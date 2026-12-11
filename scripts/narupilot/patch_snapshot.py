"""Export and validate a dev patch snapshot as data without executing dev code."""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import subprocess
import sys
from typing import Any

SHA_RE = re.compile(r"^[0-9a-f]{40}$")
PATCH_PREFIX = "narupilot/patches/"


class SnapshotError(RuntimeError):
  pass


def git(repo: Path, *args: str, check: bool = True) -> str:
  result = subprocess.run(["git", *args], cwd=repo, text=True, capture_output=True)
  if check and result.returncode:
    raise SnapshotError(f"git {' '.join(args)} failed: {result.stderr.strip() or result.returncode}")
  return result.stdout


def _safe_patch_path(path: str) -> bool:
  pure = PurePosixPath(path)
  return (not pure.is_absolute() and ".." not in pure.parts and "\\" not in path
          and path.startswith(PATCH_PREFIX)
          and (path == PATCH_PREFIX + "catalog.json"
               or path == PATCH_PREFIX + "dev.series"
               or path == PATCH_PREFIX + "stable.series"
               or path.startswith(PATCH_PREFIX + "versions/")))


def _safe_snapshot_path(path: str) -> bool:
  return _safe_patch_path(path) or path in {
    "narupilot/patches/operational-files.txt",
    "narupilot/patches/suppressed-upstream-workflows.json",
  }


def export_snapshot(repo: Path, commit_sha: str, destination: Path) -> dict[str, Any]:
  if not SHA_RE.fullmatch(commit_sha):
    raise SnapshotError("dev patch source must be a full commit SHA")
  head = git(repo, "rev-parse", "--verify", "refs/remotes/origin/dev-source^{commit}").strip()
  if head != commit_sha:
    raise SnapshotError(f"stale dev patch source: expected current origin/dev-source {head}, got {commit_sha}")
  git(repo, "cat-file", "-e", f"{commit_sha}^{{commit}}")
  listing = subprocess.check_output(
    ["git", "ls-tree", "-r", "-z", commit_sha, "--", "narupilot/patches"], cwd=repo)
  blobs: dict[str, tuple[str, str]] = {}
  for raw in listing.split(b"\0"):
    if not raw:
      continue
    header, path_bytes = raw.split(b"\t", 1)
    mode, kind, oid = header.decode("ascii").split()
    path = path_bytes.decode("utf-8")
    if not _safe_patch_path(path):
      continue
    if mode != "100644" or kind != "blob":
      raise SnapshotError(f"dev patch input must be a regular non-executable file: {path} ({mode} {kind})")
    blobs[path] = (mode, oid)
  catalog_path = PATCH_PREFIX + "catalog.json"
  series_path = PATCH_PREFIX + "dev.series"
  if catalog_path not in blobs or series_path not in blobs:
    raise SnapshotError("dev snapshot is missing catalog.json or dev.series")
  catalog_raw = subprocess.check_output(["git", "show", f"{commit_sha}:{catalog_path}"], cwd=repo)
  try:
    catalog = json.loads(catalog_raw)
  except json.JSONDecodeError as exc:
    raise SnapshotError(f"dev patch catalog is invalid JSON: {exc}") from exc
  if not isinstance(catalog, dict) or catalog.get("schema_version") != 1 or not isinstance(catalog.get("patches"), list):
    raise SnapshotError("dev patch catalog has an unsupported schema")
  referenced = set()
  for patch in catalog["patches"]:
    if not isinstance(patch, dict) or not isinstance(patch.get("versions"), list):
      raise SnapshotError("dev patch catalog entry is malformed")
    for version in patch["versions"]:
      if not isinstance(version, dict) or not isinstance(version.get("file"), str):
        raise SnapshotError("dev patch version file entry is malformed")
      path = version["file"]
      full = PATCH_PREFIX + path
      if not _safe_patch_path(full) or not path.startswith("versions/") or full not in blobs:
        raise SnapshotError(f"catalog references a missing or unsafe patch file: {path}")
      referenced.add(full)
  destination.mkdir(parents=True, exist_ok=True)
  manifest_files: dict[str, str] = {}
  for path in sorted({catalog_path, series_path, *referenced}):
    data = subprocess.check_output(["git", "show", f"{commit_sha}:{path}"], cwd=repo)
    target = destination / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(data)
    manifest_files[path] = hashlib.sha256(data).hexdigest()
  trusted_paths = (
    "narupilot/patches/operational-files.txt",
    "narupilot/patches/suppressed-upstream-workflows.json",
    "narupilot/patches/stable.series",
  )
  for path in trusted_paths:
    target = destination / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes((repo / path).read_bytes())
    manifest_files[path] = hashlib.sha256(target.read_bytes()).hexdigest()
  manifest = {"schema_version": 1, "dev_patch_commit_sha": commit_sha, "files": manifest_files}
  (destination / "narupilot/patches/snapshot-manifest.json").write_text(
    json.dumps(manifest, ensure_ascii=False, indent=2, sort_keys=True) + "\n", encoding="utf-8")
  return manifest


def verify_snapshot(destination: Path, expected_sha: str) -> dict[str, Any]:
  manifest_path = destination / "narupilot/patches/snapshot-manifest.json"
  try:
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
  except (OSError, json.JSONDecodeError) as exc:
    raise SnapshotError(f"patch snapshot manifest is unreadable: {exc}") from exc
  if manifest.get("schema_version") != 1 or manifest.get("dev_patch_commit_sha") != expected_sha:
    raise SnapshotError("patch snapshot manifest does not match the captured dev commit")
  files = manifest.get("files")
  if not isinstance(files, dict) or not files:
    raise SnapshotError("patch snapshot manifest has no file hashes")
  for path, expected in files.items():
    full = destination / path
    if not _safe_snapshot_path(path) or not full.is_file() or full.is_symlink():
      raise SnapshotError(f"unsafe or missing patch snapshot file: {path}")
    actual = hashlib.sha256(full.read_bytes()).hexdigest()
    if actual != expected:
      raise SnapshotError(f"patch snapshot hash mismatch: {path}")
  return manifest


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  sub = parser.add_subparsers(dest="command", required=True)
  export = sub.add_parser("export")
  export.add_argument("--repo", type=Path, required=True)
  export.add_argument("--commit-sha", required=True)
  export.add_argument("--destination", type=Path, required=True)
  verify = sub.add_parser("verify")
  verify.add_argument("--destination", type=Path, required=True)
  verify.add_argument("--commit-sha", required=True)
  args = parser.parse_args(argv)
  try:
    result = (export_snapshot(args.repo, args.commit_sha, args.destination)
              if args.command == "export" else verify_snapshot(args.destination, args.commit_sha))
    print(json.dumps(result, ensure_ascii=False, sort_keys=True))
  except (SnapshotError, OSError, subprocess.CalledProcessError, ValueError) as exc:
    print(f"patch-snapshot: failed: {exc}", file=sys.stderr)
    return 1
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
