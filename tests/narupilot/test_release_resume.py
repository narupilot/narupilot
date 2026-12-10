from __future__ import annotations

import hashlib
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from scripts.narupilot import release_resume, staging_pipeline


class ReleaseResumeArtifactTests(unittest.TestCase):
  def test_no_op_rerun_preserves_successful_producing_attempt(self) -> None:
    target = {"channel": "stable", "candidate_sha": "a" * 40}
    artifact = {"name": f"narupilot-candidate-stable-{target['candidate_sha']}",
                "created_at": "2026-12-10T14:53:01Z", "workflow_run": {"id": 123}}
    fragments = ("Linux checks for stable", "ARM64 AGNOS prebuild for stable",
                 "Publish validated stable source and artifact")
    jobs = [{"name": name, "conclusion": "success", "started_at": "2026-12-10T14:53:00Z",
             "completed_at": "2026-12-10T14:53:03Z"} for name in fragments]

    def api(path: str) -> dict:
      if "/actions/artifacts?" in path:
        return {"artifacts": [artifact]}
      if path.endswith("/123"):
        return {"head_branch": "main", "event": "workflow_dispatch",
                "head_sha": "b" * 40, "run_attempt": 2}
      if "/attempts/2/" in path:
        return {"jobs": [{**job, "conclusion": "skipped"} for job in jobs]}
      if "/attempts/1/" in path:
        return {"jobs": jobs}
      self.fail(f"Unexpected API request: {path}")

    with patch.object(release_resume, "gh_json", side_effect=api):
      self.assertEqual(release_resume.artifact_for(target)["trusted_workflow_sha"], "b" * 40)
      artifact["created_at"] = "2026-12-10T15:00:00Z"
      with self.assertRaisesRegex(RuntimeError, "lacks successful build jobs"):
        release_resume.artifact_for(target)


class ReleaseResumeFingerprintTests(unittest.TestCase):
  def test_sunnypilot_remote_registration_is_idempotent_and_url_checked(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-remote-idempotency-") as tmp:
      repo = Path(tmp)
      subprocess.run(["git", "init", "-q"], cwd=repo, check=True)
      old_cwd = Path.cwd()
      try:
        os.chdir(repo)
        release_resume.ensure_sunnypilot_remote()
        release_resume.ensure_sunnypilot_remote()
        result = subprocess.run(["git", "remote", "get-url", "sunnypilot"], cwd=repo,
                                text=True, capture_output=True, check=True)
        self.assertEqual(result.stdout.strip(), "https://github.com/sunnypilot/sunnypilot.git")
        subprocess.run(["git", "remote", "set-url", "sunnypilot", "https://example.invalid/wrong.git"],
                       cwd=repo, check=True)
        with self.assertRaisesRegex(RuntimeError, "unexpected sunnypilot remote URL"):
          release_resume.ensure_sunnypilot_remote()
      finally:
        os.chdir(old_cwd)

  def test_recovery_uses_the_exact_main_manifest_when_dev_manifest_differs(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-release-fingerprint-") as tmp:
      repo = Path(tmp) / "repo"
      repo.mkdir()

      def git(*args: str) -> str:
        result = subprocess.run(["git", *args], cwd=repo, text=True, capture_output=True)
        if result.returncode:
          raise AssertionError(result.stderr)
        return result.stdout.strip()

      git("init", "-q", "-b", "main")
      git("config", "user.name", "fixture")
      git("config", "user.email", "fixture@example.invalid")
      (repo / "scripts/narupilot").mkdir(parents=True)
      (repo / "scripts/narupilot/patch_stack.py").write_text("import sys\nsys.exit(0)\n", encoding="utf-8")
      patch_root = repo / "narupilot/patches"
      (patch_root / "versions/sample").mkdir(parents=True)
      patch_bytes = b"fixture patch bytes"
      (patch_root / "versions/sample/1.0.0.patch").write_bytes(patch_bytes)
      (patch_root / "catalog.json").write_text(json.dumps({"schema_version": 1, "patches": [{
        "id": "sample", "versions": [{
          "version": "1.0.0", "file": "versions/sample/1.0.0.patch",
          "sha256": hashlib.sha256(patch_bytes).hexdigest(), "depends_on": [],
          "approval": {"status": "experimental"},
        }]}]}), encoding="utf-8")
      (patch_root / "dev.series").write_text("sample@1.0.0\n", encoding="utf-8")
      (patch_root / "stable.series").write_text("", encoding="utf-8")
      main_manifest = "narupilot/deployment/staging-baseline.json\n"
      (patch_root / "operational-files.txt").write_text(main_manifest, encoding="utf-8")
      main_sha = git("add", "-A") or git("commit", "-qm", "trusted main inputs")
      main_sha = git("rev-parse", "HEAD")

      git("checkout", "-qb", "dev")
      dev_manifest = "docs/**\n"
      (patch_root / "operational-files.txt").write_text(dev_manifest, encoding="utf-8")
      git("add", "-A")
      git("commit", "-qm", "dev channel inputs")
      dev_sha = git("rev-parse", "HEAD")
      self.assertNotEqual(main_manifest, dev_manifest)
      manifest_authority = Path(tmp) / "trusted-operational-files.txt"
      manifest_authority.write_text(main_manifest, encoding="utf-8")
      expected = staging_pipeline.patchset_fingerprint(
        repo, "dev", operational_files_override=manifest_authority
      )

      old_cwd = Path.cwd()
      old_runner_temp = os.environ.get("RUNNER_TEMP")
      try:
        os.chdir(repo)
        os.environ["RUNNER_TEMP"] = str(Path(tmp) / "runner")
        Path(os.environ["RUNNER_TEMP"]).mkdir()
        release_resume.verify_candidate_patchset(
          {"channel": "dev", "branch_tip_sha": dev_sha, "candidate_sha": "a" * 40,
           "patchset_sha": expected},
          main_sha,
        )
        with self.assertRaisesRegex(RuntimeError, "fingerprint differs"):
          release_resume.verify_candidate_patchset(
            {"channel": "dev", "branch_tip_sha": dev_sha, "candidate_sha": "a" * 40,
             "patchset_sha": "0" * 64},
            main_sha,
          )
      finally:
        os.chdir(old_cwd)
        if old_runner_temp is None:
          os.environ.pop("RUNNER_TEMP", None)
        else:
          os.environ["RUNNER_TEMP"] = old_runner_temp


if __name__ == "__main__":
  unittest.main()
