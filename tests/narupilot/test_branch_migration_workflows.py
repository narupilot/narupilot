from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[2]
WORKFLOWS = ROOT / ".github/workflows"


class BranchMigrationWorkflowTests(unittest.TestCase):
  def read(self, name: str) -> str:
    return (WORKFLOWS / f"narupilot-{name}.yml").read_text()

  def test_privileged_lifecycle_is_bound_only_to_main_source(self) -> None:
    for name in ("staging", "rebuild", "channel", "release-resume"):
      text = self.read(name)
      self.assertIn("refs/heads/main-source", text, name)
      self.assertNotIn("refs/heads/main'", text, name)
      self.assertNotIn('refs/heads/main"', text, name)

    automerge = self.read("pr-automerge")
    self.assertIn("refs/heads/main-source", automerge)
    self.assertIn('("dev-source", "main-source")', automerge)
    self.assertNotIn('("dev", "main")', automerge)

  def test_source_and_distribution_branches_are_mapped_explicitly(self) -> None:
    channel = self.read("channel")
    self.assertIn("dev) target_branch=dev-source; distribution_branch=dev", channel)
    self.assertIn("stable) target_branch=main-source; distribution_branch=main", channel)
    self.assertNotIn("dev-prebuilt", channel)
    self.assertNotIn("main-prebuilt", channel)

  def test_legacy_base_keeps_only_read_only_pull_request_checks(self) -> None:
    dev_ci = self.read("dev-ci")
    self.assertIn("branches: [dev, dev-source]", dev_ci)
    self.assertIn("github.ref == 'refs/heads/dev-source'", dev_ci)
    self.assertIn("github.event.repository.default_branch == 'main'", dev_ci)
    self.assertIn("main:dev|main-source:dev-source", dev_ci)

    main_ops = self.read("main-ops-pr")
    self.assertIn("branches: [main, main-source]", main_ops)
    self.assertIn("repository.default_branch == 'main'", main_ops)
    self.assertIn("repository.default_branch == 'main-source'", main_ops)
    self.assertIn("permissions:\n  contents: read", main_ops)
    self.assertIn("main) dev_branch=dev ;;", main_ops)
    self.assertIn("main-source) dev_branch=dev-source ;;", main_ops)
    self.assertIn('dev_ref="refs/remotes/narupilot/$dev_branch"', main_ops)
    self.assertIn('"+refs/heads/$dev_branch:$dev_ref"', main_ops)
    self.assertIn("DEV_REF: ${{ steps.dev_ref.outputs.dev_ref }}", main_ops)
    self.assertIn('--dev-ref "$DEV_REF"', main_ops)
    self.assertIn("NARUPILOT_STABLE_REF: HEAD", main_ops)
    self.assertIn("NARUPILOT_DEV_REF: ${{ steps.dev_ref.outputs.dev_ref }}", main_ops)

    stable_approval = self.read("stable-approval")
    self.assertIn("branches: [main, main-source]", stable_approval)
    self.assertIn("main:main|main-source:main-source", stable_approval)
    self.assertIn("is_dev_experimental_catalog_sync", stable_approval)
    self.assertIn("dev-experimental-catalog-sync", stable_approval)
    self.assertIn('ALLOW_PRE_RENAME_DEV_BRANCH="true"', stable_approval)
    self.assertIn('run.get("head_branch") == "dev"', stable_approval)
    self.assertIn('run.get("head_sha") == sha', stable_approval)
    self.assertIn('run.get("workflow_id") == 445609327', stable_approval)
    self.assertIn("permissions:\n  contents: read", stable_approval)


if __name__ == "__main__":
  unittest.main()
