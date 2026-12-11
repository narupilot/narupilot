import unittest

from scripts.narupilot import artifact_cache


class ArtifactCacheTests(unittest.TestCase):
  def test_scons_compatible_tree_keys(self):
    prefix = "nrp-scons-v1-dev-ci-X64-toolchain-build-"
    a = artifact_cache.identity(prefix + "a"*40, "dev-ci")
    b = artifact_cache.identity(prefix + "b"*40, "dev-ci")
    self.assertEqual(a, b)
    self.assertNotEqual(a, artifact_cache.identity(prefix.replace("build", "changed") + "b"*40, "dev-ci"))
    with self.assertRaises(ValueError):
      artifact_cache.identity(prefix + "a"*40, "channel-dev-linux")

  def test_only_protected_successful_sources_are_accepted(self):
    trusted = {"status": "completed", "conclusion": "success", "head_repository": {"full_name": artifact_cache.REPO},
               "head_branch": "main-source", "event": "push", "path": ".github/workflows/narupilot-rebuild.yml"}
    self.assertTrue(artifact_cache.trusted_run(trusted, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**trusted, "event": "workflow_run"}, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**trusted, "conclusion": "failure"}, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**trusted, "head_branch": "dev-source"}, "channel-dev-arm64"))
    dev = {**trusted, "head_branch": "dev-source", "path": ".github/workflows/narupilot-dev-ci.yml"}
    self.assertTrue(artifact_cache.trusted_run(dev, "dev-ci"))
    self.assertFalse(artifact_cache.trusted_run({**dev, "event": "pull_request"}, "dev-ci"))


if __name__ == "__main__":
  unittest.main()
