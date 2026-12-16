from __future__ import annotations

import hashlib
import json
import pickle
import shutil
import subprocess
import tarfile
import tempfile
import unittest
from unittest.mock import patch
from pathlib import Path

from scripts.narupilot import model_artifact_restore as restore
from scripts.narupilot import prebuilt_ref


def git(root: Path, *args: str, input_data: bytes | None = None) -> str:
  return subprocess.check_output(["git", *args], cwd=root, input=input_data, stderr=subprocess.PIPE).decode().strip()


class ModelArtifactRestoreTests(unittest.TestCase):
  def _make_fixture(self, root: Path) -> tuple[Path, str, str, str, str]:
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

  def _add_jetlink_candidate(self, repo: Path, candidate_sha: str, *,
                             gitlink_sha: str = "a" * 40,
                             modeld: bytes | None = None,
                             dmonitoring: bytes | None = None) -> str:
    git(repo, "checkout", "-q", candidate_sha)
    (repo / restore.DEV_SERIES).parent.mkdir(parents=True, exist_ok=True)
    (repo / restore.DEV_SERIES).write_text("jetlink@1.0.2\n")
    patches = (repo / restore.DEV_SERIES).parent
    filename = "versions/jetlink/1.0.2.patch"
    (patches / filename).parent.mkdir(parents=True)
    (patches / filename).write_bytes(b"fixture")
    version = {"version": "1.0.2", "file": filename, "sha256": restore._sha256(b"fixture")}
    (patches / "catalog.json").write_text(json.dumps({"patches": [{"id": "jetlink", "versions": [version]}]}))
    (repo / restore.JETLINK_ADAPTER).write_bytes(b"adapter")
    git(repo, "add", "narupilot/patches", restore.JETLINK_ADAPTER)
    if modeld is not None:
      (repo / restore.JETLINK_MODEL_CONSUMER).write_bytes(modeld)
    if dmonitoring is not None:
      (repo / restore.MODEL_CONSUMERS[1]).write_bytes(dmonitoring)
    git(repo, "add", restore.DEV_SERIES, *(
      path for path, value in ((restore.JETLINK_MODEL_CONSUMER, modeld),
                               (restore.MODEL_CONSUMERS[1], dmonitoring)) if value is not None))
    git(repo, "update-index", "--add", "--cacheinfo", f"160000,{gitlink_sha},jetlink_repo")
    git(repo, "commit", "-qm", "Jetlink integration candidate")
    return git(repo, "rev-parse", "HEAD")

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

  @staticmethod
  def _row(source: bytes, integrated: bytes) -> dict[str, str]:
    return {"patch": "jetlink@1.0.2", "sdk_commit": "a" * 40, "patch_sha256": restore._sha256(b"fixture"),
            "adapter_sha256": restore._sha256(b"adapter"), "official_sha256": restore._sha256(source),
            "integrated_sha256": restore._sha256(integrated), "package_sha256": "b" * 64}

  def test_contract_lookup_is_exact_and_versioned(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      root = Path(tmp)
      repo, head, source, staging, _ = self._make_fixture(root)
      official = restore._blob(repo, source, restore.JETLINK_MODEL_CONSUMER)
      candidate = self._add_jetlink_candidate(repo, head, modeld=b"integrated")
      row = self._row(official, b"integrated")
      policy = root / "policy.json"
      with patch.object(restore, "JETLINK_POLICY", policy):
        for rows in ([row, row], [dict(row, patch="jetlink@2.0.0")], [dict(row, official_sha256="f" * 64)],
                     [dict(row, patch_sha256="f" * 64)], [dict(row, integrated_sha256="f" * 64)],
                     [dict(row, adapter_sha256="f" * 64)], [dict(row, sdk_commit="*")]):
          policy.write_text(json.dumps({"schema_version": 1, "contracts": rows}))
          with self.assertRaises(restore.RestoreError):
            restore._verify_compatibility(repo, candidate, source, staging, "dev")
        policy.write_text(json.dumps({"schema_version": 1, "contracts": [dict(row, patch="jetlink@2.0.0"), row]}))
        result = restore._verify_compatibility(repo, candidate, source, staging, "dev")
        self.assertEqual(row, result["jetlink_contract"])
        with self.assertRaises(restore.RestoreError):
          restore._verify_compatibility(repo, candidate, source, staging, "stable")
        (repo / "narupilot/patches/versions/jetlink/1.0.2.patch").write_bytes(b"tampered")
        git(repo, "commit", "-qam", "mutate patch without updating catalog")
        with self.assertRaisesRegex(restore.RestoreError, "patch bytes"):
          restore._jetlink_contract(repo, "HEAD", source)

  def test_jetlink_modeld_exception_requires_exact_pins_and_records_candidate_hash(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-restore-jetlink-") as tmp:
      root = Path(tmp)
      repo, candidate_sha, source_sha, staging_sha, _ = self._make_fixture(root)
      source_modeld = subprocess.check_output(
        ["git", "show", f"{source_sha}:{restore.JETLINK_MODEL_CONSUMER}"], cwd=repo)
      integrated_modeld = b"# exact pinned Jetlink integrated modeld\n"
      candidate_sha = self._add_jetlink_candidate(repo, candidate_sha, modeld=integrated_modeld)
      with patch.object(restore, "_contracts", return_value=[self._row(source_modeld, integrated_modeld)]):
        contract = restore.restore(repo, root / "build", candidate_sha, source_sha, staging_sha, channel="dev")
      self.assertEqual(contract["model_consumer_sha256"][restore.JETLINK_MODEL_CONSUMER],
                       hashlib.sha256(integrated_modeld).hexdigest())
      self.assertEqual(contract["model_consumer_sha256"][restore.MODEL_CONSUMERS[1]],
                       hashlib.sha256(subprocess.check_output(
                         ["git", "show", f"{source_sha}:{restore.MODEL_CONSUMERS[1]}"], cwd=repo)).hexdigest())

  def test_jetlink_exception_rejects_wrong_gitlink(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-restore-jetlink-gitlink-") as tmp:
      root = Path(tmp)
      repo, candidate_sha, source_sha, staging_sha, _ = self._make_fixture(root)
      source_modeld = subprocess.check_output(
        ["git", "show", f"{source_sha}:{restore.JETLINK_MODEL_CONSUMER}"], cwd=repo)
      integrated_modeld = b"# exact pinned Jetlink integrated modeld\n"
      candidate_sha = self._add_jetlink_candidate(repo, candidate_sha,
                                                   gitlink_sha="1" * 40, modeld=integrated_modeld)
      with patch.object(restore, "_contracts", return_value=[self._row(source_modeld, integrated_modeld)]):
        with self.assertRaisesRegex(restore.RestoreError, "pinned jetlink_repo commit"):
          restore.restore(repo, root / "build", candidate_sha, source_sha, staging_sha, channel="dev")

  def test_jetlink_selection_does_not_allow_other_model_consumer_changes(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-restore-jetlink-dmonitoring-") as tmp:
      root = Path(tmp)
      repo, candidate_sha, source_sha, staging_sha, _ = self._make_fixture(root)
      source_modeld = subprocess.check_output(
        ["git", "show", f"{source_sha}:{restore.JETLINK_MODEL_CONSUMER}"], cwd=repo)
      integrated_modeld = b"# exact pinned Jetlink integrated modeld\n"
      candidate_sha = self._add_jetlink_candidate(
        repo, candidate_sha, modeld=integrated_modeld,
        dmonitoring=b"# changed dmonitoring consumer\n")
      with patch.object(restore, "_contracts", return_value=[self._row(source_modeld, integrated_modeld)]):
        with self.assertRaisesRegex(restore.RestoreError, "candidate model consumer differs"):
          restore.restore(repo, root / "build", candidate_sha, source_sha, staging_sha, channel="dev")

  def test_stable_ignores_dev_series_jetlink_selection(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-restore-stable-jetlink-") as tmp:
      root = Path(tmp)
      repo, candidate_sha, source_sha, staging_sha, _ = self._make_fixture(root)
      git(repo, "checkout", "-q", candidate_sha)
      (repo / restore.DEV_SERIES).parent.mkdir(parents=True, exist_ok=True)
      (repo / restore.DEV_SERIES).write_text("jetlink@1.0.2\n")
      git(repo, "add", restore.DEV_SERIES)
      git(repo, "commit", "-qm", "dev series metadata")
      candidate_sha = git(repo, "rev-parse", "HEAD")
      contract = restore.restore(repo, root / "build", candidate_sha, source_sha,
                                 staging_sha, channel="stable")
      self.assertEqual(contract["model_consumer_sha256"][restore.JETLINK_MODEL_CONSUMER],
                       restore._sha256(subprocess.check_output(
                         ["git", "show", f"{source_sha}:{restore.JETLINK_MODEL_CONSUMER}"], cwd=repo)))

  def test_jetlink_runtime_requires_link_contents_and_mode(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      root = Path(tmp)
      sdk = root / "jetlink_repo"
      script = sdk / "jetlink/comma/jetlink-root.sh"
      script.parent.mkdir(parents=True)
      for path in (script, sdk / "LICENSE", sdk / "README.md", sdk / "pyproject.toml",
                   root / "openpilot/jetlink_adapter.py", root / restore.JETLINK_MODEL_CONSUMER):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(b"original")
      script.chmod(0o755)
      link = root / "jetlink"
      link.symlink_to("jetlink_repo/jetlink")
      row = dict(self._row(b"upstream", b"original"), package_sha256=restore._jetlink_digest(root),
                 adapter_sha256=restore._sha256(b"original"))
      restore._verify_jetlink_package(root, row)
      with tempfile.TemporaryDirectory() as out, patch.object(restore, "_contracts", return_value=[row]):
        archive = Path(out) / "test.tar.gz"
        with tarfile.open(archive, "w:gz") as stream:
          stream.add(root, arcname=".")
        restored = {"model_consumer_sha256": {restore.JETLINK_MODEL_CONSUMER: row["integrated_sha256"]},
                    "restored_model_artifact_sha256": {}}
        with self.assertRaisesRegex(restore.RestoreError, "lacks a reviewed"):
          restore.build_contract(archive, restored)
        with self.assertRaisesRegex(restore.RestoreError, "does not match"):
          restore.build_contract(archive, dict(restored, jetlink_contract=dict(row, package_sha256="0" * 64)))
        with patch.object(prebuilt_ref, "required_payload_contract", return_value={"model_artifact_sha256": {}}):
          contract = restore.build_contract(archive, dict(restored, jetlink_contract=row))
          self.assertNotIn("jetlink_contract", contract["model_build_contract"])
      script.chmod(0o644)
      with self.assertRaises(restore.RestoreError):
        restore._verify_jetlink_package(root, row)
      script.chmod(0o755)
      script.write_bytes(b"changed")
      with self.assertRaises(restore.RestoreError):
        restore._verify_jetlink_package(root, row)
      script.write_bytes(b"original")
      link.unlink()
      with self.assertRaises(restore.RestoreError):
        restore._verify_jetlink_package(root, row)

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
      restored = {
        "schema_version": 1,
        "restored_model_artifact_sha256": {path: expected[path] for path in restore.RESTORED_MODELS},
      }
      contract = restore.build_contract(archive, restored)
      package = root / "package"
      self.assertEqual(restore.build_contract(archive, restored, package), contract)
      self.assertEqual(prebuilt_ref.required_payload_contract(package), contract["required_payload_contract"])
      with self.assertRaises(FileExistsError):
        restore.build_contract(archive, restored, package)
      with self.assertRaisesRegex(restore.RestoreError, "differ from the verified official"):
        restore.build_contract(archive, dict(restored, restored_model_artifact_sha256={restore.RESTORED_MODELS[0]: "0" * 64}),
                               root / "mismatch")
      self.assertEqual(contract["required_payload_contract"]["model_artifact_sha256"], model_hashes)
      self.assertEqual(contract["required_payload_contract"]["runtime_elf_sha256"], {
        path: expected[path] for path in prebuilt_ref.REQUIRED_RUNTIME_ELF_FILES
      })
      self.assertEqual(contract["model_build_contract"]["model_artifact_sha256"], model_hashes)


if __name__ == "__main__":
  unittest.main()
