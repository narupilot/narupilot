#!/usr/bin/env python3
"""Best-effort, short-lived build caches transported by trusted Actions artifacts.

No cache is an eligibility proof. Restore only from completed successful
protected-source runs; never restore into a privileged publisher.
"""
from __future__ import annotations

import hashlib
import io
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tarfile
import tempfile
from urllib.parse import quote

REPO = "narupilot/narupilot"
MAX_ARCHIVE_BYTES = 2 * 1024**3
SCOPES = {"dev-ci", "channel-dev-linux", "channel-dev-arm64"}


def identity(key: str, scope: str) -> tuple[str, str, str]:
  if scope not in SCOPES or not re.fullmatch(r"nrp-[A-Za-z0-9-]{1,500}", key):
    raise ValueError("invalid cache identity")
  kind = key.split("-")[1]
  if kind not in {"lfs", "uv", "scons", "agnos"}:
    raise ValueError("invalid cache kind")
  if kind == "agnos":
    if scope != "channel-dev-arm64" or not key.startswith("nrp-agnos-v1-"):
      raise ValueError("invalid AGNOS scope")
  elif not key.startswith(f"nrp-{kind}-v1-{scope}-"):
    raise ValueError("cache key and scope differ")
  compatibility = key
  if kind == "scons":
    compatibility, tree = key.rsplit("-", 1)
    if not re.fullmatch(r"[a-f0-9]{40}", tree):
      raise ValueError("SCons key lacks exact Git tree")
    compatibility += "-"
  name = f"nrp-cache-v2-{scope}-{kind}-{hashlib.sha256(compatibility.encode()).hexdigest()}"
  return kind, compatibility, name


def trusted_run(run: dict, scope: str) -> bool:
  if (run.get("status") != "completed" or run.get("conclusion") != "success"
      or (run.get("head_repository") or {}).get("full_name") != REPO):
    return False
  if scope == "dev-ci":
    return (run.get("head_branch") == "dev-source" and run.get("event") == "push"
            and run.get("path") == ".github/workflows/narupilot-dev-ci.yml")
  return (run.get("head_branch") == "main-source"
          and run.get("event") in {"push", "schedule", "workflow_dispatch"}
          and run.get("path") in {".github/workflows/narupilot-rebuild.yml",
                                  ".github/workflows/narupilot-staging.yml"})


def cache_path(kind: str, scope: str) -> Path:
  runner_temp = Path(os.environ["RUNNER_TEMP"])
  expected = {
    "lfs": Path.cwd() / ".git/lfs/objects",
    "uv": Path("/data/media/0/github/.cache/uv" if scope == "channel-dev-arm64" else "/tmp/narupilot-uv"),
    "scons": Path("/data/scons_cache" if scope == "channel-dev-arm64" else "/tmp/scons_cache"),
    "agnos": runner_temp / "narupilot-agnos/system.img.xz",
  }[kind]
  supplied = Path(os.environ["CACHE_PATH"]).absolute()
  if supplied != expected.absolute() or supplied.resolve() != supplied:
    raise ValueError("cache path outside its fixed boundary")
  return supplied


def output(**values: str) -> None:
  with Path(os.environ["GITHUB_OUTPUT"]).open("a", encoding="utf-8") as dest:
    for key, value in values.items():
      if "\n" in value or "\r" in value:
        raise ValueError("invalid multiline cache output")
      print(f"{key}={value}", file=dest)


def api(endpoint: str) -> dict:
  return json.loads(subprocess.check_output(["gh", "api", endpoint], timeout=60))


def restore(key: str, scope: str, kind: str, compatibility: str, name: str, target: Path) -> None:
  output(**{"cache-hit": "false"})
  if os.environ.get("GITHUB_REPOSITORY") != REPO:
    return
  items = api(f"repos/{REPO}/actions/artifacts?name={quote(name)}&per_page=100").get("artifacts", [])
  expected_branch = "dev-source" if scope == "dev-ci" else "main-source"
  for item in sorted(items, key=lambda row: row.get("created_at", ""), reverse=True):
    run_ref = item.get("workflow_run") or {}
    run_id = run_ref.get("id")
    if (item.get("expired") or item.get("name") != name or run_ref.get("head_branch") != expected_branch
        or not isinstance(run_id, int) or str(run_id) == os.environ.get("GITHUB_RUN_ID")
        or int(item.get("size_in_bytes", 0)) > MAX_ARCHIVE_BYTES + 1024**2):
      continue
    if not trusted_run(api(f"repos/{REPO}/actions/runs/{run_id}"), scope):
      continue
    with tempfile.TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as td:
      downloaded = Path(td)
      subprocess.run(["gh", "run", "download", str(run_id), "--repo", REPO, "--name", name,
                      "--dir", str(downloaded)], check=True, timeout=600)
      archive = downloaded / "cache.tar.gz"
      if not archive.is_file() or archive.stat().st_size > MAX_ARCHIVE_BYTES:
        raise ValueError("cache archive missing or oversized")
      target.parent.mkdir(parents=True, exist_ok=True)
      with tempfile.TemporaryDirectory(prefix=".narupilot-cache-", dir=target.parent) as stage:
        temp = Path(stage)
        with tarfile.open(archive, "r:gz") as tar:
          entries = tar.getmembers()
          for entry in entries:
            if entry.name != "manifest.json" and entry.name != "payload" and not entry.name.startswith("payload/"):
              raise ValueError("unexpected cache member")
          meta = json.load(tar.extractfile("manifest.json"))
          stored_key = meta.get("key")
          if not isinstance(stored_key, str) or meta.get("scope") != scope or identity(stored_key, scope)[1] != compatibility:
            raise ValueError("cache manifest mismatch")
          tar.extractall(temp, filter="data")
        payload = temp / "payload"
        if payload.is_symlink() or (kind == "agnos" and not payload.is_file()) or (kind != "agnos" and not payload.is_dir()):
          raise ValueError("wrong cache payload type")
        previous = temp / "previous"
        if target.exists():
          target.rename(previous)
        try:
          payload.rename(target)
        except OSError:
          if previous.exists():
            previous.rename(target)
          raise
      output(**{"cache-hit": "true" if stored_key == key else "false"})
      print(f"Restored {kind} cache from verified run {run_id}; exact={stored_key == key}")
      return
  print(f"No trusted artifact cache hit for {kind}")


def pack(key: str, scope: str, name: str, kind: str, target: Path) -> None:
  if not target.exists():
    return
  # No PR or workflow_run cache writes, even if a workflow condition regresses.
  event, ref = os.environ.get("GITHUB_EVENT_NAME"), os.environ.get("GITHUB_REF")
  if scope == "dev-ci":
    allowed = event == "push" and ref == "refs/heads/dev-source"
  else:
    allowed = event in {"push", "schedule", "workflow_dispatch"} and ref == "refs/heads/main-source"
  if os.environ.get("GITHUB_REPOSITORY") != REPO or not allowed:
    raise ValueError("cache pack is restricted to trusted protected-source events")
  folder = Path(tempfile.mkdtemp(prefix=f"nrp-cache-{kind}-", dir=os.environ["RUNNER_TEMP"]))
  archive = folder / "cache.tar.gz"
  data = json.dumps({"key": key, "scope": scope}, sort_keys=True).encode()
  with tarfile.open(archive, "w:gz", compresslevel=1) as tar:
    entry = tarfile.TarInfo("manifest.json")
    entry.size = len(data)
    entry.mode = 0o644
    tar.addfile(entry, io.BytesIO(data))
    tar.add(target, arcname="payload")
  if archive.stat().st_size > MAX_ARCHIVE_BYTES:
    archive.unlink()
    print(f"Skipping {kind} cache: exceeds 2 GiB compressed limit")
    return
  output(archive=str(archive), name=name)
  print(f"Packed {kind} cache: {archive.stat().st_size} bytes")


def main() -> int:
  try:
    key, scope = os.environ["CACHE_KEY"], os.environ["CACHE_SCOPE"]
    kind, compatibility, name = identity(key, scope)
    target = cache_path(kind, scope)
    if sys.argv[1] == "restore":
      restore(key, scope, kind, compatibility, name, target)
    elif sys.argv[1] == "pack":
      pack(key, scope, name, kind, target)
    else:
      raise ValueError("unknown cache operation")
    return 0
  except (OSError, ValueError, KeyError, TypeError, tarfile.TarError, subprocess.SubprocessError) as exc:
    print(f"::warning::Optional build cache unavailable: {exc}")
    return 1


if __name__ == "__main__":
  raise SystemExit(main())
