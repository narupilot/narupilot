#!/usr/bin/env python3
"""Cache fingerprints for read-only builds, never publication eligibility."""
from __future__ import annotations

import argparse
import hashlib
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys


def digest(parts: list[bytes]) -> str:
  h = hashlib.sha256()
  for part in parts:
    h.update(len(part).to_bytes(8, "big"))
    h.update(part)
  return h.hexdigest()


def git(*args: str) -> bytes:
  return subprocess.check_output(["git", *args])


def fingerprints() -> dict[str, str]:
  # Only immutable tracked Git objects are used; no generated build outputs.
  rows = git("ls-tree", "-r", "-z", "HEAD").split(b"\0")
  links, deps, model = [], [], []
  for row in filter(None, rows):
    meta, path = row.split(b"\t", 1)
    if meta.startswith(b"160000 "):
      links.append(row)
    if path.rsplit(b"/", 1)[-1] in {b"uv.lock", b"pyproject.toml", b".python-version", b"uv.toml"}:
      deps.append(row)
    if (path.rsplit(b"/", 1)[-1] in {b"SConstruct", b"SConscript"}
        or path.startswith((b"site_scons/", b"openpilot/selfdrive/modeld/",
                            b"openpilot/common/transformations/", b"openpilot/system/camerad/cameras/"))
        or path in {b"tools/setup_dependencies.sh", b"tools/op.sh"}):
      model.append(row)
  if not deps or not links or not model:
    raise RuntimeError("cache fingerprint requires the complete tracked source tree")
  # The existing pull + git lfs fsck still verifies required objects.
  listing = git("lfs", "ls-files", "--long")
  oids = sorted({line.split()[0] for line in listing.splitlines() if line.split()})
  if any(not re.fullmatch(rb"[0-9a-f]{64}", oid) for oid in oids):
    raise RuntimeError("unexpected Git LFS object ID")
  tree = git("rev-parse", "HEAD^{tree}").decode().strip()
  return {"tree": tree, "lfs": digest(oids), "deps": digest(links + deps),
          "build": digest(links + deps + model)}


def toolchain() -> str:
  parts = [platform.machine().encode(), platform.system().encode(),
           os.environ.get("ImageOS", "").encode(), os.environ.get("ImageVersion", "").encode(),
           sys.version.encode(), sys.executable.encode()]
  for name in ("gcc", "g++", "clang", "clang++", "ld", "scons", "uv"):
    exe = shutil.which(name)
    parts.append(name.encode())
    if exe:
      parts.append(subprocess.check_output([exe, "--version"], stderr=subprocess.STDOUT))
    else:
      parts.append(b"absent")
  return digest(parts)


def main() -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("mode", choices=("inputs", "toolchain"))
  args = parser.parse_args()
  values = fingerprints() if args.mode == "inputs" else {"toolchain": toolchain()}
  with Path(os.environ["GITHUB_OUTPUT"]).open("a", encoding="ascii") as output:
    for key, value in values.items():
      print(f"{key}={value}", file=output)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
