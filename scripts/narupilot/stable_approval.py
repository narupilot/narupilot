"""Validate a stable patch-series change against the exact dev CI candidate."""

from __future__ import annotations

import argparse
import hashlib
import importlib.util
import json
import os
import re
import subprocess
import sys
from collections.abc import Callable
from dataclasses import dataclass
from pathlib import Path, PurePosixPath
from typing import Any

PATCH_REF = re.compile(r"^([a-z0-9][a-z0-9._-]*)@(\d+\.\d+\.\d+)$")
PATCH_FILE = re.compile(r"^narupilot/patches/versions/([a-z0-9][a-z0-9._-]*)/(\d+\.\d+\.\d+)\.patch$")
CATALOG = "narupilot/patches/catalog.json"
STABLE_SERIES = "narupilot/patches/stable.series"
DEV_SERIES = "narupilot/patches/dev.series"
VERSIONS_ROOT = "narupilot/patches/versions/"
# README.md is the generated channel-selection view. Its contents are checked
# against both exact channel series by the read-only main operations PR check.
ALLOWED_CHANGED = {CATALOG, STABLE_SERIES, "README.md"}
# These exact read-only workflow/validator regressions accompany the first
# dev-only catalog synchronization after the branch-name transition. They may
# share that non-stable PR; no other operational code is exempt from approval.
EXPERIMENTAL_SYNC_OPERATIONAL_FIX_FILES = {
  ".github/workflows/narupilot-main-ops-pr.yml",
  ".github/workflows/narupilot-stable-approval.yml",
  "scripts/narupilot/stable_approval.py",
  "tests/narupilot/test_branch_migration_workflows.py",
  "tests/narupilot/test_stable_approval.py",
}


class ApprovalError(ValueError):
  """An unsafe or invalid stable approval transition."""


@dataclass(frozen=True)
class Version:
  patch_id: str
  version: str
  value: dict[str, Any]
  artifact: bytes

  @property
  def ref(self) -> str:
    return f"{self.patch_id}@{self.version}"


def parse_series(content: bytes, label: str) -> list[str]:
  try:
    lines = content.decode("utf-8").splitlines()
  except UnicodeDecodeError as exc:
    raise ApprovalError(f"{label} must be UTF-8") from exc
  refs: list[str] = []
  seen_ids: set[str] = set()
  for lineno, raw in enumerate(lines, 1):
    value = raw.strip()
    if not value or value.startswith("#"):
      continue
    match = PATCH_REF.fullmatch(value)
    if not match:
      raise ApprovalError(f"invalid {label} ref at line {lineno}: {value}")
    patch_id = match.group(1)
    if patch_id in seen_ids:
      raise ApprovalError(f"{label} selects multiple versions of {patch_id}")
    seen_ids.add(patch_id)
    refs.append(value)
  return refs


def _catalog_versions(catalog_bytes: bytes, get_artifact: Callable[[str], bytes], label: str) -> dict[str, Version]:
  try:
    catalog = json.loads(catalog_bytes)
  except (UnicodeDecodeError, json.JSONDecodeError) as exc:
    raise ApprovalError(f"{label} catalog is invalid JSON") from exc
  if not isinstance(catalog, dict) or catalog.get("schema_version") != 1 or not isinstance(catalog.get("patches"), list):
    raise ApprovalError(f"{label} catalog schema is unsupported")
  result: dict[str, Version] = {}
  seen_ids: set[str] = set()
  for item in catalog["patches"]:
    if not isinstance(item, dict):
      raise ApprovalError(f"{label} catalog patch entry must be an object")
    patch_id = item.get("id")
    if not isinstance(patch_id, str) or not re.fullmatch(r"[a-z0-9][a-z0-9._-]*", patch_id) or patch_id in seen_ids:
      raise ApprovalError(f"{label} catalog has an invalid or duplicate patch ID: {patch_id!r}")
    seen_ids.add(patch_id)
    versions = item.get("versions")
    if not isinstance(versions, list) or not versions:
      raise ApprovalError(f"{label} catalog has no versions for {patch_id}")
    seen_versions: set[str] = set()
    for value in versions:
      if not isinstance(value, dict):
        raise ApprovalError(f"{label} version record must be an object: {patch_id}")
      version = value.get("version")
      if not isinstance(version, str) or not re.fullmatch(r"\d+\.\d+\.\d+", version) or version in seen_versions:
        raise ApprovalError(f"{label} has an invalid or duplicate version: {patch_id}@{version}")
      seen_versions.add(version)
      ref = f"{patch_id}@{version}"
      relfile = value.get("file")
      if not isinstance(relfile, str):
        raise ApprovalError(f"{label} has no patch file path: {ref}")
      pure = PurePosixPath(relfile)
      if pure.is_absolute() or ".." in pure.parts or not relfile.startswith("versions/") or not relfile.endswith(".patch"):
        raise ApprovalError(f"{label} has an unsafe patch file path: {ref}")
      artifact = get_artifact(f"narupilot/patches/{relfile}")
      digest = value.get("sha256")
      if not isinstance(digest, str) or not re.fullmatch(r"[0-9a-f]{64}", digest) or hashlib.sha256(artifact).hexdigest() != digest:
        raise ApprovalError(f"{label} patch hash does not match bytes: {ref}")
      result[ref] = Version(patch_id, version, value, artifact)
  return result


def _nonapproval(value: dict[str, Any]) -> dict[str, Any]:
  return {key: item for key, item in value.items() if key != "approval"}


def _approved(value: dict[str, Any]) -> bool:
  approval = value.get("approval")
  return (
    isinstance(approval, dict)
    and approval.get("status") == "approved"
    and isinstance(approval.get("approved_by"), str)
    and bool(approval["approved_by"].strip())
    and isinstance(approval.get("approved_at"), str)
    and re.fullmatch(r"\d{4}-\d{2}-\d{2}", approval["approved_at"]) is not None
    and isinstance(approval.get("evidence"), str)
    and bool(approval["evidence"].strip())
  )


def _bind_verified_dev_run(value: dict[str, Any], actor: str, dev_sha: str, run_id: str) -> None:
  approval = value.get("approval")
  if not isinstance(approval, dict) or approval.get("approved_by") != actor:
    raise ApprovalError("approval author does not match PR author")
  if approval.get("dev_ci_sha") != dev_sha or approval.get("dev_ci_run_id") != run_id:
    raise ApprovalError("approval metadata must pin the exact successful current dev CI SHA and run ID")


def is_dev_experimental_catalog_sync(
  *,
  old_catalog: bytes,
  new_catalog: bytes,
  old_series: bytes,
  new_series: bytes,
  old_artifacts: dict[str, bytes],
  new_artifacts: dict[str, bytes],
  dev_catalog: bytes,
  dev_series: bytes,
  dev_artifacts: dict[str, bytes],
  changed_files: set[str],
) -> bool:
  """Identify a pure synchronization of current dev-only experimental versions.

  This is the only catalog-changing PR shape that may skip the stable approval
  transition validator. Existing records, stable selection, approval state,
  and patch bytes must remain unchanged. New experimental records must be exact
  copies of versions present in the current dev catalog.
  """
  if old_series != new_series or CATALOG not in changed_files:
    return False

  old = _catalog_versions(old_catalog, lambda path: old_artifacts[path], "base")
  new = _catalog_versions(new_catalog, lambda path: new_artifacts[path], "PR")
  # Validate the current selection file, but use the full catalog below:
  # historical experimental versions can be synchronized even when no longer
  # selected by dev.series.
  parse_series(dev_series, "verified dev.series")
  dev = _catalog_versions(dev_catalog, lambda path: dev_artifacts[path], "dev")
  stable_refs = parse_series(old_series, "base stable.series")
  if parse_series(new_series, "PR stable.series") != stable_refs:
    return False
  for ref, prior in old.items():
    current = new.get(ref)
    if current is None or current.value != prior.value or current.artifact != prior.artifact:
      return False

  additions = set(new) - set(old)
  if not additions or additions & set(stable_refs):
    return False
  for ref in additions:
    current = new[ref]
    tested = dev.get(ref)
    approval = current.value.get("approval")
    if (
      tested is None
      or current.value != tested.value
      or current.artifact != tested.artifact
      or not isinstance(approval, dict)
      or approval.get("status") != "experimental"
    ):
      return False

  expected_patch_paths = {
    f"narupilot/patches/versions/{new[ref].patch_id}/{new[ref].version}.patch"
    for ref in additions
  }
  changed_patch_paths = {path for path in changed_files if path.startswith(VERSIONS_ROOT)}
  if changed_patch_paths != expected_patch_paths:
    return False

  allowed_changed = {CATALOG, "README.md"} | expected_patch_paths | EXPERIMENTAL_SYNC_OPERATIONAL_FIX_FILES | {
    path for path in changed_files if path.startswith("docs/patches/")
  }
  return changed_files <= allowed_changed


def validate_transition(
  *,
  old_catalog: bytes,
  new_catalog: bytes,
  old_series: bytes,
  new_series: bytes,
  old_artifacts: dict[str, bytes],
  new_artifacts: dict[str, bytes],
  dev_catalog: bytes,
  dev_series: bytes,
  dev_artifacts: dict[str, bytes],
  changed_files: set[str],
  approver: str,
  dev_ci_succeeded: bool,
  dev_ci_sha: str,
  dev_ci_run_id: str,
) -> list[str]:
  """Check a main stable-series PR against a successful exact dev branch CI run.

  The supplied dev snapshot must be the exact current origin/dev head (a caller
  checks its successful workflow id/head/event before invoking this method).
  """
  if not dev_ci_succeeded:
    raise ApprovalError("current dev head has no successful trusted Linux CI run")
  if not re.fullmatch(r"[0-9a-f]{40,64}", dev_ci_sha) or not dev_ci_run_id.isdigit():
    raise ApprovalError("verified dev CI commit SHA or run ID is malformed")
  if not approver.strip():
    raise ApprovalError("PR author is missing")

  def old_file(path: str) -> bytes:
    try:
      return old_artifacts[path]
    except KeyError as exc:
      raise ApprovalError(f"base commit is missing catalog artifact: {path}") from exc

  def new_file(path: str) -> bytes:
    try:
      return new_artifacts[path]
    except KeyError as exc:
      raise ApprovalError(f"PR head is missing catalog artifact: {path}") from exc

  old = _catalog_versions(old_catalog, old_file, "base")
  new = _catalog_versions(new_catalog, new_file, "PR")
  dev = _catalog_versions(dev_catalog, lambda path: dev_artifacts[path], "dev")
  old_refs = parse_series(old_series, "base stable.series")
  new_refs = parse_series(new_series, "PR stable.series")
  dev_refs = parse_series(dev_series, "verified dev.series")
  old_set, new_set, dev_set = set(old_refs), set(new_refs), set(dev_refs)
  if not changed_files:
    raise ApprovalError("stable approval PR contains no changes")

  # Only approval catalog state, stable channel membership, and newly imported
  # immutable patch files and their mandatory documentation may change.
  # The separate required operations check validates links, versions and hashes.
  imported_ids = {new[ref].patch_id for ref in new.keys() - old.keys()}
  docs = {f"docs/patches/{patch_id}.md" for patch_id in imported_ids}
  if imported_ids - {record.patch_id for record in old.values()}:
    docs.add("docs/patches/README.md")
  allowed = ALLOWED_CHANGED | docs | {
    path for path in changed_files
    if path.startswith(VERSIONS_ROOT) and PATCH_FILE.fullmatch(path)
  }
  if not changed_files <= allowed:
    raise ApprovalError(f"stable PR changed unauthorized files: {sorted(changed_files - allowed)}")
  if CATALOG not in changed_files and new_catalog != old_catalog:
    raise ApprovalError("catalog changed without being reported in the PR file set")
  if STABLE_SERIES not in changed_files and new_series != old_series:
    raise ApprovalError("stable.series changed without being reported in the PR file set")

  # Historical records are append-only. Their immutable fields, approval, and
  # patch bytes cannot be edited; approval status may be added only once.
  approval_transitions: set[str] = set()
  for ref, prior in old.items():
    if ref not in new:
      raise ApprovalError(f"catalog version removal is forbidden: {ref}")
    current = new[ref]
    if _nonapproval(prior.value) != _nonapproval(current.value) or prior.artifact != current.artifact:
      raise ApprovalError(f"existing immutable patch version changed: {ref}")
    prior_approval = prior.value.get("approval")
    current_approval = current.value.get("approval")
    if prior_approval == current_approval:
      continue
    if isinstance(prior_approval, dict) and prior_approval.get("status") == "approved":
      raise ApprovalError(f"existing stable approval is immutable: {ref}")
    if not _approved(current.value):
      raise ApprovalError(f"approval metadata may only transition to a complete approved record: {ref}")
    _bind_verified_dev_run(current.value, approver, dev_ci_sha, dev_ci_run_id)
    approval_transitions.add(ref)

  new_versions = set(new) - set(old)
  for ref in new_versions:
    record = new[ref]
    if not _approved(record.value):
      raise ApprovalError(f"new catalog version must be approved in this PR: {ref}")
    _bind_verified_dev_run(record.value, approver, dev_ci_sha, dev_ci_run_id)
    approval_transitions.add(ref)
    matching_path = f"narupilot/patches/versions/{record.patch_id}/{record.version}.patch"
    if record.value.get("file") != f"versions/{record.patch_id}/{record.version}.patch":
      raise ApprovalError(f"new immutable patch must use its canonical ID/version path: {ref}")
    if matching_path not in changed_files or matching_path not in new_artifacts or matching_path in old_artifacts:
      raise ApprovalError(f"new patch bytes must be added under the exact version path: {ref}")

  # A catalog-only edit cannot sneak in unused product patches. Newly imported
  # versions must be selected by stable or be a selected dependency.
  selected_closure: set[str] = set()
  for ref in new_refs:
    if ref not in new:
      raise ApprovalError(f"stable.series references a missing catalog version: {ref}")
    record = new[ref]
    if not _approved(record.value):
      raise ApprovalError(f"stable.series selects an unapproved patch: {ref}")
    deps = record.value.get("depends_on", [])
    if not isinstance(deps, list) or any(not isinstance(dep, str) for dep in deps):
      raise ApprovalError(f"invalid dependency list: {ref}")
    selected_closure.add(ref)
    for dep in deps:
      if dep not in new_refs[:new_refs.index(ref)]:
        raise ApprovalError(f"stable dependency must be selected earlier in stable.series: {ref} -> {dep}")
  if not new_versions <= selected_closure:
    raise ApprovalError(f"new catalog versions are not selected by stable: {sorted(new_versions - selected_closure)}")

  # Every newly selected/restored stable ref and its dependency closure must
  # exactly match the dev series that passed CI at the captured dev branch SHA.
  transitioned_refs = new_set - old_set
  if not approval_transitions <= new_set:
    raise ApprovalError(f"new approvals must be selected by stable.series: {sorted(approval_transitions - new_set)}")
  to_prove: set[str] = set()
  pending: list[str] = []
  for ref in transitioned_refs:
    if ref not in dev_set:
      raise ApprovalError(f"new or restored stable ref is not selected by verified dev: {ref}")
    to_prove.add(ref)
    pending.append(ref)
  while pending:
    ref = pending.pop()
    if ref not in dev_set or ref not in dev:
      raise ApprovalError(f"stable ref/dependency is absent from exact verified dev series: {ref}")
    proposed = new.get(ref)
    tested = dev[ref]
    if proposed is None or _nonapproval(proposed.value) != _nonapproval(tested.value) or proposed.artifact != tested.artifact:
      raise ApprovalError(f"stable patch bytes or dependency metadata differ from verified dev: {ref}")
    for dep in proposed.value.get("depends_on", []):
      if dep not in new_refs[:new_refs.index(ref)]:
        raise ApprovalError(f"stable dependency must precede dependent patch: {ref} -> {dep}")
      if dep not in dev_refs[:dev_refs.index(ref)]:
        raise ApprovalError(f"verified dev dependency order differs from stable selection: {ref} -> {dep}")
      if dep not in to_prove:
        to_prove.add(dep)
        pending.append(dep)

  # Verify that every changed patch path corresponds to a newly cataloged
  # immutable version and is byte-identical to the CI-verified dev artifact.
  changed_patch_paths = {path for path in changed_files if path.startswith(VERSIONS_ROOT)}
  expected_changed_paths = {
    f"narupilot/patches/versions/{new[ref].patch_id}/{new[ref].version}.patch"
    for ref in new_versions
  }
  if changed_patch_paths != expected_changed_paths:
    raise ApprovalError("patch artifact changes must exactly match newly cataloged immutable versions")
  for ref in new_versions:
    if new[ref].artifact != dev[ref].artifact:
      raise ApprovalError(f"new stable patch bytes are not identical to verified dev: {ref}")

  return new_refs


def _git(*args: str) -> bytes:
  result = subprocess.run(["git", *args], capture_output=True)
  if result.returncode:
    raise ApprovalError(result.stderr.decode("utf-8", "replace").strip() or f"git {args[0]} failed")
  return result.stdout


def _snapshot(ref: str, series_path: str) -> tuple[bytes, bytes, dict[str, bytes]]:
  catalog = _git("show", f"{ref}:{CATALOG}")
  series = _git("show", f"{ref}:{series_path}")
  raw = json.loads(catalog)
  artifacts: dict[str, bytes] = {}
  for patch in raw["patches"]:
    for version in patch["versions"]:
      path = f"narupilot/patches/{version['file']}"
      artifacts[path] = _git("show", f"{ref}:{path}")
  return catalog, series, artifacts


def validate_git_transition(base_sha: str, head_sha: str, dev_sha: str, approver: str,
                            dev_ci_succeeded: bool, dev_ci_run_id: str,
                            cwd: Path | None = None) -> list[str]:
  def git_at(*args: str) -> bytes:
    result = subprocess.run(["git", *args], cwd=cwd, capture_output=True)
    if result.returncode:
      raise ApprovalError(result.stderr.decode("utf-8", "replace").strip() or "git operation failed")
    return result.stdout

  changed = set(git_at("diff", "--name-only", f"{base_sha}...{head_sha}").decode().splitlines())
  for path in changed:
    if path.startswith("docs/patches/") and not git_at("ls-tree", head_sha, "--", path).startswith(b"100644 blob "):
      raise ApprovalError(f"stable patch documentation must be a regular file: {path}")
  old_catalog, old_series, old_artifacts = _snapshot(base_sha, STABLE_SERIES)
  new_catalog, new_series, new_artifacts = _snapshot(head_sha, STABLE_SERIES)
  dev_catalog, dev_series, dev_artifacts = _snapshot(dev_sha, DEV_SERIES)
  return validate_transition(
    old_catalog=old_catalog, new_catalog=new_catalog, old_series=old_series, new_series=new_series,
    old_artifacts=old_artifacts, new_artifacts=new_artifacts, dev_catalog=dev_catalog,
    dev_series=dev_series, dev_artifacts=dev_artifacts, changed_files=changed,
    approver=approver, dev_ci_succeeded=dev_ci_succeeded,
    dev_ci_sha=dev_sha, dev_ci_run_id=dev_ci_run_id,
  )


def replay_stable_series(source_sha: str, repo_root: Path | None = None) -> str:
  """Replay stable with the same plain `git am` path used by patch_stack."""
  repo_root = (repo_root or Path.cwd()).resolve()
  try:
    module_spec = importlib.util.spec_from_file_location("narupilot_patch_stack", repo_root / "scripts/narupilot/patch_stack.py")
    if module_spec is None or module_spec.loader is None:
      raise ApprovalError("could not load the canonical patch replay tool")
    module = importlib.util.module_from_spec(module_spec)
    sys.modules[module_spec.name] = module
    module_spec.loader.exec_module(module)
    selected = module._read_series(
      "stable", module._entries(module._read_json(module.CATALOG)),
      module._read_patterns(), module._read_suppressed_workflows()
    )
  except Exception as exc:
    if isinstance(exc, ApprovalError):
      raise
    raise ApprovalError(f"stable catalog/series validation failed: {exc}") from exc

  import tempfile

  with tempfile.TemporaryDirectory(prefix="narupilot-stable-replay-") as tmp:
    candidate = Path(tmp) / "candidate"
    hooks = Path(tmp) / "hooks"
    hooks.mkdir()
    env = os.environ.copy()
    # Product replay validates Git objects and patch bytes only. Avoid LFS
    # smudging so an approval check never needs credentials or downloads from
    # the upstream LFS store.
    env["GIT_LFS_SKIP_SMUDGE"] = "1"
    env["GIT_LFS_SKIP_PUSH"] = "1"
    # `git am` preserves the patch author, but a clean Actions runner may have
    # no committer identity configured. Keep this synthetic identity scoped to
    # the temporary replay commit; it does not rewrite the patch author.
    env["GIT_COMMITTER_NAME"] = "narupilot stable replay"
    env["GIT_COMMITTER_EMAIL"] = "narupilot-stable-replay@users.noreply.github.com"
    result = subprocess.run(["git", "-C", str(repo_root), "-c", f"core.hooksPath={hooks}",
                             "worktree", "add", "--quiet", "--detach", str(candidate), source_sha],
                           capture_output=True, env=env)
    if result.returncode:
      # `worktree add` can register metadata before a checkout failure. Prune
      # any incomplete registration before the temporary directory disappears.
      subprocess.run(["git", "-C", str(repo_root), "-c", f"core.hooksPath={hooks}",
                      "worktree", "prune"], stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, env=env)
      raise ApprovalError(f"could not create upstream replay worktree: {result.stderr.decode(errors='replace').strip()}")
    try:
      for patch_id, version, _, patch in selected:
        result = subprocess.run(["git", "-C", str(candidate), "-c", f"core.hooksPath={hooks}",
                                 "am", "--no-gpg-sign", str(patch)],
                               capture_output=True, env=env)
        if result.returncode:
          subprocess.run(["git", "-C", str(candidate), "am", "--abort"], stdout=subprocess.DEVNULL,
                         stderr=subprocess.DEVNULL, env=env)
          raise ApprovalError(
            f"stable patch replay failed at {patch_id}@{version}: {result.stderr.decode(errors='replace').strip()}"
          )
      sanitize = subprocess.run([sys.executable, str(repo_root / "scripts/narupilot/patch_stack.py"),
                                 "sanitize", "--channel", "stable", "--root", str(candidate)], cwd=repo_root,
                                capture_output=True, env=env)
      if sanitize.returncode:
        raise ApprovalError(f"canonical workflow sanitization failed: {sanitize.stderr.decode(errors='replace').strip()}")
      candidate_sha = subprocess.check_output(["git", "-C", str(candidate), "rev-parse", "HEAD"],
                                              text=True, env=env).strip()
      verify = subprocess.run([sys.executable, str(repo_root / "scripts/narupilot/patch_stack.py"),
                               "verify", "--channel", "stable", "--base", source_sha,
                               "--expected", candidate_sha], cwd=repo_root,
                              capture_output=True, env=env)
      if verify.returncode:
        raise ApprovalError(f"canonical stable replay verification failed: {verify.stderr.decode(errors='replace').strip()}")
      return candidate_sha
    finally:
      removal = subprocess.run(["git", "-C", str(repo_root), "-c", f"core.hooksPath={hooks}",
                                "worktree", "remove", "--force", str(candidate)],
                               stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=env)
      prune = subprocess.run(["git", "-C", str(repo_root), "-c", f"core.hooksPath={hooks}",
                              "worktree", "prune"], stdout=subprocess.DEVNULL,
                             stderr=subprocess.PIPE, env=env)
      if removal.returncode or prune.returncode:
        detail = (removal.stderr + prune.stderr).decode("utf-8", "replace").strip()
        raise ApprovalError(f"temporary stable replay worktree cleanup failed: {detail}")


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--base", required=True, help="main base SHA")
  parser.add_argument("--head", required=True, help="stable approval PR head SHA")
  parser.add_argument("--dev", required=True, help="exact current dev branch head SHA")
  parser.add_argument("--approver", required=True, help="stable approval PR author")
  parser.add_argument("--dev-ci-succeeded", action="store_true", help="only after trusted workflow ID/head checks")
  parser.add_argument("--dev-ci-run-id", required=True, help="successful trusted workflow run ID for exact dev head")
  parser.add_argument("--upstream", help="accepted upstream SHA to replay the resulting stable series")
  args = parser.parse_args(argv)
  try:
    refs = validate_git_transition(args.base, args.head, args.dev, args.approver,
                                   args.dev_ci_succeeded, args.dev_ci_run_id)
    if args.upstream:
      candidate = replay_stable_series(args.upstream)
  except (ApprovalError, KeyError, TypeError, json.JSONDecodeError) as exc:
    print(f"stable approval rejected: {exc}", file=sys.stderr)
    return 1
  suffix = f"; replay candidate {candidate}" if args.upstream else ""
  print(f"stable approval transition valid: {len(refs)} selected refs{suffix}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
