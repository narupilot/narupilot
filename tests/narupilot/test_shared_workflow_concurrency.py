from __future__ import annotations

import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
WORKFLOWS = ROOT / ".github" / "workflows"


def job_block(workflow: str, job: str) -> str:
  text = (WORKFLOWS / workflow).read_text(encoding="utf-8")
  match = re.search(rf"(?ms)^  {re.escape(job)}:\n(.*?)(?=^  [A-Za-z0-9_-]+:|\Z)", text)
  if not match:
    raise AssertionError(f"job {job!r} not found in {workflow}")
  return match.group(1)


class SharedWorkflowConcurrencyTests(unittest.TestCase):
  def test_irrelevant_dev_ci_runs_are_filtered_before_the_shared_lock(self) -> None:
    text = (WORKFLOWS / "narupilot-rebuild.yml").read_text(encoding="utf-8")
    workflow_run = re.search(r"(?ms)^  workflow_run:\n(.*?)(?=^\S|\Z)", text)
    self.assertIsNotNone(workflow_run)
    self.assertIn("branches: [dev-source]", workflow_run.group(1))

    lock = text.split("concurrency:\n", 1)[1].split("\npermissions:", 1)[0]
    self.assertIn("github.event.workflow_run.event != 'push'", lock)
    self.assertIn("github.event.workflow_run.head_branch != 'dev-source'", lock)
    self.assertIn("github.event.workflow_run.conclusion != 'success'", lock)
    self.assertIn("github.event.workflow_run.head_repository.full_name != github.repository", lock)
    self.assertIn("format('narupilot-rebuild-ignored-{0}', github.run_id)", lock)
    self.assertIn("'narupilot-staging-intake'", lock)

    classifier = job_block("narupilot-rebuild.yml", "classify-dev-push")
    self.assertIn("github.event.workflow_run.event == 'push'", classifier)
    self.assertIn("github.event.workflow_run.head_branch == 'dev-source'", classifier)
    self.assertIn("github.event.workflow_run.conclusion == 'success'", classifier)
    self.assertIn("github.event.workflow_run.head_repository.full_name == github.repository", classifier)

  def test_preflight_keeps_full_ancestry_and_publisher_checks_the_snapshot_once(self) -> None:
    for job in ("classify-dev-push", "load-baseline"):
      block = job_block("narupilot-rebuild.yml", job)
      self.assertIn("fetch-depth: 0", block)
      self.assertIn("scripts/narupilot", block.split("sparse-checkout: |", 1)[1].split("submodules:", 1)[0])
    for workflow in ("narupilot-staging.yml", "narupilot-rebuild.yml"):
      dev = job_block(workflow, "publish-dev-source")
      self.assertEqual(dev.count("python3 scripts/narupilot/publish_source_pr.py"), 1)
      self.assertIn('--dev-patch-sha "${DEV_PATCH_SHA:-}" --patch-snapshot "${PATCH_SNAPSHOT:-}"', dev)
      self.assertNotIn("staging_pipeline.py validate-dev-publish", dev)
      self.assertNotIn("patch_stack.py verify", dev)

  def test_shared_and_channel_publish_locks_queue_pending_runs(self) -> None:
    for workflow in ("narupilot-rebuild.yml", "narupilot-staging.yml"):
      text = (WORKFLOWS / workflow).read_text(encoding="utf-8")
      lock = text.split("concurrency:\n", 1)[1].split("\npermissions:", 1)[0]
      self.assertIn("narupilot-staging-intake", lock)
      self.assertIn("queue: max", lock)
      self.assertIn("cancel-in-progress: false", lock)
      for job in ("publish-dev-source", "publish-stable-source"):
        block = job_block(workflow, job)
        self.assertIn("queue: max", block)
        self.assertIn("cancel-in-progress: false", block)

if __name__ == "__main__":
  unittest.main()
