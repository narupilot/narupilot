#!/usr/bin/env python3
"""Restore skipped AGNOS tinygrad outputs from one verified official staging tree."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import tempfile
from pathlib import Path
from typing import Any

try:
  from . import prebuilt_ref
except ImportError:  # direct script execution
  import prebuilt_ref


SHA_RE = re.compile(r"^[0-9a-f]{40}$")
LFS_POINTER_RE = re.compile(rb"\Aversion https://git-lfs\.github\.com/spec/v1\noid sha256:([0-9a-f]{64})\nsize ([0-9]+)\n\Z")
MODEL_INPUTS = (
  "openpilot/selfdrive/modeld/models/dmonitoring_model.onnx",
  "openpilot/selfdrive/modeld/models/driving_supercombo.onnx",
)
RESTORED_MODELS = (
  "openpilot/selfdrive/modeld/models/dmonitoring_model_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/driving_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/dm_warp_1344x760_tinygrad.pkl",
  "openpilot/selfdrive/modeld/models/dm_warp_1928x1208_tinygrad.pkl",
)
MODEL_SOURCE_FILES = (
  "openpilot/selfdrive/modeld/SConscript",
  "openpilot/common/transformations/camera.py",
  "openpilot/common/transformations/model.py",
  "openpilot/system/camerad/cameras/nv12_info.py",
)
MODEL_CONSUMERS = (
  "openpilot/selfdrive/modeld/modeld.py",
  "openpilot/selfdrive/modeld/dmonitoringmodeld.py",
)
JETLINK_MODEL_CONSUMER = MODEL_CONSUMERS[0]
JETLINK_ADAPTER = "openpilot/jetlink_adapter.py"
JETLINK_POLICY = Path(__file__).with_name("jetlink-compatibility.json")
DEV_SERIES = "narupilot/patches/dev.series"
TINYGRAD_COMPILERS = (
  "examples/openpilot/compile_onnx.py",
  "examples/openpilot/compile_warp.py",
  "examples/openpilot/helpers.py",
)
MODEL_BUILD_WORKFLOW = ".github/workflows/build-default-models.yaml"


class RestoreError(ValueError):
  pass


def _git(repo: Path, *args: str) -> bytes:
  try:
    return subprocess.check_output(["git", *args], cwd=repo, stderr=subprocess.PIPE)
  except subprocess.CalledProcessError as exc:
    detail = exc.stderr.decode("utf-8", "replace").strip()
    raise RestoreError(f"git {' '.join(args)} failed: {detail}") from exc


def _blob(repo: Path, commit: str, path: str) -> bytes:
  return _git(repo, "show", f"{commit}:{path}")


def _sha256(data: bytes) -> str:
  return hashlib.sha256(data).hexdigest()


def _validate_model_artifact(data: bytes, path: str) -> None:
  try:
    prebuilt_ref.validate_model_artifact_bytes(data, path)
  except ValueError as exc:
    raise RestoreError(str(exc)) from exc


def _check_sha(value: str, label: str) -> None:
  if not SHA_RE.fullmatch(value):
    raise RestoreError(f"{label} must be a full lowercase 40-character Git SHA")


def _parse_lfs_pointer(pointer: bytes, path: str) -> tuple[str, int]:
  match = LFS_POINTER_RE.fullmatch(pointer)
  if match is None:
    raise RestoreError(f"source model input is not a canonical Git LFS pointer: {path}")
  return match.group(1).decode("ascii"), int(match.group(2))


def _tree_entry(repo: Path, commit: str, path: str) -> tuple[str, str, str]:
  raw = _git(repo, "ls-tree", commit, "--", path).decode("utf-8").strip()
  if not raw:
    raise RestoreError(f"{commit} is missing required tree path {path}")
  metadata, actual_path = raw.split("\t", 1)
  mode, kind, oid = metadata.split()
  if actual_path != path:
    raise RestoreError(f"unexpected tree path for {path}: {actual_path}")
  return mode, kind, oid


def _tree_files(repo: Path, commit: str, path: str, prefix: str = "") -> dict[str, tuple[str, str]]:
  raw = _git(repo, "ls-tree", "-r", "-z", commit, "--", path)
  files: dict[str, tuple[str, str]] = {}
  for entry in raw.split(b"\0"):
    if not entry:
      continue
    metadata, raw_path = entry.split(b"\t", 1)
    mode, kind, oid = metadata.decode("ascii").split()
    relative = raw_path.decode("utf-8")
    if prefix:
      if not relative.startswith(prefix):
        raise RestoreError(f"unexpected staged subtree path {relative}")
      relative = relative[len(prefix):]
    if kind != "blob":
      raise RestoreError(f"staged source subtree contains a non-file entry: {relative}")
    files[relative] = (mode, oid)
  return files


def _commit_metadata(repo: Path, staging_sha: str) -> tuple[str, str]:
  message = _git(repo, "show", "-s", "--format=%B", staging_sha).decode("utf-8")
  source_matches = re.findall(r"^master commit: ([0-9a-f]{40})$", message, re.MULTILINE)
  version_matches = re.findall(r"^version: (sunnypilot v[0-9]+\.[0-9]+\.[0-9]+ \(staging\))$", message, re.MULTILINE)
  if len(source_matches) != 1 or len(version_matches) != 1:
    raise RestoreError("official staging commit must map to exactly one master commit and staging version")
  return source_matches[0], version_matches[0]


def _contracts() -> list[dict[str, str]]:
  # Loaded beside the trusted validator, never from the candidate checkout.
  data = json.loads(JETLINK_POLICY.read_text(encoding="utf-8"))
  hashes = {"patch_sha256", "official_sha256", "integrated_sha256", "adapter_sha256", "package_sha256"}
  if (not isinstance(data, dict) or set(data) != {"schema_version", "contracts"} or data["schema_version"] != 1
      or not isinstance(data["contracts"], list) or not data["contracts"]):
    raise RestoreError("unsupported Jetlink contract schema")
  seen = set()
  for row in data["contracts"]:
    if (not isinstance(row, dict) or set(row) != hashes | {"patch", "sdk_commit"}
        or not all(isinstance(v, str) for v in row.values())
        or not re.fullmatch(r"jetlink@\d+\.\d+\.\d+", row["patch"])
        or not SHA_RE.fullmatch(row["sdk_commit"])
        or any(not re.fullmatch("[0-9a-f]{64}", row[key]) for key in hashes)):
      raise RestoreError("malformed Jetlink contract")
    key = row["patch"], row["official_sha256"]
    if key in seen:
      raise RestoreError("ambiguous Jetlink contract")
    seen.add(key)
  return data["contracts"]


def _jetlink_contract(repo: Path, candidate: str, source: str) -> dict[str, str] | None:
  series = _blob(repo, candidate, DEV_SERIES).decode().splitlines()
  refs = [line.strip() for line in series if line.strip().startswith("jetlink@")]
  if not refs:
    return None
  official = _sha256(_blob(repo, source, JETLINK_MODEL_CONSUMER))
  rows = [r for r in _contracts() if refs == [r["patch"]] and r["official_sha256"] == official]
  if len(rows) != 1:
    raise RestoreError("no unique reviewed Jetlink patch and official modeld.py pair")
  row = rows[0]
  version = row["patch"].split("@")[1]
  filename = f"versions/jetlink/{version}.patch"
  catalog = json.loads(_blob(repo, candidate, "narupilot/patches/catalog.json"))
  versions = [v for p in catalog["patches"] if p["id"] == "jetlink" for v in p["versions"] if v["version"] == version]
  if (len(versions) != 1 or versions[0]["file"] != filename or versions[0]["sha256"] != row["patch_sha256"]
      or _sha256(_blob(repo, candidate, "narupilot/patches/" + filename)) != row["patch_sha256"]):
    raise RestoreError("unreviewed Jetlink patch bytes or catalog entry")
  if _tree_entry(repo, candidate, "jetlink_repo") != ("160000", "commit", row["sdk_commit"]):
    raise RestoreError("candidate Jetlink gitlink differs from the pinned jetlink_repo commit")
  if _sha256(_blob(repo, candidate, JETLINK_ADAPTER)) != row["adapter_sha256"]:
    raise RestoreError("unreviewed Jetlink adapter")
  return row


def _verify_compatibility(repo: Path, candidate_sha: str, source_sha: str,
                          staging_sha: str, channel: str = "stable") -> dict[str, Any]:
  _check_sha(candidate_sha, "candidate SHA")
  _check_sha(source_sha, "source SHA")
  _check_sha(staging_sha, "staging SHA")
  mapped_source, staging_version = _commit_metadata(repo, staging_sha)
  if mapped_source != source_sha:
    raise RestoreError(f"official staging maps to {mapped_source}, not supplied source {source_sha}")

  source_tinygrad_mode, source_tinygrad_kind, tinygrad_sha = _tree_entry(repo, source_sha, "tinygrad_repo")
  if source_tinygrad_mode != "160000" or source_tinygrad_kind != "commit":
    raise RestoreError("source tinygrad_repo path is not a pinned submodule gitlink")
  candidate_mode, candidate_kind, candidate_tinygrad_sha = _tree_entry(repo, candidate_sha, "tinygrad_repo")
  if (candidate_mode, candidate_kind, candidate_tinygrad_sha) != ("160000", "commit", tinygrad_sha):
    raise RestoreError("candidate tinygrad gitlink differs from the source SHA")
  checked_out_tinygrad = _git(repo / "tinygrad_repo", "rev-parse", "HEAD").decode("ascii").strip()
  if checked_out_tinygrad != tinygrad_sha:
    raise RestoreError("checked out tinygrad submodule differs from the source gitlink")
  staging_tinygrad_mode, staging_tinygrad_kind, staging_tinygrad_tree = _tree_entry(repo, staging_sha, "tinygrad_repo")
  if (staging_tinygrad_mode, staging_tinygrad_kind) != ("040000", "tree"):
    raise RestoreError("official staging tinygrad source is not a materialized tree")
  pinned_tinygrad_files = _tree_files(repo / "tinygrad_repo", tinygrad_sha, ".")
  staged_tinygrad_files = _tree_files(repo, staging_sha, "tinygrad_repo", "tinygrad_repo/")
  if not staged_tinygrad_files or any(pinned_tinygrad_files.get(path) != value for path, value in staged_tinygrad_files.items()):
    raise RestoreError("official staging tinygrad source files differ from the source's pinned tinygrad gitlink")

  source_inputs: dict[str, str] = {}
  for path in MODEL_SOURCE_FILES:
    source_bytes = _blob(repo, source_sha, path)
    if _blob(repo, candidate_sha, path) != source_bytes:
      raise RestoreError(f"candidate compile input differs from official source {source_sha}: {path}")
    try:
      staged_bytes = _blob(repo, staging_sha, path)
    except RestoreError:
      staged_bytes = None  # release staging may strip build-only inputs
    if staged_bytes is not None and staged_bytes != source_bytes:
      raise RestoreError(f"official staging compile input differs from its mapped source SHA: {path}")
    source_inputs[path] = _sha256(source_bytes)

  model_consumers: dict[str, str] = {}
  jetlink = _jetlink_contract(repo, candidate_sha, source_sha) if channel == "dev" else None
  for path in MODEL_CONSUMERS:
    source_bytes = _blob(repo, source_sha, path)
    candidate_bytes = _blob(repo, candidate_sha, path)
    if path == JETLINK_MODEL_CONSUMER and jetlink:
      if _sha256(candidate_bytes) != jetlink["integrated_sha256"]:
        raise RestoreError("candidate Jetlink modeld.py SHA-256 differs from the integrated compatibility pin")
    elif candidate_bytes != source_bytes:
      raise RestoreError(f"candidate model consumer differs from official source {source_sha}: {path}")
    model_consumers[path] = _sha256(candidate_bytes)

  scons = _blob(repo, source_sha, MODEL_SOURCE_FILES[0]).decode("utf-8")
  flag_match = re.search(r"(?m)^if arch == 'comma_arm64':\n\s+tg_flags = '([^']+)'$", scons)
  if flag_match is None:
    raise RestoreError("pinned SConscript has no explicit comma_arm64 tinygrad flags")
  onnx_lfs_oids: dict[str, str] = {}
  for path in MODEL_INPUTS:
    source_pointer = _blob(repo, source_sha, path)
    pointer, size = _parse_lfs_pointer(source_pointer, path)
    if _blob(repo, candidate_sha, path) != source_pointer:
      raise RestoreError(f"candidate model LFS pointer differs from official source {source_sha}: {path}")
    try:
      staged_model = _blob(repo, staging_sha, path)
    except RestoreError:
      staged_model = None  # official release staging removes source ONNX after compilation
    if staged_model is not None and staged_model != source_pointer and _sha256(staged_model) != pointer:
      raise RestoreError(f"official staging model input differs from its mapped source LFS SHA: {path}")
    working_file = repo / path
    if not working_file.is_file() or _sha256(working_file.read_bytes()) != pointer:
      raise RestoreError(f"materialized candidate ONNX input does not match its source LFS SHA-256: {path}")
    if size == 0:
      raise RestoreError(f"source model LFS pointer declares an empty input: {path}")
    onnx_lfs_oids[path] = pointer

  tinygrad_compilers: dict[str, str] = {}
  for path in TINYGRAD_COMPILERS:
    compiler_source = _blob(repo / "tinygrad_repo", tinygrad_sha, path)
    if _git(repo, "show", f"{staging_sha}:tinygrad_repo/{path}") != compiler_source:
      raise RestoreError(f"official staging compiler file differs from the pinned tinygrad gitlink: {path}")
    tinygrad_compilers[f"tinygrad_repo/{path}"] = _sha256(compiler_source)
  build_workflow = _blob(repo, source_sha, MODEL_BUILD_WORKFLOW)
  workflow_hashes: dict[str, str] = {}
  # Disabled workflow snapshots in the fork are documentation, not producers.
  # Hash the actual producer chain at the source revision mapped by staging.
  for path in prebuilt_ref.REQUIRED_MODEL_WORKFLOWS:
    workflow_hashes[path] = _sha256(_blob(repo, source_sha, path))
  prebuild_workflow = _blob(repo, source_sha, ".github/workflows/sunnypilot-build-prebuilt.yaml")
  if b"SKIP_TINYGRAD_COMPILE=1 scons" not in prebuild_workflow:
    raise RestoreError("pinned prebuilt workflow no longer intentionally skips Tinygrad SCons compilation")
  workflow_flags = set(re.findall(rb'(?m)^\s+TG_FLAGS="([^"]+)"\s*$', build_workflow))
  if len(workflow_flags) != 1:
    raise RestoreError("pinned model build workflow does not declare one consistent TG_FLAGS value")
  artifact_compile_flags = workflow_flags.pop().decode("ascii")
  if not artifact_compile_flags.startswith("DEV=MOCK+QCOM HCQ_RUNTIME_DEV=CPU:LLVM:arm64,cortex-a75,"):
    raise RestoreError("pinned model build workflow does not target the expected ARM64 QCOM mock runtime")

  return {
    **({"jetlink_contract": jetlink} if jetlink else {}),
    "schema_version": 1,
    "official_staging_sha": staging_sha,
    "official_source_sha": source_sha,
    "staging_version": staging_version,
    "tinygrad_gitlink_sha": tinygrad_sha,
    "onnx_lfs_oid": onnx_lfs_oids,
    "model_source_sha256": source_inputs,
    "model_consumer_sha256": model_consumers,
    "tinygrad_compiler_sha256": tinygrad_compilers,
    "model_workflow_sha256": workflow_hashes,
    "target_hardware": "Qualcomm AGNOS ARM64",
    "target_runtime": "DEV=QCOM",
    "compile_flags": {"scons_runtime": flag_match.group(1), "artifact_compiler": artifact_compile_flags},
    "restored_model_artifact_sha256": {},
    "artifact_origin": {},
  }


def restore(repo: Path, build_root: Path, candidate_sha: str, source_sha: str,
            staging_sha: str, channel: str = "stable") -> dict[str, Any]:
  repo = repo.resolve()
  build_root = build_root.resolve()
  if channel not in {"dev", "stable"}:
    raise RestoreError("channel must be dev or stable")
  contract = _verify_compatibility(repo, candidate_sha, source_sha, staging_sha, channel)
  payloads = {path: _blob(repo, staging_sha, path) for path in RESTORED_MODELS}
  for path, data in payloads.items():
    if not data or data.startswith(b"version https://git-lfs.github.com/spec/v1"):
      raise RestoreError(f"official staging model artifact is empty or an unresolved LFS pointer: {path}")
    _validate_model_artifact(data, path)
  for path, data in payloads.items():
    destination = build_root / path
    if destination.exists():
      if not destination.is_file() or destination.read_bytes() != data:
        raise RestoreError(f"refusing to overwrite a model artifact generated by the candidate build: {path}")
      continue
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=destination.parent, prefix=f".{destination.name}.", delete=False) as stream:
      temp_path = Path(stream.name)
      stream.write(data)
    os.replace(temp_path, destination)
  contract["restored_model_artifact_sha256"] = {path: _sha256(data) for path, data in payloads.items()}
  return contract


def _jetlink_digest(root: Path) -> str:
  sdk = root / "jetlink_repo"
  if sdk.is_symlink() or (sdk / "jetlink").is_symlink():
    raise RestoreError("unexpected Jetlink SDK symlink")
  files = [sdk / name for name in ("LICENSE", "README.md", "pyproject.toml")]
  for path in (sdk / "jetlink").rglob("*"):
    if path.is_symlink():
      raise RestoreError("unexpected Jetlink runtime symlink")
    if path.is_file():
      files.append(path)
  digest = hashlib.sha256()
  for path in sorted(files):
    if not path.is_file() or path.is_symlink():
      raise RestoreError(f"missing Jetlink package file: {path}")
    digest.update(path.relative_to(sdk).as_posix().encode() + b"\\0")
    digest.update(bytes([bool(path.stat().st_mode & 0o111)]))
    digest.update(hashlib.sha256(path.read_bytes()).digest())
  return digest.hexdigest()


def _verify_jetlink_package(root: Path, row: dict[str, str]) -> None:
  link = root / "jetlink"
  if not link.is_symlink() or os.readlink(link) != "jetlink_repo/jetlink":
    raise RestoreError("missing or redirected Jetlink runtime")
  if _jetlink_digest(root) != row["package_sha256"]:
    raise RestoreError("Jetlink package differs from the pinned SDK")
  for name in ("openpilot/jetlink_adapter.py", JETLINK_MODEL_CONSUMER):
    path = root / name
    if not path.is_file() or path.is_symlink() or not path.stat().st_size:
      raise RestoreError(f"missing Jetlink integration: {name}")
  if _sha256((root / JETLINK_ADAPTER).read_bytes()) != row["adapter_sha256"]:
    raise RestoreError("archived Jetlink adapter differs from the reviewed adapter")
  if _sha256((root / JETLINK_MODEL_CONSUMER).read_bytes()) != row["integrated_sha256"]:
    raise RestoreError("archived Jetlink modeld.py differs from the verified consumer")


def build_contract(archive: Path, restore_contract: dict[str, Any], package_dir: Path | None = None) -> dict[str, Any]:
  """Use the same validated extraction for the contract and read-only AGNOS smoke tests."""
  if package_dir is None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-payload-") as tmp:
      return build_contract(archive, restore_contract, Path(tmp) / "package")
  package_dir.mkdir(mode=0o700, exist_ok=False)
  prebuilt_ref.extract_archive(archive, package_dir)
  payload_root = package_dir
  restore_contract = restore_contract.copy()
  row = restore_contract.pop("jetlink_contract", None)
  consumer = restore_contract.get("model_consumer_sha256", {}).get(JETLINK_MODEL_CONSUMER)
  if row is not None:
    if row not in _contracts() or consumer != row["integrated_sha256"]:
      raise RestoreError("Jetlink archive contract does not match restoration")
    _verify_jetlink_package(payload_root, row)
  elif any(os.path.lexists(payload_root / path) for path in ("jetlink", "jetlink_repo", JETLINK_ADAPTER)) or any(
      consumer == r["integrated_sha256"] for r in _contracts()):
    raise RestoreError("Jetlink archive lacks a reviewed restoration contract")
  payload_contract = prebuilt_ref.required_payload_contract(payload_root)
  model_artifacts = payload_contract["model_artifact_sha256"]
  restored = restore_contract.get("restored_model_artifact_sha256")
  if not isinstance(restored, dict) or any(model_artifacts.get(path) != digest for path, digest in restored.items()):
    raise RestoreError("final archive model artifacts differ from the verified official staging payloads")
  model_contract = {**restore_contract, "model_artifact_sha256": model_artifacts,
                    "artifact_origin": {path: "restored" if path in restored else "compiled" for path in model_artifacts}}
  return {"required_payload_contract": payload_contract, "model_build_contract": model_contract}


def _read_contract(path: Path) -> dict[str, Any]:
  value = json.loads(path.read_text(encoding="utf-8"))
  if not isinstance(value, dict) or value.get("schema_version") != 1:
    raise RestoreError("model restoration contract is malformed or unsupported")
  return value


def main() -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  commands = parser.add_subparsers(dest="command", required=True)
  restore_parser = commands.add_parser("restore")
  restore_parser.add_argument("--repo-root", type=Path, required=True)
  restore_parser.add_argument("--build-root", type=Path, required=True)
  restore_parser.add_argument("--candidate-sha", required=True)
  restore_parser.add_argument("--source-sha", required=True)
  restore_parser.add_argument("--staging-sha", required=True)
  restore_parser.add_argument("--channel", choices=("dev", "stable"), required=True)
  restore_parser.add_argument("--output", type=Path, required=True)
  contract_parser = commands.add_parser("archive-contract")
  contract_parser.add_argument("--package-dir", type=Path)
  contract_parser.add_argument("--archive", type=Path, required=True)
  contract_parser.add_argument("--restore-contract", type=Path, required=True)
  contract_parser.add_argument("--output", type=Path, required=True)
  args = parser.parse_args()
  try:
    if args.command == "restore":
      result = restore(args.repo_root, args.build_root, args.candidate_sha, args.source_sha,
                       args.staging_sha, args.channel)
    else:
      result = build_contract(args.archive, _read_contract(args.restore_contract), args.package_dir)
    args.output.write_text(json.dumps(result, sort_keys=True, indent=2) + "\n", encoding="utf-8")
  except (OSError, RestoreError, ValueError, KeyError) as exc:
    parser.exit(1, f"model artifact provenance failed: {exc}\n")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
