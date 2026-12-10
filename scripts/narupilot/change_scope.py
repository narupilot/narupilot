#!/usr/bin/env python3
"""Classify commit changes for deciding whether product build/release is needed.

Unknown paths and an empty/unavailable diff fail closed as product-affecting.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import PurePosixPath

OWNERSHIP_FILE = "narupilot/patches/operational-files.txt"


def is_operational_path(path: str) -> bool:
  normalized = PurePosixPath(path).as_posix()
  return (
    normalized in {"README.md", "AGENTS.md", ".github/pull_request_template.md"}
    or normalized.startswith("docs/")
    or normalized.startswith("scripts/narupilot/")
    or normalized.startswith("tests/narupilot/")
    or normalized.startswith(".github/workflows/narupilot-")
  )


def docs_patch_ownership_only(diff: str) -> bool:
  """Allow only adding the docs/patches ownership glob to the product filter."""
  added = []
  removed = []
  for line in diff.splitlines():
    if line.startswith("+++") or line.startswith("---") or not line:
      continue
    if line.startswith("+"):
      added.append(line[1:])
    elif line.startswith("-"):
      removed.append(line[1:])
  return added == ["docs/patches/**"] and not removed


def product_change(paths: list[str], ownership_diff: str | None = None) -> bool:
  # Missing diffs are never treated as safe documentation-only changes.
  if not paths:
    return True
  for path in paths:
    if is_operational_path(path):
      continue
    if path == OWNERSHIP_FILE and ownership_diff is not None and docs_patch_ownership_only(ownership_diff):
      continue
    return True
  return False


def git_output(args: list[str], repo: str = ".") -> str:
  return subprocess.run(args, cwd=repo, check=True, text=True, capture_output=True).stdout


def changed_paths(base: str, head: str, repo: str = ".") -> list[str]:
  output = git_output(
    ["git", "diff", "--name-only", "--no-renames", base, head, "--"],
    repo=repo,
  )
  return [line for line in output.splitlines() if line]


def classify(base: str, head: str, repo: str = ".") -> bool:
  paths = changed_paths(base, head, repo)
  ownership_diff = ""
  if OWNERSHIP_FILE in paths:
    ownership_diff = git_output(
      ["git", "diff", "--no-ext-diff", "--unified=0", base, head, "--", OWNERSHIP_FILE],
      repo=repo,
    )
  return product_change(paths, ownership_diff if ownership_diff else None)


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("command", choices=("classify",))
  parser.add_argument("--base", required=True)
  parser.add_argument("--head", required=True)
  parser.add_argument("--repo", default=".")
  args = parser.parse_args(argv)
  try:
    value = classify(args.base, args.head, args.repo)
  except (OSError, subprocess.CalledProcessError) as exc:
    print(f"change-scope: could not inspect diff; fail closed: {exc}", file=sys.stderr)
    print("product_change=true")
    return 0
  print(f"product_change={'true' if value else 'false'}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
