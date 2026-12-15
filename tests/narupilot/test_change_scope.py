from __future__ import annotations

import sys
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts" / "narupilot"))
from change_scope import (  # noqa: E402
  classify_path,
  classify_scope,
  docs_patch_ownership_only,
  is_operational_path,
  product_change,
)


class ChangeScopeTests(unittest.TestCase):
  def test_channel_build_inputs(self):
    for path, category, target in (
      ("openpilot/sunnypilot/ui/mici/settings.py", "ui", "ui-render"),
      ("openpilot/sunnypilot/selfdrive/controls/vehicle.py", "safety", "vehicle-safety"),
      ("openpilot/sunnypilot/selfdrive/modeld/consumer.py", "model", "model-inference"),
      ("openpilot/models/driving.onnx", "model", "model-inference"),
      ("openpilot/common/hardware/comma/agnos.json", "build-automation", "agnos-system"),
      ("openpilot/common/SConscript", "build-automation", "ci-and-build"),
      ("openpilot/common/util.cc", "native", "native-code"),
    ):
      with self.subTest(path=path):
        categories, targets, render = classify_path(path)
        self.assertTrue(product_change([path]))
        self.assertIn(category, categories)
        self.assertIn(target, targets)
        if category in {"ui", "build-automation"}:
          self.assertTrue(render)

  def setUp(self) -> None:
    self.temp_dir = tempfile.TemporaryDirectory()
    self.repo = Path(self.temp_dir.name)
    self.git("init", "-q")
    self.git("config", "user.name", "Scope Test")
    self.git("config", "user.email", "scope@example.invalid")
    self.write("narupilot/patches/dev.series", "0001-branding@1.0.0\n")
    self.write("narupilot/deployment/staging-baseline.json", '{"source_sha":"base"}\n')
    self.git("add", ".")
    self.git("commit", "-qm", "base")
    self.base = self.git("rev-parse", "HEAD")

  def tearDown(self) -> None:
    self.temp_dir.cleanup()

  def git(self, *args: str) -> str:
    return subprocess.run(
      ["git", *args], cwd=self.repo, check=True, text=True, capture_output=True,
    ).stdout.strip()

  def write(self, path: str, content: str) -> None:
    target = self.repo / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(content, encoding="utf-8")

  def scope_for_change(self, path: str, content: str):
    self.git("checkout", "-q", self.base)
    self.write(path, content)
    self.git("add", path)
    self.git("commit", "-qm", f"change {path}")
    head = self.git("rev-parse", "HEAD")
    return classify_scope(self.base, head, str(self.repo))

  def test_real_native_python_ui_model_and_upstream_diffs(self) -> None:
    native = self.scope_for_change("openpilot/selfdrive/controls/lib/example.cc", "int f() { return 1; }\n")
    self.assertEqual(native.categories, ("safety", "native"))
    self.assertEqual(native.affected_targets, ("native-code", "vehicle-safety"))
    self.assertFalse(native.render_required)

    python = self.scope_for_change("openpilot/common/example.py", "VALUE = 1\n")
    self.assertEqual(python.categories, ("python",))
    self.assertEqual(python.affected_targets, ("python-source",))

    ui = self.scope_for_change("openpilot/selfdrive/ui/mici/layouts/example.py", "VALUE = 1\n")
    self.assertEqual(ui.categories, ("ui", "python"))
    self.assertEqual(ui.affected_targets, ("mici-ui", "python-source"))
    self.assertTrue(ui.render_required)

    model = self.scope_for_change("openpilot/selfdrive/modeld/example.py", "VALUE = 1\n")
    self.assertEqual(model.categories, ("python", "model"))
    self.assertEqual(model.affected_targets, ("model-inference", "python-source"))

    upstream = self.scope_for_change(
      "narupilot/deployment/staging-baseline.json", '{"source_sha":"next"}\n',
    )
    self.assertEqual(upstream.categories, ("metadata",))
    self.assertEqual(upstream.affected_targets, ("upstream-baseline",))
    self.assertTrue(upstream.product_change)

  def test_real_asset_and_branding_selection_diffs_require_render(self) -> None:
    asset = self.scope_for_change("openpilot/selfdrive/ui/assets/logo.svg", "<svg/>\n")
    self.assertIn("ui", asset.categories)
    self.assertTrue(asset.render_required)

    branding = self.scope_for_change(
      "narupilot/patches/dev.series", "0001-branding@1.1.0\n",
    )
    self.assertEqual(branding.affected_targets, ("branding-ui", "patch-catalog"))
    self.assertIn("ui", branding.categories)
    self.assertTrue(branding.render_required)

  def test_real_documentation_exception_and_unknown_path(self) -> None:
    docs = self.scope_for_change("docs/operations.md", "updated\n")
    self.assertFalse(docs.product_change)
    self.assertEqual(docs.affected_targets, ("documentation",))
    self.assertFalse(docs.render_required)

    unknown = self.scope_for_change("new-root/something.bin", "unknown\n")
    self.assertTrue(unknown.product_change)
    self.assertEqual(unknown.categories, ("unknown",))
    self.assertEqual(unknown.affected_targets, ("unknown:new-root/something.bin",))
    self.assertTrue(unknown.render_required)

  def test_real_metadata_diff_and_empty_diff_fail_closed(self) -> None:
    metadata = self.scope_for_change("narupilot/patches/catalog.json", "{}\n")
    self.assertEqual(metadata.categories, ("metadata",))
    self.assertEqual(metadata.affected_targets, ("patch-catalog",))

    empty = classify_scope(self.base, self.base, str(self.repo))
    self.assertTrue(empty.product_change)
    self.assertEqual(empty.categories, ("unknown",))
    self.assertTrue(empty.render_required)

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
