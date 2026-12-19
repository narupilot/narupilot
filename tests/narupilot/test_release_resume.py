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
        return {"head_branch": "main-source", "event": "workflow_dispatch",
                "head_sha": "b" * 40, "run_attempt": 2,
                "path": ".github/workflows/narupilot-rebuild.yml",
                "head_repository": {"full_name": release_resume.REPO}}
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


class ReleaseResumeBoundaryTests(unittest.TestCase):
  def test_replay_executes_trusted_code_without_publisher_token(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      root = Path(tmp)
      worktree = root / "candidate"
      candidate_checker = worktree / "scripts/narupilot/patch_stack.py"
      candidate_checker.parent.mkdir(parents=True)
      candidate_checker.write_text("raise SystemExit(19)\n", encoding="utf-8")
      trusted = root / "trusted.py"
      trusted.write_text(
        "import os\n"
        "assert 'GH_TOKEN' not in os.environ\n"
        "assert os.environ['NARUPILOT_PATCH_ROOT'].endswith('candidate/narupilot/patches')\n",
        encoding="utf-8",
      )
      with patch.object(release_resume, "TRUSTED_CHECKER", trusted), patch.dict(os.environ, {"GH_TOKEN": "fixture"}):
        release_resume.patch_replay(worktree, "dev", "a" * 40, "b" * 40)

  def test_discovery_failure_does_not_block_other_channel(self) -> None:
    with patch.dict(os.environ, {"GITHUB_REF": "refs/heads/main-source",
                                 "GITHUB_REPOSITORY": release_resume.REPO}), \
         patch.object(release_resume, "git"), \
         patch.object(release_resume, "discover_channel", side_effect=[RuntimeError("invalid fixture"), {"channel": "stable"}]):
      self.assertEqual(release_resume.discover(), ([{"channel": "stable"}], ["dev"]))

  def test_historical_main_build_run_requires_trusted_source_ancestry(self) -> None:
    target = {"channel": "stable"}
    fragments = ("Linux checks for stable", "ARM64 AGNOS prebuild for stable",
                 "Publish validated stable source and artifact")
    jobs = [{"name": name, "conclusion": "success", "started_at": "2026-12-10T14:53:00Z",
             "completed_at": "2026-12-10T14:53:03Z"} for name in fragments]
    details = {"head_branch": "main", "event": "workflow_dispatch", "head_sha": "b" * 40,
               "run_attempt": 1, "path": ".github/workflows/narupilot-rebuild.yml",
               "head_repository": {"full_name": release_resume.REPO}}
    with patch.object(release_resume, "gh_json", side_effect=[details, {"jobs": jobs}]), \
         patch.object(release_resume, "is_historical_source_run", return_value=True) as ancestor:
      self.assertEqual(release_resume.verified_build_run("stable", "123"), "b" * 40)
      ancestor.assert_called_once_with("b" * 40)

    with patch.object(release_resume, "gh_json", return_value=details), \
         patch.object(release_resume, "is_historical_source_run", return_value=False):
      self.assertIsNone(release_resume.verified_build_run("stable", "123"))

  def test_candidate_scan_uses_renamed_source_branch(self) -> None:
    with patch.object(release_resume, "ref_sha", return_value="a" * 40) as ref, \
         patch.object(release_resume, "git", side_effect=["", "a" * 40, "b" * 40]), \
         patch.object(release_resume, "merged_candidate_from_tip", return_value=None):
      self.assertIsNone(release_resume.candidate_for("dev"))
      ref.assert_called_once_with("dev-source")

  def test_dev_resume_discovers_candidate_but_rejects_stale_publish_target(self) -> None:
    sha = "a" * 40
    candidate = {"candidate_sha": sha, "source_sha": "b" * 40, "staging_sha": "c" * 40, "patchset_sha": "d" * 64}
    marker = f"Narupilot-Model-Build-Contract: {release_resume.prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA}"
    calls = ["", sha, sha, marker, f"{sha} {sha}", "same tree", "same tree"]
    with tempfile.TemporaryDirectory() as tmp, patch.dict(os.environ, RUNNER_TEMP=tmp), \
         patch.object(release_resume, "ref_sha", return_value=sha), patch.object(release_resume, "git", side_effect=calls * 2), \
         patch.object(release_resume, "merged_candidate_from_tip", return_value=candidate), \
         patch.object(release_resume, "latest_ledger_baseline", return_value=dict(candidate, staging_version="test")), \
         patch.object(subprocess, "run"), patch.object(release_resume, "patch_replay"), \
         patch.object(release_resume, "publish_release") as release, patch.object(release_resume.prebuilt_ref, "publish_distribution_ref") as deploy:
      with patch.object(release_resume, "verify_accepted_staging", return_value=None), patch.object(release_resume, "verify_merged_pr_and_checks", return_value=96), \
           patch.object(release_resume, "public_artifact_for", return_value=None), patch.object(release_resume, "verify_candidate_patchset"), \
           patch.object(release_resume, "artifact_for", return_value={"name": "dev", "trusted_workflow_sha": sha, "workflow_run": {"id": 123}}):
        target = release_resume.discover_channel("dev")
      self.assertEqual(target["artifact_source"], "actions")
      with self.assertRaisesRegex(RuntimeError, "protected branch moved"):
        release_resume.verify_download(dict(target, branch_tip_sha="e" * 40), Path(tmp))
      release.assert_not_called()
      deploy.assert_not_called()

  def test_legacy_candidate_never_reuses_old_actions_artifact(self) -> None:
    with patch.object(release_resume, "ref_sha", return_value="a" * 40), \
         patch.object(release_resume, "git", side_effect=["", "a" * 40, "b" * 40, "legacy candidate"]), \
         patch.object(release_resume, "merged_candidate_from_tip", return_value={"candidate_sha": "c" * 40}), \
         patch.object(release_resume, "artifact_for") as artifact:
      self.assertIsNone(release_resume.discover_channel("dev"))
      artifact.assert_not_called()

  def test_branch_moving_during_fetch_fails_closed(self) -> None:
    with patch.object(release_resume, "ref_sha", return_value="a" * 40), \
         patch.object(release_resume, "git", side_effect=["", "b" * 40]), \
         patch.object(release_resume, "merged_candidate_from_tip") as candidate:
      with self.assertRaisesRegex(RuntimeError, "moved during release discovery"):
        release_resume.candidate_for("dev")
      candidate.assert_not_called()

  def test_missing_model_contract_rejected_before_publication(self) -> None:
    with tempfile.TemporaryDirectory() as temp:
      directory = Path(temp)
      archive = directory / "prebuilt.tar.gz"
      archive.write_bytes(b"legacy archive")
      provenance = {"artifact_sha256": hashlib.sha256(archive.read_bytes()).hexdigest()}
      with self.assertRaisesRegex(ValueError, "model build contract"):
        release_resume.validate_before_publication(directory, provenance, "dev")

  def test_durable_release_recovers_without_an_actions_artifact(self) -> None:
    target = {"channel": "stable"}
    publication = {"release_id": 123, "workflow_run_id": "456", "asset_digests": {"fixture": "digest"},
                   "trusted_workflow_sha": "a" * 40}
    with patch.object(release_resume, "candidate_for", return_value=target), \
         patch.object(release_resume, "verify_accepted_staging", return_value=None), \
         patch.object(release_resume, "verify_merged_pr_and_checks", return_value=49), \
         patch.object(release_resume, "public_artifact_for", return_value=publication), \
         patch.object(release_resume, "verify_candidate_patchset") as verify, \
         patch.object(release_resume, "artifact_for", side_effect=AssertionError("expired Actions artifact lookup")):
      self.assertEqual(release_resume.discover_channel("stable")["artifact_source"], "release")
      self.assertEqual(target["artifact_run_id"], "456")
      verify.assert_called_once_with(target, "a" * 40)

  def test_reviewed_rollback_can_only_verify_complete_publication(self):
    target = {"channel": "dev", "merge_sha": "a" * 40, "branch": "dev-source", "branch_tip_sha": "b" * 40}
    with (patch.object(release_resume, "candidate_for", return_value=target),
          patch.object(release_resume, "verify_accepted_staging", return_value="c" * 40) as stage,
          patch.object(release_resume, "verify_merged_pr_and_checks", return_value=128),
          patch.object(release_resume, "public_artifact_for", return_value=None) as public,
          patch.object(release_resume, "verify_candidate_patchset"),
          patch.object(release_resume, "ref_sha", return_value=target["branch_tip_sha"]),
          patch.object(release_resume, "git", return_value=target["branch_tip_sha"]) as git,
          patch.object(release_resume, "artifact_for", side_effect=AssertionError("unexpected recovery")),
          patch.object(release_resume.prebuilt_ref, "deployment_ref_matches", return_value=False) as matches):
      with self.assertRaisesRegex(RuntimeError, "already published"):
        release_resume.discover_channel("dev")
      public.return_value = {"trusted_workflow_sha": "d" * 40, "provenance": {}}
      with self.assertRaisesRegex(RuntimeError, "installation ref differs"):
        release_resume.discover_channel("dev")
      matches.return_value = True
      self.assertIsNone(release_resume.discover_channel("dev"))
      git.assert_any_call("fetch", "--no-tags", "origin", "+refs/heads/upstream:refs/remotes/origin/upstream",
                          "refs/tags/narupilot/staging-ledger/*:refs/tags/narupilot/staging-ledger/*")
      git.return_value = "f" * 40
      with self.assertRaisesRegex(RuntimeError, "moved"):
        release_resume.discover_channel("dev")
      git.return_value = target["branch_tip_sha"]
      stage.side_effect = ["c" * 40, "e" * 40]
      with self.assertRaisesRegex(RuntimeError, "moved"):
        release_resume.discover_channel("dev")

  def test_historical_stable_is_discovery_only_and_never_recovers(self):
    target = {"channel": "stable", "historical_read_only": True, "source_sha": "a" * 40,
              "staging_sha": "b" * 40, "staging_version": "sunnypilot v1 (staging)",
              "branch": "main-source", "branch_tip_sha": "c" * 40, "merge_sha": "d" * 40}
    latest = {"source_sha": "e" * 40, "staging_sha": "f" * 40, "staging_version": "sunnypilot v2 (staging)"}
    with (patch.object(release_resume, "candidate_for", return_value=target) as candidate,
          patch.object(release_resume, "latest_ledger_baseline", return_value=latest),
          patch.object(release_resume, "verify_accepted_staging", return_value=None),
          patch.object(release_resume, "verify_merged_pr_and_checks"),
          patch.object(release_resume, "verify_historical_staging") as historical_stage,
          patch.object(release_resume, "git", return_value="c" * 40),
          patch.object(release_resume, "ref_sha", return_value="c" * 40),
          patch.object(release_resume, "public_artifact_for", return_value=None) as public,
          patch.object(release_resume, "verify_candidate_patchset") as fingerprint,
          patch.object(release_resume, "artifact_for", side_effect=AssertionError("no recovery")),
          patch.object(release_resume.prebuilt_ref, "deployment_ref_matches", return_value=False) as matches,
          patch.object(release_resume, "publish_release", side_effect=AssertionError("no publication"))):
      with self.assertRaisesRegex(RuntimeError, "already published"):
        release_resume.discover_channel("stable")
      public.return_value = {"trusted_workflow_sha": "1" * 40, "provenance": {}}
      with self.assertRaisesRegex(RuntimeError, "installation ref differs"):
        release_resume.discover_channel("stable")
      matches.return_value = True
      self.assertIsNone(release_resume.discover_channel("stable"))
      candidate.assert_called_with("stable", allow_published_historical=True)
      historical_stage.assert_called_with(target)
      fingerprint.assert_called_with({**target, "branch_tip_sha": target["merge_sha"]}, "1" * 40)

  def test_historical_staging_fetch_and_api_fallback(self):
    target = {"staging_sha": "a" * 40, "source_sha": "b" * 40,
              "staging_version": "sunnypilot v1.0.0 (staging)"}
    message = f"master commit: {target['source_sha']}\nversion: {target['staging_version']}"
    with (patch.object(release_resume, "ensure_sunnypilot_remote"),
          patch.object(release_resume.subprocess, "run") as run,
          patch.object(release_resume, "git", return_value=target["staging_sha"]) as git,
          patch.object(release_resume, "verify_current_staging") as verify,
          patch.object(release_resume, "gh_json", return_value={"sha": target["staging_sha"], "message": message}) as api):
      run.return_value.returncode = 0
      release_resume.verify_historical_staging(target)
      run.assert_called_with(["git", "fetch", "--no-tags", "sunnypilot", target["staging_sha"]],
                             text=True, capture_output=True)
      verify.assert_called_once()
      api.assert_not_called()
      run.return_value.returncode = 1
      release_resume.verify_historical_staging(target)
      api.assert_called_once_with(f"repos/sunnypilot/sunnypilot/git/commits/{target['staging_sha']}")
      git.assert_called_with("merge-base", "--is-ancestor", target["source_sha"], "refs/remotes/sunnypilot/master")
      api.return_value = {"sha": "c" * 40, "message": message}
      with self.assertRaisesRegex(RuntimeError, "different commit"):
        release_resume.verify_historical_staging(target)

  def test_stale_candidate_cannot_be_a_publication_target(self):
    merged = {"candidate_sha": "a" * 40, "source_sha": "b" * 40, "staging_sha": "c" * 40}
    baseline = {"source_sha": "d" * 40, "staging_sha": "e" * 40, "staging_version": "sunnypilot v2 (staging)"}
    marker = f"Narupilot-Model-Build-Contract: {release_resume.prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA}"
    def git(*args):
      if args[0] == "rev-parse":
        return "f" * 40
      if args[0] == "rev-list":
        return "f" * 40
      if args[0] == "show":
        return marker
      return ""
    with (patch.object(release_resume, "ref_sha", return_value="f" * 40),
          patch.object(release_resume, "git", side_effect=git),
          patch.object(release_resume, "merged_candidate_from_tip", return_value=merged),
          patch.object(release_resume, "latest_ledger_baseline", return_value=baseline)):
      for channel in ("dev", "stable"):
        with self.assertRaisesRegex(RuntimeError, "latest accepted"):
          release_resume.candidate_for(channel)
      with self.assertRaisesRegex(RuntimeError, "latest accepted"):
        release_resume.candidate_for("dev", allow_published_historical=True)

  def test_exact_review_is_discovery_only(self):
    stage = "d" * 40
    target = {"source_sha": "a" * 40, "staging_sha": "b" * 40, "staging_version": "v", "channel": "dev"}
    obs = {"observation_id": "o", "accepted_source_sha": target["source_sha"], "staging_sha": stage,
           "source_sha": "e" * 40, "staging_version": "v", "reason": "staging_source_behind_accepted_baseline"}
    ledger = {"regression_observations": [obs], "regression_resolutions": []}
    with (tempfile.TemporaryDirectory() as td, patch.object(release_resume, "LEDGER", Path(td) / "ledger") as path,
          patch.object(release_resume, "latest_ledger_baseline", return_value=target),
          patch.object(release_resume, "ensure_sunnypilot_remote"),
          patch.object(release_resume, "git", side_effect=lambda *args: target["source_sha"] if args[-1].endswith("upstream") else stage),
          patch.object(release_resume, "verify_current_staging") as verify):
      path.write_text(json.dumps(ledger))
      with self.assertRaisesRegex(RuntimeError, "without an exact"):
        release_resume.verify_accepted_staging(target, discovery=True)
      ledger["regression_resolutions"].append({"observation_id": "o", "disposition": "reviewed_not_safety_rollback"})
      path.write_text(json.dumps(ledger))
      self.assertEqual(release_resume.verify_accepted_staging(target, discovery=True), stage)
      self.assertEqual(verify.call_args.args[:3], (stage, obs["source_sha"], "v"))
      verify.side_effect = RuntimeError("staging moved")
      with self.assertRaisesRegex(RuntimeError, "staging moved"):
        release_resume.verify_accepted_staging(target)
      self.assertEqual(verify.call_args.args[0], target["staging_sha"])

  def test_collection_reads_second_page(self) -> None:
    with patch.object(release_resume, "gh_json", side_effect=[{"artifacts": [{}] * 100},
                                                              {"artifacts": [{"id": 101}]}]) as api:
      self.assertEqual(release_resume.gh_collection("artifacts?per_page=100", "artifacts")[-1], {"id": 101})
      self.assertEqual(api.call_args.args[0], "artifacts?per_page=100&page=2")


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
      old_checker = release_resume.TRUSTED_CHECKER
      try:
        release_resume.TRUSTED_CHECKER = repo / "scripts/narupilot/patch_stack.py"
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
        release_resume.TRUSTED_CHECKER = old_checker
        os.chdir(old_cwd)
        if old_runner_temp is None:
          os.environ.pop("RUNNER_TEMP", None)
        else:
          os.environ["RUNNER_TEMP"] = old_runner_temp


if __name__ == "__main__":
  unittest.main()
