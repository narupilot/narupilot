from pathlib import Path
import unittest

from scripts.narupilot import validation_reuse


ROOT = Path(__file__).resolve().parents[2]


class DevBranchMigrationTests(unittest.TestCase):
  def test_dev_ci_accepts_both_source_refs_but_suppresses_new_deployment_pushes(self) -> None:
    workflow = (ROOT / ".github/workflows/narupilot-dev-ci.yml").read_text(encoding="utf-8")
    self.assertIn("branches: [dev, dev-source]", workflow)
    self.assertIn("github.event_name == 'pull_request'", workflow)
    self.assertIn("github.ref == 'refs/heads/dev-source'", workflow)
    self.assertIn("github.ref == 'refs/heads/dev' && github.event.repository.default_branch == 'main'", workflow)
    self.assertIn("main:dev|main-source:dev-source", workflow)

  def test_dev_ci_evidence_tracks_real_linux_gate_names_and_order(self):
    workflow = (ROOT / validation_reuse.WORKFLOW_PATH).read_text(encoding="utf-8")
    steps = workflow.split("\n      - name: ")[1:]
    names = [step.splitlines()[0] for step in steps]
    job = {"steps": [{"name": name, "conclusion": "success"} for name in names]}
    required = validation_reuse._required_step_conclusions(job, render_required=True)
    self.assertEqual(set(required), {*validation_reuse.REQUIRED_STEPS, validation_reuse.RENDER_STEP})
    record = names.index("Record full Linux verification inputs")
    self.assertLess(record, names.index("Store Linux verification inputs"))
    self.assertIn("github.event_name == 'pull_request'", steps[record])
    self.assertIn("steps.evidence.outputs.reuse != 'true'", steps[record])
    for name, conclusion in required.items():
      with self.subTest(step=name):
        self.assertEqual(conclusion, "success")
        self.assertLess(names.index(name), record)
        self.assertNotIn("continue-on-error: true", steps[names.index(name)])
    for name in ("Static analysis", "Run narupilot documentation and automation regression checks",
                 "Fetch narupilot source mirror and verify patch tree"):
      self.assertNotIn("steps.evidence.outputs.reuse", steps[names.index(name)])

  def test_protected_push_evidence_matches_channel_contract(self):
    workflow = (ROOT / validation_reuse.WORKFLOW_PATH).read_text(encoding="utf-8")
    blocks = workflow.split("\n      - name: ")[1:]
    steps = {block.splitlines()[0]: block for block in blocks}
    self.assertEqual(len(steps), len(blocks))
    record = steps["Record full Linux verification inputs"]
    self.assertIn("github.event_name == 'push' && github.ref == 'refs/heads/dev-source'", record)
    self.assertIn("steps.evidence.outputs.reuse != 'true'", record)
    self.assertIn("linux-evidence-${{ github.run_id }}-${{ github.run_attempt }}", steps["Store Linux verification inputs"])
    for name in (*validation_reuse.CHANNEL_SOURCE_STEPS, *(dev for dev, _ in validation_reuse.CHANNEL_STEP_PAIRS)):
      with self.subTest(step=name):
        self.assertIn(name, steps)
        if name not in {"Record full Linux verification inputs", "Store Linux verification inputs"}:
          self.assertNotIn("continue-on-error: true", steps[name])
    for name in ("Build Linux targets", "Run unit and integration tests", "Install pinned pytest for safety regressions",
                 "Run safety and vehicle regression tests", validation_reuse.RENDER_STEP):
      self.assertIn("steps.evidence.outputs.reuse != 'true'", steps[name])
    for name in ("Install Linux build dependencies", "Verify pinned submodules and read-only LFS assets",
                 "Static analysis", "Fetch narupilot source mirror and verify patch tree",
                 "Run narupilot documentation and automation regression checks"):
      self.assertNotIn("steps.evidence", steps[name])


if __name__ == "__main__":
  unittest.main()
