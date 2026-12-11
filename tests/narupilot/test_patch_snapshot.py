"""Tests for safe data-only dev patch snapshots."""
from pathlib import Path
import json
import subprocess
import tempfile
import unittest

from scripts.narupilot import patch_snapshot as snapshot


def git(repo: Path, *args: str) -> str:
  return subprocess.check_output(["git", *args], cwd=repo, text=True).strip()


class PatchSnapshotTests(unittest.TestCase):
  def setUp(self):
    tmp = tempfile.TemporaryDirectory()
    self.addCleanup(tmp.cleanup)
    self.repo = Path(tmp.name)
    git(self.repo, "init", "-q", "--initial-branch=dev")
    git(self.repo, "config", "user.name", "test")
    git(self.repo, "config", "user.email", "test@example.invalid")
    patch_root = self.repo / "narupilot/patches"
    (patch_root / "versions/brand").mkdir(parents=True)
    (patch_root / "catalog.json").write_text(json.dumps({
      "schema_version": 1,
      "patches": [{"id": "brand", "versions": [{"version": "1.0.0", "file": "versions/brand/1.0.0.patch"}]}]
    }), encoding="utf-8")
    (patch_root / "dev.series").write_text("brand@1.0.0\n", encoding="utf-8")
    (patch_root / "stable.series").write_text("", encoding="utf-8")
    (patch_root / "versions/brand/1.0.0.patch").write_text("From 0123456789abcdef0123456789abcdef01234567 Mon Sep 17 00:00:00 2001\n", encoding="utf-8")
    (patch_root / "operational-files.txt").write_text("scripts/narupilot/**\n", encoding="utf-8")
    (patch_root / "suppressed-upstream-workflows.json").write_text('{"schema_version":1,"suppressed":[]}\n', encoding="utf-8")
    git(self.repo, "add", ".")
    git(self.repo, "commit", "-q", "-m", "patch data")
    self.sha = git(self.repo, "rev-parse", "HEAD")
    git(self.repo, "update-ref", "refs/remotes/origin/dev-source", self.sha)
    self.destination = self.repo / "snapshot"

  def test_export_verifies_exact_data_hashes_and_safe_manifest(self):
    manifest = snapshot.export_snapshot(self.repo, self.sha, self.destination)
    self.assertEqual(manifest["dev_patch_commit_sha"], self.sha)
    verified = snapshot.verify_snapshot(self.destination, self.sha)
    self.assertEqual(verified, manifest)
    patch = self.destination / "narupilot/patches/versions/brand/1.0.0.patch"
    patch.write_text("tampered\n", encoding="utf-8")
    with self.assertRaisesRegex(snapshot.SnapshotError, "hash mismatch"):
      snapshot.verify_snapshot(self.destination, self.sha)

  def test_rejects_stale_sha_and_symlink_patch(self):
    with self.assertRaisesRegex(snapshot.SnapshotError, "stale dev patch source"):
      snapshot.export_snapshot(self.repo, "a" * 40, self.destination)
    path = self.repo / "narupilot/patches/versions/brand/1.0.0.patch"
    path.unlink()
    path.symlink_to("../../../outside")
    git(self.repo, "add", "-A")
    git(self.repo, "commit", "-q", "-m", "replace patch with symlink")
    self.sha = git(self.repo, "rev-parse", "HEAD")
    git(self.repo, "update-ref", "refs/remotes/origin/dev-source", self.sha)
    with self.assertRaisesRegex(snapshot.SnapshotError, "regular non-executable"):
      snapshot.export_snapshot(self.repo, self.sha, self.destination)


if __name__ == "__main__":
  unittest.main()
