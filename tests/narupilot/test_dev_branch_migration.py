from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[2]


class DevBranchMigrationTests(unittest.TestCase):
  def test_dev_ci_accepts_both_source_refs_but_suppresses_new_deployment_pushes(self) -> None:
    workflow = (ROOT / ".github/workflows/narupilot-dev-ci.yml").read_text(encoding="utf-8")
    self.assertIn("branches: [dev, dev-source]", workflow)
    self.assertIn("github.event_name == 'pull_request'", workflow)
    self.assertIn("github.ref == 'refs/heads/dev-source'", workflow)
    self.assertIn("github.ref == 'refs/heads/dev' && github.event.repository.default_branch == 'main'", workflow)
    self.assertIn("main:dev|main-source:dev-source", workflow)


if __name__ == "__main__":
  unittest.main()
