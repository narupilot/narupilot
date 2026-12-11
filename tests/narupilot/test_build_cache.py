from pathlib import Path
import unittest
from unittest.mock import patch

from scripts.narupilot import build_cache

ROOT = Path(__file__).resolve().parents[2]


class BuildCacheTests(unittest.TestCase):
  def test_digest_is_order_and_boundary_sensitive(self):
    self.assertEqual(build_cache.digest([b"a", b"bc"]), build_cache.digest([b"a", b"bc"]))
    self.assertNotEqual(build_cache.digest([b"a", b"bc"]), build_cache.digest([b"ab", b"c"]))
    self.assertNotEqual(build_cache.digest([b"a", b"bc"]), build_cache.digest([b"bc", b"a"]))

  def test_lfs_identity_ignores_materialization_status(self):
    def fingerprint(marker):
      records = [
        b"100644 blob " + b"a"*40 + b"\tuv.lock",
        b"100644 blob " + b"b"*40 + b"\tSConstruct",
        b"160000 commit " + b"c"*40 + b"\ttinygrad_repo",
      ]
      with patch.object(build_cache, "git", side_effect=[
        b"\0".join(records) + b"\0", b"d"*64 + b" " + marker + b" model\n", b"e"*40 + b"\n",
      ]):
        return build_cache.fingerprints()
    self.assertEqual(fingerprint(b"*"), fingerprint(b"-"))

  def test_dev_ci_saves_only_on_protected_push_and_retains_safety_checks(self):
    workflow = (ROOT / ".github/workflows/narupilot-dev-ci.yml").read_text()
    for chunk in workflow.split("uses: actions/cache/save@")[:-1]:
      step = chunk.rsplit("      - name:", 1)[1]
      self.assertIn("github.event_name == 'push'", step)
      self.assertIn("github.ref == 'refs/heads/dev-source'", step)
    self.assertIn("git lfs fsck --objects", workflow)
    self.assertIn("Run safety and vehicle regression tests", workflow)
    self.assertIn("Run narupilot documentation and automation regression checks", workflow)
    self.assertIn("UV_CACHE_DIR: /tmp/narupilot-uv", workflow)


if __name__ == "__main__":
  unittest.main()
