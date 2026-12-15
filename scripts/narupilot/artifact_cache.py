#!/usr/bin/env python3
"""Best-effort, short-lived build caches transported by trusted Actions artifacts.

No cache is an eligibility proof. Restore only from completed successful
protected-source runs; never restore into a privileged publisher.
"""
from __future__ import annotations

import gzip
import hashlib
import io
import json
import os
from pathlib import Path
from pathlib import PurePosixPath
import re
import subprocess
import sys
import tarfile
import tempfile
import time
from urllib.parse import quote
import zlib

REPO = "narupilot/narupilot"
MAX_ARCHIVE_BYTES = 2 * 1024**3
MAX_ARCHIVE_UNPACKED_BYTES = 20 * 1024**3
SCOPES = {"dev-ci", "channel-dev-linux", "channel-dev-arm64"}


def _identity_parts(key: str, scope: str) -> tuple[str, str]:
  """Return kind and scope-neutral compatibility identity for an artifact."""
  if scope not in SCOPES or not re.fullmatch(r"nrp-[A-Za-z0-9-]{1,500}", key):
    raise ValueError("invalid cache identity")
  kind = key.split("-", 2)[1]
  if kind not in {"lfs", "uv", "scons", "model", "agnos"}:
    raise ValueError("invalid cache kind")

  if kind == "lfs":
    match = re.fullmatch(r"nrp-lfs-v2-([a-f0-9]{64})", key)
    if not match:
      raise ValueError("invalid LFS cache key")
    # LFS objects are content addressed. The subsequent git-lfs fsck validates
    # the downloaded payload, so the same object set is safe on every runner.
    return kind, f"lfs-v2-{match.group(1)}"

  if kind == "uv":
    match = re.fullmatch(r"nrp-uv-v2-([A-Za-z0-9_.-]{1,40})-([a-f0-9]{64})(?:-([a-f0-9]{64}))?", key)
    if not match:
      raise ValueError("invalid uv cache key")
    arch, deps, image = match.groups()
    arch = arch.lower()
    if (scope == "channel-dev-arm64") != ("arm" in arch or "aarch" in arch):
      raise ValueError("uv cache architecture and scope differ")
    if (scope == "channel-dev-arm64") != (image is not None):
      raise ValueError("uv cache image fingerprint and scope differ")
    return kind, f"uv-v2-{arch}-{deps}" + (f"-{image}" if image else "")

  if kind == "scons":
    # Linux keys: arch, toolchain, build-input fingerprint, source tree.
    # ARM64 additionally pins the system image and workflow/toolchain identity.
    match = re.fullmatch(r"nrp-scons-v2-([A-Za-z0-9_.-]{1,40})-([a-f0-9]{64})-([a-f0-9]{64})-([a-f0-9]{40})", key)
    if match:
      if scope == "channel-dev-arm64":
        raise ValueError("Linux SCons key used in ARM64 scope")
      arch, toolchain, build, _tree = match.groups()
      return kind, f"scons-v2-linux-{arch}-{toolchain}-{build}-"
    match = re.fullmatch(r"nrp-scons-v2-([A-Za-z0-9_.-]{1,40})-([a-f0-9]{64})-([a-f0-9]{64})-([a-f0-9]{64})-([a-f0-9]{40})", key)
    if match:
      if scope != "channel-dev-arm64":
        raise ValueError("ARM64 SCons key used in Linux scope")
      arch, image, workflow, build, _tree = match.groups()
      return kind, f"scons-v2-arm64-{arch}-{image}-{workflow}-{build}-"
    raise ValueError("invalid SCons cache key")

  if kind == "model":
    match = re.fullmatch(r"nrp-model-v1-(dev-ci|channel-dev-linux)-([A-Za-z0-9_.-]{1,40})-([a-f0-9]{64})", key)
    if not match or match.group(1) != scope or scope == "channel-dev-arm64":
      raise ValueError("invalid model cache key or scope")
    _, arch, contract = match.groups()
    if "arm" in arch.lower() or "aarch" in arch.lower():
      raise ValueError("model cache is Linux-only")
    return kind, f"model-v1-linux-{arch.lower()}-{contract}"

  if kind == "agnos":
    if scope != "channel-dev-arm64" or not key.startswith("nrp-agnos-v1-"):
      raise ValueError("invalid AGNOS scope")
    return kind, key
  raise ValueError("invalid cache identity")


def identity(key: str, scope: str) -> tuple[str, str, str]:
  kind, compatibility = _identity_parts(key, scope)
  name = f"nrp-cache-v3-{kind}-{hashlib.sha256(compatibility.encode()).hexdigest()}"
  return kind, compatibility, name


def trusted_run(run: dict, scope: str) -> bool:
  if (run.get("status") != "completed" or run.get("conclusion") != "success"
      or (run.get("head_repository") or {}).get("full_name") != REPO):
    return False
  if scope == "dev-ci":
    return (run.get("head_branch") == "dev-source" and run.get("event") == "push"
            and str(run.get("path", "")).removeprefix("/") == ".github/workflows/narupilot-dev-ci.yml")
  if scope in {"channel-dev-linux", "channel-dev-arm64"} and run.get("head_branch") == "dev-source":
    return (run.get("event") == "push"
            and str(run.get("path", "")).removeprefix("/") == ".github/workflows/narupilot-dev-ci.yml")
  path = str(run.get("path", "")).removeprefix("/")
  return (run.get("head_branch") == "main-source"
          and run.get("event") in {"push", "schedule", "workflow_dispatch", "workflow_run"}
          and path in {".github/workflows/narupilot-rebuild.yml",
                       ".github/workflows/narupilot-staging.yml"}
          and (run.get("event") != "workflow_run" or path == ".github/workflows/narupilot-rebuild.yml"))


def verified_run(run_id: int, run_ref: dict, scope: str) -> dict | None:
  """Bind an artifact to its completed run and the active trusted workflow."""
  run = api(f"repos/{REPO}/actions/runs/{run_id}")
  if (run.get("id") != run_id or run.get("head_sha") != run_ref.get("head_sha")
      or (run_ref.get("workflow_id") is not None and run.get("workflow_id") != run_ref.get("workflow_id"))
      or not isinstance(run.get("workflow_id"), int) or not trusted_run(run, scope)):
    return None
  workflow = api(f"repos/{REPO}/actions/workflows/{run['workflow_id']}")
  if (workflow.get("id") != run["workflow_id"] or workflow.get("state") != "active"
      or str(workflow.get("path", "")).removeprefix("/") != str(run.get("path", "")).removeprefix("/")):
    return None
  return run


def cache_path(kind: str, scope: str) -> Path:
  runner_temp = Path(os.environ["RUNNER_TEMP"])
  expected = {
    "lfs": Path.cwd() / ".git/lfs/objects",
    "uv": Path("/data/media/0/github/.cache/uv" if scope == "channel-dev-arm64" else "/tmp/narupilot-uv"),
    "scons": Path("/data/scons_cache" if scope == "channel-dev-arm64" else "/tmp/scons_cache"),
    "model": Path("/tmp/model_scons_cache"),
    "agnos": runner_temp / "narupilot-agnos/system.img.xz",
  }[kind]
  supplied = Path(os.environ["CACHE_PATH"]).absolute()
  if supplied != expected.absolute() or supplied.resolve() != supplied:
    raise ValueError("cache path outside its fixed boundary")
  return supplied


def _scons_cache_snapshot(target: Path) -> str:
  """Fingerprint SCons cache entries cheaply to detect newly built nodes."""
  entries = []
  for path in sorted(target.rglob("*")):
    if path.is_file() and not path.is_symlink():
      stat = path.stat()
      entries.append((path.relative_to(target).as_posix(), stat.st_size, stat.st_mtime_ns))
  return hashlib.sha256(json.dumps(entries, separators=(",", ":")).encode()).hexdigest()


def _scons_refresh_marker(name: str) -> Path:
  digest = hashlib.sha256(name.encode()).hexdigest()
  return Path(os.environ["RUNNER_TEMP"]) / f"narupilot-scons-refresh-{digest}.json"


def output(**values: str) -> None:
  with Path(os.environ["GITHUB_OUTPUT"]).open("a", encoding="utf-8") as dest:
    for key, value in values.items():
      if "\n" in value or "\r" in value:
        raise ValueError("invalid multiline cache output")
      print(f"{key}={value}", file=dest)


def api(endpoint: str) -> dict:
  return json.loads(subprocess.check_output(["gh", "api", endpoint], timeout=60))


def _cache_data_file(path: PurePosixPath) -> bool:
  # An initialized uv cache can contain just these bookkeeping files.
  return path.name not in {".gitignore", ".lock", "CACHEDIR.TAG"}


def _read_manifest(tar: tarfile.TarFile, kind: str, compatibility: str, name: str) -> tuple[str, str]:
  entry = tar.next()
  if entry is None or entry.name != "manifest.json" or not entry.isfile() or entry.size > 64 * 1024:
    raise ValueError("cache manifest missing or invalid")
  stream = tar.extractfile(entry)
  if stream is None:
    raise ValueError("cache manifest missing or invalid")
  with stream:
    meta = json.load(stream)
  if not isinstance(meta, dict):
    raise ValueError("cache manifest mismatch")
  stored_key, producer_scope = meta.get("key"), meta.get("scope")
  if not isinstance(stored_key, str) or not isinstance(producer_scope, str) or producer_scope not in SCOPES:
    raise ValueError("cache manifest mismatch")
  if identity(stored_key, producer_scope) != (kind, compatibility, name):
    raise ValueError("cache manifest mismatch")
  return stored_key, producer_scope


def _extract_payload(tar: tarfile.TarFile, destination: Path, kind: str) -> Path:
  names: set[str] = set()
  unpacked_bytes = 0
  has_data = False
  for entry in iter(tar.next, None):
    path = PurePosixPath(entry.name)
    if (entry.name in names or path.as_posix() != entry.name or path.is_absolute() or ".." in path.parts or "\\" in entry.name
        or (entry.name != "payload" and (kind == "agnos" or not entry.name.startswith("payload/")))):
      raise ValueError("unexpected cache member")
    if entry.name == "payload" and not (entry.isfile() if kind == "agnos" else entry.isdir()):
      raise ValueError("wrong cache payload type")
    names.add(entry.name)
    if entry.isfile():
      unpacked_bytes += entry.size
      has_data |= kind != "uv" or _cache_data_file(path)
    elif not entry.isdir() and not (kind == "uv" and entry.issym() and not Path(entry.linkname).is_absolute()):
      raise ValueError("cache contains a link or special file")
    if unpacked_bytes > MAX_ARCHIVE_UNPACKED_BYTES:
      raise ValueError("cache archive expands beyond the size limit")
    tar.extract(entry, destination, filter="data")
  if "payload" not in names or not has_data:
    raise ValueError("cache payload missing or empty")

  payload = destination / "payload"
  if kind != "agnos":
    for entry in payload.rglob("*"):
      if kind == "uv" and entry.is_symlink() and entry.resolve().is_relative_to(payload):
        continue
      if entry.is_symlink() or not (entry.is_file() or entry.is_dir()):
        raise ValueError("cache payload contains a link or special file")
  return payload


def restore(key: str, scope: str, kind: str, compatibility: str, name: str, target: Path) -> None:
  output(**{"cache-hit": "false", "cache-exact": "false"})
  if os.environ.get("GITHUB_REPOSITORY") != REPO:
    return
  items = api(f"repos/{REPO}/actions/artifacts?name={quote(name)}&per_page=100").get("artifacts", [])
  for item in sorted(items, key=lambda row: row.get("created_at", ""), reverse=True):
    run_ref = item.get("workflow_run") or {}
    run_id = run_ref.get("id")
    if (item.get("expired") or item.get("name") != name
        or not isinstance(run_id, int) or str(run_id) == os.environ.get("GITHUB_RUN_ID")
        or int(item.get("size_in_bytes", 0)) > MAX_ARCHIVE_BYTES + 1024**2):
      continue
    # Reject untrusted/fork runs before downloading or parsing any archive.
    # Determine producer from GitHub, not from the untrusted archive.
    producer = "dev-ci" if run_ref.get("head_branch") == "dev-source" else "channel-dev-linux"
    run = verified_run(run_id, run_ref, producer)
    if run is None:
      continue
    with tempfile.TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as td:
      downloaded = Path(td)
      download_start = time.monotonic()
      subprocess.run(["gh", "run", "download", str(run_id), "--repo", REPO, "--name", name,
                      "--dir", str(downloaded)], check=True, timeout=600)
      archive = downloaded / "cache.tar.gz"
      if not archive.is_file() or archive.stat().st_size > MAX_ARCHIVE_BYTES:
        raise ValueError("cache archive missing or oversized")
      download_elapsed = time.monotonic() - download_start
      archive_bytes = archive.stat().st_size
      unpack_start = time.monotonic()
      target.parent.mkdir(parents=True, exist_ok=True)
      with tempfile.TemporaryDirectory(prefix=".narupilot-cache-", dir=target.parent) as stage:
        temp = Path(stage)
        # Read the manifest and extract in archive order. Seeking back through
        # a large gzip stream repeats decompression even when network is fast.
        try:
          with gzip.open(archive, "rb") as compressed, tarfile.open(fileobj=compressed, mode="r|") as tar:
            stored_key, producer_scope = _read_manifest(tar, kind, compatibility, name)
            if (producer_scope == "dev-ci") != (producer == "dev-ci") or not trusted_run(run, producer_scope):
              continue
            payload = _extract_payload(tar, temp, kind)
            # Finish the gzip stream so its checksum is verified. The archive
            # writer adds at most one tar record of padding.
            padding = tar.fileobj.read(tarfile.RECORDSIZE + 1)
            if len(padding) > tarfile.RECORDSIZE or any(padding):
              raise ValueError("unexpected data after cache payload")
        except (gzip.BadGzipFile, EOFError, zlib.error) as exc:
          raise tarfile.ReadError("invalid cache gzip stream") from exc
        previous = temp / "previous"
        if target.exists():
          target.rename(previous)
        try:
          payload.rename(target)
        except OSError:
          if previous.exists():
            previous.rename(target)
          raise
      exact = stored_key == key
      # A compatible SCons cache can satisfy the lookup even when its source
      # tree suffix differs. Keep exactness separate so the workflow can
      # refresh this bucket after the current build adds newly generated nodes.
      if kind == "scons" and not exact:
        _scons_refresh_marker(name).write_text(json.dumps({
          "target": str(target.resolve()), "snapshot": _scons_cache_snapshot(target),
        }), encoding="utf-8")
      output(**{"cache-hit": "true", "cache-exact": str(exact).lower()})
      unpack_elapsed = time.monotonic() - unpack_start
      print(f"Restored {kind} cache from verified run {run_id}; exact={exact}; {archive_bytes} bytes; "
            + f"download={download_elapsed:.1f}s, verify/extract={unpack_elapsed:.1f}s")
      return
  print(f"No trusted artifact cache hit for {kind}")


def pack(key: str, scope: str, name: str, kind: str, target: Path) -> None:
  if not target.exists():
    return
  # Only verified protected sources may refresh shared caches.
  event, ref = os.environ.get("GITHUB_EVENT_NAME"), os.environ.get("GITHUB_REF")
  if scope == "dev-ci":
    allowed = event == "push" and ref == "refs/heads/dev-source"
  else:
    allowed = event in {"push", "schedule", "workflow_dispatch"} and ref == "refs/heads/main-source"
    if event == "workflow_run" and scope in {"channel-dev-linux", "channel-dev-arm64"}:
      allowed = verified_dev_push_origin()
  if os.environ.get("GITHUB_REPOSITORY") != REPO or not allowed:
    raise ValueError("cache pack is restricted to trusted protected-source events")
  if kind == "agnos":
    if target.is_symlink() or not target.is_file():
      raise ValueError("AGNOS cache must be a regular file")
  else:
    if target.is_symlink() or not target.is_dir():
      raise ValueError("directory cache must be a regular directory")
    has_data = False
    for entry in target.rglob("*"):
      if kind == "uv" and entry.is_symlink() and not entry.readlink().is_absolute() and entry.resolve().is_relative_to(target.resolve()):
        continue
      if entry.is_symlink() or not (entry.is_file() or entry.is_dir()):
        raise ValueError("cache payload contains a link or special file")
      if entry.is_file() and (kind != "uv" or _cache_data_file(PurePosixPath(entry.name))):
        has_data = True
    if not has_data:
      print(f"Skipping {kind} cache: no reusable files")
      return
  if kind == "model" and not key.startswith(f"nrp-model-v1-{scope}-"):
    raise ValueError("model cache producer scope differs from key")
  if kind == "scons":
    marker = _scons_refresh_marker(name)
    if marker.is_file():
      try:
        baseline = json.loads(marker.read_text(encoding="utf-8"))
      finally:
        marker.unlink(missing_ok=True)
      if (baseline.get("target") == str(target.resolve())
          and baseline.get("snapshot") == _scons_cache_snapshot(target)):
        print("Skipping SCons cache refresh: no new cache nodes were written")
        return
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


def verified_dev_push_origin() -> bool:
  """Allow trusted main-source refreshes only for the exact current dev CI push."""
  expected = os.environ.get("CACHE_ORIGIN_SHA", "")
  if (not re.fullmatch(r"[a-f0-9]{40}", expected)
      or os.environ.get("GITHUB_REPOSITORY") != REPO
      or os.environ.get("GITHUB_REF") != "refs/heads/main-source"
      or os.environ.get("GITHUB_WORKFLOW_REF") != f"{REPO}/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source"):
    return False
  try:
    payload = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text(encoding="utf-8"))
    source_run = payload["workflow_run"]
    run_id = source_run.get("id")
    if (not isinstance(run_id, int) or source_run.get("head_sha") != expected
        or source_run.get("head_branch") != "dev-source"
        or (source_run.get("head_repository") or {}).get("full_name") != REPO
        or source_run.get("event") != "push" or source_run.get("conclusion") != "success"):
      return False
    run = verified_run(run_id, source_run, "dev-ci")
    if run is None or run.get("head_sha") != expected:
      return False
    remote = subprocess.check_output(["git", "remote", "get-url", "origin"], text=True, timeout=30).strip().rstrip("/")
    if remote not in {f"https://github.com/{REPO}", f"https://github.com/{REPO}.git",
                      f"git@github.com:{REPO}", f"git@github.com:{REPO}.git"}:
      return False
    origin = subprocess.check_output(
      ["git", "ls-remote", "origin", "refs/heads/dev-source"],
      text=True, stderr=subprocess.STDOUT, timeout=60,
    ).split()
    return bool(origin and origin[0] == expected)
  except (KeyError, OSError, ValueError, TypeError, subprocess.SubprocessError, json.JSONDecodeError):
    return False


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
