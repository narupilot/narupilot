#!/usr/bin/env python3
"""Publish an already validated channel candidate through the protected PR path.

The tested candidate is pushed only to a run-independent, candidate-specific
temporary branch. The protected target is merged by GitHub's normal PR merge
operation after its required check runs pass and the accepted staging state is
revalidated. No protected source ref is updated directly.
"""

from __future__ import annotations

import argparse
import base64
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import time

if __package__:
  from . import prebuilt_ref
  from .staging_pipeline import patchset_fingerprint
else:
  import prebuilt_ref
  from staging_pipeline import patchset_fingerprint
from urllib.parse import urlencode


SHA_RE = re.compile(r"^[0-9a-f]{40}$")
PATCHSET_RE = re.compile(r"^[0-9a-f]{64}$")
REQUIRED_CHECKS = {
  "dev": ("Linux build, patch replay and regression tests",),
  "stable": (
    "Main operations code checks (read only)",
    "Validate immutable stable patch approval",
  ),
}
GITHUB_ACTIONS_APP_ID = 15368
MAX_POLL_SECONDS = 10
WAITING_SOURCE_CHECK_SECONDS = 120
READ_TIMEOUT_SECONDS = 45


class PublishError(RuntimeError):
  """A candidate cannot be safely published."""


def _run(argv: list[str], *, cwd: Path | None = None, env: dict[str, str] | None = None,
         check: bool = True, timeout: int | None = None) -> subprocess.CompletedProcess[str]:
  try:
    result = subprocess.run(argv, cwd=cwd, env=env, text=True, capture_output=True, timeout=timeout)
  except subprocess.TimeoutExpired as exc:
    raise PublishError(f"{' '.join(argv[:2])} timed out") from exc
  if check and result.returncode:
    detail = result.stderr.strip() or result.stdout.strip() or f"exit {result.returncode}"
    raise PublishError(f"{' '.join(argv[:3])} failed: {detail}")
  return result


def _git(*args: str, cwd: Path, check: bool = True) -> str:
  return _run(["git", *args], cwd=cwd, check=check).stdout.strip()


def _gh_api_json(endpoint: str, *, fields: tuple[tuple[str, str], ...] = (),
                 check: bool = True) -> tuple[object | None, subprocess.CompletedProcess[str]]:
  argv = ["gh", "api", endpoint]
  for name, value in fields:
    argv.extend(["-f", f"{name}={value}"])
  result = _run(argv, check=False, timeout=READ_TIMEOUT_SECONDS) if check else _run(argv, check=False)
  if result.returncode:
    if check:
      detail = result.stderr.strip() or f"exit {result.returncode}"
      raise PublishError(f"GitHub API request failed: {detail}")
    return None, result
  try:
    return json.loads(result.stdout), result
  except json.JSONDecodeError as exc:
    raise PublishError(f"GitHub API returned invalid JSON for {endpoint}: {exc}") from exc


def required_contexts(channel: str) -> tuple[str, ...]:
  try:
    return REQUIRED_CHECKS[channel]
  except KeyError as exc:
    raise PublishError(f"unsupported publication channel: {channel}") from exc


def classify_required_checks(check_runs: list[dict[str, object]], channel: str) -> tuple[str, str]:
  """Return success/pending/failure using only the configured GitHub Actions checks."""
  pending: list[str] = []
  for context in required_contexts(channel):
    matching = [
      run for run in check_runs
      if run.get("name") == context
      and (run.get("app") or {}).get("id") == GITHUB_ACTIONS_APP_ID
    ]
    if not matching:
      pending.append(f"{context} (not reported)")
      continue
    if len(matching) > 1:
      if any(type(run.get("id")) is not int for run in matching):
        raise PublishError(f"could not order required check attempts for {context!r}")
      latest = max(matching, key=lambda run: int(run["id"]))
    else:
      latest = matching[0]
    status = latest.get("status")
    if status != "completed":
      phase = status if status in ("queued", "in_progress", "waiting", "requested", "pending") else "pending"
      pending.append(f"{context} ({phase})")
      continue
    conclusion = latest.get("conclusion")
    if conclusion != "success":
      return "failure", f"required check {context!r} concluded {conclusion!r}"
  if pending:
    return "pending", "waiting for required checks: " + ", ".join(pending)
  return "success", "all channel-specific required checks succeeded"


def validate_merge_graph(*, parent_sha: str, candidate_sha: str, merge_sha: str,
                         merge_parents: list[str], candidate_tree: str, merge_tree: str) -> None:
  """Require GitHub's merge commit to preserve the tested candidate tree and ancestry."""
  if merge_tree != candidate_tree:
    raise PublishError("merged source tree differs from the exact tested candidate tree")
  if merge_parents != [parent_sha, candidate_sha]:
    raise PublishError(
      "GitHub merge commit does not have the captured target parent followed by the exact candidate"
    )
  if not SHA_RE.fullmatch(merge_sha):
    raise PublishError("GitHub returned an invalid merge commit SHA")


def _verified_candidate(workspace: Path, args: argparse.Namespace) -> None:
  for name, value in (("candidate", args.candidate_sha), ("parent", args.parent_sha),
                      ("source", args.source_sha), ("staging", args.staging_sha),
                      ("observed staging", args.observed_staging_sha),
                      ("observed source", args.observed_source_sha)):
    if not SHA_RE.fullmatch(value):
      raise PublishError(f"{name} SHA is not a full lowercase commit SHA")
  if not PATCHSET_RE.fullmatch(args.patchset_sha):
    raise PublishError("patch-set fingerprint is malformed")
  if args.channel not in ("dev", "stable"):
    raise PublishError(f"unsupported channel: {args.channel}")
  expected_target = "dev-source" if args.channel == "dev" else "main-source"
  if args.target != expected_target:
    raise PublishError(f"channel/target mismatch: {args.channel} cannot publish to {args.target}")
  if os.environ.get("GITHUB_REF") != "refs/heads/main-source":
    raise PublishError("protected source publication is restricted to a trusted main workflow")
  if not os.environ.get("GH_TOKEN"):
    raise PublishError("NARUPILOT_AUTOMATION_TOKEN is unavailable in the trusted main environment")

  candidate = _git("rev-parse", f"{args.candidate_sha}^{{commit}}", cwd=workspace)
  if candidate != args.candidate_sha:
    raise PublishError("candidate ref does not resolve to the requested commit")
  parents = _git("show", "-s", "--format=%P", args.candidate_sha, cwd=workspace).split()
  if len(parents) != 2 or parents[0] != args.parent_sha:
    raise PublishError("candidate first parent does not preserve the captured protected-branch head")
  if args.candidate_base_sha != args.parent_sha:
    raise PublishError("candidate base differs from the captured protected-branch head")
  if _git("rev-parse", f"{args.candidate_sha}^2", cwd=workspace) == "":
    raise PublishError("candidate is missing the patched upstream parent")
  ancestor = _run(["git", "merge-base", "--is-ancestor", args.source_sha, args.candidate_sha],
                  cwd=workspace, check=False)
  if ancestor.returncode:
    raise PublishError("candidate does not preserve the accepted sunnypilot source ancestry")
  recorded_patchset = _git("show", "-s", "--format=%B", args.candidate_sha, cwd=workspace)
  matches = re.findall(r"^Narupilot-Patchset-SHA: ([0-9a-f]{64})$", recorded_patchset, re.MULTILINE)
  if matches != [args.patchset_sha]:
    raise PublishError("candidate commit metadata does not match the exact validated patch set")

  patched_sha = parents[1]
  _run([
    sys.executable, "scripts/narupilot/staging_pipeline.py", "verify-candidate-graph",
    "--candidate-sha", args.candidate_sha, "--parent-sha", args.candidate_base_sha,
    "--patched-sha", patched_sha, "--source-sha", args.source_sha,
  ], cwd=workspace)
  if args.channel == "dev":
    if not args.patch_snapshot or args.dev_patch_sha != args.parent_sha:
      raise PublishError("dev publication requires the exact captured parent and its patch snapshot")
    snapshot = Path(args.patch_snapshot)
    if not snapshot.is_dir():
      raise PublishError("validated dev patch snapshot is missing")
    # This command verifies the snapshot, fingerprint and canonical tree, with
    # fresh origin/dev-source checks on both sides of the replay.
    _run([
      sys.executable, "scripts/narupilot/staging_pipeline.py", "validate-dev-publish",
      "--repo", str(workspace), "--candidate-sha", args.candidate_sha,
      "--parent-sha", args.parent_sha, "--dev-patch-sha", args.dev_patch_sha,
      "--source-sha", args.source_sha, "--patchset-sha", args.patchset_sha,
      "--snapshot", str(snapshot),
    ], cwd=workspace)
  else:
    if args.patch_snapshot or args.dev_patch_sha:
      raise PublishError("stable publication cannot use dev patch inputs")
    if patchset_fingerprint(workspace, args.channel) != args.patchset_sha:
      raise PublishError("candidate patch-set fingerprint differs from the authoritative operational manifest")
    _run([
      sys.executable, "scripts/narupilot/patch_stack.py", "verify",
      "--channel", args.channel, "--base", args.source_sha, "--expected", args.candidate_sha,
    ], cwd=workspace)

  artifact_dir = Path(args.artifact_dir)
  if not artifact_dir.is_dir():
    raise PublishError("validated run-scoped channel artifact is missing")
  _run(["sha256sum", "-c", "SHA256SUMS"], cwd=artifact_dir)
  try:
    provenance = json.loads((artifact_dir / "provenance.json").read_text(encoding="utf-8"))
  except (OSError, json.JSONDecodeError) as exc:
    raise PublishError(f"channel provenance is missing or invalid: {exc}") from exc
  expected = {
    "channel": args.channel,
    "candidate_sha": args.candidate_sha,
    "source_sha": args.source_sha,
    "staging_sha": args.staging_sha,
    "patchset_sha": args.patchset_sha,
    "device_validation_status": "not_performed",
  }
  for key, value in expected.items():
    if provenance.get(key) != value:
      raise PublishError(f"artifact provenance field {key!r} does not match the validated candidate")
  if not re.fullmatch(r"[0-9a-f]{64}", str(provenance.get("artifact_sha256", ""))):
    raise PublishError("artifact provenance does not contain a SHA-256 checksum")


def _remote_sha(repo: str, branch: str) -> str:
  ref, _ = _gh_api_json(f"repos/{repo}/git/ref/heads/{branch}")
  if not isinstance(ref, dict):
    raise PublishError(f"GitHub did not return origin/{branch}")
  return str((ref.get("object") or {}).get("sha", ""))


def _ensure_candidate_branch(workspace: Path, repo: str, branch: str, candidate_sha: str) -> None:
  result = _run(["gh", "api", f"repos/{repo}/git/ref/heads/{branch}"], check=False)
  if result.returncode == 0:
    try:
      existing_sha = str(json.loads(result.stdout)["object"]["sha"])
    except (json.JSONDecodeError, KeyError, TypeError) as exc:
      raise PublishError("candidate temporary ref returned an invalid object") from exc
    if existing_sha != candidate_sha:
      raise PublishError(f"candidate temporary branch {branch} already points at another SHA")
    return
  if "HTTP 404" not in result.stderr and "Not Found" not in result.stderr:
    raise PublishError(f"could not inspect candidate temporary ref: {result.stderr.strip()}")

  token = os.environ["GH_TOKEN"]
  auth = base64.b64encode(f"x-access-token:{token}".encode()).decode()
  hooks = os.environ.get("RUNNER_TEMP", "/tmp")
  git_env = dict(os.environ)
  git_env.update({
    "GIT_CONFIG_COUNT": "2",
    "GIT_CONFIG_KEY_0": "http.https://github.com/.extraheader",
    "GIT_CONFIG_VALUE_0": f"AUTHORIZATION: basic {auth}",
    "GIT_CONFIG_KEY_1": "core.hooksPath",
    "GIT_CONFIG_VALUE_1": str(Path(hooks) / "narupilot-publisher-no-hooks"),
  })
  _run(["git", "push", "--porcelain", "origin", f"{candidate_sha}:refs/heads/{branch}"],
       cwd=workspace, env=git_env)
  if _remote_sha(repo, branch) != candidate_sha:
    raise PublishError("candidate temporary branch does not point to the exact tested commit")


def _pull_requests(repo: str, target: str, owner: str, branch: str) -> list[dict[str, object]]:
  query = urlencode({"state": "all", "base": target, "head": f"{owner}:{branch}", "per_page": "100"})
  payload, _ = _gh_api_json(f"repos/{repo}/pulls?{query}")
  if not isinstance(payload, list):
    raise PublishError("GitHub PR lookup returned an invalid response")
  return [p for p in payload if isinstance(p, dict)]


def _pull(repo: str, number: int) -> dict[str, object]:
  payload, _ = _gh_api_json(f"repos/{repo}/pulls/{number}")
  if not isinstance(payload, dict):
    raise PublishError("GitHub PR lookup returned an invalid response")
  return payload


def _find_candidate_pr(repo: str, target: str, branch: str) -> tuple[int, dict[str, object]] | None:
  owner = repo.split("/", 1)[0]
  existing = _pull_requests(repo, target, owner, branch)
  if len(existing) > 1:
    raise PublishError("multiple PRs exist for the same immutable candidate branch")
  if not existing:
    return None
  number = existing[0].get("number")
  if type(number) is not int or number < 1:
    raise PublishError("GitHub PR lookup returned an invalid pull request number")
  # The list endpoint supplies merged_at. Always read the detail endpoint
  # before deciding whether a closed PR represents a successful retry.
  return number, _pull(repo, number)


def _create_pr(workspace: Path, repo: str, target: str, branch: str,
               args: argparse.Namespace) -> tuple[int, dict[str, object]]:
  _ensure_candidate_branch(workspace, repo, branch, args.candidate_sha)
  title = f"chore: publish validated {args.channel} source candidate"
  body = "\n".join([
    "This PR was generated by a trusted main channel publisher after candidate replay, Linux and ARM64/AGNOS validation.",
    "",
    f"- Channel: `{args.channel}`",
    f"- Candidate commit: `{args.candidate_sha}`",
    f"- Captured target parent: `{args.parent_sha}`",
    f"- Accepted source: `{args.source_sha}`",
    f"- Staging commit: `{args.staging_sha}`",
    f"- Patch-set SHA-256: `{args.patchset_sha}`",
    f"- Publisher run: `{os.environ.get('GITHUB_RUN_ID', 'unknown')}/{os.environ.get('GITHUB_RUN_ATTEMPT', '1')}`",
    "",
    "The required target-branch checks must pass on this exact candidate.",
    "The publisher verifies patch inputs and artifact provenance and rechecks staging, upstream, and target before requesting a normal merge.",
  ])
  try:
    result = _run([
      "gh", "pr", "create", "--repo", repo, "--base", target, "--head", branch,
      "--title", title, "--body", body,
    ], timeout=READ_TIMEOUT_SECONDS)
  except PublishError:
    # A competing retry can create the same immutable PR between lookup and
    # creation. Reuse it only if GitHub returns that exact branch and target.
    found = _find_candidate_pr(repo, target, branch)
    if found is not None:
      return found
    raise
  match = re.search(r"/pull/(\d+)", result.stdout)
  if not match:
    raise PublishError(f"GitHub created a candidate PR but returned no PR number: {result.stdout.strip()}")
  number = int(match.group(1))
  return number, _pull(repo, number)


def _required_check_runs(repo: str, candidate_sha: str, channel: str) -> list[dict[str, object]]:
  def fetch(context: str | None = None) -> tuple[list[dict[str, object]], bool]:
    params = {"app_id": str(GITHUB_ACTIONS_APP_ID), "filter": "all", "per_page": "100"}
    if context is not None:
      params["check_name"] = context
    payload, _ = _gh_api_json(f"repos/{repo}/commits/{candidate_sha}/check-runs?{urlencode(params)}")
    if not isinstance(payload, dict) or not isinstance(payload.get("check_runs"), list):
      raise PublishError("GitHub returned invalid check-run data")
    rows = payload["check_runs"]
    count = payload.get("total_count")
    if type(count) is not int or count < len(rows) or not all(isinstance(row, dict) for row in rows):
      raise PublishError("GitHub returned incomplete or malformed check-run data")
    return rows, count > len(rows)

  rows, may_be_truncated = fetch()
  if not may_be_truncated:
    return rows
  # Unrelated checks may occupy the first page. In that case query only the
  # exact required names and fail closed if one still has omitted attempts.
  required = []
  for context in required_contexts(channel):
    rows, may_be_truncated = fetch(context)
    if may_be_truncated:
      raise PublishError(f"too many check attempts to verify {context!r}")
    required.extend(rows)
  return required


def _evaluate_pr_checks(repo: str, number: int, args: argparse.Namespace,
                        pr: dict[str, object] | None = None) -> tuple[str, str]:
  if pr is None:
    pr = _pull(repo, number)
  head = pr.get("head") or {}
  base = pr.get("base") or {}
  if pr.get("state") != "open":
    if pr.get("merged") is True:
      return "merged", "candidate PR was already merged"
    raise PublishError(f"candidate PR #{number} was closed without merging")
  if head.get("sha") != args.candidate_sha:
    raise PublishError("candidate PR head changed; the validated artifact is no longer eligible")
  if base.get("ref") != args.target or base.get("sha") != args.parent_sha:
    raise PublishError("protected target moved after candidate creation; candidate is stale")
  if (head.get("repo") or {}).get("full_name") != repo:
    raise PublishError("candidate PR head is no longer in the trusted repository")
  return classify_required_checks(_required_check_runs(repo, args.candidate_sha, args.channel), args.channel)


def _verify_waiting_source(workspace: Path, repo: str, args: argparse.Namespace) -> None:
  """Stop waiting for a candidate whose observed staging or accepted source moved."""
  if _remote_sha(repo, "upstream") != args.source_sha:
    raise PublishError("accepted origin/upstream changed while waiting for candidate checks")
  rows = _run([
    "git", "-c", "core.hooksPath=/dev/null", "ls-remote", "--exit-code", "--refs", args.upstream_url, "refs/heads/staging",
  ], cwd=workspace, timeout=READ_TIMEOUT_SECONDS).stdout.splitlines()
  if rows != [f"{args.observed_staging_sha}\trefs/heads/staging"]:
    raise PublishError("official staging changed while waiting for candidate checks")


def _verify_deployment_upstream_state(workspace: Path, args: argparse.Namespace, merge_sha: str) -> None:
  """Recheck official staging after the source merge and before the prebuilt ref push."""
  repo = os.environ["GITHUB_REPOSITORY"]
  if _remote_sha(repo, "upstream") != args.source_sha:
    raise PublishError("accepted origin/upstream changed before deployment-ref publication")
  if _remote_sha(repo, args.target) != merge_sha:
    raise PublishError(f"origin/{args.target} moved after the verified merge; stale prebuilt publication is blocked")
  remotes = _git("remote", cwd=workspace).splitlines()
  if "sunnypilot" not in remotes:
    _git("remote", "add", "sunnypilot", args.upstream_url, cwd=workspace)
  _run([
    "git", "-c", "core.hooksPath=/dev/null", "fetch", "--no-tags", "sunnypilot",
    "+refs/heads/master:refs/remotes/sunnypilot/master",
    "+refs/heads/staging:refs/remotes/sunnypilot/staging",
  ], cwd=workspace)
  _run([
    sys.executable, "scripts/narupilot/staging_pipeline.py", "verify-current-staging",
    "--expected-staging-sha", args.observed_staging_sha,
    "--expected-source-sha", args.observed_source_sha,
    "--expected-version", args.observed_staging_version,
    "--staging-ref", "refs/remotes/sunnypilot/staging",
    "--master-ref", "refs/remotes/sunnypilot/master",
  ], cwd=workspace)


def _verify_official_state(workspace: Path, repo: str, args: argparse.Namespace) -> None:
  if _remote_sha(repo, "upstream") != args.source_sha:
    raise PublishError("accepted origin/upstream changed during channel validation")
  if _remote_sha(repo, args.target) != args.parent_sha:
    raise PublishError(f"origin/{args.target} moved from the candidate's captured parent")
  if _git("rev-parse", f"refs/remotes/origin/{args.target}", cwd=workspace) != args.parent_sha:
    raise PublishError(f"local origin/{args.target} tracking ref is stale")
  if _git("rev-parse", "refs/remotes/origin/upstream", cwd=workspace) != args.source_sha:
    raise PublishError("local origin/upstream tracking ref is stale")
  remotes = _git("remote", cwd=workspace).splitlines()
  if "sunnypilot" not in remotes:
    _git("remote", "add", "sunnypilot", args.upstream_url, cwd=workspace)
  else:
    url = _git("remote", "get-url", "sunnypilot", cwd=workspace)
    if url.rstrip("/") != args.upstream_url.rstrip("/"):
      raise PublishError("sunnypilot remote URL differs from the configured fetch-only upstream")
  _run([
    "git", "-c", "core.hooksPath=/dev/null", "fetch", "--no-tags", "sunnypilot",
    "+refs/heads/master:refs/remotes/sunnypilot/master",
    "+refs/heads/staging:refs/remotes/sunnypilot/staging",
  ], cwd=workspace)
  _run([
    sys.executable, "scripts/narupilot/staging_pipeline.py", "verify-current-staging",
    "--expected-staging-sha", args.observed_staging_sha,
    "--expected-source-sha", args.observed_source_sha,
    "--expected-version", args.observed_staging_version,
    "--staging-ref", "refs/remotes/sunnypilot/staging",
    "--master-ref", "refs/remotes/sunnypilot/master",
  ], cwd=workspace)


def _verify_merged_pr(workspace: Path, repo: str, number: int, args: argparse.Namespace,
                      pr: dict[str, object] | None = None) -> str | None:
  if pr is None:
    pr = _pull(repo, number)
  if pr.get("merged") is not True:
    return None
  head = pr.get("head") or {}
  base = pr.get("base") or {}
  if (head.get("sha") != args.candidate_sha or base.get("ref") != args.target
      or (head.get("repo") or {}).get("full_name") != repo):
    raise PublishError("merged PR does not identify the exact validated candidate and channel")
  merge_sha = str(pr.get("merge_commit_sha") or "")
  if not SHA_RE.fullmatch(merge_sha):
    raise PublishError("merged candidate PR has no valid GitHub merge commit SHA")
  _run(["git", "fetch", "--no-tags", "origin", f"+refs/heads/{args.target}:refs/remotes/origin/{args.target}"],
       cwd=workspace)
  target_sha = _git("rev-parse", f"refs/remotes/origin/{args.target}", cwd=workspace)
  is_reachable = _run(["git", "merge-base", "--is-ancestor", merge_sha, target_sha],
                      cwd=workspace, check=False)
  if is_reachable.returncode:
    raise PublishError(f"origin/{args.target} no longer contains the recorded publication merge commit")
  parents = _git("show", "-s", "--format=%P", merge_sha, cwd=workspace).split()
  candidate_tree = _git("rev-parse", f"{args.candidate_sha}^{{tree}}", cwd=workspace)
  merge_tree = _git("rev-parse", f"{merge_sha}^{{tree}}", cwd=workspace)
  validate_merge_graph(
    parent_sha=args.parent_sha, candidate_sha=args.candidate_sha, merge_sha=merge_sha,
    merge_parents=parents, candidate_tree=candidate_tree, merge_tree=merge_tree,
  )
  return merge_sha


def _write_outputs(args: argparse.Namespace, number: int, merge_sha: str, artifact_sha: str) -> None:
  values = {
    "publication_pr": str(number),
    "candidate_sha": args.candidate_sha,
    "published_merge_sha": merge_sha,
    "artifact_sha256": artifact_sha,
  }
  output = os.environ.get("GITHUB_OUTPUT")
  if output:
    with open(output, "a", encoding="utf-8") as stream:
      for key, value in values.items():
        stream.write(f"{key}={value}\n")
  summary = os.environ.get("GITHUB_STEP_SUMMARY")
  if summary:
    with open(summary, "a", encoding="utf-8") as stream:
      stream.write("\n## Protected channel source publication\n\n")
      stream.write(f"- Channel: `{args.channel}`\n")
      stream.write(f"- Pull request: #{number}\n")
      stream.write(f"- Tested candidate commit: `{args.candidate_sha}`\n")
      stream.write(f"- Published GitHub merge commit: `{merge_sha}`\n")
      stream.write(f"- Candidate and merge trees match; candidate and target ancestry are preserved.\n")
      stream.write(f"- Accepted source: `{args.source_sha}`; patch set: `{args.patchset_sha}`\n")
      stream.write(f"- Run-scoped artifact SHA-256: `{artifact_sha}`\n")
      stream.write("- Device installation and distribution remain blocked.\n")


def publish(args: argparse.Namespace) -> tuple[int, str, str]:
  if args.poll_seconds < 1 or args.timeout_seconds < 1:
    raise PublishError("poll interval and timeout must be at least one second")
  repo = os.environ.get("GITHUB_REPOSITORY", "")
  workspace = Path(os.environ.get("GITHUB_WORKSPACE", ".")).resolve()
  if not re.fullmatch(r"[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+", repo):
    raise PublishError("GITHUB_REPOSITORY is missing or malformed")
  if os.environ.get("GITHUB_WORKFLOW_REF", "").split("@", 1)[-1] != "refs/heads/main-source":
    raise PublishError("source PR creation and merge are restricted to the trusted main workflow")
  _verified_candidate(workspace, args)
  artifact_dir = Path(args.artifact_dir)
  provenance = json.loads((artifact_dir / "provenance.json").read_text(encoding="utf-8"))
  artifact_sha = str(provenance["artifact_sha256"])
  branch = f"narupilot-publish-{args.channel}-{args.candidate_sha}"
  existing = _find_candidate_pr(repo, args.target, branch)

  def complete(number: int, pr: dict[str, object] | None = None) -> tuple[int, str, str]:
    merged = _verify_merged_pr(workspace, repo, number, args, pr=pr)
    if not merged:
      raise PublishError("GitHub merge did not produce a verifiable candidate merge commit")
    _write_outputs(args, number, merged, artifact_sha)
    return number, merged, artifact_sha

  if existing is not None:
    number, pr = existing
    if pr.get("merged") is True:
      return complete(number, pr)
    if pr.get("state") != "open":
      raise PublishError(f"candidate PR #{number} is closed; refusing to reopen it automatically")

  _verify_official_state(workspace, repo, args)
  number, pr = existing or _create_pr(workspace, repo, args.target, branch, args)

  started_waiting = time.monotonic()
  deadline = started_waiting + args.timeout_seconds
  next_source_check = started_waiting + WAITING_SOURCE_CHECK_SECONDS
  delay = args.poll_seconds
  previous_detail = None
  while True:
    if pr.get("merged") is True:
      return complete(number, pr)
    state, detail = _evaluate_pr_checks(repo, number, args, pr=pr)
    if state == "failure":
      raise PublishError(detail)
    now = time.monotonic()
    if now >= deadline:
      raise PublishError(f"timed out waiting for protected PR checks: {detail}")
    if state == "success":
      print(f"Required PR checks succeeded after {now - started_waiting:.1f}s", file=sys.stderr)
      break
    if now >= next_source_check:
      _verify_waiting_source(workspace, repo, args)
      next_source_check = now + WAITING_SOURCE_CHECK_SECONDS
    if detail != previous_detail:
      print(detail, file=sys.stderr)
      previous_detail = detail
      delay = args.poll_seconds
    now = time.monotonic()
    remaining = deadline - now
    if remaining <= 0:
      raise PublishError(f"timed out waiting for protected PR checks: {detail}")
    time.sleep(min(delay, remaining, max(0, next_source_check - now)))
    delay = max(args.poll_seconds, min(delay * 2, MAX_POLL_SECONDS))
    if time.monotonic() >= deadline:
      raise PublishError(f"timed out waiting for protected PR checks: {detail}")
    pr = _pull(repo, number)

  # Re-read mutable inputs after CI. The fresh PR snapshot is shared by the
  # final gate and the merge request is locked to the verified head SHA.
  try:
    _verify_official_state(workspace, repo, args)
  except PublishError:
    pr = _pull(repo, number)
    if pr.get("merged") is True:
      return complete(number, pr)
    raise
  pr = _pull(repo, number)
  if pr.get("merged") is True:
    return complete(number, pr)
  state, detail = _evaluate_pr_checks(repo, number, args, pr=pr)
  if state != "success":
    raise PublishError(f"required check state changed before merge: {detail}")

  try:
    _run(["gh", "pr", "merge", str(number), "--repo", repo, "--merge", "--match-head-commit", args.candidate_sha])
  except PublishError:
    # Another publisher may have merged this exact candidate concurrently.
    pr = _pull(repo, number)
    if pr.get("merged") is not True:
      raise
    return complete(number, pr)
  return complete(number)


def _parser() -> argparse.ArgumentParser:
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--channel", required=True, choices=("dev", "stable"))
  parser.add_argument("--target", required=True, choices=("dev-source", "main-source"))
  parser.add_argument("--candidate-sha", required=True)
  parser.add_argument("--parent-sha", required=True)
  parser.add_argument("--candidate-base-sha", required=True)
  parser.add_argument("--patchset-sha", required=True)
  parser.add_argument("--source-sha", required=True)
  parser.add_argument("--staging-sha", required=True)
  parser.add_argument("--staging-version", required=True)
  parser.add_argument("--observed-staging-sha", required=True)
  parser.add_argument("--observed-source-sha", required=True)
  parser.add_argument("--observed-staging-version", required=True)
  parser.add_argument("--upstream-url", required=True)
  parser.add_argument("--artifact-dir", required=True)
  parser.add_argument("--dev-patch-sha", default="")
  parser.add_argument("--patch-snapshot", default="")
  parser.add_argument("--poll-seconds", type=int, default=5)
  parser.add_argument("--timeout-seconds", type=int, default=21600)
  return parser


def release_metadata_mismatches(actual: dict[str, object], expected: dict[str, object]) -> list[str]:
  """Return metadata field names whose actual values differ from the verified release."""
  return [key for key, value in expected.items() if actual.get(key) != value]


def publish_release(repo: str, args: argparse.Namespace, number: int, merge_sha: str) -> None:
  """Publish only after the protected merge has been verified."""
  match = re.fullmatch(r"sunnypilot (v[A-Za-z0-9][A-Za-z0-9.+_-]*) \(staging\)", args.staging_version)
  if not match:
    raise PublishError("cannot derive the inherited release version from staging provenance")
  version = match.group(1)
  tag = f"{version}-{args.channel}-{args.candidate_sha}"
  title = f"narupilot {version} ({args.channel})"
  notes = "\n".join([
    "Verified CI build artifacts. Comma four real-device validation was not performed; no on-device result is claimed.",
    "",
    f"- Inherited sunnypilot version: `{version}`",
    f"- Channel: `{args.channel}`",
    f"- Upstream source: `{args.source_sha}`",
    f"- Candidate: `{args.candidate_sha}`",
    f"- Protected merge: `{merge_sha}` (#{number})",
    f"- Patch set SHA-256: `{args.patchset_sha}`",
  ])
  prerelease = args.channel == "dev"
  if prerelease and _git("ls-tree", "--name-only", args.candidate_sha, "--", "openpilot/jetlink_adapter.py", cwd=Path.cwd()):
    notes += ("\n\n### JetLink 개발 시험 안내\n"
              "기본값은 Off입니다. comma four 실기기 설치, 실제 외부 추론과 지연·연결 장애 시 복귀, "
              "Mirror 동시 부하, HIL 및 차량 주행은 미검증입니다. "
              "실제 차량 시험은 일반 도로와 분리된 통제된 시험 환경에서만 진행하세요.")
  directory = Path(args.artifact_dir).resolve()
  files = [directory / name for name in ("prebuilt.tar.gz", "SHA256SUMS", "provenance.json")]
  expected = {}
  for path in files:
    with path.open("rb") as stream:
      digest = hashlib.file_digest(stream, "sha256").hexdigest()
    expected[path.name] = f"sha256:{digest}"
  provenance = json.loads(files[2].read_text(encoding="utf-8"))
  if expected[files[0].name] != f"sha256:{provenance['artifact_sha256']}":
    raise PublishError("release archive digest does not match verified provenance")

  def lookup_by_tag():
    last_error = "release list unavailable"
    for attempt, delay in enumerate((0, 1, 2, 4, 8), start=1):
      if delay:
        time.sleep(delay)
      result = _run(["gh", "api", "--paginate", "--slurp", f"repos/{repo}/releases?per_page=100"],
                    check=False)
      if result.returncode:
        last_error = result.stderr.strip() or f"GitHub API read failed (attempt {attempt})"
        continue
      try:
        matches = [entry for page in json.loads(result.stdout)
                   for entry in page if entry.get("tag_name") == tag]
      except (json.JSONDecodeError, TypeError):
        last_error = "release list response was malformed"
        continue
      if len(matches) > 1:
        raise PublishError("multiple releases exist for the candidate")
      return matches[0] if matches else None
    raise PublishError(f"could not read release by exact tag after bounded retries: {last_error}")

  def lookup_by_id(release_id: int):
    last_error = "release lookup unavailable"
    for attempt, delay in enumerate((0, 1, 2, 4, 8), start=1):
      if delay:
        time.sleep(delay)
      result = _run(["gh", "api", f"repos/{repo}/releases/{release_id}"], check=False)
      if result.returncode == 0:
        try:
          entry = json.loads(result.stdout)
        except json.JSONDecodeError:
          last_error = "release lookup response was malformed"
          continue
        if entry.get("id") != release_id or entry.get("tag_name") != tag:
          raise PublishError("release ID does not identify the exact candidate tag")
        return entry
      last_error = result.stderr.strip() or f"GitHub API read failed (attempt {attempt})"
    raise PublishError(f"could not read release ID {release_id} after bounded retries: {last_error}")

  release = lookup_by_tag()
  ref = f"repos/{repo}/git/ref/tags/{tag}"
  payload, result = _gh_api_json(ref, check=False)
  if payload is None:
    if release or "HTTP 404" not in result.stderr:
      raise PublishError("could not verify the release tag")
    _run(["gh", "api", "-X", "POST", f"repos/{repo}/git/refs",
          "-f", f"ref=refs/tags/{tag}", "-f", f"sha={merge_sha}"])
    payload, _ = _gh_api_json(ref)
  if payload["object"]["type"] != "commit" or payload["object"]["sha"] != merge_sha:
    raise PublishError("release tag does not point to the protected merge")
  if release is None:
    created = _run([
      "gh", "api", "-X", "POST", f"repos/{repo}/releases",
      "-f", f"tag_name={tag}", "-f", f"target_commitish={merge_sha}",
      "-f", f"name={title}", "-f", f"body={notes}",
      "-F", "draft=true", "-F", f"prerelease={'true' if prerelease else 'false'}",
    ], check=False)
    if created.returncode == 0:
      try:
        created_payload = json.loads(created.stdout)
        release_id = int(created_payload["id"])
      except (json.JSONDecodeError, KeyError, TypeError, ValueError) as exc:
        raise PublishError("GitHub created a release without returning its exact ID") from exc
      release = lookup_by_id(release_id)
    else:
      # Another serialized publisher may have created the same exact tag
      # between lookup and POST. Reconcile it by tag; never issue a second POST.
      release = lookup_by_tag()
      if release is None:
        raise PublishError(f"GitHub release creation failed: {created.stderr.strip()}")
  if release and release.get("tag_name") != tag:
    raise PublishError("existing release does not match the verified candidate tag")
  if release:
    release = lookup_by_id(int(release["id"]))
  if not release:
    raise PublishError("release draft is unavailable after creation")
  expected_metadata = {"name": title, "body": notes, "prerelease": prerelease}
  mismatches = release_metadata_mismatches(release, expected_metadata)
  if mismatches and release.get("draft") is True:
    # The exact version/channel/candidate tag was already verified against the
    # protected merge above. Reconcile only this verified draft so a partial or
    # eventually consistent create can resume without rebuilding the product.
    print("Reconciling verified release draft metadata fields: " + ", ".join(mismatches))
    release_id = int(release["id"])
    _run([
      "gh", "api", "-X", "PATCH", f"repos/{repo}/releases/{release_id}",
      "-f", f"name={title}", "-f", f"body={notes}",
      "-F", f"prerelease={'true' if prerelease else 'false'}",
    ])
    release = lookup_by_id(release_id)
    mismatches = release_metadata_mismatches(release or {}, expected_metadata)
  if mismatches:
    raise PublishError(
      "existing release metadata differs from this verified publication; fields: "
      + ", ".join(mismatches)
    )

  def verified_assets(entry):
    assets = {}
    for asset in entry["assets"]:
      name = asset["name"]
      if name in assets or name not in expected or asset.get("digest") != expected[name] or asset["state"] != "uploaded":
        raise PublishError(f"release asset is unexpected or has a different digest: {name}")
      assets[name] = asset
    return assets

  assets = verified_assets(release)
  if release["draft"]:
    missing = [str(path) for path in files if path.name not in assets]
    if missing:
      _run(["gh", "release", "upload", tag, "--repo", repo, *missing])
    if set(verified_assets(lookup_by_id(int(release["id"])))) != set(expected):
      raise PublishError("release draft is missing verified attachments")
    _run(["gh", "release", "edit", tag, "--repo", repo, "--draft=false", "--latest=false"])
  release = lookup_by_id(int(release["id"]))
  mismatches = release_metadata_mismatches(release or {}, expected_metadata)
  if not release or release["draft"] or set(verified_assets(release)) != set(expected) or mismatches:
    raise PublishError(
      "release publication could not be verified"
      + (f"; metadata fields: {', '.join(mismatches)}" if mismatches else "")
    )
  print(f"Verified GitHub Release: {release['html_url']}", flush=True)


def main() -> int:
  try:
    args = _parser().parse_args()
    repo = os.environ["GITHUB_REPOSITORY"]
    number, merge_sha, _ = publish(args)
    workspace = Path(os.environ.get("GITHUB_WORKSPACE", ".")).resolve()
    _verify_deployment_upstream_state(workspace, args, merge_sha)
    _run(["gh", "auth", "setup-git"])
    artifact_dir = Path(args.artifact_dir)
    provenance = json.loads((artifact_dir / "provenance.json").read_text(encoding="utf-8"))

    with ThreadPoolExecutor(max_workers=1) as publisher:
      release = publisher.submit(publish_release, repo, args, number, merge_sha)

      def before_push() -> None:
        # Tree preparation can overlap the upload. The ref may advance only
        # after Release verification and a fresh source/staging check.
        release.result()
        _verify_deployment_upstream_state(workspace, args, merge_sha)

      deployment = prebuilt_ref.publish_distribution_ref(
        workspace, artifact_dir / "prebuilt.tar.gz", provenance, args.channel, merge_sha,
        before_push=before_push,
      )
      # An already-current deployment may return without invoking before_push.
      release.result()
    print(f"Published {args.channel} candidate through PR #{number} as merge commit {merge_sha}")
    print(f"Verified distribution ref {deployment['branch']} at {deployment['commit_sha']} ({deployment['status']})")
    return 0
  except (PublishError, OSError, KeyError, json.JSONDecodeError) as exc:
    print(f"source-publisher: {exc}", file=sys.stderr)
    return 1


if __name__ == "__main__":
  raise SystemExit(main())
