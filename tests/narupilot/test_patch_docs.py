from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts" / "narupilot"))
from patch_docs import END, START, render_catalog_block, render_readme, validate  # noqa: E402


class PatchDocumentationTests(unittest.TestCase):
  def copy_fixture(self) -> tuple[tempfile.TemporaryDirectory, Path]:
    temporary = tempfile.TemporaryDirectory()
    root = Path(temporary.name)
    for relative in ("README.md", "AGENTS.md", "LICENSE", "docs/patches", "docs/patch-development.md", "docs/upstream-policy.md", "docs/operations.md", "narupilot/patches"):
      source = ROOT / relative
      target = root / relative
      if source.is_dir():
        shutil.copytree(source, target)
      else:
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
    return temporary, root

  def test_repository_patch_documentation_matches_catalog_and_series(self) -> None:
    self.assertEqual(
      validate(
        ROOT,
        os.environ.get("NARUPILOT_STABLE_REF"),
        os.environ.get("NARUPILOT_DEV_REF"),
      ),
      [],
    )

  def test_render_rebuilds_readme_from_branch_series(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    path = root / "README.md"
    content = path.read_text(encoding="utf-8")
    start = content.index(START)
    end = content.index(END, start)
    path.write_text(content[:start] + START + "\\n\\nold table\\n\\n" + content[end:], encoding="utf-8")
    render_readme(root)
    self.assertEqual(validate(root), [])

  def test_readme_uses_each_channels_exact_branch_series(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    subprocess.run(["git", "init", "--quiet"], cwd=root, check=True)
    (root / "narupilot/patches/stable.series").write_text("0001-branding@1.0.0" + chr(10), encoding="utf-8")
    subprocess.run(["git", "config", "user.name", "narupilot test"], cwd=root, check=True)
    subprocess.run(["git", "config", "user.email", "narupilot-test@example.invalid"], cwd=root, check=True)
    subprocess.run(["git", "add", "."], cwd=root, check=True)
    subprocess.run(["git", "commit", "-qm", "fixture base"], cwd=root, check=True)
    subprocess.run(["git", "branch", "stable-fixture"], cwd=root, check=True)
    series = root / "narupilot/patches/dev.series"
    series.write_text(series.read_text().replace("0001-branding@1.0.0" + chr(10), ""), encoding="utf-8")
    subprocess.run(["git", "add", str(series.relative_to(root))], cwd=root, check=True)
    subprocess.run(["git", "commit", "-qm", "dev selection"], cwd=root, check=True)
    block = render_catalog_block(root, "stable-fixture", "HEAD")
    row = next(line for line in block.splitlines() if "`0001-branding`" in line)
    self.assertIn("| [1.0.0](docs/patches/0001-branding.md#version-1-0-0) | — |", row)

  def test_missing_version_section_is_reported(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    path = root / "docs/patches/0001-branding.md"
    path.write_text(path.read_text().replace("## 버전 1.0.0", "## 버전 9.9.9", 1), encoding="utf-8")
    self.assertTrue(any("version mismatch" in error for error in validate(root)))

  def test_stale_readme_selection_is_reported(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    path = root / "README.md"
    content = path.read_text()
    start = content.index("<!-- narupilot-patch-catalog:start -->")
    end = content.index("<!-- narupilot-patch-catalog:end -->", start)
    path.write_text(content[:start] + START + "\n\nold table\n\n" + content[end:], encoding="utf-8")
    errors = validate(root)
    self.assertTrue(any("README.md patch catalog is stale" in error for error in errors), repr(errors))

  def test_catalog_patch_bytes_must_match_recorded_hash(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    patch = root / "narupilot/patches/versions/0001-branding/1.0.0.patch"
    patch.write_bytes(patch.read_bytes() + b"\\n")
    errors = validate(root)
    self.assertTrue(any("patch file SHA-256 differs from catalog" in error for error in errors), repr(errors))

  def test_patch_index_cannot_omit_catalog_id(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    path = root / "docs/patches/README.md"
    content = path.read_text()
    content = content.replace("- [0001-branding — narupilot UI 워드마크](0001-branding.md)" + chr(10), "", 1)
    path.write_text(content, encoding="utf-8")
    errors = validate(root)
    self.assertTrue(any("patch ID links differ from catalog" in error for error in errors), repr(errors))

  def test_broken_local_patch_link_is_reported(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    path = root / "docs/patches/0001-branding.md"
    content = path.read_text().replace("../../narupilot/patches/versions/0001-branding/1.0.0.patch", "../../narupilot/patches/versions/0001-branding/missing.patch")
    path.write_text(content, encoding="utf-8")
    errors = validate(root)
    self.assertTrue(any("patch file link differs from catalog" in error for error in errors), repr(errors))
    self.assertTrue(any("broken link" in error for error in errors), repr(errors))


if __name__ == "__main__":
  unittest.main()
