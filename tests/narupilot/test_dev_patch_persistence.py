from __future__ import annotations

import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]


def job_block(workflow: str, job: str, next_job: str) -> str:
  text = (ROOT / ".github" / "workflows" / workflow).read_text(encoding="utf-8")
  match = re.search(
    rf"(?ms)^  {re.escape(job)}:\n(.*?)(?=^  {re.escape(next_job)}:|\Z)", text
  )
  if not match:
    raise AssertionError(f"job {job!r} not found in {workflow}")
  return match.group(1)


class DevPatchPersistenceTests(unittest.TestCase):
  """Keep every automation trigger bound to the exact current dev patch set."""

  def test_operational_patch_manifest_changes_do_not_enter_stable_approval(self) -> None:
    workflow = (ROOT / ".github" / "workflows" / "narupilot-stable-approval.yml").read_text(encoding="utf-8")
    self.assertIn(r"grep -Eq '^narupilot/patches/(catalog\.json|stable\.series|versions/)'", workflow)
    self.assertNotIn("grep -q '^narupilot/patches/'", workflow)

  def test_staging_stable_requires_trusted_opt_in(self) -> None:
    workflow = (ROOT / ".github/workflows/narupilot-staging.yml").read_text(encoding="utf-8")
    intake = job_block("narupilot-staging.yml", "accept-staging-source", "update-upstream-source")
    self.assertRegex(intake, r"(?m)^      intake_channels: (dev|both)$")
    self.assertNotIn("intake_channels", workflow.split("jobs:", 1)[0])
    guard = "needs.accept-staging-source.outputs.intake_channels == 'both' &&"
    for name in ("stable-channel", "publish-stable-source", "dev-channel", "publish-dev-source"):
      condition = workflow.split(f"\n  {name}:\n", 1)[1].split("    if: >-\n", 1)[1]
      condition = re.split(r"\n    \S", condition, maxsplit=1)[0]
      self.assertEqual(guard in condition, "stable" in name)
      self.assertIn("needs.accept-staging-source.result == 'success'", condition)

  def test_staging_intake_captures_and_passes_exact_dev_commit(self) -> None:
    workflow = (ROOT / ".github/workflows/narupilot-staging.yml").read_text(encoding="utf-8")
    intake = job_block("narupilot-staging.yml", "accept-staging-source", "update-upstream-source")
    dev = job_block("narupilot-staging.yml", "dev-channel", "stable-channel")
    stable = job_block("narupilot-staging.yml", "stable-channel", "publish-dev-source")

    self.assertIn("dev_patch_sha: ${{ steps.intake.outputs.dev_patch_sha }}", intake)
    self.assertIn("+refs/heads/dev-source:refs/remotes/origin/dev-source", intake)
    self.assertIn("dev_patch_sha=$(git rev-parse refs/remotes/origin/dev-source)", intake)
    self.assertIn('echo "dev_patch_sha=$dev_patch_sha" >> "$GITHUB_OUTPUT"', intake)
    self.assertRegex(intake, r"origin/dev-source moved during staging intake")
    self.assertIn(
      "dev_patch_commit_sha: ${{ needs.accept-staging-source.outputs.dev_patch_sha }}", dev
    )
    self.assertNotIn("dev_patch_commit_sha:", stable)
    self.assertIn("dev-channel:", workflow)

  def test_all_accepted_baseline_rebuild_triggers_capture_current_dev(self) -> None:
    load = job_block("narupilot-rebuild.yml", "load-baseline", "record-rebuild-staging-regression")
    dev = job_block("narupilot-rebuild.yml", "dev-channel", "stable-channel")
    stable = job_block("narupilot-rebuild.yml", "stable-channel", "publish-dev-source")

    self.assertIn("+refs/heads/dev-source:refs/remotes/origin/dev-source", load)
    self.assertIn("dev_patch_sha=$(git rev-parse refs/remotes/origin/dev-source)", load)
    self.assertIn("if [[ \"$GITHUB_EVENT_NAME\" == \"workflow_run\" ]]", load)
    self.assertIn('[[ "$dev_patch_sha" == "$ci_dev_patch_sha" ]]', load)
    self.assertIn('echo "dev_patch_sha=$dev_patch_sha" >> "$GITHUB_OUTPUT"', load)
    self.assertIn(
      "dev_patch_commit_sha: ${{ needs.load-baseline.outputs.dev_patch_sha }}", dev
    )
    self.assertNotIn("dev_patch_commit_sha:", stable)

  def test_channel_candidate_binds_snapshot_to_dev_but_never_stable(self) -> None:
    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text(encoding="utf-8")
    self.assertIn(
      'if [[ "$CHANNEL" == dev && -n "$DEV_PATCH_COMMIT_SHA" ]]', channel
    )
    self.assertIn(
      'patch_snapshot.py export --repo "$GITHUB_WORKSPACE"', channel
    )
    self.assertIn(
      'elif [[ "$CHANNEL" == stable && -n "$DEV_PATCH_COMMIT_SHA" ]]', channel
    )
    self.assertGreaterEqual(channel.count('"$DEV_PATCH_COMMIT_SHA"'), 3)
    self.assertIn('[[ "$(git rev-parse refs/remotes/origin/dev-source)" == "$DEV_PATCH_COMMIT_SHA" ]]', channel)
    self.assertIn('DEV_PATCH_COMMIT_SHA: ${{ inputs.dev_patch_commit_sha }}', channel)
    self.assertIn('Only the dev channel accepts a dev patch snapshot.', channel)


if __name__ == "__main__":
  unittest.main()
