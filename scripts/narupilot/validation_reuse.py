#!/usr/bin/env python3
"""Conservatively reuse a successful full Linux validation run.

This helper treats artifacts as inert JSON. GitHub's run, PR, artifact, job, and
step APIs are authoritative for identity and success; evidence JSON contains
only tree and toolchain facts collected after the run's checks completed.
"""
from __future__ import annotations

import argparse
import datetime as dt
import json
import os
import re
import subprocess
import sys
import zipfile
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from io import BytesIO
from pathlib import Path
from typing import Any


SCHEMA = 1
EVIDENCE_FILE = "evidence.json"
WORKFLOW_PATH = ".github/workflows/narupilot-dev-ci.yml"
POLICY_PATHS = (
  WORKFLOW_PATH,
  ".github/workflows/narupilot-rebuild.yml",
  ".github/workflows/narupilot-channel.yml",
  "scripts/narupilot/build_cache.py",
  "scripts/narupilot/artifact_cache.py",
  "scripts/narupilot/model_artifact_restore.py",
  "scripts/narupilot/model_build_cache.py",
  "scripts/narupilot/change_scope.py",
  "scripts/narupilot/patch_stack.py",
  "scripts/narupilot/validation_reuse.py",
  "scripts/narupilot/model_cache.py",
  "pyproject.toml",
  "uv.lock",
  "SConstruct",
)
MAX_EVIDENCE_BYTES = 64 * 1024
DEFAULT_MAX_AGE_SECONDS = 24 * 60 * 60
REQUIRED_STEPS = (
  "Static analysis",
  "Build Linux targets",
  "Run unit and integration tests",
  "Run safety and vehicle regression tests",
  "Run narupilot documentation and automation regression checks",
)
RENDER_STEP = "Render Mici branding screens with upstream replay"
FULL_JOB_NAME = "Linux build, patch replay and regression tests"
DEV_WORKFLOW_ID = 445609327
CHANNEL_WORKFLOW_PATH = ".github/workflows/narupilot-channel.yml"
CHANNEL_SHARED_PATHS = (
  WORKFLOW_PATH,
  "scripts/narupilot/validation_reuse.py",
  "scripts/narupilot/build_cache.py",
  "scripts/narupilot/change_scope.py",
  "tools/op.sh",
  "scripts/lint/lint.sh",
  "pyproject.toml",
  "uv.lock",
  "SConstruct",
)
CHANNEL_STEP_PAIRS = (
  ("Install Linux build dependencies", "Install Linux build dependencies"),
  ("Static analysis", "Static analysis"),
  ("Build Linux targets", "Linux build"),
  ("Run unit and integration tests", "Unit and integration tests"),
  ("Install pinned pytest for safety regressions", "Install pinned pytest for safety regressions"),
  ("Run safety and vehicle regression tests", "Safety and vehicle regression tests"),
)
CHANNEL_SOURCE_STEPS = (
  "Fetch narupilot source mirror and verify patch tree",
  "Verify pinned submodules and read-only LFS assets",
  "Record full Linux verification inputs",
  "Store Linux verification inputs",
)


@dataclass(frozen=True)
class Decision:
  reuse: bool
  reasons: tuple[str, ...] = ()


def _parse_time(value: str | None) -> dt.datetime | None:
  if not value:
    return None
  try:
    parsed = dt.datetime.fromisoformat(value.replace("Z", "+00:00"))
  except ValueError:
    return None
  if parsed.tzinfo is None:
    parsed = parsed.replace(tzinfo=dt.timezone.utc)
  return parsed.astimezone(dt.timezone.utc)


def _required_step_conclusions(job: dict[str, Any], render_required: bool) -> dict[str, str | None]:
  names: list[str] = []
  for item in REQUIRED_STEPS:
    names.append(item)
  if render_required:
    names.append(RENDER_STEP)
  actual_steps = job.get("steps", [])
  return {
    name: matches[0].get("conclusion") if len(matches) == 1 else None
    for name in names
    for matches in [[step for step in actual_steps if step.get("name") == name]]
  }


def evaluate_reuse(
  *,
  evidence: dict[str, Any],
  source_run: dict[str, Any],
  source_job: dict[str, Any] | None,
  artifact: dict[str, Any],
  target: dict[str, Any],
  now: dt.datetime | None = None,
  max_age_seconds: int = DEFAULT_MAX_AGE_SECONDS,
) -> Decision:
  """Check all reusable-run invariants from API data and inert evidence."""
  reasons: list[str] = []
  if evidence.get("schema") != SCHEMA:
    reasons.append("unsupported evidence schema")
  run_id = source_run.get("id")
  attempt = source_run.get("run_attempt")
  if evidence.get("run_id") != run_id or evidence.get("attempt") != attempt:
    reasons.append("evidence run id/attempt does not match GitHub run")
  if (artifact.get("workflow_run") or {}).get("id") != run_id or artifact.get("name") != f"linux-evidence-{run_id}-{attempt}":
    reasons.append("evidence artifact is not attached to this exact run attempt")
  if artifact.get("expired") is True:
    reasons.append("evidence artifact expired")
  if source_run.get("status") != "completed" or source_run.get("conclusion") != "success":
    reasons.append("source workflow run did not complete successfully")
  protected_push = target.get("event") == "channel" and source_run.get("event") == evidence.get("event") == "push"
  if not protected_push and (source_run.get("event") != "pull_request" or evidence.get("event") != "pull_request"):
    reasons.append("evidence must come from a full pull_request run; chained proofs are rejected")
  if target.get("event") not in {"push", "pull_request", "channel"}:
    reasons.append("target event type is not eligible for reuse")
  if source_job is None:
    reasons.append("full Linux CI job is missing")
  elif source_job.get("name") != FULL_JOB_NAME or source_job.get("status") != "completed" or source_job.get("conclusion") != "success":
    reasons.append("full Linux CI job did not complete successfully")

  source_repo = source_run.get("repository") or {}
  target_repo = target.get("repository") or {}
  if not source_repo or source_repo.get("full_name") != target_repo.get("full_name"):
    reasons.append("source and target repositories differ")
  head_repo = source_run.get("head_repository") or {}
  if head_repo.get("full_name") != (source_repo.get("full_name") or target_repo.get("full_name")):
    reasons.append("fork-originated run is not reusable")

  workflow_id = source_run.get("workflow_id")
  workflow_path = source_run.get("path")
  if workflow_id != target.get("workflow_id") or workflow_path != target.get("workflow_path"):
    reasons.append("workflow id/path changed")
  if evidence.get("workflow_id") != workflow_id or evidence.get("workflow_path") != workflow_path:
    reasons.append("evidence workflow id/path does not match GitHub run")
  if evidence.get("repo") != (source_repo.get("full_name") or target_repo.get("full_name")):
    reasons.append("evidence repository does not match GitHub run")

  source_pr = target.get("source_pr")
  if protected_push:
    if (source_run.get("head_branch") != "dev-source" or evidence.get("base_ref") != "dev-source"
        or evidence.get("pr_number") is not None or source_run.get("head_sha") != target.get("source_head_sha")):
      reasons.append("source push is not the exact protected dev-source snapshot")
  elif source_pr is None:
    reasons.append("source workflow run has no matching GitHub PR association")
  else:
    if not source_pr.get("merged_at") or source_pr.get("number") != evidence.get("pr_number"):
      reasons.append("source PR is not the merged PR recorded by the run")
    if source_pr.get("head", {}).get("sha") != source_run.get("head_sha"):
      reasons.append("source PR head SHA differs from run head SHA")
    if source_pr.get("head", {}).get("sha") != evidence.get("head_sha"):
      reasons.append("source PR API head differs from evidence head")
    if source_pr.get("base", {}).get("ref") != evidence.get("base_ref"):
      reasons.append("source PR base differs from recorded base")
    if source_pr.get("base", {}).get("ref") != target.get("trusted_base_ref"):
      reasons.append("source PR base does not match the verifier's trusted base")
    if source_run.get("head_repository", {}).get("full_name") != source_repo.get("full_name"):
      reasons.append("source PR head is not from this repository")
    if source_pr.get("head", {}).get("repo", {}).get("full_name") != source_repo.get("full_name"):
      reasons.append("source PR is from a fork")

  if evidence.get("head_sha") != target.get("source_head_sha"):
    reasons.append("PR head is not the protected merge's verified source head")
  if evidence.get("test_tree_sha") != target.get("test_tree_sha"):
    reasons.append("tested tree differs from target tree")
  if evidence.get("workflow_blob") != target.get("workflow_blob"):
    reasons.append("CI workflow blob differs from protected verifier")
  if evidence.get("policy_base_hashes") != evidence.get("policy_test_hashes"):
    reasons.append("PR changed a validation/cache policy file")
  if evidence.get("policy_base_hashes") != target.get("policy_base_hashes"):
    reasons.append("validation/cache policy differs from trusted base")

  target_base_ref = target.get("target_base_ref")
  if target_base_ref is not None and target_base_ref != target.get("trusted_base_ref"):
    reasons.append("target branch does not match the verifier's trusted base")
  if evidence.get("base_sha") != target.get("trusted_source_base_sha"):
    reasons.append("source validation base is not the protected PR base")

  image = evidence.get("runner_image") or {}
  if image.get("os") != target.get("image_os") or image.get("version") != target.get("image_version"):
    reasons.append("GitHub runner image changed")
  for key in ("toolchain_digest", "dependency_digest"):
    if not evidence.get(key) or evidence.get(key) != target.get(key):
      reasons.append(f"{key.replace('_', ' ')} differs or is missing")

  render_required = bool(target.get("render_required"))
  if bool(evidence.get("render_required")) != render_required:
    reasons.append("render requirement changed")
  if source_job is not None:
    for name, conclusion in _required_step_conclusions(source_job, render_required).items():
      if conclusion != "success":
        reasons.append(f"required full-validation step was missing, skipped, or failed: {name}")

  source_time = _parse_time(source_run.get("created_at"))
  now = (now or dt.datetime.now(dt.timezone.utc)).astimezone(dt.timezone.utc)
  if source_time is None or (now - source_time).total_seconds() > max_age_seconds or source_time > now:
    reasons.append("validation evidence is stale or has an invalid timestamp")
  return Decision(not reasons, tuple(dict.fromkeys(reasons)))


def _run(command: list[str], *, check: bool = True, binary: bool = False, input_text: str | None = None) -> bytes | str:
  proc = subprocess.run(command, check=False, capture_output=True, text=not binary, input=input_text)
  if check and proc.returncode:
    stderr = proc.stderr.decode(errors="replace") if isinstance(proc.stderr, bytes) else proc.stderr
    raise RuntimeError(stderr.strip() or "command failed: " + " ".join(command))
  if binary:
    return proc.stdout
  return proc.stdout.strip()


def _gh_api(endpoint: str, *, binary: bool = False) -> Any:
  result = _run(["gh", "api", endpoint], binary=binary)
  if binary:
    return result
  return json.loads(result)


def _git(ref: str) -> str:
  return str(_run(["git", "rev-parse", "--verify", ref]))


def _blob_map(ref: str, paths: tuple[str, ...] = POLICY_PATHS) -> dict[str, str | None]:
  # Query the immutable tree once. Missing optional inputs remain explicit.
  values: dict[str, str | None] = dict.fromkeys(paths)
  rows = _run(["git", "ls-tree", "-z", ref, "--", *paths])
  for row in str(rows).split("\0"):
    if row:
      metadata, path = row.split("\t", 1)
      if path not in values or values[path] is not None:
        raise RuntimeError("unexpected validation input in Git tree")
      values[path] = metadata.split()[2]
  return values


def _event(path: str) -> dict[str, Any]:
  return json.loads(Path(path).read_text(encoding="utf-8"))


def _bool_env(name: str) -> bool:
  return os.environ.get(name, "false").strip().lower() in {"1", "true", "yes"}


def _required_source_job(jobs: list[dict[str, Any]], render_required: bool) -> dict[str, Any] | None:
  candidates = [job for job in jobs if job.get("name") == FULL_JOB_NAME]
  if len(candidates) != 1:
    return None
  job = candidates[0]
  required = _required_step_conclusions(job, render_required)
  return job if job.get("status") == "completed" and job.get("conclusion") == "success" and all(
    value == "success" for value in required.values()
  ) else None


def _record(args: argparse.Namespace) -> None:
  repo = os.environ["GITHUB_REPOSITORY"]
  run_id = int(os.environ["GITHUB_RUN_ID"])
  attempt = int(os.environ["GITHUB_RUN_ATTEMPT"])
  event_name = os.environ.get("GITHUB_EVENT_NAME", "")
  event = _event(os.environ["GITHUB_EVENT_PATH"])
  pr = event.get("pull_request") or {}
  if event_name == "pull_request":
    base, head = pr.get("base") or {}, pr.get("head") or {}
    base_sha, head_sha, base_ref = base.get("sha"), head.get("sha"), base.get("ref")
  elif event_name == "push" and event.get("ref") == os.environ.get("GITHUB_REF") == "refs/heads/dev-source":
    base_sha, head_sha, base_ref = event.get("before"), event.get("after"), "dev-source"
    if head_sha != os.environ.get("GITHUB_SHA") or base_sha != _git("HEAD^1"):
      raise RuntimeError("protected push does not match its exact checkout and first parent")
  else:
    raise RuntimeError("record only accepts pull_request or protected dev-source push CI")
  if not base_sha or not head_sha or not base_ref:
    raise RuntimeError("GitHub event has no complete run base/head identity")
  run = _gh_api(f"repos/{repo}/actions/runs/{run_id}")
  if run.get("event") != event_name or run.get("run_attempt") != attempt or run.get("head_sha") != head_sha:
    raise RuntimeError("current GitHub run does not match event identity")
  if event_name == "push" and (run.get("head_branch") != base_ref or run.get("workflow_id") != DEV_WORKFLOW_ID
                               or run.get("path") != WORKFLOW_PATH):
    raise RuntimeError("current GitHub run is not protected dev-source CI")
  if run.get("repository", {}).get("full_name") != repo or run.get("head_repository", {}).get("full_name") != repo:
    raise RuntimeError("cross-repository PR runs cannot produce reusable evidence")
  # The record step runs before the job completes. The consumer rechecks the
  # completed job and each required step through the GitHub API.
  workflow_path = run.get("path")
  if not workflow_path:
    raise RuntimeError("GitHub run did not report workflow path")
  # This workflow deliberately checks out pull_request.head.sha (not the
  # synthetic github.sha merge ref), so HEAD is the exact tree that ran CI.
  test_sha = _git("HEAD")
  test_tree = _git(f"{test_sha}^{{tree}}")
  if test_sha != head_sha:
    raise RuntimeError("checkout changed after Linux validation")
  head_tree = _git(f"{head_sha}^{{tree}}")
  base_tree = _git(f"{base_sha}^{{tree}}")
  policy_base = _blob_map(base_sha)
  policy_test = _blob_map(test_sha)
  evidence = {
    "schema": SCHEMA,
    "repo": repo,
    "run_id": run_id,
    "attempt": attempt,
    "workflow_id": run.get("workflow_id"),
    "workflow_path": workflow_path,
    "event": event_name,
    "pr_number": pr.get("number"),
    "base_ref": base_ref,
    "base_sha": base_sha,
    "target_base_sha": base_sha,
    "base_tree_sha": base_tree,
    "head_sha": head_sha,
    "head_tree_sha": head_tree,
    "test_sha": test_sha,
    "test_tree_sha": test_tree,
    "workflow_blob": _blob_map(test_sha, (workflow_path,)).get(workflow_path),
    "policy_base_hashes": policy_base,
    "policy_test_hashes": policy_test,
    "runner_image": {"os": os.environ.get("ImageOS"), "version": os.environ.get("ImageVersion")},
    "toolchain_digest": os.environ.get("NARUPILOT_TOOLCHAIN"),
    "dependency_digest": os.environ.get("NARUPILOT_DEPS"),
    "render_required": _bool_env("NARUPILOT_RENDER"),
    "created_at": run.get("created_at"),
  }
  if not evidence["runner_image"]["os"] or not evidence["runner_image"]["version"]:
    raise RuntimeError("runner image identity is missing")
  if not evidence["toolchain_digest"] or not evidence["dependency_digest"]:
    raise RuntimeError("toolchain or dependency digest is missing")
  args.output.parent.mkdir(parents=True, exist_ok=True)
  args.output.write_text(json.dumps(evidence, sort_keys=True, separators=(",", ":")) + "\n", encoding="utf-8")


def _pull_request_for_commit(repo: str, merge_sha: str, expected_head: str | None = None) -> dict[str, Any] | None:
  pulls = _gh_api(f"repos/{repo}/commits/{merge_sha}/pulls?per_page=100")
  if not isinstance(pulls, list):
    return None
  matches = [pr for pr in pulls if pr.get("merged_at") and pr.get("merge_commit_sha") == merge_sha
             and (expected_head is None or (pr.get("head") or {}).get("sha") == expected_head)]
  return matches[0] if len(matches) == 1 else None


def _pull_request_by_number(repo: str, number: int) -> dict[str, Any] | None:
  try:
    return _gh_api(f"repos/{repo}/pulls/{number}")
  except Exception:
    return None


def _source_pr_from_evidence(repo: str, evidence: dict[str, Any]) -> dict[str, Any] | None:
  """Resolve the recorded PR directly; workflow-run pull_requests can be empty.

  Once a head branch is deleted GitHub may omit the run's compact PR
  association. The run artifact records the PR number, and the PR API record
  plus the merge-commit association endpoint provide the durable identity.
  """
  try:
    number = int(evidence["pr_number"])
  except (KeyError, TypeError, ValueError):
    return None
  pr = _pull_request_by_number(repo, number)
  if not pr or not pr.get("merged_at") or not pr.get("merge_commit_sha"):
    return None
  associated = _pull_request_for_commit(repo, pr["merge_commit_sha"], evidence.get("head_sha"))
  if not associated or associated.get("number") != number:
    return None
  return pr


def _source_head_for_target(event_name: str, event: dict[str, Any], merge_sha: str, repo: str) -> tuple[str, str, str, str]:
  """Return source head, trusted base SHA, target base ref, and test tree SHA."""
  tree = _git(f"{merge_sha}^{{tree}}")
  parents = str(_run(["git", "show", "-s", "--format=%P", merge_sha])).split()
  if event_name == "push":
    if len(parents) != 2:
      raise RuntimeError("protected push is not a two-parent merge commit")
    source_head = parents[1]
    pr = _pull_request_for_commit(repo, merge_sha, source_head)
    if pr is None:
      raise RuntimeError("push merge is not mapped to a unique merged PR")
    target_base_sha = parents[0]
    target_base_ref = (pr.get("base") or {}).get("ref") or ""
    return source_head, target_base_sha, target_base_ref, tree

  if event_name == "pull_request":
    pr_event = event.get("pull_request") or {}
    pr_base = pr_event.get("base") or {}
    pr_head = pr_event.get("head") or {}
    # The PR workflow checks out event.pull_request.head.sha, while github.sha
    # identifies GitHub's synthetic merge commit. Use the event's actual base
    # and compare the checked out head tree to it byte-for-byte at Git tree ID
    # level before considering reuse.
    base_sha = pr_base.get("sha")
    if not base_sha or pr_head.get("sha") != merge_sha or _git("HEAD") != pr_head.get("sha"):
      raise RuntimeError("publisher PR checkout differs from its event head SHA")
    base_tree = _git(f"{base_sha}^{{tree}}")
    if tree != base_tree:
      raise RuntimeError("publisher PR tree differs from its protected base tree")
    base_parents = str(_run(["git", "show", "-s", "--format=%P", base_sha])).split()
    if len(base_parents) != 2:
      raise RuntimeError("publisher PR base is not the protected PR merge required for reuse")
    base_merge_pr = _pull_request_for_commit(repo, base_sha, base_parents[1])
    if base_merge_pr is None or (base_merge_pr.get("head") or {}).get("sha") != base_parents[1]:
      raise RuntimeError("publisher PR base merge is not mapped to its protected PR head")
    return base_parents[1], base_parents[0], (base_merge_pr.get("base") or {}).get("ref") or "", tree

  raise RuntimeError("target event is not an eligible PR or protected push")


def _find_source_run(repo: str, workflow_id: int, source_head: str, current_run_id: int) -> dict[str, Any] | None:
  response = _gh_api(f"repos/{repo}/actions/workflows/{workflow_id}/runs?event=pull_request&head_sha={source_head}&per_page=100")
  runs = response.get("workflow_runs", [])
  matches = [run for run in runs if run.get("id") != current_run_id and run.get("event") == "pull_request"
             and run.get("head_sha") == source_head]
  matches.sort(key=lambda run: run.get("created_at", ""), reverse=True)
  return matches[0] if matches else None


def _artifact_record(repo: str, run: dict[str, Any]) -> tuple[dict[str, Any], dict[str, Any]]:
  run_id, attempt = run["id"], run["run_attempt"]
  expected = f"linux-evidence-{run_id}-{attempt}"
  artifacts = _gh_api(f"repos/{repo}/actions/runs/{run_id}/artifacts?per_page=100").get("artifacts", [])
  matches = [item for item in artifacts if item.get("name") == expected and not item.get("expired")
             and (item.get("workflow_run") or {}).get("id") == run_id]
  if len(matches) != 1:
    raise RuntimeError("exact run-attempt evidence artifact is missing or ambiguous")
  artifact = matches[0]
  if artifact.get("size_in_bytes", 0) > MAX_EVIDENCE_BYTES:
    raise RuntimeError("evidence artifact exceeds size limit")
  archive_url = artifact.get("archive_download_url")
  archive_match = re.fullmatch(rf"https://api\.github\.com/repos/{re.escape(repo)}/actions/artifacts/([1-9][0-9]*)/zip",
                              archive_url or "")
  if archive_match is None or artifact.get("id", int(archive_match[1])) != int(archive_match[1]):
    raise RuntimeError("GitHub artifact archive URL does not identify a repository artifact")
  binary = _gh_api(archive_url.removeprefix("https://api.github.com/"), binary=True)
  with zipfile.ZipFile(BytesIO(binary)) as archive:
    infos = [info for info in archive.infolist() if not info.is_dir()]
    if any(info.file_size > MAX_EVIDENCE_BYTES for info in infos) or sum(info.file_size for info in infos) > MAX_EVIDENCE_BYTES:
      raise RuntimeError("evidence archive expands beyond size limit")
    files = [info.filename for info in infos]
    if files != [EVIDENCE_FILE]:
      raise RuntimeError("evidence artifact must contain only evidence.json")
    content = archive.read(EVIDENCE_FILE)
  if len(content) > MAX_EVIDENCE_BYTES:
    raise RuntimeError("evidence JSON exceeds size limit")
  return json.loads(content), artifact


def _target_context(repo: str, current: dict[str, Any], event_name: str, event: dict[str, Any], merge_sha: str) -> dict[str, Any]:
  source_head, target_base_sha, target_base_ref, test_tree = _source_head_for_target(event_name, event, merge_sha, repo)
  protected_merge = merge_sha if event_name == "push" else event["pull_request"]["base"]["sha"]
  target_pr = _pull_request_for_commit(repo, protected_merge, source_head)
  if (event_name == "push" and target_pr and target_base_ref == "dev-source"
      and (target_pr.get("head") or {}).get("ref") == f"narupilot-publish-dev-{source_head}"
      and _git(f"{target_base_sha}^{{tree}}") == test_tree == _git(f"{source_head}^{{tree}}")):
    # A publisher PR can itself have reused evidence. Resolve exactly one
    # protected merge back to the original full run, never a chain of proofs.
    protected_merge = target_base_sha
    source_head, target_base_sha, target_base_ref, test_tree = _source_head_for_target("push", {}, protected_merge, repo)
    target_pr = _pull_request_for_commit(repo, protected_merge, source_head)
  trusted_base_ref = os.environ.get("NARUPILOT_TRUSTED_BASE", "dev-source")
  workflow_path = current.get("path")
  if not workflow_path:
    raise RuntimeError("current run workflow path missing")
  render_required = _bool_env("NARUPILOT_RENDER")
  return {
    "repository": current.get("repository"),
    "event": event_name,
    "workflow_id": current.get("workflow_id"),
    "workflow_path": workflow_path,
    "source_head_sha": source_head,
    "test_tree_sha": test_tree,
    "target_base_sha": target_base_sha,
    "target_base_ref": target_base_ref,
    "trusted_base_ref": trusted_base_ref,
    "trusted_source_base_sha": target_base_sha,
    "source_pr": target_pr,
    "workflow_blob": _blob_map(merge_sha, (workflow_path,)).get(workflow_path),
    "policy_base_hashes": _blob_map(target_base_sha),
    "image_os": os.environ.get("ImageOS"),
    "image_version": os.environ.get("ImageVersion"),
    "toolchain_digest": os.environ.get("NARUPILOT_TOOLCHAIN"),
    "dependency_digest": os.environ.get("NARUPILOT_DEPS"),
    "render_required": render_required,
  }


def _validate(args: argparse.Namespace) -> bool:
  repo = os.environ["GITHUB_REPOSITORY"]
  current_run_id = int(os.environ["GITHUB_RUN_ID"])
  event_name = os.environ.get("GITHUB_EVENT_NAME", "")
  event = _event(os.environ["GITHUB_EVENT_PATH"])
  checkout_sha = _git("HEAD")
  if event_name == "pull_request":
    expected_checkout = (event.get("pull_request") or {}).get("head", {}).get("sha")
    if not expected_checkout or checkout_sha != expected_checkout:
      raise RuntimeError("pull_request checkout differs from event head SHA")
  else:
    expected_checkout = os.environ.get("GITHUB_SHA")
    if expected_checkout and checkout_sha != expected_checkout:
      raise RuntimeError("push checkout differs from GitHub workflow SHA")
  merge_sha = checkout_sha
  current = _gh_api(f"repos/{repo}/actions/runs/{current_run_id}")
  target = _target_context(repo, current, event_name, event, merge_sha)
  if not target["trusted_base_ref"] or target["target_base_ref"] != target["trusted_base_ref"]:
    raise RuntimeError("target merge does not match the configured protected base")
  if not target["image_os"] or not target["image_version"] or not target["toolchain_digest"] or not target["dependency_digest"]:
    raise RuntimeError("current runner/toolchain/dependency identity is incomplete")
  # Recompute from immutable Git objects. Never trust an artifact's description
  # of the tested tree or workflow, even when the artifact belongs to the run.
  head = target["source_head_sha"]
  if _git(f"{head}^{{tree}}") != target["test_tree_sha"] or _blob_map(head) != target["policy_base_hashes"]:
    raise RuntimeError("merged tree or validation policy differs from original PR")
  if not target["workflow_blob"] or current["path"] != WORKFLOW_PATH:
    raise RuntimeError("trusted CI workflow unavailable")
  source_run = _find_source_run(repo, int(current["workflow_id"]), target["source_head_sha"], current_run_id)
  if source_run is None:
    raise RuntimeError("no successful source pull_request run for the protected merge head")
  # Read the exact attempt in parallel with downloading its inert evidence.
  endpoint = f"repos/{repo}/actions/runs/{int(source_run['id'])}/attempts/{int(source_run['run_attempt'])}/jobs?per_page=100"
  with ThreadPoolExecutor(max_workers=1) as worker:
    job_query = worker.submit(_gh_api, endpoint)
    evidence, artifact = _artifact_record(repo, source_run)
    evidence_pr = _source_pr_from_evidence(repo, evidence)
    jobs = job_query.result()["jobs"]
  if evidence_pr is None or evidence_pr.get("number") != (target.get("source_pr") or {}).get("number"):
    target["source_pr"] = None
  source_job = _required_source_job(jobs, bool(evidence.get("render_required")))
  decision = evaluate_reuse(
    evidence=evidence, source_run=source_run, source_job=source_job, artifact=artifact,
    target=target, max_age_seconds=int(os.environ.get("NARUPILOT_REUSE_MAX_AGE_SECONDS", DEFAULT_MAX_AGE_SECONDS)),
  )
  if not decision.reuse:
    raise RuntimeError("; ".join(decision.reasons))
  return True


def _channel_workflow_job(ref: str, path: str) -> tuple[dict[str, Any], dict[str, Any]]:
  workflow = _run(["git", "show", f"{ref}:{path}"])
  parsed = json.loads(_run(
    ["ruby", "-ryaml", "-rjson", "-e", "puts JSON.generate(YAML.safe_load(STDIN.read))"],
    input_text=str(workflow),
  ))
  return parsed, parsed["jobs"]["linux-validation"]


def _unique_step(job: dict[str, Any], name: str) -> dict[str, Any]:
  steps = [step for step in job["steps"] if step.get("name") == name]
  if len(steps) != 1:
    raise RuntimeError(f"expected exactly one Linux workflow step named {name}")
  return steps[0]


def _verify_channel_commands(dev_sha: str, main_sha: str) -> None:
  dev, dev_job = _channel_workflow_job(dev_sha, WORKFLOW_PATH)
  main, main_job = _channel_workflow_job(main_sha, CHANNEL_WORKFLOW_PATH)
  for key in ("defaults", "env"):
    if dev.get(key) != main.get(key) or dev_job.get(key) != main_job.get(key):
      raise RuntimeError(f"Linux workflow {key} differs between dev CI and the channel")
  if not dev_job.get("runs-on") or dev_job.get("runs-on") != main_job.get("runs-on"):
    raise RuntimeError("Linux workflow runner differs between dev CI and the channel")
  for dev_name, main_name in CHANNEL_STEP_PAIRS:
    dev_step = _unique_step(dev_job, dev_name)
    main_step = _unique_step(main_job, main_name)
    if not dev_step.get("run") or any(dev_step.get(key) != main_step.get(key) for key in (
        "run", "shell", "working-directory", "env", "uses", "with", "continue-on-error",
    )) or dev_step.get("continue-on-error") not in (None, False):
      raise RuntimeError(f"Linux validation commands differ for {dev_name}")


def _channel_source_run(repo: str, head_sha: str, event_name: str) -> dict[str, Any]:
  branch = "&branch=dev-source" if event_name == "push" else ""
  query = f"event={event_name}&head_sha={head_sha}{branch}&per_page=10"
  runs = _gh_api(f"repos/{repo}/actions/workflows/{DEV_WORKFLOW_ID}/runs?{query}")["workflow_runs"]
  matches = [run for run in runs if run.get("event") == event_name and run.get("head_sha") == head_sha]
  if not matches:
    raise RuntimeError(f"no successful full dev CI {event_name} run for {head_sha}")
  latest = max(matches, key=lambda run: (run["created_at"], run["id"]))
  if latest.get("status") != "completed" or latest.get("conclusion") != "success":
    raise RuntimeError("latest dev CI run did not complete successfully")
  run = _gh_api(f"repos/{repo}/actions/runs/{int(latest['id'])}")
  if (run.get("id") != latest["id"] or run.get("run_attempt") != latest.get("run_attempt")
      or run.get("status") != "completed" or run.get("conclusion") != "success"
      or run.get("event") != event_name or run.get("head_sha") != head_sha):
    raise RuntimeError("source dev CI run attempt changed")
  return run


def _channel_source_pr(repo: str, snapshot: str, tree: str) -> tuple[dict[str, Any], str]:
  def merged_pr(commit: str) -> tuple[dict[str, Any], str]:
    parents = str(_run(["git", "show", "-s", "--format=%P", commit])).split()
    if len(parents) != 2:
      raise RuntimeError("protected dev-source snapshot is not a two-parent merge")
    pr = _pull_request_for_commit(repo, commit, parents[1])
    if pr is None or (pr.get("base") or {}).get("ref") != "dev-source":
      raise RuntimeError("protected merge is not associated with a unique dev-source PR")
    return pr, parents[0]

  pr, base = merged_pr(snapshot)
  head = pr["head"]
  if head["ref"] == f"narupilot-publish-dev-{head['sha']}":
    if _git(f"{base}^{{tree}}") != tree or _git(f"{head['sha']}^{{tree}}") != tree:
      raise RuntimeError("publisher PR changed the protected source tree")
    pr, base = merged_pr(base)
    head = pr["head"]
    if head["ref"] == f"narupilot-publish-dev-{head['sha']}":
      raise RuntimeError("chained publisher PR evidence is not reusable")
  return pr, base


def _channel_render_required(main_sha: str, base: str, head: str) -> bool:
  source = _run(["git", "show", f"{main_sha}:scripts/narupilot/change_scope.py"])
  output = str(_run([sys.executable, "-I", "-", "classify", "--base", base, "--head", head], input_text=str(source)))
  facts = dict(line.split("=", 1) for line in output.splitlines())
  if facts.get("product_change") != "true" or facts.get("render_required") not in {"true", "false"}:
    raise RuntimeError("source full validation or its render scope could not be established")
  return facts["render_required"] == "true"


def _validate_channel_source(
  repo: str, main_sha: str, snapshot: str, tree: str, dev_policy: dict[str, str | None], event_name: str,
) -> None:
  if event_name == "push":
    pr, head, base = None, snapshot, _git(f"{snapshot}^1")
  else:
    pr, base = _channel_source_pr(repo, snapshot, tree)
    head = pr["head"]["sha"]
  if (_git(f"{head}^{{tree}}") != tree or _blob_map(base) != dev_policy
      or _blob_map(head) != dev_policy):
    raise RuntimeError("source head tree or protected dev policy differs from the channel candidate")

  run = _channel_source_run(repo, head, event_name)
  if run.get("event") != event_name or run.get("head_sha") != head:
    raise RuntimeError("source dev CI event or head changed")
  evidence, artifact = _artifact_record(repo, run)
  if (evidence.get("test_sha") != head or evidence.get("head_tree_sha") != tree
      or evidence.get("target_base_sha") != base or evidence.get("base_tree_sha") != _git(f"{base}^{{tree}}")):
    raise RuntimeError("evidence checkout or base differs from the exact committed source")
  source_render = _channel_render_required(main_sha, base, head)
  if evidence.get("render_required") is not source_render or (_bool_env("NARUPILOT_RENDER") and not source_render):
    raise RuntimeError("render scope does not meet the channel requirement")
  jobs = _gh_api(
    f"repos/{repo}/actions/runs/{int(run['id'])}/attempts/{int(run['run_attempt'])}/jobs?per_page=100",
  )["jobs"]
  job = _required_source_job(jobs, source_render)
  if job is None:
    raise RuntimeError("source dev CI did not complete full Linux validation")
  names = {name for name, _ in CHANNEL_STEP_PAIRS} | set(CHANNEL_SOURCE_STEPS) | set(REQUIRED_STEPS)
  if source_render:
    names.update((RENDER_STEP, "Install headless raylib and screenshot dependencies"))
  for name in sorted(names):
    step = _unique_step(job, name)
    if step.get("status") != "completed" or step.get("conclusion") != "success":
      raise RuntimeError(f"source dev CI did not complete required step: {name}")

  target = {
    "event": "channel", "repository": {"full_name": repo}, "workflow_id": DEV_WORKFLOW_ID,
    "workflow_path": WORKFLOW_PATH, "source_head_sha": head, "test_tree_sha": tree,
    "target_base_ref": "dev-source", "trusted_base_ref": "dev-source", "trusted_source_base_sha": base,
    "source_pr": pr, "workflow_blob": dev_policy[WORKFLOW_PATH], "policy_base_hashes": dev_policy,
    "image_os": os.environ.get("ImageOS"), "image_version": os.environ.get("ImageVersion"),
    "toolchain_digest": os.environ.get("NARUPILOT_TOOLCHAIN"), "dependency_digest": os.environ.get("NARUPILOT_DEPS"),
    "render_required": source_render,
  }
  decision = evaluate_reuse(evidence=evidence, source_run=run, source_job=job, artifact=artifact, target=target)
  if not decision.reuse:
    raise RuntimeError("; ".join(decision.reasons))
  print(f"Verified dev CI {event_name} run {int(run['id'])}, attempt {int(run['run_attempt'])}, tree {tree}")


def _validate_channel(args: argparse.Namespace) -> bool:
  repo = os.environ["GITHUB_REPOSITORY"]
  callers = {f"{repo}/.github/workflows/narupilot-{name}.yml@refs/heads/main-source" for name in ("staging", "rebuild")}
  if (repo != "narupilot/narupilot" or os.environ.get("NARUPILOT_CHANNEL") != "dev"
      or os.environ.get("GITHUB_REF") != "refs/heads/main-source" or os.environ.get("GITHUB_WORKFLOW_REF") not in callers):
    raise RuntimeError("channel reuse requires the trusted dev channel caller")
  for key in ("ImageOS", "ImageVersion", "NARUPILOT_TOOLCHAIN", "NARUPILOT_DEPS"):
    if not os.environ.get(key):
      raise RuntimeError(f"current runner/toolchain identity is missing {key}")

  main_sha = os.environ["GITHUB_SHA"]
  candidate, snapshot = args.candidate_sha, args.dev_snapshot_sha
  for sha in (main_sha, candidate, snapshot):
    if re.fullmatch("[0-9a-f]{40}", sha) is None or _git(f"{sha}^{{commit}}") != sha:
      raise RuntimeError("trusted main, candidate, and dev snapshot must be exact Git commits")
  if _git("HEAD") != candidate:
    raise RuntimeError("channel checkout does not match the candidate")
  branch = _gh_api(f"repos/{repo}/branches/dev-source")
  if branch.get("protected") is not True or branch.get("commit", {}).get("sha") != snapshot:
    raise RuntimeError("dev snapshot is no longer the protected dev-source tip")
  tree = _git(f"{candidate}^{{tree}}")
  if _git(f"{snapshot}^{{tree}}") != tree:
    raise RuntimeError("channel candidate differs from the protected snapshot's full tree")

  shared = _blob_map(candidate, CHANNEL_SHARED_PATHS)
  if not all(shared.values()) or shared != _blob_map(main_sha, CHANNEL_SHARED_PATHS):
    raise RuntimeError("protected dev CI and trusted channel shared validation inputs differ")
  _verify_channel_commands(snapshot, main_sha)
  dev_policy = _blob_map(candidate)

  # A newer failed/pending push, or an incomplete proof of a full push,
  # must never be rescued by an older green PR. Only trace the PR when the
  # exact protected push itself reused validation and issued no evidence.
  push = _channel_source_run(repo, snapshot, "push")
  if (push.get("head_branch") != "dev-source" or push.get("workflow_id") != DEV_WORKFLOW_ID
      or push.get("path") != WORKFLOW_PATH or (push.get("head_repository") or {}).get("full_name") != repo):
    raise RuntimeError("unexpected validation workflow for protected push")
  jobs = _gh_api(f"repos/{repo}/actions/runs/{int(push['id'])}/attempts/{int(push['run_attempt'])}/jobs?per_page=100")["jobs"]
  linux = [job for job in jobs if job.get("name") == FULL_JOB_NAME]
  if len(linux) != 1 or linux[0].get("conclusion") != "success":
    raise RuntimeError("protected push has no unique successful Linux job")
  event_name = "push"
  if _unique_step(linux[0], "Build Linux targets").get("conclusion") == "skipped":
    for name, expected in (
      ("Verify complete Linux checks for the identical merged tree", "success"),
      ("Record full Linux verification inputs", "skipped"),
      ("Run unit and integration tests", "skipped"),
      ("Run safety and vehicle regression tests", "skipped"),
      ("Static analysis", "success"),
      ("Run narupilot documentation and automation regression checks", "success"),
    ):
      if _unique_step(linux[0], name).get("conclusion") != expected:
        raise RuntimeError("protected push is not a verified reuse of full PR checks")
    event_name = "pull_request"
  _validate_channel_source(repo, main_sha, snapshot, tree, dev_policy, event_name)
  return True


def main() -> None:
  parser = argparse.ArgumentParser()
  commands = parser.add_subparsers(dest="command", required=True)
  record = commands.add_parser("record", help="write non-executable evidence after full dev CI")
  record.add_argument("--output", type=Path, required=True)
  validate = commands.add_parser("validate", help="append a fail-closed reuse decision to GITHUB_OUTPUT")
  validate.add_argument("--output", type=Path, default=Path(os.environ.get("GITHUB_OUTPUT", "/dev/null")))
  channel = commands.add_parser("validate-channel", help="verify full dev CI for an identical protected channel candidate")
  channel.add_argument("--candidate-sha", required=True)
  channel.add_argument("--dev-snapshot-sha", required=True)
  channel.add_argument("--output", type=Path, default=Path(os.environ.get("GITHUB_OUTPUT", "/dev/null")))
  args = parser.parse_args()
  if args.command == "record":
    _record(args)
    return
  value = False
  reason = ""
  try:
    value = _validate_channel(args) if args.command == "validate-channel" else _validate(args)
    reason = "verified exact successful full Linux CI run"
  except Exception as exc:  # missing/stale/malformed evidence always selects full validation
    reason = str(exc) or type(exc).__name__
  args.output.parent.mkdir(parents=True, exist_ok=True)
  with args.output.open("a", encoding="utf-8") as output:
    output.write(f"reuse={'true' if value else 'false'}\n")
  # Reasons stay in the step log, never in GITHUB_OUTPUT (where arbitrary API
  # text could become an output-file injection).
  print(f"reuse={'true' if value else 'false'}: {reason.replace(chr(10), ' ')[:500]}")


if __name__ == "__main__":
  main()
