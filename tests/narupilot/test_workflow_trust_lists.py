from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[2]


class WorkflowTrustListTests(unittest.TestCase):
  def test_release_resume_is_validated_and_excluded_from_auto_enrollment(self) -> None:
    validation = (ROOT / ".github/workflows/narupilot-main-ops-pr.yml").read_text()
    enrollment = (ROOT / ".github/workflows/narupilot-pr-automerge.yml").read_text()
    docs = (ROOT / "docs/patch-development.md").read_text()

    self.assertGreaterEqual(validation.count(".github/workflows/narupilot-release-resume.yml"), 2)
    self.assertIn(".github/workflows/narupilot-release-resume.yml", enrollment)
    self.assertIn("release-resume", docs)
    self.assertNotIn("pull_request_target", docs)


if __name__ == "__main__":
  unittest.main()
