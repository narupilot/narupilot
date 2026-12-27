from __future__ import annotations

import hashlib
import importlib.util
import json
import subprocess
import tempfile
import unittest
from pathlib import Path

MODULE_PATH = Path(__file__).resolve().parents[2] / "scripts" / "narupilot" / "patch_stack.py"
spec = importlib.util.spec_from_file_location("patch_stack", MODULE_PATH)
patch_stack = importlib.util.module_from_spec(spec)
assert spec.loader is not None
spec.loader.exec_module(patch_stack)


class PatchStackTests(unittest.TestCase):
  def setUp(self) -> None:
    self.temp = tempfile.TemporaryDirectory(prefix="narupilot-patch-test-")
    self.repo = Path(self.temp.name) / "repo"
    self.repo.mkdir()
    self.git("init", "-q", "-b", "main")
    self.git("config", "user.name", "Patch Test")
    self.git("config", "user.email", "patch-test@example.invalid")
    self.write("source.txt", "upstream\n")
    self.write(".github/workflows/inherited.yml", "name: upstream inherited workflow\n")
    self.write(".github/workflows/nested/reusable.yml", "name: upstream reusable workflow\n")
    self.git("add", "source.txt", ".github/workflows")
    self.git("commit", "-qm", "upstream baseline")
    self.base = self.git("rev-parse", "HEAD").stdout.decode().strip()

    self.write("README.md", "initial narupilot docs\n")
    self.write("AGENTS.md", "initial agent contract\n")
    self.write("docs/upstream-policy.md", "initial repository policy\n")
    self.git("add", "README.md")
    self.git("add", "AGENTS.md", "docs/upstream-policy.md")
    self.git("commit", "-qm", "core docs")
    self.core = self.git("rev-parse", "HEAD").stdout.decode().strip()

    self.write("feature.txt", "stable feature\n")
    self.git("add", "feature.txt")
    self.git("commit", "-qm", "feature stable version")
    self.stable_expected = self.git("rev-parse", "HEAD").stdout.decode().strip()
    self.stable_feature = self.stable_expected
    self.git("branch", "stable-channel", self.stable_expected)

    self.git("checkout", "-q", "-b", "dev-version", self.core)
    self.write("feature.txt", "experimental feature\n")
    self.git("add", "feature.txt")
    self.git("commit", "-qm", "feature experimental version")
    self.dev_expected = self.git("rev-parse", "HEAD").stdout.decode().strip()
    self.dev_feature = self.dev_expected

    self.patch_root = self.repo / "narupilot" / "patches"
    paths = {
      "core-docs": self.export_patch(self.core, self.base, "core-docs"),
      "feature": self.export_patch(self.stable_feature, self.core, "feature/1.0.0"),
      "feature-experimental": self.export_patch(self.dev_feature, self.core, "feature/1.1.0"),
    }
    core_doc_version = self.version("1.0.0", paths["core-docs"], self.core, [], "approved")
    catalog_entries = [
      {
        "id": "core-docs",
        "versions": [core_doc_version],
      },
      {
        "id": "feature",
        "versions": [
          self.version("1.0.0", paths["feature"], self.stable_feature, ["core-docs@1.0.0"], "approved"),
          self.version("1.1.0", paths["feature-experimental"], self.dev_feature, ["core-docs@1.0.0"], "experimental"),
        ],
      },
    ]
    (self.patch_root / "catalog.json").write_text(json.dumps({"schema_version": 1, "patches": catalog_entries}))
    (self.patch_root / "stable.series").write_text("core-docs@1.0.0\nfeature@1.0.0\n")
    (self.patch_root / "dev.series").write_text("core-docs@1.0.0\nfeature@1.1.0\n")
    (self.patch_root / "operational-files.txt").write_text(
      "narupilot/patches/**\nscripts/narupilot/**\ntests/narupilot/**\n"
      ".github/pull_request_template.md\n.github/workflows/narupilot-*.yml\n"
      ".github/workflows/inherited-disabled/**\n"
    )
    workflow_source = b"name: upstream inherited workflow\n"
    (self.patch_root / "suppressed-upstream-workflows.json").write_text(json.dumps({
      "schema_version": 1,
      "suppressed": [{
        "path": ".github/workflows/inherited.yml",
        "archive_path": ".github/workflows/inherited-disabled/inherited.yml",
        "sha256": hashlib.sha256(workflow_source).hexdigest(),
        "reviewed_by": "test reviewer",
        "reviewed_at": "2026-12-08",
        "reason": "test fixture of reviewed inherited workflow",
      }],
    }))
    self.git("checkout", "-q", "stable-channel")
    self.write("scripts/narupilot/meta.txt", "operational metadata\n")
    self.git("rm", "-q", ".github/workflows/inherited.yml")
    self.write(".github/workflows/inherited-disabled/inherited.yml", workflow_source.decode())
    self.git("add", "scripts/narupilot/meta.txt", ".github/workflows/inherited-disabled/inherited.yml")
    self.git("commit", "-qm", "stable operations")
    self.stable_expected = self.git("rev-parse", "HEAD").stdout.decode().strip()
    self.git("branch", "stable-expected", self.stable_expected)
    self.git("checkout", "-q", "dev-version")
    self.write("scripts/narupilot/meta.txt", "operational metadata\n")
    self.git("rm", "-q", ".github/workflows/inherited.yml")
    self.write(".github/workflows/inherited-disabled/inherited.yml", workflow_source.decode())
    self.git("add", "scripts/narupilot/meta.txt", ".github/workflows/inherited-disabled/inherited.yml")
    self.git("commit", "-qm", "dev operations")
    self.dev_expected = self.git("rev-parse", "HEAD").stdout.decode().strip()
    self.git("branch", "dev-expected", self.dev_expected)

    self.old = (patch_stack.ROOT, patch_stack.PATCH_ROOT, patch_stack.CATALOG,
                patch_stack.OPERATIONS, patch_stack.SUPPRESSED_WORKFLOWS, patch_stack.CHANNEL_SERIES.copy(),
                patch_stack.OPERATIONAL_MIGRATION_MANIFEST)
    patch_stack.ROOT = self.repo
    patch_stack.PATCH_ROOT = self.patch_root
    patch_stack.CATALOG = self.patch_root / "catalog.json"
    patch_stack.OPERATIONS = self.patch_root / "operational-files.txt"
    patch_stack.SUPPRESSED_WORKFLOWS = self.patch_root / "suppressed-upstream-workflows.json"
    patch_stack.CHANNEL_SERIES = {
      "dev": self.patch_root / "dev.series",
      "stable": self.patch_root / "stable.series",
    }
    core_ref = "core-docs@1.0.0"
    core_digest = core_doc_version["sha256"]
    patch_stack.OPERATIONAL_MIGRATION_MANIFEST = {
      path: {core_ref: core_digest}
      for path in ("AGENTS.md", "README.md", "docs/upstream-policy.md")
    }

  def tearDown(self) -> None:
    (patch_stack.ROOT, patch_stack.PATCH_ROOT, patch_stack.CATALOG,
     patch_stack.OPERATIONS, patch_stack.SUPPRESSED_WORKFLOWS, patch_stack.CHANNEL_SERIES,
     patch_stack.OPERATIONAL_MIGRATION_MANIFEST) = self.old
    self.temp.cleanup()

  def git(self, *args: str) -> subprocess.CompletedProcess[bytes]:
    return subprocess.run(["git", *args], cwd=self.repo, check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)

  def write(self, name: str, content: str) -> None:
    path = self.repo / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content)

  def export_patch(self, commit: str, base: str, name: str) -> str:
    rel = Path("versions") / name / "1.0.0.patch"
    if name == "feature/1.1.0":
      rel = Path("versions/feature/1.1.0.patch")
    elif name == "feature/1.2.0":
      rel = Path("versions/feature/1.2.0.patch")
    path = self.repo / "narupilot" / "patches" / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    data = subprocess.check_output(
      ["git", "format-patch", "--no-stat", "--no-signature", "-1", commit, "--stdout"], cwd=self.repo
    )
    path.write_bytes(data)
    return rel.as_posix()

  def version(self, number: str, relfile: str, source_commit: str, deps: list[str], status: str) -> dict:
    patch = self.repo / "narupilot" / "patches" / relfile
    return {
      "version": number,
      "file": relfile,
      "sha256": hashlib.sha256(patch.read_bytes()).hexdigest(),
      "source_commit": source_commit,
      "depends_on": deps,
      "approval": {"status": status, "approved_by": "test", "approved_at": "2026-12-08", "evidence": "test approval"},
    }

  def test_stable_uses_only_approved_version_while_dev_uses_newer_experimental(self) -> None:
    self.assertEqual(patch_stack.validate("stable"), ["core-docs@1.0.0", "feature@1.0.0"])
    self.assertEqual(patch_stack.validate("dev"), ["core-docs@1.0.0", "feature@1.1.0"])
    stable_series_before = (self.patch_root / "stable.series").read_bytes()
    patch_stack.verify("stable", self.base, "stable-expected")
    patch_stack.verify("dev", self.base, "dev-expected")
    self.assertEqual((self.patch_root / "stable.series").read_bytes(), stable_series_before)

  def add_followup(self, dependencies: list[str]) -> str:
    # The fixture's current dev commit includes the selected feature.
    self.git("checkout", "-q", "--detach", self.dev_expected)
    self.write("feature.txt", "experimental feature with followup\n")
    self.git("add", "feature.txt")
    self.git("commit", "-qm", "followup")
    commit = self.git("rev-parse", "HEAD").stdout.decode().strip()
    relfile = self.export_patch(commit, self.dev_expected, "followup")
    catalog_path = self.patch_root / "catalog.json"
    catalog = json.loads(catalog_path.read_text())
    catalog["patches"].append({
      "id": "followup",
      "versions": [self.version("1.0.0", relfile, commit, dependencies, "approved")],
    })
    catalog_path.write_text(json.dumps(catalog))
    with (self.patch_root / "dev.series").open("a") as series:
      series.write("followup@1.0.0\n")
    return commit

  def test_dependency_audit_replays_transitive_dependencies_and_removals(self) -> None:
    expected = self.add_followup(["feature@1.1.0"])
    before = self.git("status", "--porcelain").stdout
    patch_stack.verify("dev", self.base, expected, check_dependencies=True)
    self.assertEqual(self.git("status", "--porcelain").stdout, before)
    self.assertEqual(patch_stack.main([
      "verify", "--channel", "dev", "--base", self.base, "--expected", expected, "--check-dependencies",
    ]), 0)

  def test_dependency_audit_detects_undeclared_prerequisite(self) -> None:
    expected = self.add_followup([])
    # The canonical sequence still applies and matches the expected tree.
    patch_stack.verify("dev", self.base, expected)
    with self.assertRaisesRegex(patch_stack.PatchStackError, r"의존성 검사 실패.*followup@1\.0\.0"):
      patch_stack.verify("dev", self.base, expected, check_dependencies=True)

  def test_dependency_audit_detects_cancelled_executable_bit(self) -> None:
    # Two independent features cancel each other's accidental chmod. Plain git
    # am still applies the second change on its own, omitting the mode delta.
    self.git("checkout", "-q", "--detach", self.dev_expected)
    catalog = json.loads((self.patch_root / "catalog.json").read_text())
    for name, mode in (("first", "+x"), ("second", "-x")):
      self.write(name + ".txt", name + "\n")
      self.git("add", name + ".txt")
      self.git("update-index", "--chmod=" + mode, "source.txt")
      self.git("commit", "-qm", name)
      expected = self.git("rev-parse", "HEAD").stdout.decode().strip()
      relfile = self.export_patch(expected, "HEAD^", name)
      catalog["patches"].append({
        "id": name,
        "versions": [self.version("1.0.0", relfile, expected, [], "experimental")],
      })
      with (self.patch_root / "dev.series").open("a") as series:
        series.write(f"{name}@1.0.0\n")
    (self.patch_root / "catalog.json").write_text(json.dumps(catalog))
    patch_stack.verify("dev", self.base, expected)
    with self.assertRaisesRegex(patch_stack.PatchStackError, "second@1.0.0.*파일 모드 불일치.*source.txt"):
      patch_stack.verify("dev", self.base, expected, check_dependencies=True)

  def test_dependency_audit_runs_after_tree_verification(self) -> None:
    self.add_followup([])
    with self.assertRaisesRegex(patch_stack.PatchStackError, "제품 트리와 다릅니다"):
      patch_stack.verify("dev", self.base, "dev-expected", check_dependencies=True)

  def test_stable_rejects_experimental_version(self) -> None:
    (self.patch_root / "stable.series").write_text("core-docs@1.0.0\nfeature@1.1.0\n")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "승인된 패치만"):
      patch_stack.validate("stable")

  def test_hash_tampering_is_rejected(self) -> None:
    patch = self.patch_root / "versions" / "feature" / "1.0.0" / "1.0.0.patch"
    patch.write_bytes(patch.read_bytes() + b"# tampered\n")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "해시 불일치"):
      patch_stack.validate("stable")

  def test_rejected_version_is_blocked_even_on_dev(self) -> None:
    catalog = json.loads((self.patch_root / "catalog.json").read_text())
    catalog["patches"][1]["versions"][1]["approval"]["status"] = "rejected"
    (self.patch_root / "catalog.json").write_text(json.dumps(catalog))
    with self.assertRaisesRegex(patch_stack.PatchStackError, "거부된 패치"):
      patch_stack.validate("dev")

  def test_dependency_must_precede_dependent_patch(self) -> None:
    (self.patch_root / "dev.series").write_text("feature@1.1.0\ncore-docs@1.0.0\n")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "의존성"):
      patch_stack.validate("dev")

  def test_duplicate_and_omitted_catalog_artifacts_fail(self) -> None:
    (self.patch_root / "dev.series").write_text("core-docs@1.0.0\ncore-docs@1.0.0\n")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "중복"):
      patch_stack.validate("dev")
    (self.patch_root / "dev.series").write_text("core-docs@1.0.0\nfeature@1.1.0\n")
    (self.patch_root / "untracked.patch").write_text("untracked")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "등록되지 않은"):
      patch_stack.validate("dev")

  def test_stable_roadmap_is_operational_only_at_the_repository_root(self) -> None:
    self.git("checkout", "-q", "stable-expected")
    self.write("ROADMAP.md", "Project tasks\n")
    self.git("add", "ROADMAP.md")
    self.git("commit", "-qm", "edit roadmap")
    patch_stack.verify("stable", self.base, "HEAD")
    self.write("src/ROADMAP.md", "unexpected product file\n")
    self.git("add", "src/ROADMAP.md")
    self.git("commit", "-qm", "change product")
    with self.assertRaises(patch_stack.PatchStackError):
      patch_stack.verify("stable", self.base, "HEAD")

  def test_exact_suppression_allows_archived_copy(self) -> None:
    patch_stack.verify("stable", self.base, "stable-expected")

  def test_migrated_docs_are_filtered_but_only_exact_legacy_patch_is_allowed(self) -> None:
    self.assertEqual(patch_stack.validate("stable"), ["core-docs@1.0.0", "feature@1.0.0"])
    self.assertEqual(patch_stack.validate("dev"), ["core-docs@1.0.0", "feature@1.1.0"])
    # The docs exist in the channel tree but are excluded from the generated
    # product comparison while the exact immutable legacy artifact remains.
    patch_stack.verify("stable", self.base, "stable-expected")
    self.assertTrue({"AGENTS.md", "README.md", "docs/upstream-policy.md"}.issubset(patch_stack._read_patterns()))

    self.git("checkout", "-q", "-b", "new-feature-version-doc-change", self.core)
    self.write("README.md", "changed by a new unregistered patch\n")
    self.git("add", "README.md")
    self.git("commit", "-qm", "new feature version changes operational docs")
    commit = self.git("rev-parse", "HEAD").stdout.decode().strip()
    relpath = self.export_patch(commit, self.core, "feature/1.2.0")
    catalog_path = self.patch_root / "catalog.json"
    catalog = json.loads(catalog_path.read_text())
    catalog["patches"][1]["versions"].append(
      self.version("1.2.0", relpath, commit, ["core-docs@1.0.0"], "experimental")
    )
    catalog_path.write_text(json.dumps(catalog))
    (self.patch_root / "dev.series").write_text(
      "core-docs@1.0.0\nfeature@1.2.0\n"
    )
    with self.assertRaisesRegex(patch_stack.PatchStackError, "허용된 불변 migration 패치가 아닙니다"):
      patch_stack.validate("dev")

  def test_migration_manifest_sha_must_match_catalog_and_artifact(self) -> None:
    path = "README.md"
    original = patch_stack.OPERATIONAL_MIGRATION_MANIFEST[path]
    patch_stack.OPERATIONAL_MIGRATION_MANIFEST[path] = {"core-docs@1.0.0": "0" * 64}
    try:
      with self.assertRaisesRegex(patch_stack.PatchStackError, "SHA가 카탈로그와 다릅니다"):
        patch_stack.validate("stable")
    finally:
      patch_stack.OPERATIONAL_MIGRATION_MANIFEST[path] = original

  def test_sanitize_validates_requested_channel_only(self) -> None:
    (self.patch_root / "stable.series").write_text("missing@9.9.9\\n")
    self.git("checkout", "-q", self.base)
    result = patch_stack.main(["sanitize", "--channel", "dev", "--root", str(self.repo)])
    self.assertEqual(result, 0)
    self.assertFalse((self.repo / ".github/workflows/inherited.yml").exists())

  def test_sanitize_removes_reintroduced_reviewed_workflow_idempotently(self) -> None:
    self.git("checkout", "-q", self.base)
    source = self.repo / ".github/workflows/inherited.yml"
    self.assertTrue(source.is_file())
    suppressed = patch_stack._read_suppressed_workflows()
    patch_stack.sanitize_worktree(self.repo, suppressed)
    self.assertFalse(source.exists())
    patch_stack.sanitize_worktree(self.repo, suppressed)
    tracked = subprocess.run(
      ["git", "ls-files", "--error-unmatch", ".github/workflows/inherited.yml"],
      cwd=self.repo,
      stdout=subprocess.PIPE,
      stderr=subprocess.PIPE,
    )
    self.assertNotEqual(tracked.returncode, 0)

  def test_unlisted_top_level_upstream_workflow_fails_closed(self) -> None:
    manifest = self.patch_root / "suppressed-upstream-workflows.json"
    manifest.write_text(json.dumps({"schema_version": 1, "suppressed": []}))
    with self.assertRaisesRegex(patch_stack.PatchStackError, "검토되지 않은 upstream top-level workflow"):
      patch_stack.verify("stable", self.base, "stable-expected")

  def test_suppression_source_must_be_an_exact_path(self) -> None:
    manifest = self.patch_root / "suppressed-upstream-workflows.json"
    value = json.loads(manifest.read_text())
    value["suppressed"][0]["path"] = ".github/workflows/*.yml"
    manifest.write_text(json.dumps(value))
    with self.assertRaisesRegex(patch_stack.PatchStackError, "정확한 top-level workflow"):
      patch_stack.validate("stable")

  def test_suppression_archive_must_be_directly_under_disabled_directory(self) -> None:
    manifest = self.patch_root / "suppressed-upstream-workflows.json"
    value = json.loads(manifest.read_text())
    value["suppressed"][0]["archive_path"] = ".github/workflows/inherited-disabled/nested/inherited.yml"
    manifest.write_text(json.dumps(value))
    with self.assertRaisesRegex(patch_stack.PatchStackError, "보관 경로"):
      patch_stack.validate("stable")

  def test_broad_operation_glob_cannot_hide_unreviewed_nested_workflow(self) -> None:
    operations = self.patch_root / "operational-files.txt"
    operations.write_text(operations.read_text() + ".github/workflows/**\n")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "검토되지 않은 upstream 경로"):
      patch_stack.verify("stable", self.base, "stable-expected")

  def test_archived_copy_must_match_reviewed_digest(self) -> None:
    archive = self.repo / ".github/workflows/inherited-disabled/inherited.yml"
    archive.write_text("changed archive\n")
    self.git("add", str(archive.relative_to(self.repo)))
    self.git("commit", "-qm", "tamper archived workflow")
    with self.assertRaisesRegex(patch_stack.PatchStackError, "보관된 upstream workflow 내용"):
      patch_stack.verify("stable", self.base, "HEAD")


if __name__ == "__main__":
  unittest.main()
