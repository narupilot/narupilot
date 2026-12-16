from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
from threading import Event
import unittest
from unittest.mock import ANY, patch

from scripts.narupilot import publish_source_pr
from scripts.narupilot.publish_source_pr import (
  GITHUB_ACTIONS_APP_ID,
  PublishError,
  classify_required_checks,
  release_metadata_mismatches,
  required_contexts,
  validate_merge_graph,
)


class ProtectedSourcePublicationTests(unittest.TestCase):
  def test_verified_candidate_uses_one_authoritative_replay(self):
    candidate, parent, patched, source = ("a" * 40, "b" * 40, "c" * 40, "d" * 40)
    digest = "e" * 64
    with tempfile.TemporaryDirectory() as tmp, patch.dict("os.environ", {"GH_TOKEN": "fixture", "GITHUB_REF": "refs/heads/main-source"}):
      root = Path(tmp)
      for channel, target in (("dev", "dev-source"), ("stable", "main-source")):
        args = argparse.Namespace(channel=channel, target=target, candidate_sha=candidate, parent_sha=parent,
                                  candidate_base_sha=parent, source_sha=source, staging_sha=source, patchset_sha=digest,
                                  observed_staging_sha=source, observed_source_sha=source, artifact_dir=tmp,
                                  patch_snapshot=tmp if channel == "dev" else "", dev_patch_sha=parent if channel == "dev" else "")
        (root / "provenance.json").write_text(json.dumps({
          **vars(args), "artifact_sha256": digest, "device_validation_status": "not_performed",
        }))

        def verify():
          with (patch.object(publish_source_pr, "_git", side_effect=[
                  candidate, f"{parent} {patched}", patched, f"Narupilot-Patchset-SHA: {digest}"]),
                patch.object(publish_source_pr, "_run", return_value=subprocess.CompletedProcess([], 0)) as run,
                patch.object(publish_source_pr, "patchset_fingerprint", return_value=digest)):
            publish_source_pr._verified_candidate(root, args)
            return [call.args[0] for call in run.call_args_list]

        commands = verify()
        checks = [cmd for cmd in commands if "validate-dev-publish" in cmd or "scripts/narupilot/patch_stack.py" in cmd]
        self.assertEqual(len(checks), 1)
        if channel == "dev":
          self.assertIn("validate-dev-publish", checks[0])
          for flag, value in (("--snapshot", tmp), ("--parent-sha", parent), ("--dev-patch-sha", parent),
                              ("--patchset-sha", digest), ("--candidate-sha", candidate), ("--source-sha", source)):
            self.assertEqual(checks[0][checks[0].index(flag) + 1], value)
          args.dev_patch_sha = patched
          with self.assertRaisesRegex(PublishError, "captured parent"):
            verify()
          args.dev_patch_sha, args.patch_snapshot = parent, ""
          with self.assertRaisesRegex(PublishError, "patch snapshot"):
            verify()
        else:
          self.assertIn("stable", checks[0])
          args.patch_snapshot = tmp
          with self.assertRaisesRegex(PublishError, "cannot use dev"):
            verify()

  def check(self, name: str, *, conclusion: str | None = "success",
            status: str = "completed", app_id: int = GITHUB_ACTIONS_APP_ID) -> dict:
    return {
      "name": name,
      "status": status,
      "conclusion": conclusion,
      "app": {"id": app_id},
      "started_at": "2026-12-10T00:00:00Z",
      "completed_at": "2026-12-10T00:01:00Z",
    }

  def test_dev_publication_continues_after_protected_merge(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      args = argparse.Namespace(channel="dev", candidate_sha="a" * 40, artifact_dir=tmp)
      result = {"branch": "dev", "commit_sha": "d" * 40, "status": "published"}
      (Path(tmp) / "provenance.json").write_text("{}")
      with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot"), patch.object(publish_source_pr, "_parser") as parser, \
           patch.object(publish_source_pr, "publish", return_value=(96, "b" * 40, "c" * 40)), patch.object(publish_source_pr, "_run"), \
           patch.object(publish_source_pr, "publish_release") as release, \
           patch.object(publish_source_pr, "_verify_deployment_upstream_state"), \
           patch.object(publish_source_pr.prebuilt_ref, "publish_distribution_ref", return_value=result) as deploy:
        parser.return_value.parse_args.return_value = args
        self.assertEqual(publish_source_pr.main(), 0)
        release.assert_called_once_with("narupilot/narupilot", args, 96, "b" * 40)
        deploy.assert_called_once()

  def test_deployment_preparation_overlaps_release_but_push_waits_for_verification(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      args = argparse.Namespace(channel="dev", artifact_dir=tmp)
      (Path(tmp) / "provenance.json").write_text("{}")
      release_started = Event()
      deployment_prepared = Event()
      release_verified = Event()

      def publish_release(*_args):
        release_started.set()
        self.assertTrue(deployment_prepared.wait(timeout=5))
        release_verified.set()

      def deploy(*_args, before_push):
        self.assertTrue(release_started.wait(timeout=5))
        self.assertFalse(release_verified.is_set())
        deployment_prepared.set()
        before_push()
        self.assertTrue(release_verified.is_set())
        return {"branch": "dev", "commit_sha": "d" * 40, "status": "published"}

      with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot"), patch.object(publish_source_pr, "_parser") as parser, \
           patch.object(publish_source_pr, "publish", return_value=(96, "b" * 40, "c" * 40)), patch.object(publish_source_pr, "_run"), \
           patch.object(publish_source_pr, "publish_release", side_effect=publish_release), \
           patch.object(publish_source_pr, "_verify_deployment_upstream_state") as verify, \
           patch.object(publish_source_pr.prebuilt_ref, "publish_distribution_ref", side_effect=deploy):
        parser.return_value.parse_args.return_value = args
        self.assertEqual(publish_source_pr.main(), 0)
      self.assertEqual(verify.call_count, 2)

  def test_failed_release_blocks_new_deployment_and_unchanged_retry(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      args = argparse.Namespace(channel="dev", artifact_dir=tmp)
      (Path(tmp) / "provenance.json").write_text("{}")
      for ref_needs_push in (True, False):
        with self.subTest(ref_needs_push=ref_needs_push):
          def deploy(*_args, before_push, needs_push=ref_needs_push):
            if needs_push:
              before_push()
              self.fail("cannot continue to the deployment push on a Release failure")
            return {"branch": "dev", "commit_sha": "d" * 40, "status": "unchanged"}

          with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot"), patch.object(publish_source_pr, "_parser") as parser, \
               patch.object(publish_source_pr, "publish", return_value=(96, "b" * 40, "c" * 40)), patch.object(publish_source_pr, "_run"), \
               patch.object(publish_source_pr, "publish_release", side_effect=PublishError("release failed")), \
               patch.object(publish_source_pr, "_verify_deployment_upstream_state") as verify, \
               patch.object(publish_source_pr.prebuilt_ref, "publish_distribution_ref", side_effect=deploy):
            parser.return_value.parse_args.return_value = args
            self.assertEqual(publish_source_pr.main(), 1)
          verify.assert_called_once()

  def test_required_checks_are_channel_specific(self) -> None:
    self.assertEqual(
      required_contexts("dev"),
      ("Linux build, patch replay and regression tests",),
    )
    self.assertEqual(
      required_contexts("stable"),
      (
        "Main operations code checks (read only)",
        "Validate immutable stable patch approval",
      ),
    )

  def test_missing_or_running_required_check_blocks_publication(self) -> None:
    state, reason = classify_required_checks([], "dev")
    self.assertEqual(state, "pending")
    self.assertIn("Linux build", reason)

    state, reason = classify_required_checks([
      self.check("Linux build, patch replay and regression tests",
                 status="in_progress", conclusion=None),
    ], "dev")
    self.assertEqual(state, "pending")
    self.assertIn("(in_progress)", reason)

  def test_failed_required_check_blocks_publication(self) -> None:
    state, reason = classify_required_checks([
      self.check("Main operations code checks (read only)"),
      self.check("Validate immutable stable patch approval", conclusion="failure"),
    ], "stable")
    self.assertEqual(state, "failure")
    self.assertIn("Validate immutable stable patch approval", reason)

  def test_untrusted_check_app_does_not_satisfy_ruleset_context(self) -> None:
    state, reason = classify_required_checks([
      self.check("Linux build, patch replay and regression tests", app_id=0),
    ], "dev")
    self.assertEqual(state, "pending")
    self.assertIn("Linux build", reason)

  def test_check_poll_reuses_the_pull_request_snapshot(self) -> None:
    args = argparse.Namespace(channel="dev", candidate_sha="a" * 40, target="dev-source",
                              parent_sha="b" * 40)
    pull_request = {
      "state": "open",
      "merged": False,
      "head": {"sha": args.candidate_sha, "repo": {"full_name": "narupilot/narupilot"}},
      "base": {"ref": args.target, "sha": args.parent_sha},
    }
    checks = {"total_count": 1, "check_runs": [self.check("Linux build, patch replay and regression tests")]}
    with patch.object(publish_source_pr, "_pull", side_effect=AssertionError("duplicate PR read")), \
         patch.object(publish_source_pr, "_gh_api_json", return_value=(checks, None)):
      result = publish_source_pr._evaluate_pr_checks("narupilot/narupilot", 10, args, pr=pull_request)
      self.assertEqual(result, ("success", "all channel-specific required checks succeeded"))

  def test_publish_rejects_zero_poll_interval(self) -> None:
    with self.assertRaisesRegex(PublishError, "at least one second"):
      publish_source_pr.publish(argparse.Namespace(poll_seconds=0))

  def test_new_queued_check_blocks_previous_success(self) -> None:
    context = required_contexts("dev")[0]
    previous = dict(self.check(context), id=100)
    rerun = dict(self.check(context, status="queued", conclusion=None), id=101, started_at=None, completed_at=None)
    self.assertEqual(classify_required_checks([previous, rerun], "dev")[0], "pending")

  def test_truncated_check_response_uses_exact_names(self) -> None:
    context = required_contexts("dev")[0]
    other = {"total_count": 101, "check_runs": [self.check("unrelated check")]}
    required = {"total_count": 1, "check_runs": [self.check(context)]}
    with patch.object(publish_source_pr, "_gh_api_json", side_effect=[(other, None), (required, None)]) as api:
      self.assertEqual(publish_source_pr._required_check_runs("narupilot/narupilot", "a" * 40, "dev"), required["check_runs"])
      self.assertNotIn("check_name=", api.call_args_list[0].args[0])
      self.assertIn("check_name=Linux+build", api.call_args_list[1].args[0])

  def test_already_merged_retry_uses_pr_detail_without_opening_a_new_pr(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      (Path(tmp) / "provenance.json").write_text(json.dumps({"artifact_sha256": "c" * 64}))
      args = argparse.Namespace(channel="dev", target="dev-source", candidate_sha="a" * 40,
                                artifact_dir=tmp, poll_seconds=5, timeout_seconds=300)
      merged = {"number": 10, "state": "closed", "merged": True}
      with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot", GITHUB_WORKFLOW_REF="test@refs/heads/main-source"), \
           patch.object(publish_source_pr, "_verified_candidate"), \
           patch.object(publish_source_pr, "_pull_requests", return_value=[{"number": 10, "state": "closed"}]) as lookup, \
           patch.object(publish_source_pr, "_pull", return_value=merged) as detail, \
           patch.object(publish_source_pr, "_verify_merged_pr", return_value="b" * 40) as verify, \
           patch.object(publish_source_pr, "_verify_official_state") as official, \
           patch.object(publish_source_pr, "_create_pr") as create, \
           patch.object(publish_source_pr, "_write_outputs"):
        self.assertEqual(publish_source_pr.publish(args), (10, "b" * 40, "c" * 64))
        lookup.assert_called_once()
        detail.assert_called_once_with("narupilot/narupilot", 10)
        verify.assert_called_once_with(ANY, "narupilot/narupilot", 10, args, pr=merged)
        official.assert_not_called()
        create.assert_not_called()

  def test_wait_stops_when_official_source_is_superseded(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      (Path(tmp) / "provenance.json").write_text(json.dumps({"artifact_sha256": "c" * 64}))
      args = argparse.Namespace(channel="dev", target="dev-source", candidate_sha="a" * 40,
                                artifact_dir=tmp, poll_seconds=5, timeout_seconds=300)
      pr = {"number": 10, "state": "open", "merged": False}
      elapsed = 0
      delays = []

      def sleep(seconds: int) -> None:
        nonlocal elapsed
        elapsed += seconds
        delays.append(seconds)

      with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot", GITHUB_WORKFLOW_REF="test@refs/heads/main-source"), \
           patch.object(publish_source_pr, "_verified_candidate"), \
           patch.object(publish_source_pr, "_find_candidate_pr", return_value=(10, pr)), \
           patch.object(publish_source_pr, "_verify_official_state"), \
           patch.object(publish_source_pr, "_pull", return_value=pr), \
           patch.object(publish_source_pr, "_evaluate_pr_checks", return_value=("pending", "required check pending")), \
           patch.object(publish_source_pr, "_verify_waiting_source", side_effect=PublishError("official staging changed")) as verify, \
           patch.object(publish_source_pr, "_run") as command, \
           patch.object(publish_source_pr.time, "monotonic", side_effect=lambda: elapsed), \
           patch.object(publish_source_pr.time, "sleep", side_effect=sleep):
        with self.assertRaisesRegex(PublishError, "official staging changed"):
          publish_source_pr.publish(args)
        self.assertEqual(delays, [5, *([10] * 11), 5])
        verify.assert_called_once()
        command.assert_not_called()

  def test_merge_uses_reviewed_head_and_one_final_pr_snapshot(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      (Path(tmp) / "provenance.json").write_text(json.dumps({"artifact_sha256": "c" * 64}))
      args = argparse.Namespace(channel="dev", target="dev-source", candidate_sha="a" * 40,
                                artifact_dir=tmp, poll_seconds=5, timeout_seconds=300)
      original = {"state": "open", "merged": False}
      final = {"state": "open", "merged": False}
      with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot", GITHUB_WORKFLOW_REF="test@refs/heads/main-source"), \
           patch.object(publish_source_pr, "_verified_candidate"), \
           patch.object(publish_source_pr, "_find_candidate_pr", return_value=(10, original)), \
           patch.object(publish_source_pr, "_verify_official_state"), \
           patch.object(publish_source_pr, "_pull", return_value=final) as detail, \
           patch.object(publish_source_pr, "_evaluate_pr_checks", return_value=("success", "passed")) as checks, \
           patch.object(publish_source_pr, "_run") as run, \
           patch.object(publish_source_pr, "_verify_merged_pr", return_value="b" * 40), \
           patch.object(publish_source_pr, "_write_outputs"):
        self.assertEqual(publish_source_pr.publish(args), (10, "b" * 40, "c" * 64))
        run.assert_called_once_with([
          "gh", "pr", "merge", "10", "--repo", "narupilot/narupilot", "--merge", "--match-head-commit", "a" * 40,
        ])
        detail.assert_called_once_with("narupilot/narupilot", 10)
        self.assertIs(checks.call_args.kwargs["pr"], final)

  def test_superseded_merge_stops_before_release(self) -> None:
    with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot"), \
         patch.object(publish_source_pr, "_parser") as parser, \
         patch.object(publish_source_pr, "publish", return_value=(10, "b" * 40, "c" * 64)), \
         patch.object(publish_source_pr, "_verify_deployment_upstream_state", side_effect=PublishError("target moved")), \
         patch.object(publish_source_pr, "publish_release") as release:
      parser.return_value.parse_args.return_value = argparse.Namespace(channel="dev")
      self.assertEqual(publish_source_pr.main(), 1)
      release.assert_not_called()

  def test_release_metadata_diagnostic_identifies_body_as_stale_field(self) -> None:
    actual = {
      "name": "narupilot v2026.003.000 (dev)",
      "body": "Verified CI build artifacts.\n\n- Protected merge: `old-sha` (#20)",
      "prerelease": True,
    }
    expected = {
      "name": "narupilot v2026.003.000 (dev)",
      "body": "Verified CI build artifacts.\n\n- Protected merge: `new-sha` (#21)",
      "prerelease": True,
    }
    self.assertEqual(release_metadata_mismatches(actual, expected), ["body"])

  def test_release_resume_uses_exact_created_id_and_retries_transient_get(self) -> None:
    for jetlink, resume_partial in ((True, False), (False, True)):
      with self.subTest(jetlink=jetlink, resume_partial=resume_partial):
        self._exercise_release(jetlink, resume_partial)

  def _exercise_release(self, jetlink: bool, resume_partial: bool) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-release-id-") as tmp:
      directory = Path(tmp).resolve()
      archive = directory / "prebuilt.tar.gz"
      archive.write_bytes(b"verified archive")
      archive_sha = hashlib.sha256(archive.read_bytes()).hexdigest()
      sums = directory / "SHA256SUMS"
      sums.write_text(f"{archive_sha}  prebuilt.tar.gz\n", encoding="ascii")
      provenance = directory / "provenance.json"
      provenance.write_text(json.dumps({"artifact_sha256": archive_sha}), encoding="utf-8")
      files = [archive, sums, provenance]
      expected_assets = {
        item.name: "sha256:" + hashlib.sha256(item.read_bytes()).hexdigest() for item in files
      }
      tag = "v2026.003.000-dev-" + "a" * 40
      merge_sha = "b" * 40
      candidate_sha = "a" * 40
      notes = "\n".join([
        "Verified CI build artifacts. Comma four real-device validation was not performed; no on-device result is claimed.",
        "", "- Inherited sunnypilot version: `v2026.003.000`", "- Channel: `dev`",
        f"- Upstream source: `{'c' * 40}`", f"- Candidate: `{candidate_sha}`",
        f"- Protected merge: `{merge_sha}` (#17)", f"- Patch set SHA-256: `{'d' * 64}`",
      ])
      if jetlink:
        notes += ("\n\n### JetLink 개발 시험 안내\n"
                  "기본값은 Off입니다. comma four 실기기 설치, 실제 외부 추론과 지연·연결 장애 시 복귀, "
                  "Mirror 동시 부하, HIL 및 차량 주행은 미검증입니다. "
                  "실제 차량 시험은 일반 도로와 분리된 통제된 시험 환경에서만 진행하세요.")
      uploaded_assets: list[dict[str, str]] = []
      release = {"id": 777, "tag_name": tag, "name": "narupilot v2026.003.000 (dev)",
                 "body": notes, "prerelease": True, "draft": True, "html_url": "https://example.invalid/release",
                 "assets": uploaded_assets}
      attempts = {"id_get": 0, "create": 0, "upload": 0}
      if resume_partial:
        uploaded_assets.append({"name": archive.name, "digest": expected_assets[archive.name], "state": "uploaded"})

      def fake_run(argv, *, cwd=None, env=None, check=True):
        command = " ".join(str(value) for value in argv)
        if argv[:2] == ["git", "ls-tree"]:
          self.assertEqual(argv[3], candidate_sha)
          return subprocess.CompletedProcess(argv, 0, "openpilot/jetlink_adapter.py" if jetlink else "", "")
        if "releases?per_page=100" in command:
          return subprocess.CompletedProcess(argv, 0, json.dumps([[release]] if resume_partial else [[]]), "")
        if "git/ref/tags/" in command:
          return subprocess.CompletedProcess(argv, 0, json.dumps({"object": {"type": "commit", "sha": merge_sha}}), "")
        if "-X POST" in command and "releases" in command:
          attempts["create"] += 1
          return subprocess.CompletedProcess(argv, 0, json.dumps({"id": 777, "tag_name": tag}), "")
        if "releases/777" in command and "-X PATCH" not in command:
          attempts["id_get"] += 1
          if attempts["id_get"] == 1:
            return subprocess.CompletedProcess(argv, 1, "", "HTTP 502 temporary")
          return subprocess.CompletedProcess(argv, 0, json.dumps(release), "")
        if "release upload" in command:
          attempts["upload"] += 1
          paths = [Path(path) for path in argv[6:]]
          self.assertEqual(paths, files[1:] if resume_partial else files)
          for path in paths:
            uploaded_assets.append({"name": path.name, "digest": expected_assets[path.name], "state": "uploaded"})
          return subprocess.CompletedProcess(argv, 0, "", "")
        if "release edit" in command:
          release["draft"] = False
          return subprocess.CompletedProcess(argv, 0, "", "")
        return subprocess.CompletedProcess(argv, 0, "", "")

      args = argparse.Namespace(
        channel="dev", staging_version="sunnypilot v2026.003.000 (staging)",
        source_sha="c" * 40, candidate_sha=candidate_sha, patchset_sha="d" * 64,
        artifact_dir=str(directory),
      )
      with patch.object(publish_source_pr, "_run", side_effect=fake_run), patch.object(publish_source_pr.time, "sleep"):
        publish_source_pr.publish_release("narupilot/narupilot", args, 17, merge_sha)
      self.assertEqual(attempts["create"], 0 if resume_partial else 1)
      self.assertEqual(attempts["upload"], 1)
      self.assertGreaterEqual(attempts["id_get"], 3)
      self.assertFalse(release["draft"])
      self.assertEqual({asset["name"] for asset in release["assets"]}, set(expected_assets))

  def test_merge_commit_must_preserve_candidate_tree_and_parents(self) -> None:
    validate_merge_graph(
      parent_sha="1" * 40,
      candidate_sha="2" * 40,
      merge_sha="3" * 40,
      merge_parents=["1" * 40, "2" * 40],
      candidate_tree="4" * 40,
      merge_tree="4" * 40,
    )

    with self.assertRaisesRegex(PublishError, "tree differs"):
      validate_merge_graph(
        parent_sha="1" * 40,
        candidate_sha="2" * 40,
        merge_sha="3" * 40,
        merge_parents=["1" * 40, "2" * 40],
        candidate_tree="4" * 40,
        merge_tree="5" * 40,
      )

    with self.assertRaisesRegex(PublishError, "parent"):
      validate_merge_graph(
        parent_sha="1" * 40,
        candidate_sha="2" * 40,
        merge_sha="3" * 40,
        merge_parents=["1" * 40, "6" * 40],
        candidate_tree="4" * 40,
        merge_tree="4" * 40,
      )


if __name__ == "__main__":
  unittest.main()
