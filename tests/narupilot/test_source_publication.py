from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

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

  def test_jetlink_hold_reads_exact_candidate_and_active_series(self) -> None:
    with tempfile.TemporaryDirectory() as tmp:
      repo = Path(tmp)
      def git(*args):
        return subprocess.check_output(["git", "-C", tmp, *args], text=True).strip()
      git("init", "-q")
      patches = repo / "narupilot/patches"
      patches.mkdir(parents=True)
      (patches / "dev.series").write_text("jetlink@2.0.0\n")
      (patches / "stable.series").write_text("branding@1.0.0\n")
      git("add", ".")
      git("-c", "user.name=test", "-c", "user.email=test@example.org", "commit", "-qm", "series")
      original = git("rev-parse", "HEAD")
      (patches / "dev.series").write_text("branding@1.0.0\n")
      (repo / "jetlink_repo").mkdir()
      (repo / "jetlink_repo/LICENSE").write_text("fixture")
      git("add", ".")
      git("-c", "user.name=test", "-c", "user.email=test@example.org", "commit", "-qm", "runtime")
      with patch.object(Path, "cwd", return_value=repo):
        self.assertTrue(publish_source_pr.jetlink_publication_held("dev", original))
        self.assertFalse(publish_source_pr.jetlink_publication_held("stable", original))
        self.assertTrue(publish_source_pr.jetlink_publication_held("dev", git("rev-parse", "HEAD")))
        with self.assertRaises(PublishError):
          publish_source_pr.jetlink_publication_held("dev", "f" * 40)

  def test_jetlink_allows_source_merge_but_no_release_or_ref_write(self) -> None:
    args = argparse.Namespace(channel="dev", candidate_sha="a" * 40)
    with patch.dict("os.environ", GITHUB_REPOSITORY="narupilot/narupilot"), patch.object(publish_source_pr, "_parser") as parser, \
         patch.object(publish_source_pr, "publish", return_value=(1, "b" * 40, "c" * 40)) as merge, \
         patch.object(publish_source_pr, "jetlink_publication_held", return_value=True) as hold, \
         patch.object(publish_source_pr, "publish_release") as release, \
         patch.object(publish_source_pr.prebuilt_ref, "publish_distribution_ref") as deploy:
      parser.return_value.parse_args.return_value = args
      self.assertEqual(publish_source_pr.main(), 0)
      merge.assert_called_once_with(args)
      hold.assert_called_once_with("dev", args.candidate_sha)
      release.assert_not_called()
      deploy.assert_not_called()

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
    self.assertIn("waiting", reason)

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
    checks = {"check_runs": [self.check("Linux build, patch replay and regression tests")]}
    with patch.object(publish_source_pr, "_pull", side_effect=AssertionError("duplicate PR read")), \
         patch.object(publish_source_pr, "_gh_api_json", return_value=(checks, None)):
      result = publish_source_pr._evaluate_pr_checks("narupilot/narupilot", 10, args, pr=pull_request)
      self.assertEqual(result, ("success", "all channel-specific required checks succeeded"))

  def test_publish_rejects_zero_poll_interval(self) -> None:
    with self.assertRaisesRegex(PublishError, "at least one second"):
      publish_source_pr.publish(argparse.Namespace(poll_seconds=0))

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
    with tempfile.TemporaryDirectory(prefix="narupilot-release-id-") as tmp:
      directory = Path(tmp)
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
      release = {"id": 777, "tag_name": tag, "name": "narupilot v2026.003.000 (dev)",
                 "body": notes, "prerelease": True, "draft": True, "html_url": "https://example.invalid/release",
                 "assets": []}
      attempts = {"id_get": 0, "create": 0}

      def fake_run(argv, *, cwd=None, env=None, check=True):
        command = " ".join(str(value) for value in argv)
        if "releases?per_page=100" in command:
          return subprocess.CompletedProcess(argv, 0, "[[]]", "")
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
          path = Path(str(argv[-1]))
          release["assets"].append({"name": path.name, "digest": expected_assets[path.name], "state": "uploaded"})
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
      self.assertEqual(attempts["create"], 1)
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
