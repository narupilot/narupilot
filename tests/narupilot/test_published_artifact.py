from __future__ import annotations

import hashlib
import io
import json
import pickle
from pathlib import Path
import struct
import subprocess
import tempfile
import tarfile
import unittest
from unittest.mock import patch

from scripts.narupilot import published_artifact
from scripts.narupilot import prebuilt_ref


class PublishedArtifactTests(unittest.TestCase):
  def setUp(self) -> None:
    self.temp = tempfile.TemporaryDirectory(prefix="narupilot-published-artifact-")
    self.directory = Path(self.temp.name)
    archive_file = self.directory / "fixture.tar.gz"
    self.write_runtime_archive(archive_file, "stable")
    self.archive = archive_file.read_bytes()
    archive_sha = hashlib.sha256(self.archive).hexdigest()
    self.provenance = {
      "channel": "stable", "candidate_sha": "a" * 40, "published_merge_sha": "b" * 40,
      "source_sha": "c" * 40, "staging_sha": "d" * 40, "patchset_sha": "e" * 64,
      "staging_version": "sunnypilot v2026.003.000 (staging)",
      "device_validation_status": "not_performed", "linux_ci": "passed",
      "arm64_agnos_build": "passed", "artifact_sha256": archive_sha, "workflow_run_id": "101",
      "runtime_channel_schema": 1,
      "required_payload_contract": self.payload_contract,
      "model_build_contract": self.model_contract,
    }
    self.payloads = {
      "prebuilt.tar.gz": self.archive,
      "provenance.json": json.dumps(self.provenance, sort_keys=True).encode(),
      "SHA256SUMS": f"{archive_sha}  prebuilt.tar.gz\n".encode(),
    }
    self.assets = [{"name": name, "digest": "sha256:" + hashlib.sha256(data).hexdigest()}
                   for name, data in self.payloads.items()]
    self.release = {
      "id": 12, "tag_name": "v2026.003.000-stable-" + "a" * 40, "draft": False,
      "prerelease": False, "name": "narupilot v2026.003.000 (stable)",
      "body": "- Inherited sunnypilot version: `v2026.003.000`\n- Channel: `stable`\n"
              "- Upstream source: `" + "c" * 40 + "`\n- Candidate: `" + "a" * 40
              + "`\n- Protected merge: `" + "b" * 40 + "` (#3)\n- Patch set SHA-256: `" + "e" * 64 + "`",
      "assets": self.assets,
    }

  def tearDown(self) -> None:
    self.temp.cleanup()

  def write_runtime_archive(self, archive_file: Path, channel: str) -> None:
    runtime = self.directory / f"runtime-{channel}"
    runtime.mkdir(exist_ok=True)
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

    files = {
      "prebuilt": b"",
      **{relative: elf64_aarch64() for relative in prebuilt_ref.REQUIRED_RUNTIME_ELF_FILES},
      **{relative: pickle_artifact(relative) for relative in prebuilt_ref.REQUIRED_MODEL_ARTIFACTS},
    }
    for relative, data in files.items():
      path = runtime / relative
      path.parent.mkdir(parents=True, exist_ok=True)
      path.write_bytes(data)
      if relative in prebuilt_ref.REQUIRED_RUNTIME_EXECUTABLES:
        path.chmod(0o755)
    (runtime / "narupilot-channel.json").write_text(
      json.dumps({"schema_version": 1, "channel": channel}) + "\n", encoding="utf-8")
    with tarfile.open(archive_file, "w:gz") as archive:
      archive.add(runtime, arcname=".")
    self.payload_contract = prebuilt_ref.required_payload_contract(runtime)
    restored = tuple(path for path in prebuilt_ref.REQUIRED_MODEL_ARTIFACTS if "driving_warp_" not in path)
    self.model_contract = {
      "schema_version": 1,
      "official_staging_sha": "d" * 40,
      "official_source_sha": "c" * 40,
      "staging_version": "sunnypilot v2026.003.000 (staging)",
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
      "restored_model_artifact_sha256": {path: self.payload_contract["model_artifact_sha256"][path]
                                          for path in restored},
      "model_artifact_sha256": self.payload_contract["model_artifact_sha256"],
    }
    if hasattr(self, "provenance"):
      self.provenance["required_payload_contract"] = self.payload_contract
      self.provenance["model_build_contract"] = self.model_contract

  def run_api(self, args: list[str], **kwargs):
    if "releases?per_page=100" in args[-1]:
      return subprocess.CompletedProcess(args, 0, json.dumps([[self.release]]), "")
    if "git/ref/tags/" in args[-1]:
      return subprocess.CompletedProcess(args, 0, json.dumps({"object": {"type": "commit", "sha": "b" * 40}}), "")
    if "release" in args and "download" in args:
      directory = Path(args[args.index("--dir") + 1])
      directory.mkdir(parents=True, exist_ok=True)
      for name, data in self.payloads.items():
        (directory / name).write_bytes(data)
      return subprocess.CompletedProcess(args, 0, "", "")
    raise AssertionError(args)

  def verify(self, directory: Path | None = None):
    return published_artifact.verify_publication(
      "narupilot/narupilot", "stable", "a" * 40, "b" * 40, "c" * 40, "d" * 40,
      "e" * 64, "sunnypilot v2026.003.000 (staging)", directory,
    )

  def test_public_release_is_verified_and_assets_are_retained(self) -> None:
    with patch.object(published_artifact, "_run", side_effect=self.run_api):
      result = self.verify(self.directory / "assets")
    self.assertEqual(result["release_id"], 12)
    self.assertEqual(result["workflow_run_id"], "101")
    self.assertEqual((self.directory / "assets/prebuilt.tar.gz").read_bytes(), self.archive)

  def test_runtime_channel_marker_must_match_release_channel(self) -> None:
    archive_file = self.directory / "wrong.tar.gz"
    self.write_runtime_archive(archive_file, "dev")
    self.archive = archive_file.read_bytes()
    digest = hashlib.sha256(self.archive).hexdigest()
    self.provenance["artifact_sha256"] = digest
    self.payloads["prebuilt.tar.gz"] = self.archive
    self.payloads["provenance.json"] = json.dumps(self.provenance, sort_keys=True).encode()
    self.payloads["SHA256SUMS"] = f"{digest}  prebuilt.tar.gz\n".encode()
    self.assets = [{"name": name, "digest": "sha256:" + hashlib.sha256(data).hexdigest()}
                   for name, data in self.payloads.items()]
    self.release["assets"] = self.assets
    with patch.object(published_artifact, "_run", side_effect=self.run_api):
      with self.assertRaisesRegex(published_artifact.PublishedArtifactError, "runtime channel marker"):
        self.verify(self.directory / "assets-wrong-channel")

  def test_legacy_release_without_required_payload_contract_is_not_resume_eligible(self) -> None:
    archive_file = self.directory / "legacy-runtime.tar.gz"
    self.write_runtime_archive(archive_file, "stable")
    self.archive = archive_file.read_bytes()
    self.provenance.pop("required_payload_contract")
    digest = hashlib.sha256(self.archive).hexdigest()
    self.provenance["artifact_sha256"] = digest
    self.payloads["prebuilt.tar.gz"] = self.archive
    self.payloads["provenance.json"] = json.dumps(self.provenance, sort_keys=True).encode()
    self.payloads["SHA256SUMS"] = f"{digest}  prebuilt.tar.gz\n".encode()
    self.assets = [{"name": name, "digest": "sha256:" + hashlib.sha256(data).hexdigest()}
                   for name, data in self.payloads.items()]
    self.release["assets"] = self.assets
    with patch.object(published_artifact, "_run", side_effect=self.run_api):
      result = self.verify(self.directory / "assets-legacy")
    self.assertIsNone(result)

  def test_missing_release_is_distinguished_from_api_failure(self) -> None:
    with patch.object(published_artifact, "_run", return_value=subprocess.CompletedProcess([], 0, "[[]]", "")):
      self.assertIsNone(self.verify())

  def test_release_api_failure_does_not_look_like_absence(self) -> None:
    with patch.object(published_artifact, "_run", side_effect=published_artifact.PublishedArtifactError("API unavailable")):
      with self.assertRaisesRegex(published_artifact.PublishedArtifactError, "API unavailable"):
        self.verify()

  def test_mismatched_merge_tag_fails_closed(self) -> None:
    self.release["body"] = self.release["body"].replace("b" * 40, "f" * 40)
    with patch.object(published_artifact, "_run", side_effect=self.run_api):
      with self.assertRaisesRegex(published_artifact.PublishedArtifactError, "metadata differs"):
        self.verify()

  def test_asset_digest_mismatch_fails_closed(self) -> None:
    self.assets[0]["digest"] = "sha256:" + "0" * 64
    with patch.object(published_artifact, "_run", side_effect=self.run_api):
      with self.assertRaisesRegex(published_artifact.PublishedArtifactError, "asset digest mismatch"):
        self.verify()
