#!/usr/bin/env python3
"""Build a safe Git tree from a validated AGNOS prebuilt archive."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import stat
import subprocess
import tarfile
import tempfile
from pathlib import Path, PurePosixPath
from typing import Callable

try:
  from .runtime_channel import channel_from_archive
except ImportError:  # direct script execution from scripts/narupilot
  from runtime_channel import channel_from_archive


def extract_archive(archive: Path, destination: Path) -> None:
  """Extract regular files, directories, and safe relative symlinks only."""
  with tarfile.open(archive, "r:gz") as tf:
    members = tf.getmembers()
    safe_members = []
    seen: set[str] = set()
    for member in members:
      name = member.name.rstrip("/")
      path = PurePosixPath(name)
      # `tar czf archive.tar.gz .` emits a harmless root directory entry.
      if name in {"", "."}:
        if member.isdir():
          continue
        raise ValueError(f"archive root entry is not a directory: {member.name!r}")
      normalized = "/".join(path.parts)
      if path.is_absolute() or not path.parts or any(part in {"", ".", ".."} for part in path.parts):
        raise ValueError(f"unsafe archive path: {member.name!r}")
      if ".git" in path.parts or normalized == ".gitmodules":
        raise ValueError(f"archive contains prohibited Git metadata: {normalized}")
      if normalized == "narupilot-release.json":
        raise ValueError("archive contains the reserved Narupilot deployment provenance path")
      if normalized in seen:
        raise ValueError(f"duplicate archive path: {normalized}")
      seen.add(normalized)
      if not (member.isdir() or member.isfile() or member.issym()):
        raise ValueError(f"unsupported archive entry type: {normalized}")
      if member.issym():
        target = PurePosixPath(member.linkname)
        if target.is_absolute():
          raise ValueError(f"absolute symlink target: {normalized} -> {member.linkname}")
        stack = list(path.parent.parts)
        for part in target.parts:
          if part == "..":
            if not stack:
              raise ValueError(f"escaping symlink target: {normalized} -> {member.linkname}")
            stack.pop()
          elif part not in {"", "."}:
            stack.append(part)
      safe_members.append(member)
    try:
      tf.extractall(destination, members=safe_members, filter="data")
    except TypeError:
      # Python versions before the extraction filter API use the explicit checks above.
      tf.extractall(destination, members=safe_members)


REQUIRED_RUNTIME_EXECUTABLES = (
  "openpilot/system/camerad/camerad",
  "openpilot/system/loggerd/loggerd",
  "openpilot/system/loggerd/encoderd",
  "openpilot/system/loggerd/bootlog",
  "openpilot/selfdrive/pandad/pandad",
  "openpilot/common/hardware/comma/updater",
)


def validate_runtime_payload(root: Path) -> None:
  """Require the ARM64 runtime outputs needed by the prebuilt installation."""
  required_files = (
    "prebuilt",
    "openpilot/common/libparams_c.so",
    *REQUIRED_RUNTIME_EXECUTABLES,
  )
  for relative in required_files:
    path = root / relative
    try:
      mode = path.lstat().st_mode
    except FileNotFoundError as exc:
      raise ValueError(f"prebuilt archive is missing required runtime file: {relative}") from exc
    if not stat.S_ISREG(mode) or (relative != "prebuilt" and path.stat().st_size == 0):
      raise ValueError(f"prebuilt runtime file is missing, empty, or not regular: {relative}")
    if relative in REQUIRED_RUNTIME_EXECUTABLES and not mode & 0o111:
      raise ValueError(f"required runtime executable is not executable: {relative}")

  msgq_extensions = (
    root / "msgq_repo/msgq/_ipc.cpython-*-aarch64-linux-gnu.so",
    root / "msgq_repo/msgq/visionipc/_visionipc.cpython-*-aarch64-linux-gnu.so",
  )
  for pattern in msgq_extensions:
    matches = [path for path in pattern.parent.glob(pattern.name)
               if stat.S_ISREG(path.lstat().st_mode) and path.stat().st_size > 0]
    if len(matches) != 1:
      raise ValueError(f"prebuilt archive must contain exactly one non-empty ARM64 msgq extension matching: {pattern.relative_to(root)}")


def _blob_oid(object_format: str, content: bytes) -> str:
  digest = hashlib.new(object_format)
  digest.update(f"blob {len(content)}\0".encode("ascii"))
  digest.update(content)
  return digest.hexdigest()


def _filesystem_entries(root: Path, repo: Path) -> dict[bytes, tuple[str, str]]:
  """Return Git-representable path, mode, and blob identities without filters."""
  object_format = git("rev-parse", "--show-object-format", cwd=repo)
  if object_format not in {"sha1", "sha256"}:
    raise ValueError(f"unsupported Git object format for deployment tree comparison: {object_format}")
  entries: dict[bytes, tuple[str, str]] = {}
  for parent, directories, files in os.walk(root, topdown=True, followlinks=False):
    parent_path = Path(parent)
    # Symlinked directories are Git symlinks, not traversable directories.
    for name in list(directories):
      path = parent_path / name
      if path.is_symlink():
        directories.remove(name)
        files.append(name)
    for name in files:
      path = parent_path / name
      relative = os.fsencode(path.relative_to(root).as_posix())
      mode = path.lstat().st_mode
      if stat.S_ISLNK(mode):
        git_mode = "120000"
        data = os.fsencode(os.readlink(path))
      elif stat.S_ISREG(mode):
        git_mode = "100755" if mode & 0o111 else "100644"
        data = path.read_bytes()
      else:
        raise ValueError(f"prebuilt tree contains a non-regular filesystem entry: {os.fsdecode(relative)}")
      entries[relative] = (git_mode, _blob_oid(object_format, data))
  return entries


def verify_tree_matches_content(repo: Path, tree: str, content: Path) -> None:
  """Require exact path, blob bytes, executable bits, and symlink parity."""
  result = subprocess.run(["git", "ls-tree", "-r", "-z", "--full-tree", tree],
                          cwd=repo, capture_output=True)
  if result.returncode:
    raise RuntimeError(result.stderr.decode("utf-8", "replace").strip() or "git ls-tree failed")
  actual: dict[bytes, tuple[str, str]] = {}
  for entry in result.stdout.split(b"\0"):
    if not entry:
      continue
    header, path = entry.split(b"\t", 1)
    mode, object_type, oid = header.decode("ascii").split(" ", 2)
    if object_type != "blob":
      raise ValueError(f"prebuilt Git tree contains a non-blob entry: {os.fsdecode(path)}")
    actual[path] = (mode, oid)
  expected = _filesystem_entries(content, repo)
  if actual != expected:
    missing = sorted(os.fsdecode(path) for path in expected.keys() - actual.keys())
    unexpected = sorted(os.fsdecode(path) for path in actual.keys() - expected.keys())
    changed = sorted(os.fsdecode(path) for path in expected.keys() & actual.keys()
                     if expected[path] != actual[path])
    raise ValueError("prebuilt Git tree differs from archive contents "
                     f"(missing={missing[:8]}, unexpected={unexpected[:8]}, changed={changed[:8]})")


def git(*args: str, cwd: Path, env: dict[str, str] | None = None) -> str:
  result = subprocess.run(["git", *args], cwd=cwd, env=env, text=True, capture_output=True)
  if result.returncode:
    raise RuntimeError(result.stderr.strip() or f"git {' '.join(args)} failed")
  return result.stdout.strip()


def prepare_tree(repo: Path, archive: Path, provenance: dict[str, str], temp: Path) -> str:
  content = temp / "content"
  content.mkdir(parents=True)
  extract_archive(archive, content)
  validate_runtime_payload(content)
  (content / "narupilot-release.json").write_text(json.dumps(provenance, sort_keys=True, indent=2) + "\n", encoding="utf-8")
  index = temp / "index"
  env = dict(os.environ, GIT_INDEX_FILE=str(index))
  git("read-tree", "--empty", cwd=repo, env=env)
  git("-c", "core.filemode=true", "--work-tree", str(content), "add", "-f", "-A", "--", ".", cwd=repo, env=env)
  staged = git("ls-files", "--stage", cwd=repo, env=env)
  if any(line.startswith("160000 ") for line in staged.splitlines()):
    raise ValueError("prebuilt tree contains a Git submodule gitlink")
  tree = git("write-tree", cwd=repo, env=env)
  verify_tree_matches_content(repo, tree, content)
  return tree


def validate_archive(archive: Path, channel: str) -> None:
  """Validate the archive's required ARM64 runtime files and explicit channel marker."""
  with tempfile.TemporaryDirectory(prefix="narupilot-archive-check-") as td:
    content = Path(td) / "content"
    content.mkdir()
    extract_archive(archive, content)
    validate_runtime_payload(content)
  actual_channel = channel_from_archive(archive)
  if actual_channel != channel:
    raise ValueError(f"archive runtime channel {actual_channel!r} does not match expected channel {channel!r}")


def deployment_ref_matches(repo: Path, archive: Path, provenance: dict[str, str],
                           channel: str, published_merge_sha: str) -> bool:
  """Verify an existing distribution ref against the exact public archive tree."""
  import re

  if channel not in CHANNEL_BRANCHES or not re.fullmatch(r"[0-9a-f]{40}", published_merge_sha):
    raise ValueError("invalid channel or published merge SHA")
  branch = deployment_branch(channel)
  if provenance.get("channel") != channel:
    raise ValueError("archive provenance channel does not match deployment ref")
  archive_digest = hashlib.sha256(archive.read_bytes()).hexdigest()
  if provenance.get("artifact_sha256") != archive_digest:
    raise ValueError("archive bytes do not match their verified provenance SHA-256")
  validate_archive(archive, channel)
  with tempfile.TemporaryDirectory(prefix="narupilot-check-deployment-") as td:
    tree = prepare_tree(repo, archive, {**provenance, "published_merge_sha": published_merge_sha,
                                       "deployment_branch": branch}, Path(td))
  listing = git("ls-remote", "--heads", "origin", f"refs/heads/{branch}", cwd=repo)
  rows = [line.split() for line in listing.splitlines() if line.strip()]
  if not rows:
    return False
  if len(rows) != 1 or len(rows[0]) != 2 or rows[0][1] != f"refs/heads/{branch}" or not re.fullmatch(r"[0-9a-f]{40}", rows[0][0]):
    raise ValueError(f"remote deployment ref {branch} did not resolve to exactly one full commit SHA")
  remote_sha = rows[0][0]
  tracking_ref = f"refs/remotes/narupilot/deployment/{branch}"
  git("fetch", "--no-tags", "origin", f"+refs/heads/{branch}:{tracking_ref}", cwd=repo)
  fetched_sha = git("rev-parse", f"{tracking_ref}^{{commit}}", cwd=repo)
  if fetched_sha != remote_sha:
    raise ValueError("deployment ref moved while its tree was being verified")
  if git("rev-parse", f"{remote_sha}^{{tree}}", cwd=repo) != tree:
    return False
  try:
    deployed = json.loads(git("show", f"{remote_sha}:narupilot-release.json", cwd=repo))
  except (json.JSONDecodeError, RuntimeError) as exc:
    raise ValueError("deployment ref has invalid narupilot-release.json provenance") from exc
  expected = {**provenance, "published_merge_sha": published_merge_sha, "deployment_branch": branch}
  if deployed != expected:
    return False
  message = git("show", "-s", "--format=%B", remote_sha, cwd=repo)
  expected_lines = {
    f"Narupilot-Channel: {channel}",
    f"Narupilot-Candidate-SHA: {published_merge_sha}",
    f"Narupilot-Merge-SHA: {published_merge_sha}",
    f"Narupilot-Source-SHA: {provenance.get('source_sha', '')}",
    f"Narupilot-Staging-SHA: {provenance.get('staging_sha', '')}",
    f"Narupilot-Patchset-SHA: {provenance.get('patchset_sha', '')}",
    f"Narupilot-Artifact-SHA256: {provenance.get('artifact_sha256', '')}",
    "Narupilot-Device-Validation: not_performed",
  }
  lines = message.splitlines()
  if any(lines.count(line) != 1 for line in expected_lines):
    return False
  parents = git("rev-list", "--parents", "-n", "1", remote_sha, cwd=repo).split()[1:]
  return published_merge_sha in parents



CHANNEL_BRANCHES = {"dev": "dev", "stable": "main"}
LEGACY_CHANNEL_BRANCHES = {"dev": "dev-prebuilt", "stable": "main-prebuilt"}


def deployment_branch(channel: str) -> str:
  try:
    return CHANNEL_BRANCHES[channel]
  except KeyError as exc:
    raise ValueError(f"unsupported deployment channel: {channel}") from exc


def publish_distribution_ref(repo: Path, archive: Path, provenance: dict[str, str],
                             channel: str, published_merge_sha: str,
                             before_push: Callable[[], None] | None = None) -> dict[str, str]:
  """Publish verified product bytes through a non-forced fast-forward deployment ref."""
  import re

  if channel not in CHANNEL_BRANCHES:
    raise ValueError(f"unsupported deployment channel: {channel}")
  if not re.fullmatch(r"[0-9a-f]{40}", published_merge_sha):
    raise ValueError("published source merge SHA must be a full commit SHA")
  if provenance.get("channel") != channel:
    raise ValueError("artifact channel does not match deployment ref")
  if provenance.get("device_validation_status") != "not_performed":
    raise ValueError("artifact must explicitly record device_validation_status=not_performed")
  if provenance.get("runtime_channel_schema") != 1:
    raise ValueError("new device distribution must declare runtime_channel_schema=1")
  for key, pattern in (("candidate_sha", r"[0-9a-f]{40}"), ("source_sha", r"[0-9a-f]{40}"),
                       ("staging_sha", r"[0-9a-f]{40}"), ("patchset_sha", r"[0-9a-f]{64}"),
                       ("artifact_sha256", r"[0-9a-f]{64}")):
    if not re.fullmatch(pattern, str(provenance.get(key, ""))):
      raise ValueError(f"verified provenance {key} is missing or malformed")
  branch = deployment_branch(channel)
  archive_digest = hashlib.sha256(archive.read_bytes()).hexdigest()
  if provenance["artifact_sha256"] != archive_digest:
    raise ValueError("artifact archive bytes do not match the provenance SHA-256")
  runtime_channel = channel_from_archive(archive)
  if runtime_channel != provenance.get("channel"):
    raise ValueError("artifact runtime channel marker does not match provenance")
  git("cat-file", "-e", f"{published_merge_sha}^{{commit}}", cwd=repo)
  git("merge-base", "--is-ancestor", str(provenance["source_sha"]), published_merge_sha, cwd=repo)
  with tempfile.TemporaryDirectory(prefix="narupilot-deploy-ref-") as td:
    temp = Path(td)
    tree = prepare_tree(repo, archive, {**provenance, "published_merge_sha": published_merge_sha,
                                       "deployment_branch": branch}, temp)
  remote_ref = f"refs/heads/{branch}"
  listing = git("ls-remote", "--heads", "origin", remote_ref, cwd=repo)
  rows = [line.split() for line in listing.splitlines() if line.strip()]
  if len(rows) > 1 or (rows and (len(rows[0]) != 2 or rows[0][1] != remote_ref
                                 or not re.fullmatch(r"[0-9a-f]{40}", rows[0][0]))):
    raise ValueError(f"remote deployment ref {branch} did not resolve to exactly one full commit SHA")
  old_sha = rows[0][0] if rows else ""
  parents: list[str] = []
  if old_sha:
    tracking_ref = f"refs/remotes/narupilot/deployment/{branch}"
    git("fetch", "--no-tags", "origin", f"+{remote_ref}:{tracking_ref}", cwd=repo)
    old_sha = git("rev-parse", tracking_ref, cwd=repo)
    old_tree = git("rev-parse", f"{old_sha}^{{tree}}", cwd=repo)
    old_message = git("show", "-s", "--format=%B", old_sha, cwd=repo)
    if old_tree == tree and f"Narupilot-Merge-SHA: {published_merge_sha}" in old_message:
      return {"branch": branch, "commit_sha": old_sha, "status": "unchanged"}
    old_metadata = json.loads(git("show", f"{old_sha}:narupilot-release.json", cwd=repo))
    previous_merge = old_metadata.get("published_merge_sha")
    # Renaming the ref leaves the already-published bytes intact. Compare the
    # entire verified Git tree with only the historic metadata spelling.
    if (previous_merge == published_merge_sha
        and old_metadata.get("deployment_branch") == LEGACY_CHANNEL_BRANCHES[channel]
        and f"Narupilot-Merge-SHA: {published_merge_sha}" in old_message):
      with tempfile.TemporaryDirectory(prefix="narupilot-legacy-deploy-ref-") as td:
        legacy_tree = prepare_tree(repo, archive, {**provenance, "published_merge_sha": published_merge_sha,
                                                  "deployment_branch": LEGACY_CHANNEL_BRANCHES[channel]}, Path(td))
      if old_tree == legacy_tree:
        return {"branch": branch, "commit_sha": old_sha, "status": "unchanged"}
    if not isinstance(previous_merge, str) or not re.fullmatch(r"[0-9a-f]{40}", previous_merge):
      raise ValueError("existing deployment ref has no valid source-merge provenance")
    git("merge-base", "--is-ancestor", previous_merge, published_merge_sha, cwd=repo)
    parents.append(old_sha)
  parents.append(published_merge_sha)
  message = "\n".join([
    f"narupilot: publish verified {channel} prebuilt",
    "",
    f"Narupilot-Channel: {channel}",
    f"Narupilot-Candidate-SHA: {published_merge_sha}",
    f"Narupilot-Merge-SHA: {published_merge_sha}",
    f"Narupilot-Source-SHA: {provenance['source_sha']}",
    f"Narupilot-Staging-SHA: {provenance['staging_sha']}",
    f"Narupilot-Patchset-SHA: {provenance['patchset_sha']}",
    f"Narupilot-Artifact-SHA256: {provenance['artifact_sha256']}",
    "Narupilot-Device-Validation: not_performed",
  ])
  commit_args = ["-c", "user.name=narupilot automation", "-c",
                 "user.email=41898282+github-actions[bot]@users.noreply.github.com",
                 "commit-tree", tree]
  for parent in parents:
    commit_args.extend(["-p", parent])
  commit_args.extend(["-m", message])
  commit_sha = git(*commit_args, cwd=repo)
  # Re-read mutable source/staging state immediately before the normal push.
  # A failed callback, race, or branch protection rejection leaves the old ref intact.
  if before_push is not None:
    before_push()
  git("push", "origin", f"{commit_sha}:{remote_ref}", cwd=repo)
  observed = git("ls-remote", "--heads", "origin", remote_ref, cwd=repo).split()
  if not observed or observed[0] != commit_sha:
    raise RuntimeError("deployment ref did not resolve to the exact verified commit after push")
  return {"branch": branch, "commit_sha": commit_sha, "status": "published"}

def main() -> int:
  parser = argparse.ArgumentParser()
  sub = parser.add_subparsers(dest="command", required=True)
  prepare = sub.add_parser("prepare-tree")
  prepare.add_argument("--repo", type=Path, required=True)
  prepare.add_argument("--archive", type=Path, required=True)
  prepare.add_argument("--provenance", type=Path, required=True)
  prepare.add_argument("--output", type=Path, required=True)
  validate = sub.add_parser("validate-archive")
  validate.add_argument("--archive", type=Path, required=True)
  validate.add_argument("--channel", choices=sorted(CHANNEL_BRANCHES), required=True)
  check = sub.add_parser("check-deployment")
  check.add_argument("--repo", type=Path, required=True)
  check.add_argument("--archive", type=Path, required=True)
  check.add_argument("--provenance", type=Path, required=True)
  check.add_argument("--channel", choices=sorted(CHANNEL_BRANCHES), required=True)
  check.add_argument("--merge-sha", required=True)
  args = parser.parse_args()
  if args.command == "validate-archive":
    validate_archive(args.archive, args.channel)
    print("valid")
  elif args.command == "check-deployment":
    provenance = json.loads(args.provenance.read_text(encoding="utf-8"))
    print("true" if deployment_ref_matches(args.repo, args.archive, provenance, args.channel, args.merge_sha) else "false")
  else:
    provenance = json.loads(args.provenance.read_text(encoding="utf-8"))
    with tempfile.TemporaryDirectory(prefix="narupilot-prebuilt-") as td:
      tree = prepare_tree(args.repo, args.archive, provenance, Path(td))
    args.output.write_text(tree + "\n", encoding="ascii")
    print(tree)
  return 0


if __name__ == "__main__":
  try:
    raise SystemExit(main())
  except (OSError, ValueError, RuntimeError, tarfile.TarError, json.JSONDecodeError) as exc:
    raise SystemExit(f"prebuilt-ref: blocked: {exc}")
