#!/usr/bin/env python3
"""Exact compatibility identity for Linux tinygrad model SCons cache nodes.

This identity is only a cache key. A cache hit never skips the normal SCons
build or the later model loading checks.
"""
from __future__ import annotations

import argparse
import ctypes.util
import glob
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys

SCHEMA = "nrp-linux-tinygrad-model-v1"
MODEL_DIR = "openpilot/selfdrive/modeld/models"
MODEL_TARGETS = (
  f"{MODEL_DIR}/dmonitoring_model_tinygrad.pkl",
  f"{MODEL_DIR}/driving_tinygrad.pkl",
  f"{MODEL_DIR}/dm_warp_1344x760_tinygrad.pkl",
  f"{MODEL_DIR}/dm_warp_1928x1208_tinygrad.pkl",
  f"{MODEL_DIR}/driving_warp_1344x760_tinygrad.pkl",
  f"{MODEL_DIR}/driving_warp_1928x1208_tinygrad.pkl",
)
SOURCE_FILES = (
  "SConstruct",
  "pyproject.toml",
  "uv.lock",
  "scripts/narupilot/model_build_cache.py",
  "openpilot/common/transformations/camera.py",
  "openpilot/common/transformations/model.py",
  "openpilot/system/camerad/cameras/nv12_info.py",
  "openpilot/selfdrive/modeld/SConscript",
  "tinygrad_repo/examples/openpilot/compile_onnx.py",
  "tinygrad_repo/examples/openpilot/compile_warp.py",
)
# These are the values currently selected by modeld/SConscript on generic Linux.
# Hashing that SConscript below also binds the cache to command templates/args.
LINUX_BACKEND_FLAGS = "DEV=CPU:LLVM"
ENVIRONMENT_KEYS = (
  "CI", "HOME", "PYTHONPATH", "PYTHONHOME", "LD_LIBRARY_PATH", "TMPDIR",
  "ImageOS", "ImageVersion",
  "LLVM_CONFIG", "LLVM_CONFIG_PATH", "OMP_NUM_THREADS", "OPENPILOT_HACKS",
  "JIT", "JIT_BATCH_SIZE", "FLOAT16", "NOLOCALS", "HCQ_RUNTIME_DEV",
  "SKIP_TINYGRAD_COMPILE",
)


def digest_json(value: object) -> str:
  encoded = json.dumps(value, sort_keys=True, separators=(",", ":")).encode()
  return hashlib.sha256(encoded).hexdigest()


def sha256_file(path: Path) -> str:
  h = hashlib.sha256()
  with path.open("rb") as source:
    for block in iter(lambda: source.read(1024 * 1024), b""):
      h.update(block)
  return h.hexdigest()


def tracked_modeld_paths(root: Path) -> list[str]:
  result = subprocess.check_output(
    ["git", "ls-files", "-z", "--", "openpilot/selfdrive/modeld"], cwd=root,
  ).decode().split("\0")
  # Generated tinygrad pickle files are the cache targets, never inputs.
  return sorted(path for path in result if path and not path.endswith(".pkl"))


def tinygrad_paths(root: Path) -> list[str]:
  tinygrad = root / "tinygrad_repo"
  if not tinygrad.is_dir():
    raise RuntimeError("tinygrad submodule is not materialized")
  # Match SConscript's recursive glob: every file except Python bytecode caches.
  return sorted(
    os.path.relpath(path, root)
    for path in glob.glob(str(tinygrad / "**"), recursive=True)
    if "pycache" not in path and os.path.isfile(path)
  )


def tinygrad_revision(root: Path) -> str:
  revision = subprocess.check_output(["git", "-C", "tinygrad_repo", "rev-parse", "HEAD"], cwd=root).decode().strip()
  dirty = subprocess.check_output(
    ["git", "-C", "tinygrad_repo", "status", "--porcelain", "--untracked-files=all"], cwd=root,
  )
  if dirty:
    raise RuntimeError("tinygrad submodule is not clean; model cache disabled")
  return revision


def llvm_identity() -> dict[str, str]:
  library = ctypes.util.find_library("LLVM")
  if not library:
    raise RuntimeError("libLLVM is unavailable; model cache disabled")
  config = shutil.which("llvm-config")
  version = subprocess.check_output([config, "--version"], stderr=subprocess.STDOUT).decode().strip() if config else ""
  resolved = ""
  if shutil.which("ldconfig"):
    for line in subprocess.check_output(["ldconfig", "-p"], text=True).splitlines():
      if line.strip().startswith(library + " "):
        resolved = line.rsplit("=>", 1)[-1].strip()
        break
  if not resolved or not Path(resolved).is_file():
    raise RuntimeError(f"could not resolve libLLVM to a file: {library}")
  return {"library": library, "library_sha256": sha256_file(Path(resolved)),
          "llvm_config": version, "resolved_path": resolved}


def compiler_identity() -> dict[str, str]:
  try:
    import SCons
    scons_version = str(SCons.__version__)
  except ImportError:
    scons_version = "unavailable"
  tools = {}
  for name in ("python3", "clang", "clang++", "gcc", "g++", "llvm-config", "taskset"):
    executable = shutil.which(name)
    if executable:
      try:
        version = subprocess.check_output([executable, "--version"], stderr=subprocess.STDOUT, timeout=15).decode(errors="replace")
      except (OSError, subprocess.SubprocessError):
        version = "version-unavailable"
      tools[name] = {"path": os.path.realpath(executable), "version": version}
    else:
      tools[name] = "absent"
  return {
    "python": sys.version,
    "python_executable": os.path.realpath(sys.executable),
    "scons": scons_version,
    "resolved_tools": digest_json(tools),
    **llvm_identity(),
  }


def compatibility_inputs(*, arch: str, compiler: dict[str, str], environment: dict[str, str],
                         files: dict[str, str], tinygrad_revision: str) -> dict[str, object]:
  """Build the versioned identity payload; each field must bind a cache hit."""
  return {
    "schema": SCHEMA,
    "os": "Linux",
    "arch": arch,
    "backend_flags": LINUX_BACKEND_FLAGS,
    "tinygrad_revision": tinygrad_revision,
    "compiler": compiler,
    "environment": environment,
    "files": files,
  }


def model_identity(root: Path, *, environ: dict[str, str] | None = None,
                   machine: str | None = None, compiler: dict[str, str] | None = None) -> dict[str, object]:
  if platform.system() != "Linux":
    raise RuntimeError("model cache identity is Linux-only")
  tinygrad_rev = tinygrad_revision(root)
  paths = sorted(set(list(SOURCE_FILES) + tracked_modeld_paths(root) + tinygrad_paths(root)))
  files = {}
  for relative in paths:
    path = root / relative
    if not path.is_file():
      raise RuntimeError(f"required model cache input is missing: {relative}")
    files[relative] = sha256_file(path)
  env = os.environ if environ is None else environ
  environment = {key: env.get(key, "") for key in ENVIRONMENT_KEYS}
  submodule_paths = ["", "msgq_repo", "opendbc_repo", "rednose_repo", "teleoprtc_repo", "tinygrad_repo"]
  python_paths = [str((root / path).resolve()) for path in submodule_paths]
  for path in env.get("PYTHONPATH", "").split(os.pathsep):
    if path and path not in python_paths:
      python_paths.append(path)
  environment["effective_pythonpath"] = os.pathsep.join(python_paths)
  environment["effective_tmpdir"] = env.get("TMPDIR") or "/tmp"
  inputs = compatibility_inputs(
    arch=platform.machine() if machine is None else machine,
    compiler=compiler_identity() if compiler is None else compiler,
    environment=environment,
    files=files,
    tinygrad_revision=tinygrad_rev,
  )
  return {"schema": SCHEMA, "identity": digest_json(inputs), "input_count": len(files)}


def main() -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("mode", choices=("inputs",))
  parser.parse_args()
  values = model_identity(Path.cwd())
  with Path(os.environ["GITHUB_OUTPUT"]).open("a", encoding="ascii") as output:
    for key, value in values.items():
      print(f"{key}={value}", file=output)
  print(f"Linux model cache identity: {values['identity']} ({values['input_count']} files)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
