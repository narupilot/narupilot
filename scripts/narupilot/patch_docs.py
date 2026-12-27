#!/usr/bin/env python3
"""Validate patch detail pages and the README catalog against the immutable catalog."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
import subprocess
from pathlib import Path, PurePosixPath
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parents[2]
PATCH_ROOT = Path("narupilot/patches")
DOC_ROOT = Path("docs/patches")
START = "<!-- narupilot-patch-catalog:start -->"
END = "<!-- narupilot-patch-catalog:end -->"
PATCH_REF = re.compile(r"^([a-z0-9][a-z0-9._-]*)@([0-9]+\.[0-9]+\.[0-9]+)$")
DOC_META = re.compile(r"<!-- patch-doc\n(.*?)\n-->", re.DOTALL)
VERSION_HEADING = re.compile(r"^## 버전 ([0-9]+\.[0-9]+\.[0-9]+)\s*$", re.MULTILINE)
LINK = re.compile(r"!?\[[^\]]*\]\(([^)]+)\)")
REQUIRED_GLOBAL = ("## 개발 목적", "## 작동 원리", "## 변경 범위")
REQUIRED_VERSION = (
  "### 변경 사항", "### 의존성", "### 안전 영향", "### 검증 결과", "### 실제 패치 파일",
)


def _metadata_text(source: str, label: str) -> dict[str, str]:
  match = DOC_META.search(source)
  if not match:
    raise ValueError(f"{label}: patch-doc metadata is missing")
  values = {}
  for line in match.group(1).splitlines():
    if ":" not in line:
      continue
    key, value = line.split(":", 1)
    values[key.strip()] = value.strip()
  for key in ("id", "category", "name", "summary"):
    if not values.get(key):
      raise ValueError(f"{label}: metadata field {key!r} is missing")
  if values["category"] not in {"product", "operations"}:
    raise ValueError(f"{label}: category must be product or operations")
  return values


def _metadata(path: Path) -> dict[str, str]:
  return _metadata_text(path.read_text(encoding="utf-8"), str(path))


def _catalog(root: Path, ref: str | None = None) -> tuple[dict[str, list[dict]], dict[str, dict[str, str]]]:
  def read(relative: Path) -> str:
    if ref is None:
      return (root / relative).read_text(encoding="utf-8")
    result = subprocess.run(
      ["git", "show", f"{ref}:{relative.as_posix()}"],
      cwd=root, check=True, text=True, capture_output=True,
    )
    return result.stdout

  value = json.loads(read(PATCH_ROOT / "catalog.json"))
  if value.get("schema_version") != 1 or not isinstance(value.get("patches"), list):
    raise ValueError("catalog.json schema is invalid")
  entries = {}
  for item in value["patches"]:
    patch_id = item.get("id")
    versions = item.get("versions")
    if not isinstance(patch_id, str) or patch_id in entries or not isinstance(versions, list):
      raise ValueError(f"catalog patch entry is invalid or duplicated: {patch_id!r}")
    by_version = {}
    for version in versions:
      number = version.get("version")
      if not isinstance(number, str) or not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", number) or number in by_version:
        raise ValueError(f"catalog version is invalid or duplicated: {patch_id}@{number}")
      by_version[number] = version
    entries[patch_id] = by_version
  selected = {}
  for channel in ("stable", "dev"):
    selected[channel] = {}
    series_path = PATCH_ROOT / f"{channel}.series"
    try:
      series_text = read(series_path)
    except (OSError, subprocess.CalledProcessError) as exc:
      raise ValueError(f"missing channel series: {series_path} at {ref or 'working tree'}") from exc
    for raw in series_text.splitlines():
      patch_ref = raw.strip()
      if not patch_ref or patch_ref.startswith("#"):
        continue
      match = PATCH_REF.fullmatch(patch_ref)
      if not match:
        raise ValueError(f"{series_path}: malformed patch reference {patch_ref!r}")
      patch_id, version = match.groups()
      if patch_id in selected[channel]:
        raise ValueError(f"{series_path}: multiple versions selected for {patch_id}")
      if patch_id not in entries or version not in entries[patch_id]:
        raise ValueError(f"{series_path}: selection is absent from catalog: {patch_ref}")
      selected[channel][patch_id] = version
  return entries, selected


def _version_link(patch_id: str, version: str | None, local_versions: set[str], branch: str) -> str:
  if version is None:
    return "—"
  anchor = version.replace(".", "-")
  if version in local_versions:
    link = f"docs/patches/{patch_id}.md#version-{anchor}"
  else:
    link = f"https://github.com/narupilot/narupilot/blob/{branch}/docs/patches/{patch_id}.md#version-{anchor}"
  return f"[{version}]({link})"


def render_catalog_block(
  root: Path,
  stable_ref: str | None = None,
  dev_ref: str | None = None,
  stable_branch: str = "main-source",
  dev_branch: str = "dev-source",
) -> str:
  local_entries, _ = _catalog(root)
  stable_entries, stable_selection = _catalog(root, stable_ref)
  dev_entries, dev_selection = _catalog(root, dev_ref)
  patch_ids = list(dict.fromkeys([*stable_entries, *dev_entries]))
  rows: dict[str, list[str]] = {"product": [], "archive": [], "operations": []}
  # Keep the channel application order visible. IDs selected only in dev follow
  # the stable series, and unselected IDs retain catalog order in the archive.
  selected_ids = dict.fromkeys([*stable_selection["stable"], *dev_selection["dev"]])
  ordered_ids = [*selected_ids, *(patch_id for patch_id in patch_ids if patch_id not in selected_ids)]
  for patch_id in ordered_ids:
    path = root / DOC_ROOT / f"{patch_id}.md"
    if path.is_file():
      metadata = _metadata(path)
      detail = f"[{metadata['name']}](docs/patches/{patch_id}.md)"
    else:
      source_ref = dev_ref if patch_id in dev_entries else stable_ref
      source_branch = dev_branch if patch_id in dev_entries else stable_branch
      if source_ref is None:
        raise ValueError(f"missing patch detail document: {path}")
      result = subprocess.run(
        ["git", "show", f"{source_ref}:{(DOC_ROOT / f'{patch_id}.md').as_posix()}"],
        cwd=root, check=True, text=True, capture_output=True,
      )
      metadata = _metadata_text(result.stdout, f"{source_branch}:{DOC_ROOT / f'{patch_id}.md'}")
      detail = f"[{metadata['name']}](https://github.com/narupilot/narupilot/blob/{source_branch}/docs/patches/{patch_id}.md)"

    if metadata["id"] != patch_id:
      raise ValueError(f"{path}: metadata ID does not match catalog ID {patch_id}")
    category = metadata["category"]
    local_versions = set(local_entries.get(patch_id, {}))
    stable = _version_link(
      patch_id, stable_selection["stable"].get(patch_id), local_versions, stable_branch
    )
    dev = _version_link(
      patch_id, dev_selection["dev"].get(patch_id), local_versions, dev_branch
    )
    group = "archive" if category == "product" and patch_id not in selected_ids else category
    rows[group].append(f"| `{patch_id}` | {detail} | {metadata['summary']} | {stable} | {dev} |")
  header = ["| ID | 명칭 | 간략 설명 | stable 선택 | dev 선택 |", "| --- | --- | --- | --- | --- |"]
  sections = ["### 제품 패치", "", "stable 또는 dev에서 선택한 제품 패치입니다.", "", *header, *rows["product"], ""]
  if rows["archive"]:
    sections.extend([
      "<details>", "<summary>이전 제품 패치 (현재 미선택)</summary>", "",
      *header, *rows["archive"], "", "</details>", "",
    ])
  sections.extend(["### 내부 인프라·운영 정책 패치", "", *header, *rows["operations"], ""])
  return "\n".join(sections).rstrip()


def _check_links(root: Path, paths: list[Path]) -> list[str]:
  errors = []
  for path in paths:
    source = path.read_text(encoding="utf-8")
    for destination in LINK.findall(source):
      destination = destination.strip()
      parsed = urlsplit(destination)
      if parsed.scheme or destination.startswith("//"):
        continue
      target_path = parsed.path
      target = (path.parent / target_path).resolve() if target_path else path.resolve()
      if not target.exists():
        errors.append(f"{path.relative_to(root)}: broken link {destination}")
        continue
      if parsed.fragment:
        try:
          target_text = target.read_text(encoding="utf-8")
        except (UnicodeDecodeError, OSError):
          continue
        if f'id="{parsed.fragment}"' not in target_text:
          errors.append(f"{path.relative_to(root)}: missing link anchor {destination}")
  return errors


def validate(root: Path = ROOT, stable_ref: str | None = None, dev_ref: str | None = None, stable_branch: str = "main-source", dev_branch: str = "dev-source") -> list[str]:
  errors = []
  try:
    entries, _ = _catalog(root)
  except (OSError, ValueError, json.JSONDecodeError) as exc:
    return [str(exc)]
  doc_dir = root / DOC_ROOT
  expected_docs = {f"{patch_id}.md" for patch_id in entries}
  actual_docs = {path.name for path in doc_dir.glob("*.md") if path.name != "README.md"}
  for missing in sorted(expected_docs - actual_docs):
    errors.append(f"missing patch detail document: {DOC_ROOT / missing}")
  for extra in sorted(actual_docs - expected_docs):
    errors.append(f"detail document has no catalog patch: {DOC_ROOT / extra}")

  for patch_id, versions in entries.items():
    path = doc_dir / f"{patch_id}.md"
    if not path.is_file():
      continue
    try:
      metadata = _metadata(path)
    except (OSError, ValueError) as exc:
      errors.append(str(exc))
      continue
    if metadata["id"] != patch_id:
      errors.append(f"{path.relative_to(root)}: metadata ID {metadata['id']} != {patch_id}")
    text = path.read_text(encoding="utf-8")
    for heading in REQUIRED_GLOBAL:
      if heading not in text:
        errors.append(f"{path.relative_to(root)}: missing section {heading}")
    blocks = list(VERSION_HEADING.finditer(text))
    documented = {match.group(1) for match in blocks}
    if documented != set(versions):
      errors.append(
        f"{path.relative_to(root)}: version mismatch; docs={sorted(documented)}, catalog={sorted(versions)}"
      )
    for index, match in enumerate(blocks):
      version_number = match.group(1)
      if version_number not in versions:
        continue
      end = blocks[index + 1].start() if index + 1 < len(blocks) else len(text)
      block = text[match.start():end]
      for heading in REQUIRED_VERSION:
        if heading not in block:
          errors.append(f"{path.relative_to(root)} {version_number}: missing section {heading}")
      record = versions[version_number]
      relfile = record.get("file")
      digest = record.get("sha256")
      relpath = PurePosixPath(relfile) if isinstance(relfile, str) else PurePosixPath("/")
      if relpath.is_absolute() or ".." in relpath.parts:
        errors.append(f"{path.relative_to(root)} {version_number}: unsafe catalog patch path")
      elif not isinstance(digest, str) or not re.fullmatch(r"[0-9a-f]{64}", digest):
        errors.append(f"{path.relative_to(root)} {version_number}: invalid catalog SHA-256")
      else:
        patch_file = root / PATCH_ROOT.joinpath(*relpath.parts)
        if not patch_file.is_file():
          errors.append(f"{path.relative_to(root)} {version_number}: catalog patch file is missing")
        elif hashlib.sha256(patch_file.read_bytes()).hexdigest() != digest:
          errors.append(f"{path.relative_to(root)} {version_number}: patch file SHA-256 differs from catalog")
      deps = record.get("depends_on", [])
      expected_deps = ", ".join(f"`{dep}`" for dep in deps) if deps else "없음"
      dependency_section = block.split("### 의존성", 1)[-1].split("### ", 1)[0]
      if expected_deps not in dependency_section:
        errors.append(f"{path.relative_to(root)} {version_number}: dependency list differs from catalog")
      patch_section = block.split("### 실제 패치 파일", 1)[-1]
      patch_links = LINK.findall(patch_section)
      expected_path = str((root / PATCH_ROOT / record["file"]).resolve())
      if not patch_links:
        errors.append(f"{path.relative_to(root)} {version_number}: patch file link is missing")
      else:
        linked_path = (path.parent / urlsplit(patch_links[0]).path).resolve()
        if str(linked_path) != expected_path:
          errors.append(f"{path.relative_to(root)} {version_number}: patch file link differs from catalog")
      digest = record.get("sha256")
      if not isinstance(digest, str) or f"`{digest}`" not in block:
        errors.append(f"{path.relative_to(root)} {version_number}: SHA-256 differs from catalog")
      source_commit = record.get("source_commit")
      if not isinstance(source_commit, str) or f"`{source_commit}`" not in block:
        errors.append(f"{path.relative_to(root)} {version_number}: source commit differs from catalog")

  index_path = doc_dir / "README.md"
  if not index_path.is_file():
    errors.append(f"missing patch index: {DOC_ROOT / 'README.md'}")
  else:
    index_text = index_path.read_text(encoding="utf-8")
    try:
      product_section = index_text.split("## 제품 패치", 1)[1].split("## 내부 인프라·운영 정책 패치", 1)[0]
      operations_section = index_text.split("## 내부 인프라·운영 정책 패치", 1)[1]
      linked_targets = {urlsplit(link).path for link in LINK.findall(index_text) if not urlsplit(link).scheme}
      expected_targets = {f"{patch_id}.md" for patch_id in entries}
      if linked_targets != expected_targets:
        errors.append("docs/patches/README.md patch ID links differ from catalog")
      for patch_id in entries:
        detail_path = doc_dir / f"{patch_id}.md"
        if not detail_path.is_file():
          continue
        try:
          category = _metadata(detail_path)["category"]
        except (OSError, ValueError):
          continue
        expected_section = product_section if category == "product" else operations_section
        other_section = operations_section if category == "product" else product_section
        target = f"]({patch_id}.md)"
        if expected_section.count(target) != 1 or target in other_section:
          errors.append(f"docs/patches/README.md category or link differs for {patch_id}")
    except IndexError:
      errors.append("docs/patches/README.md product and operations headings are required")

  readme = root / "README.md"
  if not readme.is_file():
    errors.append("README.md is missing")
  else:
    content = readme.read_text(encoding="utf-8")
    if content.count(START) != 1 or content.count(END) != 1:
      errors.append("README.md must contain one patch catalog marker pair")
    else:
      actual = content.split(START, 1)[1].split(END, 1)[0].strip()
      try:
        expected = render_catalog_block(root, stable_ref, dev_ref, stable_branch, dev_branch)
        if actual != expected:
          errors.append("README.md patch catalog is stale or differs from catalog/series")
      except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        errors.append(str(exc))
  if doc_dir.is_dir():
    paths = [readme] if readme.is_file() else []
    paths.extend(doc_dir.glob("*.md"))
    errors.extend(_check_links(root, paths))
  return errors


def render_readme(
  root: Path = ROOT,
  stable_ref: str | None = None,
  dev_ref: str | None = None,
  stable_branch: str = "main-source",
  dev_branch: str = "dev-source",
) -> None:
  readme = root / "README.md"
  content = readme.read_text(encoding="utf-8")
  if content.count(START) != 1 or content.count(END) != 1:
    raise ValueError("README.md must contain one patch catalog marker pair")
  before, remainder = content.split(START, 1)
  _, after = remainder.split(END, 1)
  block = render_catalog_block(root, stable_ref, dev_ref, stable_branch, dev_branch)
  readme.write_text(f"{before}{START}\n\n{block}\n\n{END}{after}", encoding="utf-8")


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("command", choices=("render", "validate"))
  parser.add_argument("--stable-ref")
  parser.add_argument("--dev-ref")
  parser.add_argument("--stable-branch", default="main-source")
  parser.add_argument("--dev-branch", default="dev-source")
  args = parser.parse_args(argv)
  if args.command == "render":
    try:
      render_readme(ROOT, args.stable_ref, args.dev_ref, args.stable_branch, args.dev_branch)
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
      print(f"patch-docs: {exc}", file=sys.stderr)
      return 1
    print("patch-docs: README patch catalog rendered from supplied channel refs")
    return 0
  errors = validate(ROOT, args.stable_ref, args.dev_ref, args.stable_branch, args.dev_branch)
  if errors:
    print("\n".join(f"patch-docs: {error}" for error in errors), file=sys.stderr)
    return 1
  entries, _ = _catalog(ROOT)
  count = sum(len(versions) for versions in entries.values())
  print(f"patch-docs: passed: {len(entries)} patch IDs and {count} immutable versions")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
