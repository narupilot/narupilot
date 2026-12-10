#!/usr/bin/env python3
"""Classify commit changes for deciding whether product build/release is needed.

Unknown paths and an empty/unavailable diff fail closed as product-affecting.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import PurePosixPath


def is_operational_path(path: str) -> bool:
  normalized = PurePosixPath(path).as_posix()
  return (
    normalized in {"README.md", "AGENTS.md", ".github/pull_request_template.md"}
    or normalized.startswith("docs/")
    or normalized.startswith("scripts/narupilot/")
    or normalized.startswith("tests/narupilot/")
    or normalized.startswith(".github/workflows/narupilot-")
  )


def product_change(paths: list[str]) -> bool:
  # Missing diffs are never treated as safe documentation-only changes.
  return not paths or any(not is_operational_path(path) for path in paths)


def changed_paths(base: str, head: str, repo: str = ".") -> list[str]:
  result = subprocess.run(
    ["git", "diff", "--name-only", "--no-renames", base, head, "--"],
    cwd=repo, check=True, text=True, capture_output=True,
  )
  return [line for line in result.stdout.splitlines() if line]


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("command", choices=("classify",))
  parser.add_argument("--base", required=True)
  parser.add_argument("--head", required=True)
  parser.add_argument("--repo", default=".")
  args = parser.parse_args(argv)
  try:
    paths = changed_paths(args.base, args.head, args.repo)
  except (OSError, subprocess.CalledProcessError) as exc:
    print(f"change-scope: could not inspect diff; fail closed: {exc}", file=sys.stderr)
    print("product_change=true")
    return 0
  value = product_change(paths)
  print(f"product_change={'true' if value else 'false'}")
  if not paths:
    print("change-scope: empty diff treated as product-affecting", file=sys.stderr)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
