from __future__ import annotations

import json
import hashlib
import io
import os
import pickle
import shutil
import struct
import subprocess
import tempfile
import tarfile
import unittest
from pathlib import Path

from scripts.narupilot import staging_pipeline as pipeline
from scripts.narupilot import prebuilt_ref


def populate_runtime_payload(root: Path, channel: str = "dev") -> None:
  """Create the minimum ARM64 runtime payload expected in production archives."""
  def elf64_aarch64() -> bytes:
    data = bytearray(120)
    data[:16] = b"\x7fELF" + bytes((2, 1, 1, 0)) + bytes(8)
    struct.pack_into("<HHIQQQIHHHHHH", data, 16, 3, 183, 1, 0, 64, 0, 0, 64, 56, 1, 0, 0, 0)
    struct.pack_into("<IIQQQQQQ", data, 64, 1, 5, 0, 0, 0, len(data), len(data), 0x1000)
    return bytes(data)

  def pickle_artifact(relative: str) -> bytes:
    if relative.endswith(("driving_tinygrad.pkl", "dmonitoring_model_tinygrad.pkl")):
      opcodes = b"\x80\x04K\x01K\x00\x86\x94Q."
      return len(opcodes).to_bytes(8, "little", signed=True) + opcodes + b"x"
    return pickle.dumps({"model": relative}, protocol=4)

  payloads = {
    "prebuilt": b"",
    **{relative: elf64_aarch64() for relative in prebuilt_ref.REQUIRED_RUNTIME_ELF_FILES},
    **{relative: pickle_artifact(relative) for relative in prebuilt_ref.REQUIRED_MODEL_ARTIFACTS},
  }
  for relative, data in payloads.items():
    path = root / relative
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    if relative in prebuilt_ref.REQUIRED_RUNTIME_EXECUTABLES:
      path.chmod(0o755)
  marker = root / "narupilot-channel.json"
  marker.write_text(json.dumps({"schema_version": 1, "channel": channel}) + "\n", encoding="utf-8")


def model_build_contract(root: Path, source_sha: str, staging_sha: str,
                         staging_version: str = "sunnypilot v2026.003.000 (staging)") -> dict:
  payload_contract = prebuilt_ref.required_payload_contract(root)
  restored = tuple(path for path in prebuilt_ref.REQUIRED_MODEL_ARTIFACTS if "driving_warp_" not in path)
  return {
    "schema_version": 1,
    "official_staging_sha": staging_sha,
    "official_source_sha": source_sha,
    "staging_version": staging_version,
    "tinygrad_gitlink_sha": "1" * 40,
    "onnx_lfs_oid": {path: "2" * 64 for path in prebuilt_ref.REQUIRED_MODEL_INPUTS},
    "model_source_sha256": {path: "3" * 64 for path in prebuilt_ref.REQUIRED_MODEL_SOURCE_HASHES},
    "model_consumer_sha256": {path: "3" * 64 for path in prebuilt_ref.REQUIRED_MODEL_CONSUMERS},
    "tinygrad_compiler_sha256": {path: "4" * 64 for path in prebuilt_ref.REQUIRED_TINYGRAD_COMPILERS},
    "model_workflow_sha256": {path: "5" * 64 for path in prebuilt_ref.REQUIRED_MODEL_WORKFLOWS},
    "target_hardware": "Qualcomm AGNOS ARM64",
    "target_runtime": "DEV=QCOM",
    "compile_flags": {"scons_runtime": "DEV=QCOM", "artifact_compiler": "DEV=MOCK+QCOM"},
    "artifact_origin": {path: ("compiled" if "driving_warp_" in path else "restored")
                        for path in prebuilt_ref.REQUIRED_MODEL_ARTIFACTS},
    "restored_model_artifact_sha256": {path: payload_contract["model_artifact_sha256"][path]
                                        for path in restored},
    "model_artifact_sha256": payload_contract["model_artifact_sha256"],
  }


class StagingMetadataTests(unittest.TestCase):
  def test_parses_one_official_mapping_and_version(self) -> None:
    metadata = pipeline.parse_staging_metadata(
      "sunnypilot v2026.003.000\n\nversion: sunnypilot v2026.003.000 (staging)\n"
      "master commit: 0123456789abcdef0123456789abcdef01234567\n"
    )
    self.assertEqual(metadata["source_sha"], "0123456789abcdef0123456789abcdef01234567")
    self.assertEqual(metadata["staging_version"], "sunnypilot v2026.003.000 (staging)")

  def test_rejects_missing_duplicate_or_malformed_mapping(self) -> None:
    valid = "version: sunnypilot v2026.003.000 (staging)\nmaster commit: 0123456789abcdef0123456789abcdef01234567"
    for message in (
      "version: sunnypilot v2026.003.000 (staging)",
      valid + "\nmaster commit: 1123456789abcdef0123456789abcdef01234567",
      valid.replace("0123456789abcdef0123456789abcdef01234567", "deadbeef"),
      valid.replace("v2026.003.000", "v2026.003.000\"\nmalicious"),
    ):
      with self.subTest(message=message), self.assertRaises(pipeline.PipelineError):
        pipeline.parse_staging_metadata(message)


class GitPipelineTests(unittest.TestCase):
  def setUp(self) -> None:
    self.temp = tempfile.TemporaryDirectory(prefix="narupilot-pipeline-test-")
    self.root = Path(self.temp.name)
    self.repo = self.root / "repo"
    self.repo.mkdir()
    self.git("init", "--quiet", "--initial-branch=main")
    self.git("config", "user.name", "Test User")
    self.git("config", "user.email", "test@example.invalid")

  def tearDown(self) -> None:
    self.temp.cleanup()

  def git(self, *args: str, input: str | None = None) -> str:
    result = subprocess.run(["git", *args], cwd=self.repo, text=True, input=input, capture_output=True)
    if result.returncode:
      raise AssertionError(result.stderr)
    return result.stdout.strip()

  def commit(self, filename: str, content: str, message: str) -> str:
    (self.repo / filename).write_text(content, encoding="utf-8")
    self.git("add", filename)
    self.git("commit", "--quiet", "-m", message)
    return self.git("rev-parse", "HEAD")

  def commit_tree(self, tree: str, message: str, *parents: str) -> str:
    args = ["commit-tree", tree]
    for parent in parents:
      args.extend(["-p", parent])
    return self.git(*args, "-m", message)

  def test_inspect_staging_checks_source_is_in_master_and_fast_forward_of_mirror(self) -> None:
    mirror = self.commit("base", "base\n", "mirror base")
    source = self.commit("source", "source\n", "source on master")
    master_tip = source
    message = (
      "sunnypilot v2026.003.000\n\n"
      "version: sunnypilot v2026.003.000 (staging)\n"
      f"master commit: {source}\n"
    )
    staging = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-m", message)
    self.git("update-ref", "refs/heads/master", master_tip)
    self.git("update-ref", "refs/heads/upstream", mirror)
    result = pipeline.inspect_staging(staging, "refs/heads/master", "refs/heads/upstream", self.repo)
    self.assertEqual(result["source_sha"], source)
    self.assertEqual(result["staging_sha"], staging)

  def test_inspect_staging_rejects_source_not_in_master_and_source_rewind(self) -> None:
    base = self.commit("base", "base\n", "base")
    master = self.commit("master", "master\n", "master source")
    other = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-m", "other source")
    staging = self.git(
      "commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-m",
      f"version: sunnypilot v2026.003.000 (staging)\nmaster commit: {other}\n",
    )
    self.git("update-ref", "refs/heads/master", master)
    self.git("update-ref", "refs/heads/upstream", base)
    with self.assertRaisesRegex(pipeline.PipelineError, "not reachable"):
      pipeline.inspect_staging(staging, "refs/heads/master", "refs/heads/upstream", self.repo)

    staging_master = self.git(
      "commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-m",
      f"version: sunnypilot v2026.003.000 (staging)\nmaster commit: {base}\n",
    )
    self.git("update-ref", "refs/heads/upstream", master)
    with self.assertRaisesRegex(pipeline.PipelineError, "rewinds or diverges"):
      pipeline.inspect_staging(staging_master, "refs/heads/master", "refs/heads/upstream", self.repo)

  def test_candidate_graph_requires_both_ordered_parents_and_source_ancestry(self) -> None:
    base = self.commit("base", "base\n", "base")
    source = self.commit("source", "source\n", "source")
    channel_parent = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-p", base, "-m", "channel branch")
    patched = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-p", source, "-m", "patched source")
    tree = self.git("rev-parse", "HEAD^{tree}")
    candidate = self.commit_tree(tree, "integration", channel_parent, patched)
    result = pipeline.verify_candidate_graph(candidate, channel_parent, patched, source, self.repo)
    self.assertEqual(result["candidate_sha"], candidate)
    with self.assertRaisesRegex(pipeline.PipelineError, "parents"):
      pipeline.verify_candidate_graph(candidate, patched, channel_parent, source, self.repo)

  def test_candidate_graph_requires_source_ancestry_on_patched_second_parent(self) -> None:
    self.commit("base", "base\n", "base")
    source = self.commit("source", "source\n", "accepted source")
    branch_parent = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-p", source, "-m", "branch tip")
    unrelated_patch_parent = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-p", self.git("rev-parse", "HEAD~1"), "-m", "unrelated patch parent")
    candidate = self.git("commit-tree", self.git("rev-parse", "HEAD^{tree}"), "-p", branch_parent,
                         "-p", unrelated_patch_parent, "-m", "candidate")
    with self.assertRaisesRegex(pipeline.PipelineError, "patched second parent"):
      pipeline.verify_candidate_graph(candidate, branch_parent, unrelated_patch_parent, source, self.repo)


  def test_protected_merge_tip_recovers_candidate_metadata_and_tree_identity(self) -> None:
    base = self.commit("product", "verified tree\n", "base")
    tree = self.git("rev-parse", "HEAD^{tree}")
    patched = self.commit_tree(tree, "patched source", base)
    candidate_message = "\n".join((
      "chore: accepted staging",
      "",
      f"Narupilot-Staging-SHA: {'b' * 40}",
      f"Narupilot-Source-SHA: {base}",
      f"Narupilot-Patchset-SHA: {'c' * 64}",
      "Narupilot-Artifact-Built-At: 1000",
    ))
    candidate = self.commit_tree(tree, candidate_message, base, patched)
    merge = self.commit_tree(tree, "Merge pull request #1", base, candidate)

    recovered = pipeline.merged_candidate_from_tip(merge, self.repo)
    self.assertEqual(recovered, {
      "candidate_sha": candidate,
      "source_sha": base,
      "staging_sha": "b" * 40,
      "patchset_sha": "c" * 64,
      "artifact_built_at": "1000",
    })
    self.assertIsNone(pipeline.merged_candidate_from_tip(candidate, self.repo))

    moved_base = self.commit_tree(tree, "new protected branch revision", base)
    stale_merge = self.commit_tree(tree, "GitHub merge against moved target", moved_base, candidate)
    self.assertIsNone(pipeline.merged_candidate_from_tip(stale_merge, self.repo))

    unrelated = self.commit_tree(tree, "unrelated second parent")
    invalid_candidate = self.commit_tree(tree, candidate_message, base, unrelated)
    invalid_merge = self.commit_tree(tree, "merge without source ancestry", base, invalid_candidate)
    self.assertIsNone(pipeline.merged_candidate_from_tip(invalid_merge, self.repo))

class ChannelPolicyTests(unittest.TestCase):
  def test_patchset_fingerprint_binds_order_catalog_and_patch_bytes(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-patchset-test-") as tmp:
      root = Path(tmp)
      patch = root / "narupilot/patches/versions/sample/1.0.0.patch"
      patch.parent.mkdir(parents=True)
      patch.write_bytes(b"immutable patch bytes")
      (root / "narupilot/patches/catalog.json").write_text(json.dumps({"schema_version": 1, "patches": [{
        "id": "sample", "versions": [{"version": "1.0.0", "file": "versions/sample/1.0.0.patch",
        "sha256": __import__("hashlib").sha256(patch.read_bytes()).hexdigest(), "depends_on": [],
        "approval": {"status": "approved"}}]}]}), encoding="utf-8")
      (root / "narupilot/patches/dev.series").write_text("sample@1.0.0\n", encoding="utf-8")
      (root / "narupilot/patches/operational-files.txt").write_text("narupilot/patches/**\n", encoding="utf-8")
      (root / "scripts/narupilot").mkdir(parents=True)
      (root / "scripts/narupilot/patch_stack.py").write_text("import sys\nsys.exit(0)\n", encoding="utf-8")
      first = pipeline.patchset_fingerprint(root, "dev")
      patch.write_bytes(b"changed bytes")
      second = pipeline.patchset_fingerprint(root, "dev")
      self.assertNotEqual(first, second)

  def test_patchset_fingerprint_uses_one_manifest_when_channel_operational_files_differ(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-patchset-authority-") as tmp:
      root = Path(tmp)
      (root / "scripts/narupilot").mkdir(parents=True)
      (root / "scripts/narupilot/patch_stack.py").write_text("import sys\nsys.exit(0)\n", encoding="utf-8")
      main = root / "main-patches"
      dev = root / "dev-patches"
      for patch_root, series_name in ((main, "stable.series"), (dev, "dev.series")):
        (patch_root / "versions/sample").mkdir(parents=True)
        patch = patch_root / "versions/sample/1.0.0.patch"
        patch.write_bytes(b"same immutable patch bytes")
        (patch_root / "catalog.json").write_text(json.dumps({"schema_version": 1, "patches": [{
          "id": "sample", "versions": [{"version": "1.0.0", "file": "versions/sample/1.0.0.patch",
          "sha256": __import__("hashlib").sha256(patch.read_bytes()).hexdigest(), "depends_on": [],
          "approval": {"status": "approved"}}]}]}), encoding="utf-8")
        (patch_root / series_name).write_text("sample@1.0.0\n", encoding="utf-8")
      main_manifest = main / "operational-files.txt"
      dev_manifest = dev / "operational-files.txt"
      main_manifest.write_text("narupilot/deployment/staging-baseline.json\n", encoding="utf-8")
      dev_manifest.write_text("docs/**\n", encoding="utf-8")

      # The candidate and recovery contexts intentionally see different
      # channel trees; both must bind the trusted main manifest bytes.
      candidate = pipeline.patchset_fingerprint(root, "dev", dev, main_manifest)
      recovery = pipeline.patchset_fingerprint(root, "dev", dev, main_manifest)
      wrong_authority = pipeline.patchset_fingerprint(root, "dev", dev, dev_manifest)
      self.assertEqual(candidate, recovery)
      self.assertNotEqual(candidate, wrong_authority)

  def test_idempotency_requires_exact_input_ancestry_and_tree(self) -> None:
    message = "\n".join((
      "Narupilot-Source-SHA: source",
      "Narupilot-Staging-SHA: staging",
      "Narupilot-Patchset-SHA: patchset",
    ))
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "patchset", True, True),
                     "rebuild", "Legacy model-less release needs a new candidate identity")
    message += f"\nNarupilot-Model-Build-Contract: {prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA}"
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "patchset", True, True,
                                                 artifact_exists=True), "no-op")
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "patchset", True, True,
                                                 artifact_exists=True, deployment_ref_matches=False), "resume")
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "new", True, False), "rebuild")
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "patchset", False, True), "rebuild")
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "patchset", True, False,
                                                 artifact_exists=True), "integrity-error")
    self.assertEqual(pipeline.candidate_decision(message, "source", "staging", "patchset", True, True,
                                                 artifact_exists=False), "refresh")

  def test_idempotency_rejects_duplicate_candidate_identity_trailers(self) -> None:
    message = "\n".join((
      "Narupilot-Source-SHA: source",
      "Narupilot-Staging-SHA: staging",
      "Narupilot-Patchset-SHA: patchset",
      "Narupilot-Patchset-SHA: superseded-patchset",
      f"Narupilot-Model-Build-Contract: {prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA}",
    ))
    for value in (" superseded-patchset", "", " ", "no-space"):
      with self.subTest(value=value), self.assertRaisesRegex(pipeline.PipelineError, "duplicate Narupilot-Patchset-SHA"):
        pipeline.candidate_decision(message.replace(" superseded-patchset", value), "source", "staging", "patchset", True, True)

  def test_channels_fail_independently_and_common_source_failure_blocks_both(self) -> None:
    dev = pipeline.channel_publishable(True, {"linux": "failure", "agnos": "success"})
    stable = pipeline.channel_publishable(True, {"linux": "success", "agnos": "success", "patches": "success"})
    self.assertFalse(dev)
    self.assertTrue(stable)
    self.assertFalse(pipeline.channel_publishable(False, {"linux": "success", "agnos": "success"}))

  def test_build_provenance_binds_channel_sha_and_archive_checksum(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-prebuilt-test-") as tmp:
      root = Path(tmp)
      archive = root / "prebuilt.tar.gz"
      content = root / "runtime"
      content.mkdir()
      populate_runtime_payload(content, "stable")
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(content, arcname=".")
      expected = {
        "channel": "stable",
        "candidate_sha": "a" * 40,
        "source_sha": "b" * 40,
        "staging_sha": "c" * 40,
        "staging_version": "sunnypilot v2026.003.000 (staging)",
        "patchset_sha": "d" * 64,
        "agnos_system_image_url": "https://example.invalid/system.img.xz",
        "agnos_system_image_compressed_sha256": "e" * 64,
        "agnos_system_image_raw_sha256": "f" * 64,
        "build_runner_os": "Linux",
        "build_runner_arch": "ARM64",
        "workflow_run_id": "42",
        "device_validation_status": "not_performed",
        "runtime_channel_schema": 1,
        "required_payload_contract": prebuilt_ref.required_payload_contract(content),
      }
      expected["model_build_contract"] = model_build_contract(content, expected["source_sha"], expected["staging_sha"])
      (root / "build-input.json").write_text(json.dumps(expected), encoding="utf-8")
      digest = hashlib.sha256(archive.read_bytes()).hexdigest()
      (root / "SHA256SUMS").write_text(f"{digest}  prebuilt.tar.gz\n", encoding="ascii")
      verified = pipeline.verify_build_provenance(root, expected)
      self.assertEqual(verified["artifact_sha256"], digest)
      with self.assertRaisesRegex(pipeline.PipelineError, "candidate_sha mismatch"):
        pipeline.verify_build_provenance(root, {**expected, "candidate_sha": "e" * 40})
      (root / "build-input.json").write_text(json.dumps({**expected, "device_validation_status": "passed"}), encoding="utf-8")
      with self.assertRaisesRegex(pipeline.PipelineError, "device_validation_status=not_performed"):
        pipeline.verify_build_provenance(root, expected)
      (root / "build-input.json").write_text(json.dumps({**expected, "agnos_system_image_raw_sha256": "bad"}), encoding="utf-8")
      with self.assertRaisesRegex(pipeline.PipelineError, "raw_sha256 is missing or malformed"):
        pipeline.verify_build_provenance(root, expected)
      wrong_channel = b'{"schema_version":1,"channel":"dev"}\n'
      (content / "narupilot-channel.json").write_bytes(wrong_channel)
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(content, arcname=".")
      (root / "build-input.json").write_text(json.dumps(expected), encoding="utf-8")
      digest = hashlib.sha256(archive.read_bytes()).hexdigest()
      (root / "SHA256SUMS").write_text(f"{digest}  prebuilt.tar.gz\n", encoding="ascii")
      with self.assertRaisesRegex(pipeline.PipelineError, "runtime channel marker"):
        pipeline.verify_build_provenance(root, expected)

  def test_prebuilt_tree_rejects_git_metadata_and_gitlinks(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-prebuilt-ref-test-") as tmp:
      root = Path(tmp)
      archive = root / "release.tar.gz"
      content = root / "content"
      content.mkdir()
      populate_runtime_payload(content)
      import tarfile
      with tarfile.open(archive, "w:gz") as tf:
        # Mirrors the real pipeline's `tar czf prebuilt.tar.gz .` root entry.
        tf.add(content, arcname=".")
      repo = root / "repo"
      repo.mkdir()
      subprocess.run(["git", "init", "--quiet", str(repo)], check=True)
      temp = root / "tmp"
      temp.mkdir()
      tree_provenance = {
        "candidate_sha": "a" * 40, "source_sha": "c" * 40, "staging_sha": "d" * 40,
        "staging_version": "sunnypilot v2026.003.000 (staging)",
        "required_payload_contract": prebuilt_ref.required_payload_contract(content),
      }
      tree_provenance["model_build_contract"] = model_build_contract(content, "c" * 40, "d" * 40)
      tree = prebuilt_ref.prepare_tree(repo, archive, tree_provenance, temp)
      self.assertEqual(subprocess.check_output(["git", "rev-parse", tree], cwd=repo, text=True).strip(), tree)
      self.assertIn("openpilot/common/libparams_c.so", subprocess.check_output(
        ["git", "ls-tree", "-r", "--name-only", tree], cwd=repo, text=True))
      (content / ".gitmodules").write_text("bad", encoding="utf-8")
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(content / ".gitmodules", arcname=".gitmodules")
      with self.assertRaisesRegex(ValueError, "prohibited Git metadata"):
        prebuilt_ref.extract_archive(archive, root / "unsafe")
      reserved = root / "narupilot-release.json"
      reserved.write_text('{"untrusted":true}\n', encoding="utf-8")
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(reserved, arcname="narupilot-release.json")
      with self.assertRaisesRegex(ValueError, "reserved Narupilot deployment provenance path"):
        prebuilt_ref.extract_archive(archive, root / "unsafe-reserved")

  def test_ignored_native_artifacts_are_force_added_with_exact_path_mode_and_symlink_parity(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-prebuilt-parity-test-") as tmp:
      root = Path(tmp)
      content = root / "content"
      content.mkdir()
      populate_runtime_payload(content)
      ignored_binary = content / "openpilot/system/camerad/camerad"
      ignored_library = content / "openpilot/common/libparams_c.so"
      (content / ".gitignore").write_text("*.so\nopenpilot/system/camerad/camerad\nopenpilot/system/loggerd/loggerd\n", encoding="utf-8")
      link_dir = content / "openpilot/system/camerad"
      (link_dir / "active-camera").symlink_to("camerad")
      archive = root / "release.tar.gz"
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(content, arcname=".")
      repo = root / "repo"
      repo.mkdir()
      subprocess.run(["git", "init", "--quiet", str(repo)], check=True)
      (repo / ".gitignore").write_text("*.so\nopenpilot/system/camerad/camerad\nopenpilot/system/loggerd/loggerd\n", encoding="utf-8")
      temp = root / "tmp"
      temp.mkdir()
      tree_provenance = {
        "candidate_sha": "b" * 40, "source_sha": "c" * 40, "staging_sha": "d" * 40,
        "staging_version": "sunnypilot v2026.003.000 (staging)",
        "required_payload_contract": prebuilt_ref.required_payload_contract(content),
      }
      tree_provenance["model_build_contract"] = model_build_contract(content, "c" * 40, "d" * 40)
      tree = prebuilt_ref.prepare_tree(repo, archive, tree_provenance, temp)
      entries = subprocess.check_output(["git", "ls-tree", "-r", "-z", tree], cwd=repo)
      decoded = {}
      for entry in entries.split(b"\0"):
        if entry:
          header, name = entry.split(b"\t", 1)
          mode, object_type, oid = header.decode("ascii").split(" ", 2)
          decoded[name.decode()] = (mode, object_type, oid)
      self.assertIn("openpilot/system/camerad/camerad", decoded)
      self.assertIn("openpilot/common/libparams_c.so", decoded)
      self.assertIn("msgq_repo/msgq/_ipc.cpython-312-aarch64-linux-gnu.so", decoded)
      self.assertEqual(decoded["openpilot/system/camerad/camerad"][0], "100755")
      self.assertEqual(decoded["openpilot/system/camerad/active-camera"][0], "120000")
      self.assertEqual(subprocess.check_output(["git", "cat-file", "blob", decoded["openpilot/common/libparams_c.so"][2]], cwd=repo),
                       ignored_library.read_bytes())
      self.assertEqual(subprocess.check_output(["git", "cat-file", "blob", decoded["openpilot/system/camerad/camerad"][2]], cwd=repo),
                       ignored_binary.read_bytes())
      prebuilt_ref.verify_tree_matches_content(repo, tree, temp / "content")

  def test_archive_validation_requires_native_runtime_libraries_and_executables(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-prebuilt-required-test-") as tmp:
      root = Path(tmp)
      content = root / "content"
      content.mkdir()
      populate_runtime_payload(content, "stable")
      prebuilt_ref.validate_runtime_payload(content)
      (content / "openpilot/system/camerad/camerad").unlink()
      with self.assertRaisesRegex(ValueError, "missing required runtime file: openpilot/system/camerad/camerad"):
        prebuilt_ref.validate_runtime_payload(content)
      populate_runtime_payload(content, "stable")
      (content / "openpilot/system/loggerd/loggerd").chmod(0o644)
      with self.assertRaisesRegex(ValueError, "required runtime executable is not executable: openpilot/system/loggerd/loggerd"):
        prebuilt_ref.validate_runtime_payload(content)

  def test_runtime_contract_rejects_non_aarch64_and_malformed_elf(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-elf-check-") as tmp:
      content = Path(tmp)
      populate_runtime_payload(content)
      executable = content / prebuilt_ref.REQUIRED_RUNTIME_EXECUTABLES[0]
      wrong_arch = bytearray(executable.read_bytes())
      struct.pack_into("<H", wrong_arch, 18, 62)
      executable.write_bytes(wrong_arch)
      with self.assertRaisesRegex(ValueError, "not AArch64"):
        prebuilt_ref.validate_runtime_payload(content)
      populate_runtime_payload(content)
      executable.write_bytes(executable.read_bytes()[:40])
      with self.assertRaisesRegex(ValueError, "not a valid ELF file"):
        prebuilt_ref.validate_runtime_payload(content)

  def test_runtime_contract_rejects_lfs_corrupt_models_and_hash_mismatch(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-model-contract-") as tmp:
      content = Path(tmp)
      populate_runtime_payload(content)
      model = content / prebuilt_ref.REQUIRED_MODEL_ARTIFACTS[0]
      contract = prebuilt_ref.required_payload_contract(content)
      model.write_bytes(b"version https://git-lfs.github.com/spec/v1\noid sha256:" + b"a" * 64 + b"\nsize 10\n")
      with self.assertRaisesRegex(ValueError, "unresolved Git LFS pointer"):
        prebuilt_ref.validate_runtime_payload(content)
      model.write_bytes(b"not a pickle")
      with self.assertRaisesRegex(ValueError, "invalid opcode-stream length"):
        prebuilt_ref.validate_runtime_payload(content)
      opcodes = b"\x80\x04K\x01K\x00\x86\x94Q."
      model.write_bytes(len(opcodes).to_bytes(8, "little", signed=True) + opcodes)
      with self.assertRaisesRegex(ValueError, "persistent buffer exceeds appended data area"):
        prebuilt_ref.validate_runtime_payload(content)
      populate_runtime_payload(content)
      contract["model_artifact_sha256"][prebuilt_ref.REQUIRED_MODEL_ARTIFACTS[0]] = "0" * 64
      with self.assertRaisesRegex(ValueError, "payload contract does not match"):
        prebuilt_ref.validate_runtime_payload(content, contract)

  def test_ignored_file_missing_from_git_tree_fails_exact_parity_check(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-prebuilt-parity-failure-") as tmp:
      root = Path(tmp)
      content = root / "content"
      content.mkdir()
      populate_runtime_payload(content)
      repo = root / "repo"
      repo.mkdir()
      subprocess.run(["git", "init", "--quiet", str(repo)], check=True)
      (content / "extra.so").write_bytes(b"ignored if force-add is omitted")
      (content / ".gitignore").write_text("*.so\n", encoding="utf-8")
      env = dict(__import__("os").environ, GIT_INDEX_FILE=str(root / "empty-index"))
      subprocess.run(["git", "read-tree", "--empty"], cwd=repo, env=env, check=True)
      subprocess.run(["git", "--work-tree", str(content), "add", "-A", "--", "."], cwd=repo, env=env, check=True)
      tree = subprocess.check_output(["git", "write-tree"], cwd=repo, env=env, text=True).strip()
      with self.assertRaisesRegex(ValueError, "prebuilt Git tree differs from archive contents"):
        prebuilt_ref.verify_tree_matches_content(repo, tree, content)


if __name__ == "__main__":
  unittest.main()


class DevCITrustTests(unittest.TestCase):
  def test_accepts_only_the_actual_dev_ci_workflow_id_and_exact_head(self) -> None:
    head = "a" * 40
    event = {"workflow_run": {
      "name": "narupilot dev Linux CI", "workflow_id": 445609327,
      "event": "push", "head_branch": "dev-source", "conclusion": "success",
      "head_repository": {"full_name": "narupilot/narupilot"}, "head_sha": head,
    }}
    self.assertEqual(pipeline.validate_dev_ci_event(event, "narupilot/narupilot", head), head)
    for changed in (
      {**event["workflow_run"], "workflow_id": 445609330},
      {**event["workflow_run"], "event": "pull_request"},
      {**event["workflow_run"], "conclusion": "failure"},
      {**event["workflow_run"], "head_repository": {"full_name": "attacker/fork"}},
    ):
      with self.subTest(changed=changed), self.assertRaises(pipeline.PipelineError):
        pipeline.validate_dev_ci_event({"workflow_run": changed}, "narupilot/narupilot", head)
    with self.assertRaisesRegex(pipeline.PipelineError, "stale"):
      pipeline.validate_dev_ci_event(event, "narupilot/narupilot", "b" * 40)



class StagingRaceTests(unittest.TestCase):
  def test_changed_official_staging_ref_blocks_post_build_publication(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-staging-race-") as tmp:
      repo = Path(tmp)
      def git(*args: str) -> str:
        return subprocess.check_output(["git", *args], cwd=repo, text=True).strip()
      git("init", "-q", "--initial-branch=main")
      git("config", "user.name", "test")
      git("config", "user.email", "test@example.invalid")
      (repo / "base").write_text("base")
      git("add", "base"); git("commit", "-q", "-m", "base")
      source = git("rev-parse", "HEAD")
      git("update-ref", "refs/heads/master", source)
      def stage(version: str) -> str:
        message = f"version: sunnypilot {version} (staging)\nmaster commit: {source}\n"
        return git("commit-tree", f"{source}^{{tree}}", "-m", message)
      first = stage("v2026.003.000")
      second = stage("v2026.004.000")
      git("update-ref", "refs/heads/staging", first)
      result = pipeline.verify_current_staging(first, source, "sunnypilot v2026.003.000 (staging)",
                                               "refs/heads/staging", "refs/heads/master", repo)
      self.assertEqual(result["staging_sha"], first)
      git("update-ref", "refs/heads/staging", second)
      with self.assertRaisesRegex(pipeline.PipelineError, "moved during the build"):
        pipeline.verify_current_staging(first, source, "sunnypilot v2026.003.000 (staging)",
                                        "refs/heads/staging", "refs/heads/master", repo)


class ChannelSourceIsolationTests(unittest.TestCase):
  def test_dev_operational_tree_uses_dev_and_stable_uses_main(self) -> None:
    self.assertEqual(pipeline.operational_source_branch("dev"), "dev-source")
    self.assertEqual(pipeline.operational_source_branch("stable"), "main-source")

  def test_dev_patch_snapshot_cannot_enter_stable(self) -> None:
    pipeline.validate_channel_patch_source("dev", "a" * 40)
    pipeline.validate_channel_patch_source("stable", None)
    with self.assertRaisesRegex(pipeline.PipelineError, "forbidden in stable"):
      pipeline.validate_channel_patch_source("stable", "a" * 40)



class PrebuiltDistributionRefTests(unittest.TestCase):
  def test_channel_branch_names_are_fixed(self) -> None:
    self.assertEqual(prebuilt_ref.deployment_branch("dev"), "dev")
    self.assertEqual(prebuilt_ref.deployment_branch("stable"), "main")
    with self.assertRaisesRegex(ValueError, "unsupported deployment channel"):
      prebuilt_ref.deployment_branch("arbitrary")

  def test_channel_ref_creation_fast_forward_and_idempotency(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-deployment-ref-test-") as tmp:
      root = Path(tmp)
      bare = root / "origin.git"
      repo = root / "repo"
      subprocess.run(["git", "init", "--bare", str(bare)], check=True, capture_output=True)
      repo.mkdir()
      subprocess.run(["git", "init", str(repo)], check=True, capture_output=True)
      def git(*args: str) -> str:
        return subprocess.run(["git", *args], cwd=repo, check=True, text=True,
                              capture_output=True).stdout.strip()
      git("config", "user.name", "fixture")
      git("config", "user.email", "fixture@example.invalid")
      git("remote", "add", "origin", str(bare))
      (repo / "source.txt").write_text("source one\n", encoding="utf-8")
      git("add", "source.txt")
      git("commit", "-m", "source one")
      upstream_one = git("rev-parse", "HEAD")
      git("commit", "--allow-empty", "-m", "published channel merge one")
      first_merge = git("rev-parse", "HEAD")
      git("push", "origin", "HEAD:refs/heads/main-source")

      archive = root / "prebuilt.tar.gz"
      import tarfile
      payload = root / "payload"
      payload.mkdir()
      populate_runtime_payload(payload)
      (payload / "bin").mkdir()
      (payload / "bin/device").write_text("build one\n", encoding="utf-8")
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(payload, arcname=".")
      valid_archive = archive.read_bytes()
      import hashlib
      def provenance(source: str) -> dict[str, object]:
        return {
          "channel": "dev", "candidate_sha": source, "source_sha": source,
          "staging_sha": source, "patchset_sha": "b" * 64,
          "artifact_sha256": hashlib.sha256(archive.read_bytes()).hexdigest(),
          "device_validation_status": "not_performed", "runtime_channel_schema": 1,
          "required_payload_contract": prebuilt_ref.required_payload_contract(payload),
          "model_build_contract": model_build_contract(payload, source, source),
          "staging_version": "sunnypilot v2026.003.000 (staging)",
        }
      from unittest.mock import patch
      with patch.dict(prebuilt_ref.CHANNEL_BRANCHES, {"dev": "dev-prebuilt"}):
        first = prebuilt_ref.publish_distribution_ref(repo, archive, provenance(upstream_one), "dev", first_merge)
      self.assertEqual(first["branch"], "dev-prebuilt")
      self.assertEqual(first["status"], "published")
      first_tip = first["commit_sha"]
      first_parents = git("show", "-s", "--format=%P", first_tip).split()
      self.assertEqual(first_parents, [first_merge])
      self.assertIn('"device_validation_status": "not_performed"',
                    git("show", f"{first_tip}:narupilot-release.json"))

      (payload / "bin/device").write_text("build one\n", encoding="utf-8")
      wrong_marker = b'{"schema_version":1,"channel":"stable"}\n'
      (payload / "narupilot-channel.json").write_bytes(wrong_marker)
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(payload, arcname=".")
      with self.assertRaisesRegex(ValueError, "runtime channel marker"):
        prebuilt_ref.publish_distribution_ref(repo, archive, provenance(upstream_one), "dev", first_merge)

      archive.write_bytes(valid_archive)

      git("--git-dir", str(bare), "branch", "-m", "dev-prebuilt", "dev")
      self.assertIn('"deployment_branch": "dev-prebuilt"', git("show", f"{first_tip}:narupilot-release.json"))
      same = prebuilt_ref.publish_distribution_ref(repo, archive, provenance(upstream_one), "dev", first_merge)
      self.assertEqual(same, {"branch": "dev", "commit_sha": first_tip, "status": "unchanged"})

      (repo / "source.txt").write_text("source two\n", encoding="utf-8")
      git("add", "source.txt")
      git("commit", "-m", "source two")
      upstream_two = git("rev-parse", "HEAD")
      git("commit", "--allow-empty", "-m", "published channel merge two")
      second_merge = git("rev-parse", "HEAD")
      git("push", "origin", "HEAD:refs/heads/main-source")
      (payload / "bin/device").write_text("build two\n", encoding="utf-8")
      (payload / "narupilot-channel.json").write_text('{"schema_version":1,"channel":"dev"}\n', encoding="utf-8")
      with tarfile.open(archive, "w:gz") as tf:
        tf.add(payload, arcname=".")
        # Keep the deployment marker bound to the dev provenance.
      with self.assertRaisesRegex(RuntimeError, "simulated source race"):
        prebuilt_ref.publish_distribution_ref(
          repo, archive, provenance(upstream_two), "dev", second_merge,
          before_push=lambda: (_ for _ in ()).throw(RuntimeError("simulated source race")),
        )
      self.assertEqual(git("ls-remote", "--heads", "origin", "refs/heads/dev").split()[0],
                       first_tip)
      second = prebuilt_ref.publish_distribution_ref(repo, archive, provenance(upstream_two), "dev", second_merge)
      self.assertEqual(second["status"], "published")
      parents = git("show", "-s", "--format=%P", second["commit_sha"]).split()
      self.assertEqual(parents, [first_tip, second_merge])
      self.assertEqual(git("ls-remote", "--heads", "origin", "refs/heads/dev").split()[0],
                       second["commit_sha"])
      self.assertTrue(prebuilt_ref.deployment_ref_matches(repo, archive, provenance(upstream_two), "dev", second_merge))

      # Simulate the prior bug: publish an otherwise well-formed deployment
      # commit whose Git tree omitted an ignored native library.
      malformed = root / "malformed-payload"
      shutil.copytree(payload, malformed)
      (malformed / "openpilot/common/libparams_c.so").unlink()
      malformed_metadata = {**provenance(upstream_two), "published_merge_sha": second_merge,
                            "deployment_branch": "dev"}
      (malformed / "narupilot-release.json").write_text(
        json.dumps(malformed_metadata, sort_keys=True, indent=2) + "\n", encoding="utf-8")
      bad_index = root / "malformed-index"
      bad_env = dict(os.environ, GIT_INDEX_FILE=str(bad_index))
      subprocess.run(["git", "read-tree", "--empty"], cwd=repo, env=bad_env, check=True)
      subprocess.run(["git", "--work-tree", str(malformed), "add", "-f", "-A", "--", "."],
                     cwd=repo, env=bad_env, check=True)
      bad_tree = subprocess.check_output(["git", "write-tree"], cwd=repo, env=bad_env, text=True).strip()
      bad_message = "\n".join((
        "narupilot: publish verified dev prebuilt", "", "Narupilot-Channel: dev",
        f"Narupilot-Candidate-SHA: {second_merge}", f"Narupilot-Merge-SHA: {second_merge}",
        f"Narupilot-Source-SHA: {provenance(upstream_two)['source_sha']}",
        f"Narupilot-Staging-SHA: {provenance(upstream_two)['staging_sha']}",
        f"Narupilot-Patchset-SHA: {provenance(upstream_two)['patchset_sha']}",
        f"Narupilot-Artifact-SHA256: {provenance(upstream_two)['artifact_sha256']}",
        f"Narupilot-Model-Build-Contract: {prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA}",
        "Narupilot-Device-Validation: not_performed"))
      bad_commit = git("commit-tree", bad_tree, "-p", second["commit_sha"], "-p", second_merge, "-m", bad_message)
      git("push", "origin", f"{bad_commit}:refs/heads/dev")
      self.assertFalse(prebuilt_ref.deployment_ref_matches(repo, archive, provenance(upstream_two), "dev", second_merge))
      self.assertEqual(pipeline.candidate_decision(
        bad_message, upstream_two, upstream_two, "b" * 64, True, True,
        deployment_ref_matches=False, artifact_exists=True), "resume")
      repaired = prebuilt_ref.publish_distribution_ref(repo, archive, provenance(upstream_two), "dev", second_merge)
      self.assertEqual(repaired["status"], "published")
      self.assertTrue(prebuilt_ref.deployment_ref_matches(repo, archive, provenance(upstream_two), "dev", second_merge))
      with self.assertRaisesRegex(ValueError, "device_validation_status=not_performed"):
        prebuilt_ref.publish_distribution_ref(repo, archive,
          {**provenance(upstream_two), "device_validation_status": "passed"}, "dev", second_merge)
