#!/usr/bin/env python3
"""Build a safe Git tree from a validated AGNOS prebuilt archive."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import pickletools
import stat
import struct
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

REQUIRED_RUNTIME_ELF_FILES = (
  "openpilot/common/libparams_c.so",
  *REQUIRED_RUNTIME_EXECUTABLES,
  "openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/acados_ocp_solver_pyx.so",
  "openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libacados.so",
  "openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libacados_ocp_solver_long.so",
  "openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libblasfeo.so",
  "openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libhpipm.so",
  "openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libqpOASES_e.so.3.1",
  "openpilot/selfdrive/locationd/models/generated/libcar.so",
  "openpilot/selfdrive/locationd/models/generated/libpose.so",
  "rednose_repo/rednose/helpers/ekf_sym_pyx.so",
  "msgq_repo/msgq/_ipc.cpython-312-aarch64-linux-gnu.so",
  "msgq_repo/msgq/visionipc/_visionipc.cpython-312-aarch64-linux-gnu.so",
)

# This exact inventory is part of the installed runtime contract. Bump the
# schema when paths, formats, or target architecture requirements change.
REQUIRED_MODEL_ARTIFACTS = (
  "openpilot/selfdrive/modeld/models/driving_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/dmonitoring_model_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/dm_warp_1344x760_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/dm_warp_1928x1208_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/driving_warp_1344x760_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/driving_warp_1928x1208_tinygrad.pkl",
)
REQUIRED_PAYLOAD_CONTRACT_SCHEMA = 1
MODEL_BUILD_CONTRACT_SCHEMA = 1
REQUIRED_MODEL_INPUTS = (
  "openpilot/selfdrive/modeld/models/driving_supercombo.onnx",
  "openpilot/selfdrive/modeld/models/dmonitoring_model.onnx",
)
REQUIRED_MODEL_SOURCE_HASHES = (
  "openpilot/selfdrive/modeld/SConscript",
  "openpilot/common/transformations/model.py",
  "openpilot/common/transformations/camera.py",
  "openpilot/system/camerad/cameras/nv12_info.py",
)
REQUIRED_MODEL_CONSUMERS = (
  "openpilot/selfdrive/modeld/modeld.py",
  "openpilot/selfdrive/modeld/dmonitoringmodeld.py",
)
REQUIRED_TINYGRAD_COMPILERS = (
  "tinygrad_repo/examples/openpilot/compile_onnx.py",
  "tinygrad_repo/examples/openpilot/compile_warp.py",
  "tinygrad_repo/examples/openpilot/helpers.py",
)
REQUIRED_MODEL_WORKFLOWS = (
  ".github/workflows/build-default-models.yaml",
  ".github/workflows/sunnypilot-build-prebuilt.yaml",
  ".github/workflows/download-hf-model/action.yml",
)


def _validate_aarch64_elf(path: Path, relative: str) -> None:
  data = path.read_bytes()
  if len(data) < 64 or data[:4] != b"\x7fELF":
    raise ValueError(f"required runtime file is not a valid ELF file: {relative}")
  ident = data[:16]
  if ident[4] != 2 or ident[5] != 1 or ident[6] != 1:
    raise ValueError(f"required runtime ELF is not ELF64 little-endian: {relative}")
  (elf_type, machine, version, _entry, phoff, shoff, _flags, ehsize,
   phentsize, phnum, shentsize, shnum, _shstrndx) = struct.unpack_from("<HHIQQQIHHHHHH", data, 16)
  if machine != 183:
    raise ValueError(f"required runtime ELF is not AArch64: {relative}")
  if (elf_type not in {2, 3} or version != 1 or ehsize != 64 or phnum == 0
      or phentsize != 56 or phoff < ehsize or phoff + phentsize * phnum > len(data)
      or (shnum and (shentsize != 64 or shoff < ehsize or shoff + shentsize * shnum > len(data)))):
    raise ValueError(f"required runtime file is a malformed ELF image: {relative}")
  has_loadable_segment = False
  for index in range(phnum):
    (segment_type, _segment_flags, offset, virtual_address, _physical_address,
     file_size, memory_size, alignment) = struct.unpack_from("<IIQQQQQQ", data, phoff + index * phentsize)
    if segment_type == 1:
      has_loadable_segment = True
      if (file_size > memory_size or offset + file_size > len(data)
          or (alignment > 1 and (alignment & (alignment - 1) != 0
                                 or offset % alignment != virtual_address % alignment))):
        raise ValueError(f"required runtime ELF has a malformed loadable segment: {relative}")
  if not has_loadable_segment:
    raise ValueError(f"required runtime ELF has no loadable segment: {relative}")


def _validate_model_artifact(path: Path, relative: str) -> None:
  data = path.read_bytes()
  validate_model_artifact_bytes(data, relative)


def _pickle_operations(data: bytes, relative: str) -> list[tuple[object, object, int]]:
  try:
    return list(pickletools.genops(data))
  except Exception as exc:
    raise ValueError(f"required model artifact is corrupt: {relative}") from exc


def _validate_plain_pickle(data: bytes, relative: str) -> None:
  operations = _pickle_operations(data, relative)
  if (not operations or operations[0][0].name != "PROTO" or operations[0][1] not in {4, 5}
      or operations[-1][0].name != "STOP" or operations[-1][2] + 1 != len(data)):
    raise ValueError(f"required model artifact is corrupt: {relative}")


def _validate_out_of_band_pickle(data: bytes, relative: str) -> None:
  if len(data) < 8:
    raise ValueError(f"required model artifact has a truncated out-of-band header: {relative}")
  opcode_length = struct.unpack_from("<q", data)[0]
  if opcode_length <= 0 or opcode_length > len(data) - 8:
    raise ValueError(f"required model artifact has an invalid opcode-stream length: {relative}")
  opcode_stream = data[8:8 + opcode_length]
  buffer_length = len(data) - 8 - opcode_length
  operations = _pickle_operations(opcode_stream, relative)
  if (not operations or operations[0][0].name != "PROTO" or operations[0][1] not in {4, 5}
      or operations[-1][0].name != "STOP" or operations[-1][2] + 1 != len(opcode_stream)):
    raise ValueError(f"required model artifact has trailing or incomplete opcode data: {relative}")
  integer_opcodes = {"BININT1", "BININT2", "BININT", "LONG1", "LONG4"}
  memo_opcodes = {"MEMOIZE", "BINPUT", "LONG_BINPUT", "PUT"}
  persistent_count = 0
  for index, (opcode, _argument, _position) in enumerate(operations):
    if opcode.name != "BINPERSID":
      continue
    persistent_count += 1
    previous = index - 1
    while previous >= 0 and operations[previous][0].name in memo_opcodes:
      previous -= 1
    if previous < 2 or operations[previous][0].name != "TUPLE2":
      raise ValueError(f"required model artifact has an unsupported persistent buffer ID: {relative}")
    size_op, size, _ = operations[previous - 2]
    offset_op, offset, _ = operations[previous - 1]
    if size_op.name not in integer_opcodes or offset_op.name not in integer_opcodes:
      raise ValueError(f"required model artifact has a non-integer buffer ID: {relative}")
    if not isinstance(size, int) or not isinstance(offset, int) or size <= 0 or offset < 0 or offset + size > buffer_length:
      raise ValueError(f"required model artifact persistent buffer exceeds appended data area: {relative}")
  if persistent_count == 0 or buffer_length == 0:
    raise ValueError(f"required model artifact has no payload buffers: {relative}")


def validate_model_artifact_bytes(data: bytes, relative: str) -> None:
  """Validate tinygrad ordinary or out-of-band pickle framing without unpickling."""
  if not data:
    raise ValueError(f"required model artifact is empty: {relative}")
  if data.startswith(b"version https://git-lfs.github.com/spec/v1"):
    raise ValueError(f"required model artifact is an unresolved Git LFS pointer: {relative}")
  if relative.endswith(("driving_tinygrad.pkl", "dmonitoring_model_tinygrad.pkl")):
    _validate_out_of_band_pickle(data, relative)
  else:
    _validate_plain_pickle(data, relative)


def _sha256_file(path: Path) -> str:
  digest = hashlib.sha256()
  with path.open("rb") as stream:
    for chunk in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(chunk)
  return digest.hexdigest()


def required_payload_contract(root: Path) -> dict[str, object]:
  """Return the deterministic v1 digest manifest for required runtime/model files."""
  runtime_hashes = {relative: _sha256_file(root / relative) for relative in REQUIRED_RUNTIME_ELF_FILES}
  model_hashes = {relative: _sha256_file(root / relative) for relative in REQUIRED_MODEL_ARTIFACTS}
  return {"schema_version": REQUIRED_PAYLOAD_CONTRACT_SCHEMA,
          "runtime_elf_sha256": runtime_hashes,
          "model_artifact_sha256": model_hashes}


def _require_payload_contract(value: object) -> dict[str, object]:
  if (not isinstance(value, dict) or type(value.get("schema_version")) is not int
      or value.get("schema_version") != REQUIRED_PAYLOAD_CONTRACT_SCHEMA):
    raise ValueError("required runtime/model payload contract is missing or unsupported")
  if set(value) != {"schema_version", "runtime_elf_sha256", "model_artifact_sha256"}:
    raise ValueError("required runtime/model payload contract has unexpected fields")
  for field, required in (("runtime_elf_sha256", REQUIRED_RUNTIME_ELF_FILES),
                          ("model_artifact_sha256", REQUIRED_MODEL_ARTIFACTS)):
    hashes = value.get(field)
    # JSON object insertion order is not a schema property.
    if not isinstance(hashes, dict) or set(hashes) != set(required):
      raise ValueError(f"required runtime/model payload contract has incomplete {field}")
    if any(not isinstance(digest, str) or len(digest) != 64
           or any(char not in "0123456789abcdef" for char in digest)
           for digest in hashes.values()):
      raise ValueError(f"required runtime/model payload contract has malformed {field}")
  return value


def _require_hash_map(value: object, field: str, required_paths: tuple[str, ...]) -> dict[str, str]:
  if not isinstance(value, dict) or set(value) != set(required_paths):
    raise ValueError(f"model build contract has incomplete {field}")
  if any(not isinstance(digest, str) or len(digest) != 64
         or any(char not in "0123456789abcdef" for char in digest)
         for digest in value.values()):
    raise ValueError(f"model build contract has malformed {field}")
  return value


def validate_model_build_contract(provenance: dict) -> dict:
  """Validate versioned model source/toolchain identity and per-output origin records."""
  contract = provenance.get("model_build_contract")
  required_fields = {
    "schema_version", "official_staging_sha", "official_source_sha", "staging_version",
    "tinygrad_gitlink_sha", "onnx_lfs_oid", "model_source_sha256", "model_consumer_sha256",
    "tinygrad_compiler_sha256",
    "model_workflow_sha256", "target_hardware", "target_runtime", "compile_flags", "artifact_origin",
    "restored_model_artifact_sha256", "model_artifact_sha256",
  }
  if (not isinstance(contract, dict) or type(contract.get("schema_version")) is not int
      or contract.get("schema_version") != MODEL_BUILD_CONTRACT_SCHEMA):
    raise ValueError("model build contract is missing or unsupported")
  if set(contract) != required_fields:
    raise ValueError("model build contract has missing or unexpected fields")
  for field, top_level in (("official_staging_sha", "staging_sha"),
                           ("official_source_sha", "source_sha"),
                           ("staging_version", "staging_version")):
    if contract.get(field) != provenance.get(top_level):
      raise ValueError(f"model build contract {field} does not match top-level provenance")
  tinygrad_sha = contract.get("tinygrad_gitlink_sha")
  if not isinstance(tinygrad_sha, str) or len(tinygrad_sha) != 40 or any(c not in "0123456789abcdef" for c in tinygrad_sha):
    raise ValueError("model build contract tinygrad_gitlink_sha is malformed")
  _require_hash_map(contract.get("onnx_lfs_oid"), "onnx_lfs_oid", REQUIRED_MODEL_INPUTS)
  _require_hash_map(contract.get("model_source_sha256"), "model_source_sha256", REQUIRED_MODEL_SOURCE_HASHES)
  _require_hash_map(contract.get("model_consumer_sha256"), "model_consumer_sha256", REQUIRED_MODEL_CONSUMERS)
  _require_hash_map(contract.get("tinygrad_compiler_sha256"), "tinygrad_compiler_sha256", REQUIRED_TINYGRAD_COMPILERS)
  _require_hash_map(contract.get("model_workflow_sha256"), "model_workflow_sha256", REQUIRED_MODEL_WORKFLOWS)
  if contract.get("target_hardware") != "Qualcomm AGNOS ARM64" or contract.get("target_runtime") != "DEV=QCOM":
    raise ValueError("model build contract target hardware/runtime is unsupported")
  flags = contract.get("compile_flags")
  if (not isinstance(flags, dict) or set(flags) != {"scons_runtime", "artifact_compiler"}
      or any(not isinstance(value, str) or not value for value in flags.values())):
    raise ValueError("model build contract compile_flags is missing or malformed")
  origins = contract.get("artifact_origin")
  if (not isinstance(origins, dict) or set(origins) != set(REQUIRED_MODEL_ARTIFACTS)
      or any(not isinstance(origin, str) or origin not in {"compiled", "restored"}
             for origin in origins.values())):
    raise ValueError("model build contract artifact_origin is incomplete or malformed")
  restored_paths = tuple(path for path in REQUIRED_MODEL_ARTIFACTS if origins[path] == "restored")
  restored_hashes = contract.get("restored_model_artifact_sha256")
  if not isinstance(restored_hashes, dict) or set(restored_hashes) != set(restored_paths):
    raise ValueError("model build contract restored artifact hashes do not match restored outputs")
  _require_hash_map(restored_hashes, "restored_model_artifact_sha256", restored_paths)
  output_hashes = _require_hash_map(contract.get("model_artifact_sha256"),
                                    "model_artifact_sha256", REQUIRED_MODEL_ARTIFACTS)
  payload_contract = _require_payload_contract(provenance.get("required_payload_contract"))
  if payload_contract["model_artifact_sha256"] != output_hashes:
    raise ValueError("model build contract output hashes do not match required payload contract")
  if any(output_hashes[path] != restored_hashes[path] for path in restored_paths):
    raise ValueError("restored model artifact hashes do not match final model outputs")
  return contract


def validate_runtime_payload(root: Path, payload_contract: object | None = None) -> dict[str, object]:
  """Require the ARM64 runtime outputs needed by the prebuilt installation."""
  required_files = (
    "prebuilt",
    *REQUIRED_RUNTIME_EXECUTABLES,
    "openpilot/common/libparams_c.so",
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
  for relative in REQUIRED_RUNTIME_ELF_FILES:
    path = root / relative
    if not stat.S_ISREG(path.lstat().st_mode) or path.stat().st_size == 0:
      raise ValueError(f"prebuilt archive is missing or empty required runtime ELF: {relative}")
    _validate_aarch64_elf(path, relative)
  for relative in REQUIRED_MODEL_ARTIFACTS:
    path = root / relative
    try:
      mode = path.lstat().st_mode
    except FileNotFoundError as exc:
      raise ValueError(f"prebuilt archive is missing required model artifact: {relative}") from exc
    if not stat.S_ISREG(mode):
      raise ValueError(f"required model artifact is not a regular file: {relative}")
    _validate_model_artifact(path, relative)

  actual_contract = required_payload_contract(root)
  if payload_contract is not None and payload_contract != actual_contract:
    raise ValueError("required runtime/model payload contract does not match archive bytes")
  return actual_contract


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
  payload_contract = _require_payload_contract(provenance.get("required_payload_contract"))
  validate_model_build_contract(provenance)
  validate_runtime_payload(content, payload_contract)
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


def validate_archive(archive: Path, channel: str, payload_contract: object | None = None) -> None:
  """Validate the archive's required ARM64 runtime files and explicit channel marker."""
  with tempfile.TemporaryDirectory(prefix="narupilot-archive-check-") as td:
    content = Path(td) / "content"
    content.mkdir()
    extract_archive(archive, content)
    validate_runtime_payload(content, _require_payload_contract(payload_contract))
  actual_channel = channel_from_archive(archive)
  if actual_channel != channel:
    raise ValueError(f"archive runtime channel marker {actual_channel!r} does not match expected channel {channel!r}")


def deployment_ref_matches(repo: Path, archive: Path, provenance: dict[str, str],
                           channel: str, published_merge_sha: str) -> bool:
  """Verify an existing distribution ref against the exact public archive tree."""
  import re

  if channel not in CHANNEL_BRANCHES or not re.fullmatch(r"[0-9a-f]{40}", published_merge_sha):
    raise ValueError("invalid channel or published merge SHA")
  branch = deployment_branch(channel)
  if provenance.get("channel") != channel:
    raise ValueError("archive provenance channel does not match deployment ref")
  archive_digest = _sha256_file(archive)
  if provenance.get("artifact_sha256") != archive_digest:
    raise ValueError("archive bytes do not match their verified provenance SHA-256")
  # prepare_tree below extracts and verifies the runtime/model contract and
  # compares every entry with the Git index. Check the archive marker separately.
  if channel_from_archive(archive) != channel:
    raise ValueError("archive runtime channel marker does not match deployment ref")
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
  archive_digest = _sha256_file(archive)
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
  validate.add_argument("--provenance", type=Path, required=True,
                        help="JSON file containing the verified runtime/model contracts")
  check = sub.add_parser("check-deployment")
  check.add_argument("--repo", type=Path, required=True)
  check.add_argument("--archive", type=Path, required=True)
  check.add_argument("--provenance", type=Path, required=True)
  check.add_argument("--channel", choices=sorted(CHANNEL_BRANCHES), required=True)
  check.add_argument("--merge-sha", required=True)
  args = parser.parse_args()
  if args.command == "validate-archive":
    provenance = json.loads(args.provenance.read_text(encoding="utf-8"))
    _require_payload_contract(provenance.get("required_payload_contract"))
    validate_model_build_contract(provenance)
    validate_archive(args.archive, args.channel, provenance.get("required_payload_contract"))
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
