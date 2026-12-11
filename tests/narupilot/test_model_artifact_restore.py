from __future__ import annotations

import hashlib
import json
import pickle
import shutil
import subprocess
import tarfile
import tempfile
import unittest
from pathlib import Path

from scripts.narupilot import model_artifact_restore as restore
from scripts.narupilot import prebuilt_ref


def git(root: Path, *args: str, input_data: bytes | None = None) -> str:
  return subprocess.check_output(["git", *args], cwd=root, input=input_data, stderr=subprocess.PIPE).decode().strip()


class ModelArtifactRestoreTests(unittest.TestCase):
  def _make_fixture(self, root: Path) -> tuple[Path, str, str, str]:
    repo = root / "repo"
    tinygrad_source = root / "tinygrad-source"
    tinygrad_source.mkdir()
    git(tinygrad_source, "init", "-q")
    git(tinygrad_source, "config", "user.name", "Fixture")
    git(tinygrad_source, "config", "user.email", "fixture@example.invalid")
    (tinygrad_source / "examples/openpilot").mkdir(parents=True)
    (tinygrad_source / "examples/openpilot/compile_onnx.py").write_text("# compiler\n")
    (tinygrad_source / "examples/openpilot/compile_warp.py").write_text("# warp\n")
    (tinygrad_source / "examples/openpilot/helpers.py").write_text("# serializer and loader\n")
    git(tinygrad_source, "add", ".")
    git(tinygrad_source, "commit", "-qm", "tinygrad")
    tinygrad_sha = git(tinygrad_source, "rev-parse", "HEAD")

    repo.mkdir()
    git(repo, "init", "-q")
    git(repo, "config", "user.name", "Fixture")
    git(repo, "config", "user.email", "fixture@example.invalid")
    (repo / "openpilot/selfdrive/modeld/models").mkdir(parents=True)
    (repo / "openpilot/selfdrive/modeld").mkdir(parents=True, exist_ok=True)
    (repo / "openpilot/common/transformations").mkdir(parents=True)
    (repo / "openpilot/system/camerad/cameras").mkdir(parents=True)
    (repo / "openpilot/selfdrive/modeld/SConscript").write_text(
      "if arch == 'comma_arm64':\n  tg_flags = 'DEV=QCOM IMAGE=1 FLOAT16=1 NOLOCALS=1 JIT_BATCH_SIZE=0 OPENPILOT_HACKS=1'\n")
    for path in restore.MODEL_SOURCE_FILES[1:]:
      (repo / path).write_text(f"# {path}\n")
    for path in restore.MODEL_CONSUMERS:
      (repo / path).write_text(f"# consumer {path}\n")
    build_workflow = repo / restore.MODEL_BUILD_WORKFLOW
    build_workflow.parent.mkdir(parents=True, exist_ok=True)
    build_workflow.write_text(
      '          TG_FLAGS="DEV=MOCK+QCOM HCQ_RUNTIME_DEV=CPU:LLVM:arm64,cortex-a75,fp-armv8,sha2,lse,neon,crc,aes IMAGE=1 FLOAT16=1 NOLOCALS=1 JIT_BATCH_SIZE=0 OPENPILOT_HACKS=1"\n')
    prebuild_workflow = repo / ".github/workflows/sunnypilot-build-prebuilt.yaml"
    prebuild_workflow.write_text("SKIP_TINYGRAD_COMPILE=1 scons\n")
    action = repo / ".github/workflows/download-hf-model/action.yml"
    action.parent.mkdir(parents=True, exist_ok=True)
    action.write_text("name: pinned model download action\n")
    for path, payload in zip(restore.MODEL_INPUTS, (b"model-a", b"model-b")):
      digest = hashlib.sha256(payload).hexdigest()
      pointer = f"version https://git-lfs.github.com/spec/v1\noid sha256:{digest}\nsize {len(payload)}\n"
      (repo / path).write_text(pointer)
    shutil.copytree(tinygrad_source, repo / "tinygrad_repo")
    git(repo, "add", ".")
    git(repo, "commit", "-qm", "source")
    source_sha = git(repo, "rev-parse", "HEAD")

    # The official deployment tree expands its pinned tinygrad gitlink.
    git(repo, "update-index", "--force-remove", "tinygrad_repo")
    shutil.rmtree(repo / "tinygrad_repo", ignore_errors=True)
    shutil.copytree(tinygrad_source, repo / "tinygrad_repo", ignore=shutil.ignore_patterns(".git"))
    for path in restore.RESTORED_MODELS:
      target = repo / path
      target.parent.mkdir(parents=True, exist_ok=True)
      if path.endswith(("driving_tinygrad.pkl", "dmonitoring_model_tinygrad.pkl")):
        opcodes = b"\x80\x04K\x01K\x00\x86\x94Q."
        target.write_bytes(len(opcodes).to_bytes(8, "little", signed=True) + opcodes + b"x")
      else:
        target.write_bytes(pickle.dumps({"fixture": path}, protocol=4))
    git(repo, "add", ".")
    git(repo, "commit", "-qm", f"version: sunnypilot v2026.003.000 (staging)\n\nmaster commit: {source_sha}")
    staging_sha = git(repo, "rev-parse", "HEAD")

    git(repo, "checkout", "-q", source_sha)
    shutil.rmtree(repo / "tinygrad_repo", ignore_errors=True)
    shutil.copytree(tinygrad_source, repo / "tinygrad_repo")
    archived_workflow = repo / ".github/workflows/inherited-disabled/sunnypilot-build-prebuilt.yaml"
    archived_workflow.parent.mkdir(parents=True)
    archived_workflow.write_text("# archival copy; not the producer of the official models\n")
    git(repo, "add", ".")
    git(repo, "commit", "-qm", "candidate source mirror")
    candidate_sha = git(repo, "rev-parse", "HEAD")
    for path, payload in zip(restore.MODEL_INPUTS, (b"model-a", b"model-b")):
      (repo / path).write_bytes(payload)  # materialized LFS object for the build
    return repo, candidate_sha, source_sha, staging_sha, tinygrad_sha

  def test_restore_requires_matching_source_inputs_and_copies_exact_stage_blobs(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-restore-") as tmp:
      root = Path(tmp)
      repo, candidate_sha, source_sha, staging_sha, tinygrad_sha = self._make_fixture(root)
      build_root = root / "build"
      contract = restore.restore(repo, build_root, candidate_sha, source_sha, staging_sha)
      self.assertEqual(contract["tinygrad_gitlink_sha"], tinygrad_sha)
      self.assertEqual(contract["official_source_sha"], source_sha)
      self.assertEqual(contract["target_runtime"], "DEV=QCOM")
      self.assertEqual(set(contract["restored_model_artifact_sha256"]), set(restore.RESTORED_MODELS))
      for path in restore.RESTORED_MODELS:
        self.assertEqual((build_root / path).read_bytes(), subprocess.check_output(["git", "show", f"{staging_sha}:{path}"], cwd=repo))

  def test_restore_rejects_staging_source_mismatch(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-restore-") as tmp:
      root = Path(tmp)
      repo, candidate_sha, source_sha, staging_sha, _ = self._make_fixture(root)
      with self.assertRaisesRegex(restore.RestoreError, "maps to"):
        restore.restore(repo, root / "build", candidate_sha, "0" * 40, staging_sha)

  def test_archive_contract_hashes_payload_from_archive_bytes(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-contract-") as tmp:
      root = Path(tmp)
      payload = root / "payload"
      payload.mkdir()
      expected: dict[str, str] = {}
      for path in (*prebuilt_ref.REQUIRED_RUNTIME_ELF_FILES, *prebuilt_ref.REQUIRED_MODEL_ARTIFACTS):
        content = f"payload:{path}".encode()
        target = payload / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(content)
        expected[path] = hashlib.sha256(content).hexdigest()
      archive = root / "prebuilt.tar.gz"
      with tarfile.open(archive, "w:gz") as stream:
        stream.add(payload, arcname=".")
      model_hashes = {path: expected[path] for path in prebuilt_ref.REQUIRED_MODEL_ARTIFACTS}
      contract = restore.build_contract(archive, {
        "schema_version": 1,
        "restored_model_artifact_sha256": {path: expected[path] for path in restore.RESTORED_MODELS},
      })
      self.assertEqual(contract["required_payload_contract"]["model_artifact_sha256"], model_hashes)
      self.assertEqual(contract["required_payload_contract"]["runtime_elf_sha256"], {
        path: expected[path] for path in prebuilt_ref.REQUIRED_RUNTIME_ELF_FILES
      })
      self.assertEqual(contract["model_build_contract"]["model_artifact_sha256"], model_hashes)


if __name__ == "__main__":
  unittest.main()
