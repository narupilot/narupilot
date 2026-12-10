from __future__ import annotations

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts" / "narupilot"))
from change_scope import docs_patch_ownership_only, is_operational_path, product_change  # noqa: E402


class ChangeScopeTests(unittest.TestCase):
  def test_only_documentation_and_documentation_tools_skip_product_build(self) -> None:
    paths = [
      "README.md",
      "AGENTS.md",
      "docs/patches/0001-branding.md",
      "scripts/narupilot/patch_docs.py",
      "tests/narupilot/test_patch_docs.py",
    ]
    self.assertFalse(product_change(paths))

  def test_core_automation_verification_safety_and_mixed_changes_require_product_build(self) -> None:
    paths = [
      "scripts/narupilot/patch_stack.py",
      "scripts/narupilot/change_scope.py",
      "tests/narupilot/test_staging_pipeline.py",
      "tests/narupilot/test_change_scope.py",
      ".github/workflows/narupilot-dev-ci.yml",
      ".github/workflows/narupilot-rebuild.yml",
      "openpilot/selfdrive/controls/lib/drive_helpers.py",
      "README.md",
    ]
    for path in paths:
      with self.subTest(path=path):
        self.assertTrue(product_change([path]))
    self.assertTrue(product_change(["docs/patches/0001-branding.md", "scripts/narupilot/patch_stack.py"]))

  def test_product_patch_and_filter_changes_require_product_build(self) -> None:
    self.assertTrue(product_change(["narupilot/patches/versions/example/1.0.0.patch"]))
    self.assertTrue(product_change(["narupilot/patches/operational-files.txt"]))
    self.assertTrue(product_change(["openpilot/selfdrive/ui/mici/layouts/home.py"]))

  def test_unknown_or_empty_scope_fails_closed(self) -> None:
    self.assertTrue(product_change([]))
    self.assertTrue(product_change([".github/workflows/unreviewed.yml"]))
    self.assertTrue(product_change(["LICENSE"]))

  def test_adding_only_docs_ownership_glob_skips_product_build(self) -> None:
    diff = """diff --git a/narupilot/patches/operational-files.txt b/narupilot/patches/operational-files.txt
index 1111111..2222222 100644
--- a/narupilot/patches/operational-files.txt
+++ b/narupilot/patches/operational-files.txt
@@ -7,0 +8 @@
+docs/patches/**
"""
    self.assertTrue(docs_patch_ownership_only(diff))
    self.assertFalse(product_change(["narupilot/patches/operational-files.txt"], diff))

  def test_other_operational_filter_edits_remain_product_affecting(self) -> None:
    changed_filter = """@@ -7 +7 @@
-docs/operations.md
+docs/**
"""
    self.assertFalse(docs_patch_ownership_only(changed_filter))
    self.assertTrue(product_change(["narupilot/patches/operational-files.txt"], changed_filter))
    self.assertTrue(product_change(["narupilot/patches/operational-files.txt"], None))

  def test_paths_are_classified_by_explicit_allowlist(self) -> None:
    self.assertTrue(is_operational_path("docs/patches/README.md"))
    self.assertFalse(is_operational_path("narupilot/patches/operational-files.txt"))


if __name__ == "__main__":
  unittest.main()
