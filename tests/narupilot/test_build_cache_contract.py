from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


class BuildCacheContractTests(unittest.TestCase):
  def test_arm64_workflow_key_uses_actual_sha256(self):
    import hashlib
    import os
    from scripts.narupilot.artifact_cache import identity

    path = ".github/workflows/narupilot-channel.yml"
    line = next(line.strip() for line in (ROOT / path).read_text().splitlines() if line.strip().startswith("workflow=$("))
    digest = subprocess.check_output(["bash", "-euo", "pipefail", "-c", line + '; echo "$workflow"'],
                                     cwd=ROOT, env=dict(os.environ, GITHUB_SHA="HEAD"), text=True).strip()
    expected = hashlib.sha256(subprocess.check_output(["git", "show", f"HEAD:{path}"], cwd=ROOT)).hexdigest()
    self.assertEqual(digest, expected)
    key = "-".join(["nrp-scons-v2-ARM64", "a" * 64, digest, "b" * 64, "c" * 40])
    self.assertEqual(identity(key, "channel-dev-arm64")[0], "scons")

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
    pack_steps = [block.split("\n", 1)[0] for block in channel.split("      - name: Pack ")[1:]]
    self.assertEqual(sum("lfs build cache" in step for step in pack_steps), 1)
    for block in channel.split("      - name: Pack ")[1:]:
      if "artifact_cache.py\" pack" not in block.split("\n      - name:", 1)[0]:
        continue
      header = block.split("\n      - name:", 1)[0]
      self.assertIn("inputs.channel == 'dev'", header)
      self.assertIn("inputs.dev_patch_commit_sha != ''", header)
      self.assertIn("CACHE_ORIGIN_SHA: ${{ inputs.dev_patch_commit_sha }}", header)
    cache_source = (ROOT / "scripts/narupilot/artifact_cache.py").read_text()
    self.assertIn('event == "push" and ref == "refs/heads/dev-source"', cache_source)
    self.assertIn("verified_dev_push_origin()", cache_source)
    self.assertIn('run.get("event") == "push"', cache_source)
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
