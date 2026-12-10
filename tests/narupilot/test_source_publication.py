from __future__ import annotations

import unittest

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
