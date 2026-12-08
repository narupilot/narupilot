#!/usr/bin/env python3
"""Build a safe Git tree from a validated AGNOS prebuilt archive."""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import tarfile
import tempfile
from pathlib import Path, PurePosixPath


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
    tf.extractall(destination, members=safe_members, filter="data")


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
