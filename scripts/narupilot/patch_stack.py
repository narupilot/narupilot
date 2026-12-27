#!/usr/bin/env python3
"""Validate and replay an ordered, immutable narupilot patch channel."""

from __future__ import annotations

import argparse
import fnmatch
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path, PurePosixPath
from typing import Any, Sequence

ROOT = Path(__file__).resolve().parents[2]
PATCH_ROOT = Path(os.environ.get("NARUPILOT_PATCH_ROOT", str(ROOT / "narupilot" / "patches"))).resolve()
CATALOG = PATCH_ROOT / "catalog.json"
OPERATIONS = PATCH_ROOT / "operational-files.txt"
SUPPRESSED_WORKFLOWS = PATCH_ROOT / "suppressed-upstream-workflows.json"
CHANNEL_SERIES = {"dev": PATCH_ROOT / "dev.series", "stable": PATCH_ROOT / "stable.series"}
PATCH_HEADER = re.compile(rb"^From ([0-9a-f]{40,64}) Mon Sep 17 00:00:00 2001$", re.M)
PATCH_ID = re.compile(r"^[a-z0-9][a-z0-9._-]*$")
PATCH_REF = re.compile(r"^([a-z0-9][a-z0-9._-]*)@([0-9]+\.[0-9]+\.[0-9]+)$")

# These exact immutable artifacts historically introduced narupilot's repo
# documentation before those paths moved to operational ownership. The SHA is
# pinned independently of catalog.json so a catalog edit cannot bless changed
# bytes as a legacy exception. New patch versions must not touch these paths.
OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {
  "AGENTS.md": {
    "patch-based-integration@1.0.0": "7964a79ce3aba5e238b00224655a7b232393d485df1750a29c287a75cb955d92",
    "staging-independent-channels@1.0.0": "570a88aece3dcddf0013332d5467102781cc97ec1a52d69153baa69797bcfffe",
    "staging-independent-channels@1.1.0": "eb87c0ba356569086f325cea6ade0cc40843b871154290b5ca909e62cdcdab0a",
  },
  "README.md": {
    "repo-initial-policy@1.0.0": "ad5ede506926d3cd48b498616d5be50038a1e2e4b9da4a424c8a3db1bfc60320",
    "patch-based-integration@1.0.0": "7964a79ce3aba5e238b00224655a7b232393d485df1750a29c287a75cb955d92",
    "staging-independent-channels@1.0.0": "570a88aece3dcddf0013332d5467102781cc97ec1a52d69153baa69797bcfffe",
    "staging-independent-channels@1.1.0": "eb87c0ba356569086f325cea6ade0cc40843b871154290b5ca909e62cdcdab0a",
    "operations-status@1.0.0": "8fe3edda31070194e2291f2bda41de67be955604631f534943222af3eb792b64",
  },
  "docs/upstream-policy.md": {
    "repo-initial-policy@1.0.0": "ad5ede506926d3cd48b498616d5be50038a1e2e4b9da4a424c8a3db1bfc60320",
    "baseline-validation@1.0.0": "f10bde693ac4f4489c86e3227be92bc8576d384e0be568693d98fdb3178fa1a0",
    "actions-safety-audit@1.0.0": "d7b54bc3c6f841181f12c02be814831f2f75e4437d53fdfff3dca7e3581aa684",
    "branch-remote-scope@1.0.0": "6dffc6f87c0870c29ea4b7336613863b420b582bede60e1bb76916852cff697e",
    "patch-based-integration@1.0.0": "7964a79ce3aba5e238b00224655a7b232393d485df1750a29c287a75cb955d92",
    "staging-independent-channels@1.0.0": "570a88aece3dcddf0013332d5467102781cc97ec1a52d69153baa69797bcfffe",
    "staging-independent-channels@1.1.0": "eb87c0ba356569086f325cea6ade0cc40843b871154290b5ca909e62cdcdab0a",
    "operations-status@1.0.0": "8fe3edda31070194e2291f2bda41de67be955604631f534943222af3eb792b64",
  },
}


class PatchStackError(RuntimeError):
  pass


def git(*args: str, cwd: Path | None = None, check: bool = True) -> subprocess.CompletedProcess[bytes]:
  env = os.environ.copy()
  # Patch verification compares LFS pointer blobs; it must never trigger an
  # implicit Hugging Face download, and it must never upload LFS objects.
  env["GIT_LFS_SKIP_SMUDGE"] = "1"
  result = subprocess.run(["git", *args], cwd=cwd or ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
  if check and result.returncode:
    detail = result.stderr.decode("utf-8", "replace").strip()
    raise PatchStackError(f"git {' '.join(args)} 실패: {detail or result.returncode}")
  return result


def _read_json(path: Path) -> dict[str, Any]:
  try:
    value = json.loads(path.read_text(encoding="utf-8"))
  except (OSError, json.JSONDecodeError) as exc:
    raise PatchStackError(f"카탈로그를 읽을 수 없습니다: {exc}") from exc
  if not isinstance(value, dict) or value.get("schema_version") != 1 or not isinstance(value.get("patches"), list):
    raise PatchStackError("지원하지 않는 패치 카탈로그 스키마입니다")
  return value


def _read_patterns(path: Path | None = None, *, channel: str | None = None) -> list[str]:
  path = path or OPERATIONS
  if not path.is_file():
    raise PatchStackError(f"운영 파일 목록이 없습니다: {path}")
  patterns: list[str] = []
  for lineno, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
    value = raw.strip()
    if not value or value.startswith("#"):
      continue
    pure = PurePosixPath(value)
    if pure.is_absolute() or ".." in pure.parts or "\\" in value:
      raise PatchStackError(f"운영 파일 목록의 안전하지 않은 경로 ({lineno}): {value}")
    if value in patterns:
      raise PatchStackError(f"운영 파일 목록에 중복 경로가 있습니다 ({lineno}): {value}")
    patterns.append(value)
  if not patterns:
    raise PatchStackError("운영 파일 목록이 비어 있습니다")
  # This source-only document is not part of the shared patch-set fingerprint.
  if channel == "stable":
    patterns.append("ROADMAP.md")
  # Migrated documentation remains present in the channel branch, but is no
  # longer part of the generated upstream product tree.
  return list(dict.fromkeys([*patterns, *OPERATIONAL_MIGRATION_MANIFEST]))


def _validate_operational_migration_manifest(
  entries: dict[str, dict[str, Any]],
) -> dict[str, dict[str, str]]:
  manifest: dict[str, dict[str, str]] = {}
  for path, artifacts in OPERATIONAL_MIGRATION_MANIFEST.items():
    if not isinstance(path, str):
      raise PatchStackError("운영 문서 migration manifest의 경로는 문자열이어야 합니다")
    pure = PurePosixPath(path)
    if (pure.is_absolute() or ".." in pure.parts or not pure.parts
        or any(char in path for char in "*?[]\\")):
      raise PatchStackError(f"운영 문서 migration manifest의 경로는 정확한 상대 경로여야 합니다: {path}")
    if not isinstance(artifacts, dict) or not artifacts:
      raise PatchStackError(f"운영 문서 migration manifest 항목이 비어 있거나 잘못되었습니다: {path}")
    manifest[path] = {}
    for ref, pinned_digest in artifacts.items():
      match = PATCH_REF.fullmatch(ref) if isinstance(ref, str) else None
      if not match or not isinstance(pinned_digest, str) or not re.fullmatch(r"[0-9a-f]{64}", pinned_digest):
        raise PatchStackError(f"운영 문서 migration manifest의 패치 참조 또는 SHA-256이 잘못되었습니다: {path} -> {ref}")
      patch_id, version_number = match.groups()
      version = entries.get(patch_id, {}).get(version_number)
      if not isinstance(version, dict):
        raise PatchStackError(f"운영 문서 migration manifest가 등록되지 않은 불변 패치를 참조합니다: {ref}")
      if version.get("sha256") != pinned_digest:
        raise PatchStackError(f"운영 문서 migration manifest의 불변 패치 SHA가 카탈로그와 다릅니다: {ref}")
      relfile = version.get("file")
      if not isinstance(relfile, str):
        raise PatchStackError(f"운영 문서 migration manifest의 패치 파일 경로가 없습니다: {ref}")
      patch_path = PurePosixPath(relfile)
      if patch_path.is_absolute() or ".." in patch_path.parts:
        raise PatchStackError(f"운영 문서 migration manifest의 안전하지 않은 패치 경로입니다: {ref}")
      artifact = PATCH_ROOT.joinpath(*patch_path.parts)
      if not artifact.is_file() or hashlib.sha256(artifact.read_bytes()).hexdigest() != pinned_digest:
        raise PatchStackError(f"운영 문서 migration manifest의 불변 패치 파일이 pin과 다릅니다: {ref}")
      manifest[path][ref] = pinned_digest
  return manifest


def _matches(path: str, patterns: Sequence[str]) -> bool:
  return any(fnmatch.fnmatchcase(path, pattern) for pattern in patterns)


def _read_suppressed_workflows(path: Path | None = None) -> list[dict[str, str]]:
  path = path or SUPPRESSED_WORKFLOWS
  try:
    value = json.loads(path.read_text(encoding="utf-8"))
  except (OSError, json.JSONDecodeError) as exc:
    raise PatchStackError(f"억제 워크플로 manifest를 읽을 수 없습니다: {exc}") from exc
  if not isinstance(value, dict) or value.get("schema_version") != 1 or not isinstance(value.get("suppressed"), list):
    raise PatchStackError("지원하지 않는 억제 워크플로 manifest 스키마입니다")

  result: list[dict[str, str]] = []
  paths: set[str] = set()
  archives: set[str] = set()
  required = ("path", "archive_path", "sha256", "reviewed_by", "reviewed_at", "reason")
  for index, item in enumerate(value["suppressed"], 1):
    if not isinstance(item, dict) or any(not isinstance(item.get(key), str) for key in required):
      raise PatchStackError(f"억제 manifest 항목 {index}에 필수 문자열 필드가 없습니다")
    entry = {key: item[key] for key in required}
    source = PurePosixPath(entry["path"])
    archive = PurePosixPath(entry["archive_path"])
    # Only direct upstream workflow files may be suppressed. No patterns,
    # directory entries, absolute paths, or path traversal are accepted.
    if (
      source.is_absolute()
      or ".." in source.parts
      or len(source.parts) != 3
      or source.parts[:2] != (".github", "workflows")
      or source.suffix not in {".yml", ".yaml"}
      or any(char in entry["path"] for char in "*?[]")
    ):
      raise PatchStackError(f"억제 대상은 정확한 top-level workflow 경로여야 합니다: {entry['path']}")
    if (
      archive.is_absolute()
      or ".." in archive.parts
      or len(archive.parts) != 4
      or archive.parts[:3] != (".github", "workflows", "inherited-disabled")
      or archive.name != source.name
    ):
      raise PatchStackError(f"보관 경로가 허용된 inherited-disabled 위치와 일치하지 않습니다: {entry['archive_path']}")
    if not re.fullmatch(r"[0-9a-f]{64}", entry["sha256"]):
      raise PatchStackError(f"보관 파일 SHA-256 형식이 잘못되었습니다: {entry['path']}")
    if any(not entry[key].strip() for key in ("reviewed_by", "reviewed_at", "reason")):
      raise PatchStackError(f"억제 항목의 검토자·일자·사유가 필요합니다: {entry['path']}")
    if entry["path"] in paths or entry["archive_path"] in archives:
      raise PatchStackError(f"억제 source/archive 경로가 중복입니다: {entry['path']}")
    paths.add(entry["path"])
    archives.add(entry["archive_path"])
    result.append(entry)
  return result


def _entries(catalog: dict[str, Any]) -> dict[str, dict[str, Any]]:
  entries: dict[str, dict[str, Any]] = {}
  for item in catalog["patches"]:
    if not isinstance(item, dict):
      raise PatchStackError("catalog patches 항목은 객체여야 합니다")
    patch_id = item.get("id")
    versions = item.get("versions")
    if not isinstance(patch_id, str) or not PATCH_ID.fullmatch(patch_id) or patch_id in entries:
      raise PatchStackError(f"패치 ID가 유효하지 않거나 중복입니다: {patch_id!r}")
    if not isinstance(versions, list) or not versions:
      raise PatchStackError(f"패치 버전 목록이 비어 있습니다: {patch_id}")
    entries[patch_id] = {}
    for version in versions:
      if not isinstance(version, dict):
        raise PatchStackError(f"패치 버전은 객체여야 합니다: {patch_id}")
      number = version.get("version")
      if not isinstance(number, str) or not re.fullmatch(r"\d+\.\d+\.\d+", number):
        raise PatchStackError(f"버전 형식은 major.minor.patch여야 합니다: {patch_id}@{number}")
      if number in entries[patch_id]:
        raise PatchStackError(f"패치 버전이 중복입니다: {patch_id}@{number}")
      entries[patch_id][number] = version
  if not entries:
    raise PatchStackError("패치 카탈로그가 비어 있습니다")
  return entries


def _read_series(
  channel: str,
  entries: dict[str, dict[str, Any]],
  patterns: Sequence[str],
  suppressed: Sequence[dict[str, str]],
  *,
  series_path: Path | None = None,
) -> list[tuple[str, str, dict[str, Any], Path]]:
  if channel not in CHANNEL_SERIES:
    raise PatchStackError(f"알 수 없는 패치 채널: {channel}")
  path = series_path or CHANNEL_SERIES[channel]
  if not path.is_file():
    raise PatchStackError(f"채널 series가 없습니다: {path}")
  selected: list[tuple[str, str, dict[str, Any], Path]] = []
  migration_manifest = _validate_operational_migration_manifest(entries)
  selected_ids: set[str] = set()
  selected_refs: set[str] = set()
  for lineno, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
    value = raw.strip()
    if not value or value.startswith("#"):
      continue
    match = PATCH_REF.fullmatch(value)
    if not match:
      raise PatchStackError(f"series의 패치 참조 형식이 잘못되었습니다 ({lineno}): {value}")
    patch_id, version_number = match.groups()
    if value in selected_refs:
      raise PatchStackError(f"series에 중복 패치 참조가 있습니다 ({lineno}): {value}")
    if patch_id in selected_ids:
      raise PatchStackError(f"채널에서 패치 ID의 여러 버전을 선택했습니다 ({lineno}): {patch_id}")
    if patch_id not in entries or version_number not in entries[patch_id]:
      raise PatchStackError(f"카탈로그에 없는 패치 버전입니다 ({lineno}): {value}")
    version = entries[patch_id][version_number]
    approval = version.get("approval")
    if not isinstance(approval, dict) or approval.get("status") not in {"approved", "experimental", "pending", "rejected"}:
      raise PatchStackError(f"승인 메타데이터가 유효하지 않습니다: {value}")
    if approval.get("status") == "rejected":
      raise PatchStackError(f"거부된 패치는 어떤 채널에도 적용할 수 없습니다: {value}")
    if approval.get("status") == "approved":
      required = ("approved_by", "approved_at", "evidence")
      if any(not isinstance(approval.get(key), str) or not approval[key].strip() for key in required):
        raise PatchStackError(f"승인된 패치의 승인자·일자·근거가 필요합니다: {value}")
    if channel == "stable" and approval.get("status") != "approved":
      raise PatchStackError(f"stable 채널은 승인된 패치만 선택할 수 있습니다: {value} ({approval.get('status')})")

    relfile = version.get("file")
    digest = version.get("sha256")
    relpath = PurePosixPath(relfile) if isinstance(relfile, str) else PurePosixPath("/")
    if relpath.is_absolute() or ".." in relpath.parts or not isinstance(digest, str) or not re.fullmatch(r"[0-9a-f]{64}", digest):
      raise PatchStackError(f"패치 경로 또는 SHA-256 값이 유효하지 않습니다: {value}")
    patch = PATCH_ROOT.joinpath(*relpath.parts)
    if not patch.is_file():
      raise PatchStackError(f"패치 파일이 없습니다: {value} -> {relfile}")
    actual_hash = hashlib.sha256(patch.read_bytes()).hexdigest()
    if actual_hash != digest:
      raise PatchStackError(f"패치 내용 해시 불일치: {value}, expected={digest}, actual={actual_hash}")
    content = patch.read_bytes()
    if not PATCH_HEADER.search(content):
      raise PatchStackError(f"git-format-patch 커밋 헤더가 없습니다: {value}")
    touched = git("apply", "--numstat", str(patch)).stdout.decode("utf-8", "replace")
    suppressed_paths = {item["path"] for item in suppressed} | {item["archive_path"] for item in suppressed}
    for line in touched.splitlines():
      fields = line.split("\t", 2)
      if len(fields) == 3:
        path = fields[2]
        if path in suppressed_paths:
          raise PatchStackError(f"패치가 운영/억제 워크플로 경로를 변경합니다: {value} -> {path}")
        if _matches(path, patterns):
          pinned_digest = migration_manifest.get(path, {}).get(value)
          if pinned_digest is None or actual_hash != pinned_digest:
            raise PatchStackError(
              f"패치가 운영 파일을 변경합니다. 허용된 불변 migration 패치가 아닙니다: {value} -> {path}"
            )

    dependencies = version.get("depends_on", [])
    if not isinstance(dependencies, list) or any(not isinstance(dep, str) for dep in dependencies):
      raise PatchStackError(f"의존성 메타데이터가 유효하지 않습니다: {value}")
    unresolved = [dep for dep in dependencies if dep not in selected_refs]
    if unresolved:
      raise PatchStackError(f"선행 적용되지 않은 패치 의존성: {value} -> {', '.join(unresolved)}")

    selected.append((patch_id, version_number, version, patch))
    selected_ids.add(patch_id)
    selected_refs.add(value)
  if not selected:
    raise PatchStackError(f"{channel} series가 비어 있습니다")

  # Detect unlisted versions and repeated original commits. Immutable artifacts
  # must be present in the catalog even when not selected by a channel.
  catalog_files: set[Path] = set()
  commit_owners: dict[str, str] = {}
  for patch_id, versions in entries.items():
    for version_number, version in versions.items():
      relfile = version.get("file")
      if not isinstance(relfile, str):
        raise PatchStackError(f"카탈로그 파일 경로가 없습니다: {patch_id}@{version_number}")
      relpath = PurePosixPath(relfile)
      if relpath.is_absolute() or ".." in relpath.parts:
        raise PatchStackError(f"카탈로그의 안전하지 않은 파일 경로: {relfile}")
      patch = PATCH_ROOT.joinpath(*relpath.parts)
      catalog_files.add(patch)
      if not patch.is_file():
        raise PatchStackError(f"카탈로그 패치 파일이 없습니다: {patch_id}@{version_number}")
      if hashlib.sha256(patch.read_bytes()).hexdigest() != version.get("sha256"):
        raise PatchStackError(f"패치 내용 해시 불일치: {patch_id}@{version_number}")
      match = PATCH_HEADER.search(patch.read_bytes())
      if not match:
        raise PatchStackError(f"git-format-patch 커밋 헤더가 없습니다: {patch_id}@{version_number}")
      commit = match.group(1).decode("ascii")
      owner = f"{patch_id}@{version_number}"
      if commit in commit_owners:
        raise PatchStackError(f"중복 원본 커밋 패치: {commit} ({commit_owners[commit]}, {owner})")
      commit_owners[commit] = owner
  patch_files = set(PATCH_ROOT.rglob("*.patch"))
  omitted = sorted(str(p.relative_to(PATCH_ROOT)) for p in patch_files - catalog_files)
  if omitted:
    raise PatchStackError("카탈로그에 등록되지 않은 패치 파일: " + ", ".join(omitted))
  return selected


def _tree_entries(ref: str, cwd: Path | None = None) -> dict[str, bytes]:
  result = git("ls-tree", "-r", "-z", "--full-tree", ref, cwd=cwd)
  entries: dict[str, bytes] = {}
  for item in result.stdout.split(b"\0"):
    if not item:
      continue
    metadata, path = item.split(b"\t", 1)
    entries[os.fsdecode(path)] = metadata
  return entries


def _filtered_tree(
  ref: str,
  patterns: Sequence[str],
  exact_paths: set[str] | None = None,
  cwd: Path | None = None,
) -> dict[str, bytes]:
  exact_paths = exact_paths or set()
  return {
    path: mode_oid
    for path, mode_oid in _tree_entries(ref, cwd).items()
    if not _matches(path, patterns) and path not in exact_paths
  }


def _is_top_level_workflow(path: str) -> bool:
  pure = PurePosixPath(path)
  return len(pure.parts) == 3 and pure.parts[:2] == (".github", "workflows") and pure.suffix in {".yml", ".yaml"}


def _blob_sha(metadata: bytes) -> str:
  fields = metadata.decode("ascii").split()
  if len(fields) != 3 or fields[1] != "blob" or fields[0] not in {"100644", "100755"}:
    raise PatchStackError("워크플로 파일이 일반 파일 blob이 아닙니다")
  return fields[2]


def _blob_bytes(ref: str, path: str, tree: dict[str, bytes], cwd: Path | None = None) -> bytes:
  try:
    oid = _blob_sha(tree[path])
  except KeyError as exc:
    raise PatchStackError(f"필수 워크플로 경로가 없습니다: {path} ({ref})") from exc
  return git("cat-file", "blob", oid, cwd=cwd).stdout


def _validate_suppressed_workflows(
  base: str,
  expected: str,
  patterns: Sequence[str],
  suppressed: Sequence[dict[str, str]],
) -> set[str]:
  base_tree = _tree_entries(base)
  expected_tree = _tree_entries(expected)
  by_path = {item["path"]: item for item in suppressed}
  suppressed_paths = set(by_path)
  expected_workflows = {path for path in base_tree if _is_top_level_workflow(path)}
  unreviewed = sorted(expected_workflows - suppressed_paths)
  if unreviewed:
    raise PatchStackError("검토되지 않은 upstream top-level workflow가 있습니다: " + ", ".join(unreviewed))

  for source, item in by_path.items():
    if source not in base_tree:
      raise PatchStackError(f"manifest에 등록된 upstream workflow가 기준선에 없습니다: {source}")
    archive = item["archive_path"]
    if source in expected_tree:
      raise PatchStackError(f"비활성화 대상 workflow가 제품 트리에 남아 있습니다: {source}")
    # The archive is an operational control-plane file. The product tree is
    # intentionally allowed to omit it; validate the trusted checkout copy
    # instead of requiring it in every channel's generated product tree.
    trusted_tree = _tree_entries("HEAD", cwd=ROOT)
    archived = _blob_bytes("HEAD", archive, trusted_tree, cwd=ROOT)
    archive_hash = hashlib.sha256(archived).hexdigest()
    if archive_hash != item["sha256"]:
      raise PatchStackError(
        f"보관된 upstream workflow 내용이 검토된 해시와 다릅니다: {archive}, "
        f"expected={item['sha256']}, actual={archive_hash}"
      )
    if not _matches(archive, patterns):
      raise PatchStackError(f"보관 workflow가 운영 파일 목록에 없습니다: {archive}")

  # Operation globs are allowed to overlap base paths only through explicit,
  # individually reviewed suppressions. This prevents a broad glob from
  # silently hiding future upstream source or workflow files.
  migrated_paths = set(OPERATIONAL_MIGRATION_MANIFEST)
  collisions = sorted(
    path for path in base_tree
    if _matches(path, patterns) and path not in suppressed_paths and path not in migrated_paths
  )
  if collisions:
    raise PatchStackError("운영 파일 glob이 검토되지 않은 upstream 경로와 충돌합니다: " + ", ".join(collisions[:20]))
  return suppressed_paths


def _resolve_commit(ref: str) -> str:
  result = git("rev-parse", "--verify", f"{ref}^{{commit}}", check=False)
  if result.returncode:
    raise PatchStackError(f"커밋 ref를 찾을 수 없습니다: {ref}")
  return result.stdout.decode("ascii").strip()


def _isolated_candidate(path: Path, base_sha: str) -> None:
  """Create an isolated temporary repo backed by read-only shared objects.

  Unlike `git worktree add`, this does not need to write into the source
  repository's .git/worktrees, so read-only source metadata is supported.
  """
  objects = git("rev-parse", "--git-path", "objects").stdout.decode().strip()
  object_dir = Path(objects)
  if not object_dir.is_absolute():
    object_dir = (ROOT / object_dir).resolve()
  path.mkdir(parents=True, exist_ok=True)
  git("init", "--quiet", "--initial-branch=patch-check", cwd=path)
  alternates = path / ".git" / "objects" / "info" / "alternates"
  alternates.parent.mkdir(parents=True, exist_ok=True)
  alternates.write_text(str(object_dir) + "\n", encoding="utf-8")
  git("update-ref", "refs/heads/seed", base_sha, cwd=path)
  git("checkout", "--quiet", "--detach", base_sha, cwd=path)
  # git am preserves each patch's author metadata but still needs a local
  # committer identity to replay it in this isolated verification repository.
  # This synthetic identity is confined to temporary replay commits and never
  # changes the source patch or its recorded author.
  git("config", "user.name", "narupilot patch verifier", cwd=path)
  git("config", "user.email", "narupilot-patch-verifier@users.noreply.github.com", cwd=path)


def sanitize_worktree(path: Path, suppressed: Sequence[dict[str, str]] | None = None) -> None:
  """Remove reviewed upstream workflows from a generated product worktree.

  The source baseline can reintroduce a previously reviewed workflow at the
  same path. The exact archived copy remains in narupilot's operational files;
  this deterministic step keeps that source workflow out of candidate trees.
  New, unreviewed workflow paths still fail closed during manifest validation.
  """
  entries = suppressed if suppressed is not None else _read_suppressed_workflows()
  for item in entries:
    result = git("-C", str(path), "ls-files", "--error-unmatch", "--", item["path"], check=False)
    if result.returncode == 0:
      git("-C", str(path), "rm", "--quiet", "--force", "--", item["path"])
  staged = git("-C", str(path), "diff", "--cached", "--quiet", check=False)
  if staged.returncode == 1:
    git(
      "-C", str(path), "-c", "user.name=narupilot workflow sanitizer",
      "-c", "user.email=narupilot-patch-verifier@users.noreply.github.com",
      "commit", "--quiet", "--no-gpg-sign", "-m", "narupilot: suppress reviewed upstream workflows",
    )


def _audit_dependencies(candidate: Path, base_sha: str, selected: list[tuple[str, str, dict[str, Any], Path]]) -> None:
  """Replay dependency subsets in the disposable repository after full verification."""
  refs = [f"{patch_id}@{version}" for patch_id, version, _, _ in selected]
  # The canonical replay already established every prefix. Reuse those commits
  # to avoid replaying an unchanged prefix for each audit.
  commits = git("rev-list", "--reverse", f"{base_sha}..HEAD", cwd=candidate).stdout.decode("ascii").splitlines()
  if len(commits) != len(refs):
    raise PatchStackError("의존성 검사: 정규 재생 커밋 수가 패치 수와 다릅니다")
  prefixes = [base_sha, *commits]
  entries = dict(zip(refs, selected, strict=True))
  dependencies = {ref: set(entry[2].get("depends_on", [])) for ref, entry in entries.items()}
  verified: set[tuple[str, ...]] = set()

  def changed_modes(commit: str) -> dict[bytes, tuple[bytes, bytes]]:
    # git am can succeed with a warning when a mode change is already present.
    raw = git("diff-tree", "--no-commit-id", "--no-renames", "-r", "--raw", "-z", commit, cwd=candidate).stdout
    fields = raw.split(b"\0")[:-1]
    modes = {}
    for metadata, path in zip(fields[::2], fields[1::2], strict=True):
      before, after = metadata[1:].split()[:2]
      modes[path] = (before, after)
    return modes

  canonical_modes = {ref: changed_modes(commit) for ref, commit in zip(refs, commits, strict=True)}

  def replay(wanted: set[str], reason: str) -> None:
    ordered = tuple(ref for ref in refs if ref in wanted)
    if ordered in verified:
      return
    prefix = 0
    while prefix < len(ordered) and ordered[prefix] == refs[prefix]:
      prefix += 1
    if prefix == len(ordered):
      return
    git("reset", "--hard", "--quiet", prefixes[prefix], cwd=candidate)
    for ref in ordered[prefix:]:
      patch = entries[ref][3]
      result = git("am", "--no-gpg-sign", str(patch), cwd=candidate, check=False)
      if result.returncode:
        git("am", "--abort", cwd=candidate, check=False)
        detail = (result.stderr + result.stdout).decode("utf-8", "replace").strip()
        raise PatchStackError(f"의존성 검사 실패 ({reason}): 실패 패치 {ref}: {detail}")
      modes = changed_modes("HEAD")
      if modes != canonical_modes[ref]:
        expected = canonical_modes[ref]
        paths = sorted(os.fsdecode(p) for p in modes.keys() | expected.keys() if modes.get(p) != expected.get(p))
        raise PatchStackError(f"의존성 검사 실패 ({reason}): {ref} 변경 경로 또는 파일 모드 불일치: {', '.join(paths)}")
    verified.add(ordered)

  for target in refs:
    required = {target}
    for ref in reversed(refs):
      if ref in required:
        required.update(dependencies[ref])
    replay(required, f"{target} 및 선언된 선행 패치")

    removed = {target}
    for ref in refs:
      if dependencies[ref] & removed:
        removed.add(ref)
    replay(set(refs) - removed, f"{target} 및 종속 패치 제거")


def verify(channel: str, base: str, expected: str, *, check_dependencies: bool = False) -> None:
  patterns = _read_patterns(channel=channel)
  suppressed = _read_suppressed_workflows()
  entries = _entries(_read_json(CATALOG))
  selected = _read_series(channel, entries, patterns, suppressed)
  base_sha = _resolve_commit(base)
  expected_sha = _resolve_commit(expected)
  if git("merge-base", "--is-ancestor", base_sha, expected_sha, check=False).returncode != 0:
    raise PatchStackError(f"기준 커밋 {base_sha}가 예상 결과 {expected_sha}의 조상이 아닙니다")

  suppressed_paths = _validate_suppressed_workflows(base_sha, expected_sha, patterns, suppressed)
  expected_tree = _filtered_tree(expected_sha, patterns, suppressed_paths)
  with tempfile.TemporaryDirectory(prefix="narupilot-patch-check-") as temp:
    candidate = Path(temp) / "candidate"
    _isolated_candidate(candidate, base_sha)
    for patch_id, version, _, patch in selected:
      ref = f"{patch_id}@{version}"
      result = git("-C", str(candidate), "am", "--no-gpg-sign", str(patch), check=False)
      if result.returncode:
        detail = result.stderr.decode("utf-8", "replace").strip()
        git("-C", str(candidate), "am", "--abort", check=False)
        raise PatchStackError(f"패치 적용 충돌/실패: {ref}: {detail}")
    replay_head = git("rev-parse", "HEAD", cwd=candidate).stdout.decode("ascii").strip() if check_dependencies else None
    sanitize_worktree(candidate, suppressed)
    actual_tree = _filtered_tree("HEAD", patterns, suppressed_paths, cwd=candidate)
    if actual_tree != expected_tree:
      missing = sorted(expected_tree.keys() - actual_tree.keys())
      extra = sorted(actual_tree.keys() - expected_tree.keys())
      changed = sorted(k for k in expected_tree.keys() & actual_tree.keys() if expected_tree[k] != actual_tree[k])
      details = []
      if missing:
        details.append("누락=" + ",".join(missing[:10]))
      if extra:
        details.append("추가=" + ",".join(extra[:10]))
      if changed:
        details.append("내용/모드 불일치=" + ",".join(changed[:10]))
      raise PatchStackError(
        f"패치 재생 결과가 예상 제품 트리와 다릅니다 (channel={channel}, base={base_sha}, expected={expected_sha}): "
        + "; ".join(details)
      )
    if replay_head is not None:
      git("reset", "--hard", "--quiet", replay_head, cwd=candidate)
      _audit_dependencies(candidate, base_sha, selected)


def validate(channel: str) -> list[str]:
  patterns = _read_patterns(channel=channel)
  suppressed = _read_suppressed_workflows()
  entries = _entries(_read_json(CATALOG))
  selected = _read_series(channel, entries, patterns, suppressed)
  return [f"{patch_id}@{version}" for patch_id, version, _, _ in selected]


def main(argv: Sequence[str] | None = None) -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  sub = parser.add_subparsers(dest="command", required=True)
  listing = sub.add_parser("list", help="채널별 패치 버전 선택 및 승인 정책 검증")
  listing.add_argument("--channel", choices=sorted(CHANNEL_SERIES), required=True)
  sanitize = sub.add_parser("sanitize", help="검토된 상속 workflow를 생성 후보 worktree에서 제거")
  sanitize.add_argument("--channel", choices=sorted(CHANNEL_SERIES), required=True, help="후보를 생성하는 패치 채널")
  sanitize.add_argument("--root", type=Path, required=True, help="패치가 재생된 임시 worktree")
  check = sub.add_parser("verify", help="clean repo에서 패치를 재생하고 예상 제품 트리와 비교")
  check.add_argument("--channel", choices=sorted(CHANNEL_SERIES), required=True)
  check.add_argument("--base", required=True, help="패치를 적용할 upstream 커밋 SHA 또는 ref")
  check.add_argument("--expected", required=True, help="비교할 통합 결과 커밋 SHA 또는 ref")
  check.add_argument("--check-dependencies", action="store_true", help="전체 검증 후 선언된 의존성과 패치 제거 재생도 검사")
  args = parser.parse_args(argv)
  try:
    if args.command == "list":
      refs = validate(args.channel)
      print(f"{args.channel}: " + " -> ".join(refs))
    elif args.command == "sanitize":
      validate(args.channel)
      suppressed = _read_suppressed_workflows()
      sanitize_worktree(args.root, suppressed)
      print("patch-stack: reviewed inherited workflows removed from candidate worktree")
    else:
      verify(args.channel, args.base, args.expected, check_dependencies=args.check_dependencies)
      print(f"patch-stack: 통과: {args.channel} {args.expected} 제품 트리가 고정 패치 재생 결과와 일치합니다")
      if args.check_dependencies:
        print("patch-stack: 선언한 의존성만 포함한 재생과 각 패치 및 종속 패치 제거 후 재생을 확인했습니다")
  except PatchStackError as exc:
    print(f"patch-stack: 실패: {exc}", file=sys.stderr)
    return 1
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
