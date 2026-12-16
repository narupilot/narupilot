from __future__ import annotations

import copy
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from scripts.narupilot.stable_approval import (
  EXPERIMENTAL_SYNC_OPERATIONAL_FIX_FILES,
  ApprovalError,
  is_dev_experimental_catalog_sync,
  validate_transition,
)

REPO_ROOT = Path(__file__).resolve().parents[2]


APPROVER = "release-maintainer"
CORE = "platform-policy"
FEATURE = "lane-monitoring"


def artifact(patch_id: str, version: str) -> bytes:
  return f"From {patch_id}-{version} Mon Sep 17 00:00:00 2001\nSubject: {patch_id} {version}\n".encode()


def version_record(patch_id: str, version: str, state: str, deps: list[str] | None = None,
                   approved_by: str = APPROVER) -> tuple[dict, bytes, str]:
  patch = artifact(patch_id, version)
  approval = {"status": state}
  if state == "approved":
    approval.update({"approved_by": approved_by, "approved_at": "2026-12-09",
                     "evidence": "isolated fixture approval"})
  return ({"version": version, "file": f"versions/{patch_id}/{version}.patch",
           "sha256": hashlib.sha256(patch).hexdigest(),
           "source_commit": f"{patch_id}-{version}-source", "depends_on": deps or [],
           "approval": approval}, patch, f"narupilot/patches/versions/{patch_id}/{version}.patch")


def catalog_bytes(values: dict[str, list[dict]]) -> bytes:
  return json.dumps({"schema_version": 1,
                     "patches": [{"id": key, "versions": versions} for key, versions in values.items()]},
                    sort_keys=True).encode()


def files(*versions: tuple[dict, bytes, str]) -> dict[str, bytes]:
  return {path: patch for _, patch, path in versions}


class StableApprovalTests(unittest.TestCase):
  SYNC_FIX_FILES = {
    ".github/workflows/narupilot-main-ops-pr.yml",
    ".github/workflows/narupilot-stable-approval.yml",
    "scripts/narupilot/stable_approval.py",
    "tests/narupilot/test_branch_migration_workflows.py",
    "tests/narupilot/test_stable_approval.py",
  }

  def setUp(self) -> None:
    self.core = version_record(CORE, "1.0.0", "approved")
    self.feature_v1 = version_record(FEATURE, "1.0.0", "experimental", [f"{CORE}@1.0.0"])
    self.feature_v11 = version_record(FEATURE, "1.1.0", "experimental", [f"{CORE}@1.0.0"])
    self.approved_v1 = version_record(FEATURE, "1.0.0", "approved", [f"{CORE}@1.0.0"])
    self.approved_v11 = version_record(FEATURE, "1.1.0", "approved", [f"{CORE}@1.0.0"])
    for record in (self.approved_v1, self.approved_v11):
      record[0]["approval"].update({"dev_ci_sha": "d" * 40, "dev_ci_run_id": "42"})
    self.old_catalog = catalog_bytes({CORE: [self.core[0]]})
    self.old_series = f"{CORE}@1.0.0\n".encode()
    self.old_artifacts = files(self.core)

  def validate(self, *, new_records: dict[str, list[dict]] | None = None,
               new_series: bytes | None = None,
               new_artifacts: dict[str, bytes] | None = None,
               dev_records: dict[str, list[dict]] | None = None,
               dev_series: bytes | None = None,
               dev_artifacts: dict[str, bytes] | None = None,
               changed: set[str] | None = None,
               ci: bool = True) -> list[str]:
    new_records = new_records or {CORE: [self.core[0]]}
    new_series = new_series if new_series is not None else self.old_series
    new_artifacts = new_artifacts if new_artifacts is not None else self.old_artifacts
    dev_records = dev_records or {CORE: [self.core[0]], FEATURE: [self.feature_v1[0]]}
    dev_series = dev_series if dev_series is not None else f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode()
    dev_artifacts = dev_artifacts if dev_artifacts is not None else files(self.core, self.feature_v1)
    return validate_transition(
      old_catalog=self.old_catalog, new_catalog=catalog_bytes(new_records),
      old_series=self.old_series, new_series=new_series,
      old_artifacts=self.old_artifacts, new_artifacts=new_artifacts,
      dev_catalog=catalog_bytes(dev_records), dev_series=dev_series,
      dev_artifacts=dev_artifacts,
      changed_files=changed if changed is not None else {
        "narupilot/patches/catalog.json", "narupilot/patches/stable.series",
        self.feature_v1[2], "README.md",
      }, approver=APPROVER, dev_ci_succeeded=ci, dev_ci_sha="d" * 40, dev_ci_run_id="42",
    )

  def is_experimental_sync(self, *, new_records: dict[str, list[dict]],
                           new_series: bytes | None = None,
                           new_artifacts: dict[str, bytes],
                           changed: set[str]) -> bool:
    dev_records = {CORE: [self.core[0]], FEATURE: [self.feature_v1[0], self.feature_v11[0]]}
    return is_dev_experimental_catalog_sync(
      old_catalog=self.old_catalog, new_catalog=catalog_bytes(new_records),
      old_series=self.old_series,
      new_series=new_series if new_series is not None else self.old_series,
      old_artifacts=self.old_artifacts, new_artifacts=new_artifacts,
      dev_catalog=catalog_bytes(dev_records),
      # 1.0.0 remains in the full dev catalog but is no longer selected.
      dev_series=f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode(),
      dev_artifacts=files(self.core, self.feature_v1, self.feature_v11), changed_files=changed,
    )

  def test_dev_only_experimental_catalog_artifact_sync_skips_stable_transition(self) -> None:
    changed = {
      "narupilot/patches/catalog.json",
      "narupilot/patches/versions/lane-monitoring/1.0.0.patch",
      "narupilot/patches/versions/lane-monitoring/1.1.0.patch",
      "README.md",
      "docs/patches/lane-monitoring.md",
      *self.SYNC_FIX_FILES,
    }
    self.assertEqual(EXPERIMENTAL_SYNC_OPERATIONAL_FIX_FILES, self.SYNC_FIX_FILES)
    self.assertTrue(self.is_experimental_sync(
      new_records={CORE: [self.core[0]], FEATURE: [self.feature_v1[0], self.feature_v11[0]]},
      new_artifacts={**self.old_artifacts,
                     self.feature_v1[2]: self.feature_v1[1],
                     self.feature_v11[2]: self.feature_v11[1]},
      changed=changed,
    ))

  def test_mixed_sync_does_not_skip_malicious_existing_stable_metadata_change(self) -> None:
    changed = {
      "narupilot/patches/catalog.json",
      "narupilot/patches/versions/lane-monitoring/1.0.0.patch",
      "narupilot/patches/versions/lane-monitoring/1.1.0.patch",
      "README.md",
      "docs/patches/lane-monitoring.md",
      *self.SYNC_FIX_FILES,
    }
    tampered_core = copy.deepcopy(self.core[0])
    tampered_core["approval"]["evidence"] = "changed approved evidence"
    self.assertFalse(self.is_experimental_sync(
      new_records={CORE: [tampered_core], FEATURE: [self.feature_v1[0], self.feature_v11[0]]},
      new_artifacts={**self.old_artifacts,
                     self.feature_v1[2]: self.feature_v1[1],
                     self.feature_v11[2]: self.feature_v11[1]},
      changed=changed,
    ))

  def test_stable_series_or_approval_projection_change_is_not_skipped(self) -> None:
    approved_catalog = {CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]}
    approved_series = f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode()
    changed = {
      "narupilot/patches/catalog.json", "narupilot/patches/stable.series",
      self.feature_v1[2], "README.md",
    }
    self.assertFalse(self.is_experimental_sync(
      new_records=approved_catalog,
      new_series=approved_series,
      new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
      changed=changed,
    ))
    refs = self.validate(
      new_records=approved_catalog,
      new_series=approved_series,
      new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
      changed=changed,
    )
    self.assertEqual(refs, [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])

    approved_but_unselected = {CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]}
    self.assertFalse(self.is_experimental_sync(
      new_records=approved_but_unselected,
      new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
      changed={"narupilot/patches/catalog.json", self.feature_v1[2]},
    ))

  def test_non_branding_patch_can_be_approved_from_exact_verified_dev_bytes(self) -> None:
    refs = self.validate(
      new_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]},
      new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
      new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
      changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2]},
    )
    self.assertEqual(refs, [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])

  def test_generated_readme_can_follow_stable_series_transition(self) -> None:
    refs = self.validate(
      new_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]},
      new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
      new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
      changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series",
               self.feature_v1[2], "README.md"},
    )
    self.assertEqual(refs, [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])

  def test_only_imported_patch_documentation_may_accompany_new_approval(self) -> None:
    paths = {"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2],
             "README.md", "docs/patches/README.md", f"docs/patches/{FEATURE}.md"}
    def validate(changed):
      return self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]}, changed=changed)
    self.assertEqual(validate(paths), [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])
    for extra in (f"docs/patches/{CORE}.md", "docs/operations.md", "docs/patches/unrelated.md"):
      with self.subTest(extra=extra), self.assertRaisesRegex(ApprovalError, "unauthorized"):
        validate(paths | {extra})

  def test_version_update_restore_upstream_independent_selection_and_removal(self) -> None:
    # v1.0.0 is approved first.
    approved_catalog = {CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]}
    approved_files = {**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]}
    approved_series = f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode()

    # A later dev CI selects exact v1.1.0 bytes; stable promotes it as a new immutable version.
    updated = version_record(FEATURE, "1.1.0", "approved", [f"{CORE}@1.0.0"])
    updated[0]["approval"].update({"dev_ci_sha": "d" * 40, "dev_ci_run_id": "42"})
    update_records = {CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]}
    self.old_catalog, self.old_series, self.old_artifacts = (
      catalog_bytes(approved_catalog), approved_series, approved_files
    )
    update_refs = self.validate(
      new_records=update_records,
      new_series=f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode(),
      new_artifacts={**approved_files, updated[2]: updated[1]},
      dev_records={CORE: [self.core[0]], FEATURE: [self.feature_v11[0]]},
      dev_series=f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode(),
      dev_artifacts=files(self.core, self.feature_v11),
      changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", updated[2]},
    )
    self.assertIn(f"{FEATURE}@1.1.0", update_refs)

    # Restoration is allowed once dev explicitly selects the previous approved version again.
    self.old_catalog = catalog_bytes(update_records)
    self.old_series = f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode()
    self.old_artifacts = {**approved_files, updated[2]: updated[1]}
    restored = self.validate(
      new_records=update_records,
      new_series=approved_series,
      new_artifacts=self.old_artifacts,
      dev_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]},
      dev_series=approved_series,
      dev_artifacts={**approved_files, self.feature_v11[2]: self.feature_v11[1]},
      changed={"narupilot/patches/stable.series"},
    )
    self.assertEqual(restored, [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])

    # A forward upstream movement is handled by the separate replay gate; it does not rewrite refs.
    upstream_advanced_stable = self.validate(
      new_records=update_records,
      new_series=approved_series,
      new_artifacts=self.old_artifacts,
      dev_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]},
      dev_series=approved_series,
      dev_artifacts={**approved_files, self.feature_v11[2]: self.feature_v11[1]},
      changed={"narupilot/patches/stable.series"},
    )
    self.assertEqual(upstream_advanced_stable, restored)

    # Removing the non-branding patch from stable leaves immutable catalog history intact.
    self.old_catalog = catalog_bytes(update_records)
    self.old_series = approved_series
    self.old_artifacts = {**approved_files, updated[2]: updated[1]}
    removed = self.validate(
      new_records=update_records,
      new_series=f"{CORE}@1.0.0\n".encode(),
      new_artifacts=self.old_artifacts,
      dev_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]},
      dev_series=approved_series,
      dev_artifacts={**approved_files, self.feature_v11[2]: self.feature_v11[1]},
      changed={"narupilot/patches/stable.series"},
    )
    self.assertEqual(removed, [f"{CORE}@1.0.0"])

  def test_rejects_missing_current_dev_ci_and_unapproved_dependency(self) -> None:
    with self.assertRaisesRegex(ApprovalError, "no successful trusted Linux CI"):
      self.validate(ci=False)

    new_feature = version_record(FEATURE, "1.0.0", "approved", ["missing-dependency@1.0.0"])
    new_feature[0]["approval"].update({"dev_ci_sha": "d" * 40, "dev_ci_run_id": "42"})
    with self.assertRaisesRegex(ApprovalError, "dependency"):
      self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [new_feature[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, new_feature[2]: new_feature[1]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", new_feature[2]},
      )

  def test_rejects_edited_existing_bytes_changed_actor_and_product_changes(self) -> None:
    changed_core = dict(self.core[0])
    changed_core["evidence"] = "tampered"
    with self.assertRaisesRegex(ApprovalError, "immutable patch version changed"):
      self.validate(
        new_records={CORE: [changed_core]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series"},
      )
    wrong_actor = version_record(FEATURE, "1.0.0", "approved", [f"{CORE}@1.0.0"], "someone-else")
    with self.assertRaisesRegex(ApprovalError, "PR author"):
      self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [wrong_actor[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2]},
      )
    with self.assertRaisesRegex(ApprovalError, "unauthorized files"):
      self.validate(changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", "openpilot/product.py"})
    with self.assertRaisesRegex(ApprovalError, "artifact changes"):
      self.validate(changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series",
                             self.feature_v1[2], "narupilot/patches/versions/orphan/9.9.9.patch"})

  def test_new_approval_pins_exact_successful_dev_sha_and_run(self) -> None:
    approval = self.approved_v1[0]["approval"]
    approval["dev_ci_sha"] = "e" * 40
    with self.assertRaisesRegex(ApprovalError, "pin the exact successful"):
      self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2]},
      )


class StableApprovalCliIntegrationTests(unittest.TestCase):
  """Run the real approval CLI from a clean Git environment and fixture repo."""

  def test_cli_replays_and_cleans_worktree_without_global_identity_or_lfs(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-stable-cli-") as temp_dir:
      temp = Path(temp_dir)
      repo = temp / "repo"
      repo.mkdir()

      def git(*args: str) -> str:
        env = os.environ.copy()
        env["GIT_LFS_SKIP_SMUDGE"] = "1"
        result = subprocess.run(["git", *args], cwd=repo, env=env, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        return result.stdout.strip()

      def write(name: str, content: str) -> None:
        path = repo / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")

      def commit(message: str) -> str:
        git("add", "-A")
        git("commit", "--quiet", "--no-gpg-sign", "-m", message)
        return git("rev-parse", "HEAD")

      git("init", "--quiet", "--initial-branch=upstream")
      git("config", "user.name", "Fixture author")
      git("config", "user.email", "fixture-author@example.invalid")
      write("product.txt", "mode=stock\nassist=stock\n")
      write(".gitattributes", "*.bin filter=lfs diff=lfs merge=lfs -text\n")
      write("asset.bin", "version https://git-lfs.github.com/spec/v1\noid sha256:" + "a" * 64 + "\nsize 1\n")
      upstream_sha = commit("isolated upstream baseline")

      git("switch", "--quiet", "-c", "patch-source")
      write("product.txt", "mode=stock\nassist=narupilot\n")
      source_patch_sha = commit("fixture product patch")
      patch = subprocess.run(
        ["git", "format-patch", "-1", "--binary", "--full-index", "--no-signature", "--stdout", source_patch_sha],
        cwd=repo, env={**os.environ, "GIT_LFS_SKIP_SMUDGE": "1"}, capture_output=True, check=True,
      ).stdout
      git("switch", "--quiet", "upstream")
      git("switch", "--quiet", "-c", "upstream-conflict")
      write("product.txt", "mode=stock\nassist=conflicting-upstream-change\n")
      conflict_sha = commit("upstream conflicts with fixture patch")
      git("switch", "--quiet", "upstream")

      patch_rel = "narupilot/patches/versions/example-feature/1.0.0.patch"
      patch_path = repo / patch_rel
      patch_path.parent.mkdir(parents=True, exist_ok=True)
      patch_path.write_bytes(patch)
      approval = {"status": "experimental"}
      record = {
        "version": "1.0.0",
        "file": "versions/example-feature/1.0.0.patch",
        "sha256": hashlib.sha256(patch).hexdigest(),
        "source_commit": source_patch_sha,
        "depends_on": [],
        "approval": approval,
      }
      catalog_path = repo / "narupilot/patches/catalog.json"
      catalog_path.parent.mkdir(parents=True, exist_ok=True)
      catalog_path.write_text(json.dumps({"schema_version": 1, "patches": [{"id": "example-feature", "versions": [record]}]}, sort_keys=True) + "\n", encoding="utf-8")
      write("narupilot/patches/dev.series", "example-feature@1.0.0\n")
      write("narupilot/patches/stable.series", "# no approved patches yet\n")
      write("narupilot/patches/operational-files.txt", "narupilot/patches/**\nscripts/narupilot/**\n")
      write("narupilot/patches/suppressed-upstream-workflows.json", '{"schema_version":1,"suppressed":[]}\n')

      tools = repo / "scripts/narupilot"
      tools.mkdir(parents=True, exist_ok=True)
      shutil.copy2(REPO_ROOT / "scripts/narupilot/stable_approval.py", tools / "stable_approval.py")
      patch_stack_source = (REPO_ROOT / "scripts/narupilot/patch_stack.py").read_text(encoding="utf-8")
      manifest_start = patch_stack_source.index("OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {")
      manifest_end = patch_stack_source.index("\n\n\nclass PatchStackError", manifest_start)
      patch_stack_source = patch_stack_source[:manifest_start] + "OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {}" + patch_stack_source[manifest_end:]
      (tools / "patch_stack.py").write_text(patch_stack_source, encoding="utf-8")

      git("switch", "--quiet", "-c", "main")
      base_sha = commit("stable approval base")

      git("switch", "--quiet", "-c", "dev")
      write("dev-ci-marker.txt", "successful exact dev CI fixture\n")
      dev_sha = commit("dev CI validated patch snapshot")

      git("switch", "--quiet", "main")
      approved = dict(record)
      approved["approval"] = {
        "status": "approved",
        "approved_by": "fixture-maintainer",
        "approved_at": "2026-12-09",
        "evidence": "isolated CLI end-to-end fixture",
        "dev_ci_sha": dev_sha,
        "dev_ci_run_id": "12345",
      }
      catalog_path.write_text(json.dumps({"schema_version": 1, "patches": [{"id": "example-feature", "versions": [approved]}]}, sort_keys=True) + "\n", encoding="utf-8")
      write("narupilot/patches/stable.series", "example-feature@1.0.0\n")
      head_sha = commit("approve fixture patch")

      # Remove the local identity used to construct the fixture commits. The
      # subprocess also has no system/global Git config, so replay must supply
      # its temporary committer identity explicitly.
      git("config", "--unset", "user.name")
      git("config", "--unset", "user.email")
      before = git("worktree", "list", "--porcelain")
      clean_home = temp / "home"
      clean_home.mkdir()
      empty_global_config = temp / "empty-gitconfig"
      empty_global_config.write_text("", encoding="utf-8")
      clean_env = {key: value for key, value in os.environ.items() if not key.startswith("GIT_")}
      clean_env.update({
        "HOME": str(clean_home),
        "GIT_CONFIG_NOSYSTEM": "1",
        "GIT_CONFIG_GLOBAL": str(empty_global_config),
        "GIT_LFS_SKIP_SMUDGE": "1",
        "GIT_TERMINAL_PROMPT": "0",
      })
      cli = subprocess.run(
        [sys.executable, str(tools / "stable_approval.py"), "--base", base_sha,
         "--head", head_sha, "--dev", dev_sha, "--approver", "fixture-maintainer",
         "--dev-ci-succeeded", "--dev-ci-run-id", "12345", "--upstream", upstream_sha],
        cwd=repo, env=clean_env, capture_output=True, text=True,
      )
      self.assertEqual(cli.returncode, 0, cli.stderr + cli.stdout)
      self.assertRegex(cli.stdout, r"stable approval transition valid: 1 selected refs; replay candidate [0-9a-f]{40}")
      after = git("worktree", "list", "--porcelain")
      self.assertEqual(after, before)
      self.assertNotIn("narupilot-stable-replay-", after)

      # The replay commit was created without user.name/email config. Verify
      # git am retained the patch's original author despite the synthetic
      # committer identity used only for candidate construction.
      candidate_sha = re.search(r"replay candidate ([0-9a-f]{40})", cli.stdout).group(1)
      author = git("show", "-s", "--format=%an <%ae>", candidate_sha)
      self.assertEqual(author, "Fixture author <fixture-author@example.invalid>")

      failed_replay = subprocess.run(
        [sys.executable, str(tools / "stable_approval.py"), "--base", base_sha,
         "--head", head_sha, "--dev", dev_sha, "--approver", "fixture-maintainer",
         "--dev-ci-succeeded", "--dev-ci-run-id", "12345", "--upstream", conflict_sha],
        cwd=repo, env=clean_env, capture_output=True, text=True,
      )
      self.assertNotEqual(failed_replay.returncode, 0)
      self.assertIn("stable patch replay failed", failed_replay.stderr)
      self.assertEqual(git("worktree", "list", "--porcelain"), before)


if __name__ == "__main__":
  unittest.main()
