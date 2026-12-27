from __future__ import annotations

import copy
import json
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

  def run_git(self, root: Path, *args: str) -> str:
    result = subprocess.run(["git", *args], cwd=root, check=True, text=True, capture_output=True)
    return result.stdout

  def write_catalog(self, root: Path, catalog: dict) -> None:
    (root / "narupilot/patches/catalog.json").write_text(
      json.dumps(catalog, indent=2) + chr(10), encoding="utf-8"
    )

  def initialize_channel_history(self, root: Path) -> None:
    (root / "narupilot/patches/stable.series").write_text(
      "0001-branding@1.0.0" + chr(10), encoding="utf-8"
    )
    # Start each fixture from the historical branding selection even if the
    # real development catalog has already advanced.
    dev_series = root / "narupilot/patches/dev.series"
    lines = dev_series.read_text(encoding="utf-8").splitlines()
    dev_series.write_text("\n".join("0001-branding@1.0.0" if line.startswith("0001-branding@") else line
                                    for line in lines) + "\n", encoding="utf-8")
    self.run_git(root, "init", "--quiet")
    self.run_git(root, "config", "user.name", "narupilot fixture")
    self.run_git(root, "config", "user.email", "narupilot-fixture@example.invalid")
    self.run_git(root, "add", ".")
    self.run_git(root, "commit", "-qm", "fixture base")
    self.run_git(root, "branch", "-M", "main-fixture")
    self.run_git(root, "switch", "-c", "dev-fixture")

  def write_fixture_spec(self, root: Path, patch_id: str, version: dict, name: str, summary: str) -> None:
    tick = chr(96)
    doc = (
      "<!-- patch-doc\n"
      f"id: {patch_id}\n"
      "category: product\n"
      f"name: {name}\n"
      f"summary: {summary}\n"
      "-->\n"
      "## 개발 목적\nFixture 문서화 검증.\n\n"
      "## 작동 원리\n격리 저장소에서 카탈로그 연결을 검증합니다.\n\n"
      "## 변경 범위\n제품 트리는 변경하지 않는 테스트 fixture입니다.\n\n"
      f"<a id=\"version-{version['version'].replace('.', '-')}\"></a>\n"
      f"## 버전 {version['version']}\n"
      "### 변경 사항\nFixture 변경.\n\n"
      "### 의존성\n없음\n\n"
      "### 안전 영향\n실제 제품이나 차량 제어에 영향이 없습니다.\n\n"
      "### 검증 결과\n격리 README 생성 테스트.\n\n"
      "### 실제 패치 파일\n"
      f"[{Path(version['file']).name}](../../narupilot/patches/{version['file']})\n\n"
      f"SHA-256: {tick}{version['sha256']}{tick}\n\n"
      f"원본 커밋: {tick}{version['source_commit']}{tick}\n"
    )
    (root / "docs/patches" / f"{patch_id}.md").write_text(doc, encoding="utf-8")

  def add_dev_only_patch(self, root: Path) -> None:
    catalog_path = root / "narupilot/patches/catalog.json"
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    template = catalog["patches"][0]
    template_version = template["versions"][0]
    patch_id = "test-channel-only"
    version = copy.deepcopy(template_version)
    source = root / "narupilot/patches" / template_version["file"]
    version.update({
      "version": "1.0.0",
      "file": f"versions/{patch_id}/1.0.0.patch",
      "depends_on": [],
    })
    target = root / "narupilot/patches" / version["file"]
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(source.read_bytes())
    entry = copy.deepcopy(template)
    entry.update({"id": patch_id, "versions": [version]})
    catalog["patches"].append(entry)
    self.write_catalog(root, catalog)
    self.write_fixture_spec(root, patch_id, version, "Test channel patch", "Fixture for channel catalog union.")
    index = root / "docs/patches/README.md"
    index.write_text(
      index.read_text(encoding="utf-8").replace(
        "## 제품 패치\n",
        "## 제품 패치\n\n- [test-channel-only — Test channel patch](test-channel-only.md)\n",
        1,
      ),
      encoding="utf-8",
    )
    series = root / "narupilot/patches/dev.series"
    existing = series.read_text(encoding="utf-8").rstrip()
    series.write_text(existing + chr(10) + f"{patch_id}@1.0.0" + chr(10), encoding="utf-8")
    self.run_git(root, "add", ".")
    self.run_git(root, "commit", "-qm", "register dev-only fixture patch")

  def update_dev_version(self, root: Path) -> str:
    catalog_path = root / "narupilot/patches/catalog.json"
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    entry = next(item for item in catalog["patches"] if item["id"] == "0001-branding")
    previous = next(item for item in entry["versions"] if item["version"] == "1.0.0")
    updated = copy.deepcopy(previous)
    versions = {item["version"] for item in entry["versions"]}
    minor = 1
    while f"1.{minor}.0" in versions:
      minor += 1
    version = f"1.{minor}.0"
    anchor = version.replace(".", "-")
    updated.update({"version": version, "file": f"versions/0001-branding/{version}.patch"})
    source = root / "narupilot/patches" / previous["file"]
    target = root / "narupilot/patches" / updated["file"]
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(source.read_bytes())
    entry["versions"].append(updated)
    self.write_catalog(root, catalog)
    detail = root / "docs/patches/0001-branding.md"
    tick = chr(96)
    detail.write_text(
      detail.read_text(encoding="utf-8")
      + chr(10)
      + f"<a id=\"version-{anchor}\"></a>\n## 버전 {version}\n"
      + "### 변경 사항\n새 불변 버전 fixture.\n\n"
      + "### 의존성\n없음\n\n"
      + "### 안전 영향\n실제 제품이나 차량 제어에 영향이 없습니다.\n\n"
      + "### 검증 결과\n격리 README 생성 테스트.\n\n"
      + f"### 실제 패치 파일\n[{version}.patch](../../narupilot/patches/versions/0001-branding/{version}.patch)\n\n"
      + f"SHA-256: {tick}{updated['sha256']}{tick}\n\n"
      + f"원본 커밋: {tick}{updated['source_commit']}{tick}\n",
      encoding="utf-8",
    )
    series = root / "narupilot/patches/dev.series"
    lines = series.read_text(encoding="utf-8").splitlines()
    lines = [f"0001-branding@{version}" if line.startswith("0001-branding@") else line for line in lines]
    series.write_text("\n".join(lines) + chr(10), encoding="utf-8")
    self.run_git(root, "add", ".")
    self.run_git(root, "commit", "-qm", "update dev patch version")
    return version

  def include_dev_patch_in_stable(self, root: Path, patch_id: str) -> None:
    self.run_git(root, "switch", "main-fixture")
    catalog = json.loads((root / "narupilot/patches/catalog.json").read_text(encoding="utf-8"))
    dev_catalog = json.loads(self.run_git(
      root, "show", f"dev-fixture:narupilot/patches/catalog.json"
    ))
    entry = copy.deepcopy(next(item for item in dev_catalog["patches"] if item["id"] == patch_id))
    catalog["patches"].append(entry)
    self.write_catalog(root, catalog)
    record = entry["versions"][0]
    patch_path = f"narupilot/patches/{record['file']}"
    patch_bytes = self.run_git(root, "show", f"dev-fixture:{patch_path}")
    destination = root / patch_path
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(patch_bytes.encode())
    doc_path = f"docs/patches/{patch_id}.md"
    doc_text = self.run_git(root, "show", f"dev-fixture:{doc_path}")
    (root / doc_path).write_text(doc_text, encoding="utf-8")
    series = root / "narupilot/patches/stable.series"
    current = series.read_text(encoding="utf-8").rstrip()
    series.write_text(current + chr(10) + f"{patch_id}@1.0.0" + chr(10), encoding="utf-8")
    index = root / "docs/patches/README.md"
    index.write_text(
      index.read_text(encoding="utf-8").replace(
        "## 제품 패치\n",
        "## 제품 패치\n\n- [test-channel-only — Test channel patch](test-channel-only.md)\n",
        1,
      ),
      encoding="utf-8",
    )
    self.run_git(root, "add", ".")
    self.run_git(root, "commit", "-qm", "approve fixture patch in stable")

  def render_both_channel_readmes(self, root: Path) -> tuple[str, str]:
    render_readme(
      root, "HEAD", "dev-fixture",
      stable_branch="main-fixture", dev_branch="dev-fixture",
    )
    main_readme = (root / "README.md").read_text(encoding="utf-8")
    dev_root = root.parent / f"{root.name}-dev-view"
    self.addCleanup(shutil.rmtree, dev_root, ignore_errors=True)
    self.run_git(root, "clone", "--quiet", "--shared", "--branch", "dev-fixture", str(root), str(dev_root))
    render_readme(
      dev_root, "origin/main-fixture", "HEAD",
      stable_branch="main-fixture", dev_branch="dev-fixture",
    )
    dev_readme = (dev_root / "README.md").read_text(encoding="utf-8")
    self.assertEqual(validate(root, "HEAD", "dev-fixture", "main-fixture", "dev-fixture"), [])
    self.assertEqual(
      validate(dev_root, "origin/main-fixture", "HEAD", "main-fixture", "dev-fixture"),
      [],
    )
    return main_readme, dev_readme

  def readme_row(self, content: str, patch_id: str) -> str:
    tick = chr(96)
    return next(line for line in content.splitlines() if f"| {tick}{patch_id}{tick} |" in line)
  def test_dev_only_patch_is_listed_in_both_channel_readmes(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    self.initialize_channel_history(root)
    self.add_dev_only_patch(root)
    self.run_git(root, "switch", "main-fixture")
    main_readme, dev_readme = self.render_both_channel_readmes(root)
    main_row = self.readme_row(main_readme, "test-channel-only")
    dev_row = self.readme_row(dev_readme, "test-channel-only")
    self.assertIn(" | — | [1.0.0](https://github.com/narupilot/narupilot/blob/dev-fixture/docs/patches/test-channel-only.md#version-1-0-0) |", main_row)
    self.assertIn(" | — | [1.0.0](docs/patches/test-channel-only.md#version-1-0-0) |", dev_row)

  def test_dev_version_update_keeps_stable_selection_unchanged_in_both_readmes(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    self.initialize_channel_history(root)
    version = self.update_dev_version(root)
    anchor = version.replace(".", "-")
    self.run_git(root, "switch", "main-fixture")
    main_readme, dev_readme = self.render_both_channel_readmes(root)
    main_row = self.readme_row(main_readme, "0001-branding")
    dev_row = self.readme_row(dev_readme, "0001-branding")
    self.assertIn(f"| [1.0.0](docs/patches/0001-branding.md#version-1-0-0) | [{version}](https://github.com/narupilot/narupilot/blob/dev-fixture/docs/patches/0001-branding.md#version-{anchor}) |", main_row)
    self.assertIn(f"| [1.0.0](docs/patches/0001-branding.md#version-1-0-0) | [{version}](docs/patches/0001-branding.md#version-{anchor}) |", dev_row)

  def test_stable_inclusion_updates_both_channel_readmes(self) -> None:
    temporary, root = self.copy_fixture()
    self.addCleanup(temporary.cleanup)
    self.initialize_channel_history(root)
    self.add_dev_only_patch(root)
    self.include_dev_patch_in_stable(root, "test-channel-only")
    main_readme, dev_readme = self.render_both_channel_readmes(root)
    main_row = self.readme_row(main_readme, "test-channel-only")
    dev_row = self.readme_row(dev_readme, "test-channel-only")
    self.assertIn("| [1.0.0](docs/patches/test-channel-only.md#version-1-0-0) | [1.0.0](docs/patches/test-channel-only.md#version-1-0-0) |", main_row)
    self.assertIn("| [1.0.0](docs/patches/test-channel-only.md#version-1-0-0) | [1.0.0](docs/patches/test-channel-only.md#version-1-0-0) |", dev_row)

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
    series.write_text("\n".join(line for line in series.read_text(encoding="utf-8").splitlines()
                                if not line.startswith("0001-branding@")) + "\n", encoding="utf-8")
    subprocess.run(["git", "add", str(series.relative_to(root))], cwd=root, check=True)
    subprocess.run(["git", "commit", "-qm", "dev selection"], cwd=root, check=True)
    block = render_catalog_block(root, "stable-fixture", "HEAD")
    row = next(line for line in block.splitlines() if "`0001-branding`" in line)
    self.assertIn("| [1.0.0](docs/patches/0001-branding.md#version-1-0-0) | — |", row)

  def test_catalog_separates_unselected_product_ids_and_keeps_series_order(self) -> None:
    temporary = tempfile.TemporaryDirectory()
    self.addCleanup(temporary.cleanup)
    root = Path(temporary.name)
    patches = root / "narupilot/patches"
    docs = root / "docs/patches"
    patches.mkdir(parents=True)
    docs.mkdir(parents=True)
    ids = ["old", "dev-only", "stable-second", "stable-first", "ops"]
    catalog = {
      "schema_version": 1,
      "patches": [{"id": patch_id, "versions": [{"version": "1.0.0"}]} for patch_id in ids],
    }
    (patches / "catalog.json").write_text(json.dumps(catalog), encoding="utf-8")
    (patches / "stable.series").write_text(
      "stable-first@1.0.0\nstable-second@1.0.0\nops@1.0.0\n", encoding="utf-8"
    )
    (patches / "dev.series").write_text("dev-only@1.0.0\nstable-first@1.0.0\n", encoding="utf-8")
    for patch_id in ids:
      category = "operations" if patch_id == "ops" else "product"
      (docs / f"{patch_id}.md").write_text(
        f"<!-- patch-doc\nid: {patch_id}\ncategory: {category}\nname: {patch_id} name\nsummary: {patch_id} summary\n-->\n",
        encoding="utf-8",
      )
    block = render_catalog_block(root)
    selected, archive_and_operations = block.split("<details>", 1)
    archive, operations = archive_and_operations.split("</details>", 1)
    self.assertLess(selected.index("`stable-first`"), selected.index("`stable-second`"))
    self.assertLess(selected.index("`stable-second`"), selected.index("`dev-only`"))
    self.assertNotIn("`old`", selected)
    self.assertIn("| `old` | [old name](docs/patches/old.md) | old summary | — | — |", archive)
    self.assertIn("### 내부 인프라·운영 정책 패치", operations)
    self.assertIn("| `ops` |", operations)
    row = self.readme_row(block, "stable-first")
    # The updater identifies rows by their exact prefix and replaces the final
    # dev link using this suffix.
    self.assertTrue(row.startswith("| `stable-first` |"))
    self.assertTrue(row.endswith(" | [1.0.0](docs/patches/stable-first.md#version-1-0-0) |"))
    self.assertEqual(sum(line.startswith("| `old` |") for line in block.splitlines()), 1)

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
