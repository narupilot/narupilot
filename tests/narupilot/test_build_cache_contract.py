from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


class BuildCacheContractTests(unittest.TestCase):
  def test_temporary_worktree_cleanup_does_not_fail_on_dirty_lfs_checkout(self):
    workflow = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    self.assertIn('worktree remove --force "$docs_tree"', workflow)
    with tempfile.TemporaryDirectory() as temp:
      repo = Path(temp) / "repo"
      docs = Path(temp) / "docs"
      repo.mkdir()
      def git(*args):
        return subprocess.run(["git", "-C", str(repo), *args], check=True, capture_output=True)
      git("init", "-q")
      git("config", "user.name", "fixture")
      git("config", "user.email", "fixture@example.invalid")
      (repo / "file").write_text("tracked")
      git("add", "file")
      git("commit", "-qm", "fixture")
      git("worktree", "add", "--detach", str(docs), "HEAD")
      (docs / "file").write_text("dirty filter result")
      git("worktree", "remove", "--force", str(docs))
      self.assertFalse(docs.exists())
      self.assertEqual((repo / "file").read_text(), "tracked")

  def test_cache_actions_do_not_enter_publisher(self):
    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    publisher = channel.split("\n  publish-channel:", 1)[1]
    self.assertNotIn("artifact_cache.py", publisher)
    self.assertNotIn("uses: actions/cache/", channel)
    self.assertNotIn("cache-mode: write", channel)
    for chunk in channel.split("artifact_cache.py\" pack")[:-1]:
      self.assertIn("github.event_name != 'workflow_run'", chunk.rsplit("      - name:", 1)[1])
    self.assertIn("git lfs fsck --objects", channel)
    self.assertIn('echo "$hash_raw  $RUNNER_TEMP/system.img" | sha256sum -c', channel)
    self.assertIn('echo "$hash  $RUNNER_TEMP/system.sparse.img" | sha256sum -c', channel)

  def test_infrastructure_retry_does_not_request_stable(self):
    rebuild = (ROOT / ".github/workflows/narupilot-rebuild.yml").read_text()
    self.assertIn("- .github/workflows/narupilot-channel.yml", rebuild)
    stable = rebuild.split("  stable-channel:", 1)[1].split("  publish-dev-source:", 1)[0]
    self.assertIn("needs.classify-dev-push.outputs.stable_requested == 'true'", stable)


if __name__ == "__main__":
  unittest.main()
