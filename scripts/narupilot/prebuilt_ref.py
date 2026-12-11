#!/usr/bin/env python3
"""Build a safe Git tree from a validated AGNOS prebuilt archive."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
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
      if path.parts[0] == ".git" or normalized == ".gitmodules":
        raise ValueError(f"archive contains prohibited Git metadata: {normalized}")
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


def git(*args: str, cwd: Path, env: dict[str, str] | None = None) -> str:
  result = subprocess.run(["git", *args], cwd=cwd, env=env, text=True, capture_output=True)
  if result.returncode:
    raise RuntimeError(result.stderr.strip() or f"git {' '.join(args)} failed")
  return result.stdout.strip()


def prepare_tree(repo: Path, archive: Path, provenance: dict[str, str], temp: Path) -> str:
  content = temp / "content"
  content.mkdir(parents=True)
  extract_archive(archive, content)
  (content / "narupilot-release.json").write_text(json.dumps(provenance, sort_keys=True, indent=2) + "\n", encoding="utf-8")
  index = temp / "index"
  env = dict(os.environ, GIT_INDEX_FILE=str(index))
  git("read-tree", "--empty", cwd=repo, env=env)
  git("--work-tree", str(content), "add", "-A", "--", ".", cwd=repo, env=env)
  staged = git("ls-files", "--stage", cwd=repo, env=env)
  if any(line.startswith("160000 ") for line in staged.splitlines()):
    raise ValueError("prebuilt tree contains a Git submodule gitlink")
  return git("write-tree", cwd=repo, env=env)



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
  old_sha = listing.split()[0] if listing.strip() else ""
  parents: list[str] = []
  if old_sha:
    git("fetch", "--no-tags", "origin", f"+{remote_ref}:refs/remotes/narupilot/deployment", cwd=repo)
    old_sha = git("rev-parse", "refs/remotes/narupilot/deployment", cwd=repo)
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
  parser.add_argument("--repo", type=Path, required=True)
  parser.add_argument("--archive", type=Path, required=True)
  parser.add_argument("--provenance", type=Path, required=True)
  parser.add_argument("--output", type=Path, required=True)
  args = parser.parse_args()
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
