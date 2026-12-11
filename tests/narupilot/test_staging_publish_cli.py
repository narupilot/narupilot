from __future__ import annotations

import hashlib
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


class DevPublishCliTests(unittest.TestCase):
  """Exercise the real pre-publish CLI against an isolated origin and candidate bundle graph."""

  def setUp(self) -> None:
    self.temp = tempfile.TemporaryDirectory(prefix="narupilot-dev-publish-")
    self.root = Path(self.temp.name) / "repo"
    self.root.mkdir()
    scripts = self.root / "scripts/narupilot"
    scripts.mkdir(parents=True)
    for name in ("staging_pipeline.py", "patch_snapshot.py", "runtime_channel.py", "prebuilt_ref.py"):
      (scripts / name).write_bytes((ROOT / "scripts/narupilot" / name).read_bytes())
    patch_stack = (ROOT / "scripts/narupilot/patch_stack.py").read_text(encoding="utf-8")
    start = patch_stack.index("OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {")
    end = patch_stack.index("\n\n\nclass PatchStackError", start)
    (scripts / "patch_stack.py").write_text(
      patch_stack[:start] + "OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {}" + patch_stack[end:],
      encoding="utf-8",
    )

    self.env = dict(os.environ, GIT_LFS_SKIP_SMUDGE="1", GIT_LFS_SKIP_PUSH="1")
    self.git("init", "-q", "-b", "upstream")
    self.git("config", "user.name", "Dev Publish Fixture")
    self.git("config", "user.email", "dev-publish@example.invalid")
    self.write("product.txt", "control=stock\n")
    self.git("add", "product.txt")
    self.git("commit", "-qm", "synthetic upstream")
    self.source_sha = self.rev("HEAD")

    self.git("checkout", "-q", "-b", "patch-source", self.source_sha)
    self.write("product.txt", "control=narupilot\n")
    self.git("add", "product.txt")
    self.git("commit", "-qm", "synthetic product patch")
    patch_source = self.rev("HEAD")
    patch = self.git("format-patch", "-1", "--binary", "--full-index", "--no-signature", "--stdout", patch_source).stdout
    self.git("checkout", "-q", "upstream")
    self.git("checkout", "-q", "-b", "dev")

    patch_path = Path("versions/fixture-control/1.0.0.patch")
    self.write(f"narupilot/patches/{patch_path}", patch.decode())
    version = {
      "version": "1.0.0", "file": str(patch_path),
      "sha256": hashlib.sha256(patch).hexdigest(), "source_commit": patch_source,
      "depends_on": [], "approval": {"status": "experimental"},
    }
    self.write_json("narupilot/patches/catalog.json", {
      "schema_version": 1,
      "patches": [{"id": "fixture-control", "versions": [version]}],
    })
    self.write("narupilot/patches/dev.series", "fixture-control@1.0.0\n")
    self.write("narupilot/patches/stable.series", "")
    self.write("narupilot/patches/operational-files.txt",
               "narupilot/patches/**\nscripts/narupilot/**\n")
    self.write_json("narupilot/patches/suppressed-upstream-workflows.json", {
      "schema_version": 1, "suppressed": [],
    })
    self.git("add", "narupilot/patches", "scripts/narupilot")
    self.git("commit", "-qm", "synthetic dev patch registration")
    self.dev_sha = self.rev("HEAD")

    self.remote = Path(self.temp.name) / "origin.git"
    subprocess.run(["git", "init", "--bare", "-q", str(self.remote)], check=True)
    self.git("remote", "add", "origin", str(self.remote))
    self.git("push", "-q", "origin", "dev:refs/heads/dev-source")
    self.git("fetch", "-q", "origin", "+refs/heads/dev-source:refs/remotes/origin/dev-source")

    self.snapshot = Path(self.temp.name) / "snapshot"
    self.run_cli("patch_snapshot.py", "export", "--repo", str(self.root),
                 "--commit-sha", self.dev_sha, "--destination", str(self.snapshot))
    self.patchset_sha = self.run_cli(
      "staging_pipeline.py", "patchset-fingerprint", "--root", str(self.root), "--channel", "dev",
    ).stdout.decode().strip()

    patch_file = Path(self.temp.name) / "fixture.patch"
    patch_file.write_bytes(patch)
    self.git("checkout", "-q", "-b", "patched-upstream", self.source_sha)
    self.git("am", "--no-gpg-sign", str(patch_file))
    self.patched_sha = self.rev("HEAD")
    self.git("checkout", "-q", "dev")
    tree = self.git("rev-parse", f"{self.patched_sha}^{{tree}}").stdout.decode().strip()
    message = ("synthetic dev channel candidate\n\n"
               f"Narupilot-Source-SHA: {self.source_sha}\n"
               f"Narupilot-Patchset-SHA: {self.patchset_sha}\n")
    commit_env = dict(self.env, GIT_AUTHOR_NAME="Fixture Publisher", GIT_AUTHOR_EMAIL="publisher@example.invalid",
                      GIT_COMMITTER_NAME="Fixture Publisher", GIT_COMMITTER_EMAIL="publisher@example.invalid")
    candidate = subprocess.run(
      ["git", "commit-tree", tree, "-p", self.dev_sha, "-p", self.patched_sha, "-m", message],
      cwd=self.root, env=commit_env, text=True, capture_output=True, check=True,
    )
    self.candidate_sha = candidate.stdout.strip()
    self.git("update-ref", "refs/narupilot/candidates/dev", self.candidate_sha)

  def tearDown(self) -> None:
    self.temp.cleanup()

  def git(self, *args: str, check: bool = True) -> subprocess.CompletedProcess[bytes]:
    result = subprocess.run(["git", *args], cwd=self.root, env=self.env, capture_output=True)
    if check and result.returncode:
      self.fail(f"git {' '.join(args)} failed: {result.stderr.decode(errors='replace')}")
    return result

  def rev(self, ref: str) -> str:
    return self.git("rev-parse", ref).stdout.decode().strip()

  def write(self, path: str, value: str) -> None:
    target = self.root / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(value, encoding="utf-8")

  def write_json(self, path: str, value: dict) -> None:
    self.write(path, json.dumps(value, sort_keys=True, indent=2) + "\n")

  def run_cli(self, script: str, *args: str, check: bool = True) -> subprocess.CompletedProcess[bytes]:
    result = subprocess.run([sys.executable, str(self.root / "scripts/narupilot" / script), *args],
                            cwd=self.root, env=self.env, capture_output=True)
    if check and result.returncode:
      self.fail(f"{script} {' '.join(args)} failed: {result.stderr.decode(errors='replace')}")
    return result

  def validate_publish(self, check: bool = True) -> subprocess.CompletedProcess[bytes]:
    return self.run_cli(
      "staging_pipeline.py", "validate-dev-publish", "--repo", str(self.root),
      "--candidate-sha", self.candidate_sha, "--parent-sha", self.dev_sha,
      "--dev-patch-sha", self.dev_sha, "--source-sha", self.source_sha,
      "--patchset-sha", self.patchset_sha, "--snapshot", str(self.snapshot), check=check,
    )

  def test_real_publish_boundary_cli_replays_exact_snapshot(self) -> None:
    before = self.git("worktree", "list", "--porcelain").stdout
    result = self.validate_publish()
    self.assertEqual(json.loads(result.stdout)["candidate_sha"], self.candidate_sha)
    self.assertEqual(self.git("worktree", "list", "--porcelain").stdout, before)

  def test_snapshot_mutation_blocks_publication(self) -> None:
    artifact = self.snapshot / "narupilot/patches/versions/fixture-control/1.0.0.patch"
    artifact.write_bytes(artifact.read_bytes() + b"# tampered\n")
    result = self.validate_publish(check=False)
    self.assertNotEqual(result.returncode, 0)
    self.assertIn(b"snapshot hash mismatch", result.stderr)

  def test_dev_ref_race_blocks_publication(self) -> None:
    self.write("race.txt", "advanced dev ref\n")
    self.git("add", "race.txt")
    self.git("commit", "-qm", "advance dev after candidate")
    self.git("push", "-q", "origin", "HEAD:refs/heads/dev-source")
    result = self.validate_publish(check=False)
    self.assertNotEqual(result.returncode, 0)
    self.assertIn(b"origin/dev-source moved before publication", result.stderr)


if __name__ == "__main__":
  unittest.main()
