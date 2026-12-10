from __future__ import annotations

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts" / "narupilot"))
from change_scope import is_operational_path, product_change  # noqa: E402


class ChangeScopeTests(unittest.TestCase):
  def test_docs_and_automation_changes_do_not_require_product_build(self) -> None:
    paths = [
      "README.md",
      "AGENTS.md",
      "docs/patches/0001-branding.md",
      "scripts/narupilot/patch_docs.py",
      "tests/narupilot/test_patch_docs.py",
      ".github/workflows/narupilot-dev-ci.yml",
    ]
    self.assertFalse(product_change(paths))

  def test_product_patch_and_filter_changes_require_product_build(self) -> None:
    self.assertTrue(product_change(["narupilot/patches/versions/example/1.0.0.patch"]))
    self.assertTrue(product_change(["narupilot/patches/operational-files.txt"]))
    self.assertTrue(product_change(["openpilot/selfdrive/ui/mici/layouts/home.py"]))

  def test_unknown_or_empty_scope_fails_closed(self) -> None:
    self.assertTrue(product_change([]))
    self.assertTrue(product_change([".github/workflows/unreviewed.yml"]))
    self.assertTrue(product_change(["LICENSE"]))

  def test_paths_are_classified_by_explicit_allowlist(self) -> None:
    self.assertTrue(is_operational_path("docs/patches/README.md"))
    self.assertFalse(is_operational_path("narupilot/patches/operational-files.txt"))


if __name__ == "__main__":
  unittest.main()
