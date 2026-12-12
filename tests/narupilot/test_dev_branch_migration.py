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


if __name__ == "__main__":
  unittest.main()
