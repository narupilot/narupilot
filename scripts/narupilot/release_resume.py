#!/usr/bin/env python3
"""Resume publication for already merged, independently verified channel candidates."""

from __future__ import annotations

import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from argparse import Namespace
from pathlib import Path
from typing import Any

if __package__:
  from . import prebuilt_ref, published_artifact
  from .staging_pipeline import merged_candidate_from_tip, parse_staging_metadata, patchset_fingerprint, verify_current_staging
  from .publish_source_pr import PublishError, classify_required_checks, publish_release, required_contexts
else:
  from staging_pipeline import merged_candidate_from_tip, parse_staging_metadata, patchset_fingerprint, verify_current_staging
  from publish_source_pr import PublishError, classify_required_checks, publish_release, required_contexts
  import prebuilt_ref
  import published_artifact

REPO = "narupilot/narupilot"
SHA_RE = re.compile(r"^[0-9a-f]{40}$")
PATCHSET_RE = re.compile(r"^[0-9a-f]{64}$")
LEDGER = Path("narupilot/deployment/staging-baseline.json")
TRUSTED_CHECKER = Path(__file__).resolve().with_name("patch_stack.py")


def fail(message: str) -> None:
  raise RuntimeError(message)


def gh_json(path: str) -> Any:
  result = subprocess.run(["gh", "api", path], text=True, capture_output=True)
  if result.returncode:
    fail(f"GitHub API read failed for {path}: {result.stderr.strip()}")
  return json.loads(result.stdout)


def gh_collection(path: str, key: str) -> list[dict[str, Any]]:
  items = []
  page = 1
  while True:
    payload = gh_json(f"{path}&page={page}")
    batch = payload.get(key)
    if not isinstance(batch, list):
      fail(f"GitHub API response for {path} has no {key} collection")
    items.extend(batch)
    if len(batch) < 100:
      return items
    page += 1


def git(*args: str) -> str:
  result = subprocess.run(["git", *args], text=True, capture_output=True)
  if result.returncode:
    fail(f"git {' '.join(args)} failed: {result.stderr.strip()}")
  return result.stdout.strip()


def ensure_sunnypilot_remote() -> None:
  expected = "https://github.com/sunnypilot/sunnypilot.git"
  current = subprocess.run(["git", "remote", "get-url", "sunnypilot"],
                           text=True, capture_output=True)
  if current.returncode:
    git("remote", "add", "sunnypilot", expected)
  elif current.stdout.strip() != expected:
    fail("unexpected sunnypilot remote URL")


def verify_historical_staging(target: dict[str, Any]) -> None:
  """Authenticate an old staging commit after the official staging history was replaced."""
  staging_sha = target["staging_sha"]
  if not SHA_RE.fullmatch(staging_sha) or not SHA_RE.fullmatch(target["source_sha"]):
    fail("historical staging or source SHA is malformed")
  ensure_sunnypilot_remote()
  fetched = subprocess.run(["git", "fetch", "--no-tags", "sunnypilot", staging_sha],
                           text=True, capture_output=True)
  if not fetched.returncode:
    if git("rev-parse", "FETCH_HEAD^{commit}") != staging_sha:
      fail("official historical staging fetch returned a different commit")
    verify_current_staging(staging_sha, target["source_sha"], target["staging_version"],
                           staging_sha, "refs/remotes/sunnypilot/master")
    return
  # Git servers may refuse unadvertised commits even when the official
  # repository still serves their immutable metadata through its Git API.
  commit = gh_json(f"repos/sunnypilot/sunnypilot/git/commits/{staging_sha}")
  if commit.get("sha") != staging_sha:
    fail("official historical staging API returned a different commit")
  metadata = parse_staging_metadata(commit.get("message", ""))
  if metadata["source_sha"] != target["source_sha"] or metadata["staging_version"] != target["staging_version"]:
    fail("official historical staging metadata differs from the candidate")
  git("merge-base", "--is-ancestor", target["source_sha"], "refs/remotes/sunnypilot/master")


def ref_sha(branch: str) -> str:
  payload = gh_json(f"repos/{REPO}/git/ref/heads/{branch}")
  sha = payload.get("object", {}).get("sha", "")
  if not SHA_RE.fullmatch(sha):
    fail(f"protected branch {branch} did not resolve to a full commit SHA")
  return sha


def latest_ledger_baseline() -> dict[str, str]:
  verified = subprocess.run(
    [sys.executable, "scripts/narupilot/staging_ledger.py", "load-latest-snapshot",
     "--path", str(LEDGER), "--repo", str(Path.cwd())],
    text=True, capture_output=True,
  )
  if verified.returncode:
    fail(f"persistent staging ledger snapshot validation failed: {verified.stderr.strip()}")
  ledger = json.loads(LEDGER.read_text(encoding="utf-8"))
  accepted = ledger.get("accepted_baselines")
  if not isinstance(accepted, list) or not accepted:
    fail("accepted staging ledger has no baseline")
  latest = accepted[-1]
  resolutions = {item.get("observation_id"): item for item in ledger.get("regression_resolutions", [])}
  holds = [
    item for item in ledger.get("regression_observations", [])
    if item.get("accepted_source_sha") == latest.get("source_sha")
    and resolutions.get(item.get("observation_id"), {}).get("disposition") != "reviewed_not_safety_rollback"
  ]
  if holds:
    fail("accepted staging baseline remains under an unresolved safety rollback hold")
  for key in ("staging_sha", "source_sha", "staging_version"):
    if not isinstance(latest.get(key), str) or not latest[key]:
      fail(f"latest accepted ledger entry is missing {key}")
  return {key: latest[key] for key in ("staging_sha", "source_sha", "staging_version")}


def patch_replay(worktree: Path, channel: str, source: str, expected: str) -> None:
  # The worktree supplies patch data only. The executable lives beside the
  # trusted main publisher, and the elevated credential is not inherited.
  checker_env = {key: os.environ[key] for key in ("PATH", "HOME", "RUNNER_TEMP") if key in os.environ}
  checker_env.update(GIT_LFS_SKIP_SMUDGE="1", GIT_LFS_SKIP_PUSH="1",
                     NARUPILOT_PATCH_ROOT=str(worktree / "narupilot/patches"))
  subprocess.run([sys.executable, "-I", str(TRUSTED_CHECKER), "verify", "--channel", channel,
                  "--base", source, "--expected", expected],
                 env=checker_env, check=True)


def candidate_for(channel: str, *, allow_published_historical: bool = False) -> dict[str, Any] | None:
  branch = "dev-source" if channel == "dev" else "main-source"
  branch_tip = ref_sha(branch)
  tracking_ref = f"refs/remotes/origin/{branch}"
  git("fetch", "--no-tags", "origin", f"+refs/heads/{branch}:{tracking_ref}")
  if git("rev-parse", tracking_ref) != branch_tip:
    fail(f"{branch} moved during release discovery; retry with the new protected tip")
  merges = git("rev-list", "--first-parent", branch_tip).splitlines()
  match: tuple[str, dict[str, str]] | None = None
  for merge_sha in merges:
    candidate = merged_candidate_from_tip(merge_sha, Path.cwd())
    if candidate:
      match = (merge_sha, candidate)
      break
  if match is None:
    return None
  merge_sha, merged = match
  candidate_sha = merged["candidate_sha"]
  markers = [line for line in git("show", "-s", "--format=%B", candidate_sha).splitlines()
             if line.startswith("Narupilot-Model-Build-Contract:")]
  if not markers:
    print(f"release-resume: {channel}: historical candidate predates the complete model contract; rebuild required.",
          file=sys.stderr)
    return None
  if markers != [f"Narupilot-Model-Build-Contract: {prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA}"]:
    fail(f"{channel} candidate has a malformed or unsupported model build contract marker")
  baseline = latest_ledger_baseline()
  historical = (merged["staging_sha"] != baseline["staging_sha"]
                or merged["source_sha"] != baseline["source_sha"])
  if historical:
    if channel != "stable" or not allow_published_historical:
      fail(f"{channel} candidate does not match the latest accepted staging baseline")
    versions = [line.removeprefix("Staging-Version: ") for line in
                git("show", "-s", "--format=%B", candidate_sha).splitlines()
                if line.startswith("Staging-Version: ")]
    if len(versions) != 1 or not re.fullmatch(r"sunnypilot v[A-Za-z0-9][A-Za-z0-9.+_-]* \(staging\)", versions[0]):
      fail("historical stable candidate has no valid staging version")
    version = versions[0]
  else:
    version = baseline["staging_version"]
  metadata = {
    "channel": channel,
    "branch": branch,
    "branch_tip_sha": branch_tip,
    "merge_sha": merge_sha,
    "candidate_sha": candidate_sha,
    "source_sha": merged["source_sha"],
    "staging_sha": merged["staging_sha"],
    "patchset_sha": merged["patchset_sha"],
    "staging_version": version,
  }
  if historical:
    metadata["historical_read_only"] = True
  if not SHA_RE.fullmatch(metadata["source_sha"]) or not SHA_RE.fullmatch(metadata["staging_sha"]):
    fail(f"{channel} candidate source/staging metadata is malformed")
  if not PATCHSET_RE.fullmatch(metadata["patchset_sha"]):
    fail(f"{channel} candidate patch-set metadata is malformed")
  parents = git("show", "-s", "--format=%P", merge_sha).split()
  if len(parents) != 2 or parents[1] != candidate_sha:
    fail(f"{channel} protected merge does not retain the exact candidate as its second parent")
  if git("rev-parse", f"{merge_sha}^{{tree}}") != git("rev-parse", f"{candidate_sha}^{{tree}}"):
    fail(f"{channel} merge tree differs from its tested candidate")

  worktree = Path(os.environ["RUNNER_TEMP"]) / f"release-channel-tip-{channel}"
  hooks = Path(os.environ["RUNNER_TEMP"]) / "release-resume-no-hooks"
  hooks.mkdir(exist_ok=True)
  subprocess.run(["git", "-c", f"core.hooksPath={hooks}", "worktree", "add", "--quiet",
                  "--detach", str(worktree), merge_sha if historical else branch_tip], check=True)
  try:
    patch_replay(worktree, channel, metadata["source_sha"], merge_sha if historical else branch_tip)
  finally:
    subprocess.run(["git", "-c", f"core.hooksPath={hooks}", "worktree", "remove", "--force",
                    str(worktree)], check=True)
  return metadata


def verify_accepted_staging(target: dict[str, Any], *, discovery: bool = False) -> str | None:
  """Return an exact reviewed observation only for read-only verification of completed deployments."""
  latest = latest_ledger_baseline()
  if any(target[key] != latest[key] for key in latest):
    fail(f"{target['channel']} candidate does not match the latest accepted staging ledger baseline")
  ensure_sunnypilot_remote()
  git("fetch", "--no-tags", "sunnypilot",
      "+refs/heads/master:refs/remotes/sunnypilot/master",
      "+refs/heads/staging:refs/remotes/sunnypilot/staging")
  if git("rev-parse", "refs/remotes/origin/upstream") != target["source_sha"]:
    fail("origin/upstream no longer matches the accepted candidate source")
  if discovery:
    stage = git("rev-parse", "refs/remotes/sunnypilot/staging")
    if stage != target["staging_sha"]:
      # latest_ledger_baseline loaded the protected snapshot and rejected all
      # unresolved holds on this source. Never authorize a write on this path.
      ledger = json.loads(LEDGER.read_text(encoding="utf-8"))
      decisions = {r["observation_id"]: r["disposition"] for r in ledger["regression_resolutions"]}
      matches = [o for o in ledger["regression_observations"]
                 if o["accepted_source_sha"] == target["source_sha"] and o["staging_sha"] == stage
                 and o["reason"] == "staging_source_behind_accepted_baseline"
                 and decisions.get(o["observation_id"]) == "reviewed_not_safety_rollback"]
      if len(matches) != 1:
        fail("official staging changed without an exact reviewed observation")
      obs = matches[0]
      verify_current_staging(stage, obs["source_sha"], obs["staging_version"],
                             "refs/remotes/sunnypilot/staging", "refs/remotes/sunnypilot/master")
      git("merge-base", "--is-ancestor", obs["source_sha"], target["source_sha"])
      git("merge-base", "--is-ancestor", target["source_sha"], "refs/remotes/sunnypilot/master")
      return stage
  observed = verify_current_staging(
    target["staging_sha"], target["source_sha"], target["staging_version"],
    "refs/remotes/sunnypilot/staging", "refs/remotes/sunnypilot/master")
  if observed["source_sha"] != target["source_sha"]:
    fail(f"{target['channel']} staging source changed since candidate validation")
  return None


def verify_merged_pr_and_checks(target: dict[str, Any]) -> int:
  channel, merge_sha, candidate_sha = target["channel"], target["merge_sha"], target["candidate_sha"]
  # Renamed source branches retain old PR records in their first-parent history.
  # Current and historical target names are accepted only with the exact merged
  # candidate/merge evidence returned by GitHub below.
  base_refs = {"dev-source", "dev"} if channel == "dev" else {"main-source", "main"}
  prs = gh_json(f"repos/{REPO}/commits/{merge_sha}/pulls")
  matches = [
    pr for pr in prs
    if pr.get("merged_at") and pr.get("merge_commit_sha") == merge_sha
    and pr.get("base", {}).get("ref") in base_refs
    and pr.get("head", {}).get("sha") == candidate_sha
  ]
  if len(matches) != 1:
    fail(f"{channel} merge does not resolve to one merged PR for the exact candidate and target")
  check_payload = gh_json(f"repos/{REPO}/commits/{candidate_sha}/check-runs?per_page=100")
  status, reason = classify_required_checks(check_payload.get("check_runs", []), channel)
  if status != "success":
    fail(f"{channel} candidate required checks are {status}: {reason}")
  return int(matches[0]["number"])


def artifact_for(target: dict[str, Any]) -> dict[str, Any]:
  name = f"narupilot-candidate-{target['channel']}-{target['candidate_sha']}"
  artifact_list = gh_collection(f"repos/{REPO}/actions/artifacts?name={name}&per_page=100", "artifacts")
  exact = [
    item for item in artifact_list
    if item.get("name") == name and not item.get("expired")
    and (not target.get("artifact_run_id")
         or str(item.get("workflow_run", {}).get("id")) == str(target["artifact_run_id"]))
  ]
  validated = []
  for item in exact:
    run_id = str(item.get("workflow_run", {}).get("id", ""))
    created_at = item.get("created_at")
    if not isinstance(created_at, str) or not created_at:
      continue
    workflow_sha = verified_build_run(target["channel"], run_id, created_at)
    if workflow_sha:
      item["trusted_workflow_sha"] = workflow_sha
      validated.append(item)
  if not validated:
    fail(f"exact validated artifact {name} is missing, expired, or lacks successful build jobs")
  return max(validated, key=lambda item: str(item.get("created_at", "")))


def verified_build_run(channel: str, run_id: str, uploaded_at: str | None = None) -> str | None:
  if not run_id.isdigit():
    return None
  details = gh_json(f"repos/{REPO}/actions/runs/{run_id}")
  workflow_sha = details.get("head_sha", "")
  head_branch = details.get("head_branch")
  current_source_run = head_branch == "main-source"
  historical_source_run = head_branch == "main" and is_historical_source_run(workflow_sha)
  if (not (current_source_run or historical_source_run)
      or (details.get("head_repository") or {}).get("full_name") != REPO
      or details.get("path") not in {".github/workflows/narupilot-rebuild.yml",
                                    ".github/workflows/narupilot-staging.yml"}
      or details.get("event") not in {"workflow_dispatch", "schedule", "workflow_run", "push"}):
    return None
  if not SHA_RE.fullmatch(workflow_sha):
    return None
  required_fragments = [
    f"Linux checks for {channel}",
    f"ARM64 AGNOS prebuild for {channel}",
    f"Publish validated {channel} source and artifact",
  ]
  for attempt in range(details.get("run_attempt", 1), 0, -1):
    jobs = gh_collection(
      f"repos/{REPO}/actions/runs/{run_id}/attempts/{attempt}/jobs?per_page=100", "jobs"
    )
    successful = [job for job in jobs if job.get("conclusion") == "success"]
    if not all(any(fragment in job.get("name", "") for job in successful)
               for fragment in required_fragments):
      continue
    if uploaded_at is None or any(
      required_fragments[-1] in job.get("name", "")
      and (job.get("started_at") or "~") <= uploaded_at <= (job.get("completed_at") or "")
      for job in successful
    ):
      return workflow_sha
  return None


def is_historical_source_run(workflow_sha: str) -> bool:
  """Accept old `main` runs only when their workflow commit remains in main-source history."""
  if not SHA_RE.fullmatch(workflow_sha):
    return False
  result = subprocess.run(
    ["git", "merge-base", "--is-ancestor", workflow_sha,
     "refs/remotes/origin/main-source"],
    text=True, capture_output=True,
  )
  return result.returncode == 0


def public_artifact_for(target: dict[str, Any], directory: Path | None = None) -> dict[str, Any] | None:
  publication = published_artifact.verify_publication(
    REPO, target["channel"], target["candidate_sha"], target["merge_sha"],
    target["source_sha"], target["staging_sha"], target["patchset_sha"],
    target["staging_version"], artifact_dir=directory,
  )
  if publication is not None:
    workflow_sha = verified_build_run(target["channel"], publication["workflow_run_id"])
    if not workflow_sha:
      fail("published provenance lacks a verified producing workflow run")
    publication["trusted_workflow_sha"] = workflow_sha
  return publication


def verify_candidate_patchset(target: dict[str, Any], workflow_sha: str) -> None:
  """Recompute with the exact trusted manifest from the candidate build run."""
  if not SHA_RE.fullmatch(workflow_sha):
    fail("candidate artifact is missing its trusted workflow source SHA")
  manifest = subprocess.run(
    ["git", "show", f"{workflow_sha}:narupilot/patches/operational-files.txt"],
    text=True, capture_output=True,
  )
  if manifest.returncode:
    fail("trusted build-run commit does not contain operational-files.txt")
  temp = Path(os.environ["RUNNER_TEMP"])
  manifest_path = temp / f"operational-files-{target['channel']}-{target['candidate_sha']}.txt"
  manifest_path.write_text(manifest.stdout, encoding="utf-8")
  worktree = temp / f"release-fingerprint-{target['channel']}-{target['candidate_sha']}"
  hooks = temp / "release-resume-no-hooks"
  hooks.mkdir(exist_ok=True)
  subprocess.run(["git", "-c", f"core.hooksPath={hooks}", "worktree", "add", "--quiet",
                  "--detach", str(worktree), target["branch_tip_sha"]], check=True)
  try:
    fingerprint = patchset_fingerprint(
      worktree, target["channel"],
      operational_files_override=manifest_path, trusted_checker=TRUSTED_CHECKER,
    )
    if fingerprint != target["patchset_sha"]:
      fail(f"{target['channel']} candidate patch-set fingerprint differs from its trusted build-run inputs")
  finally:
    subprocess.run(["git", "-c", f"core.hooksPath={hooks}", "worktree", "remove", "--force",
                    str(worktree)], check=True)
    manifest_path.unlink(missing_ok=True)


def discover() -> tuple[list[dict[str, Any]], list[str]]:
  if os.environ.get("GITHUB_REF") != "refs/heads/main-source" or os.environ.get("GITHUB_REPOSITORY") != REPO:
    fail("release resume discovery is restricted to this repository's trusted main-source ref")
  git("fetch", "--no-tags", "origin",
      "+refs/heads/upstream:refs/remotes/origin/upstream",
      "+refs/heads/dev-source:refs/remotes/origin/dev-source",
      "+refs/heads/main-source:refs/remotes/origin/main-source")
  targets = []
  failures = []
  for channel in ("dev", "stable"):
    try:
      target = discover_channel(channel)
      if target is not None:
        targets.append(target)
    except (RuntimeError, OSError, ValueError, KeyError, subprocess.CalledProcessError) as exc:
      print(f"release-resume: {channel}: {exc}", file=sys.stderr)
      failures.append(channel)
  return targets, failures


def discover_channel(channel: str) -> dict[str, Any] | None:
  item = candidate_for(channel, allow_published_historical=True) if channel == "stable" else candidate_for(channel)
  if item is None:
    return None
  if item.get("historical_read_only"):
    latest = {"channel": channel, **latest_ledger_baseline()}
    reviewed_stage = verify_accepted_staging(latest, discovery=True)
    # Historical metadata is only used to authenticate a completed release.
    # It never becomes an Actions recovery target or a deployment write.
    verify_merged_pr_and_checks(item)
    git("merge-base", "--is-ancestor", item["source_sha"], latest["source_sha"])
    verify_historical_staging(item)
    with tempfile.TemporaryDirectory() as temp:
      archive = Path(temp) / "prebuilt.tar.gz"
      public = public_artifact_for(item, archive.parent)
      if public is None:
        fail("historical stable candidate requires an already published release")
      # The build fingerprint describes the merged candidate, not later
      # operations-only commits on main-source.
      verify_candidate_patchset({**item, "branch_tip_sha": item["merge_sha"]}, public["trusted_workflow_sha"])
      if not prebuilt_ref.deployment_ref_matches(Path.cwd(), archive, public["provenance"], channel, item["merge_sha"]):
        fail("historical stable installation ref differs from verified release")
      branch = prebuilt_ref.deployment_branch(channel)
      if (verify_accepted_staging(latest, discovery=True) != reviewed_stage
          or ref_sha(item["branch"]) != item["branch_tip_sha"]
          or ref_sha(branch) != git("rev-parse", f"refs/remotes/narupilot/deployment/{branch}")):
        fail("source, deployment or staging moved during historical stable verification")
    print("stable: verified historical public release and installation ref; no writes")
    return None
  reviewed_stage = verify_accepted_staging(item, discovery=True)
  item["pr_number"] = verify_merged_pr_and_checks(item)
  if reviewed_stage:
    with tempfile.TemporaryDirectory() as temp:
      archive = Path(temp) / "prebuilt.tar.gz"
      public = public_artifact_for(item, archive.parent)
      if public is None:
        fail("reviewed rollback requires an already published release for read-only verification")
      verify_candidate_patchset(item, public["trusted_workflow_sha"])
      if not prebuilt_ref.deployment_ref_matches(Path.cwd(), archive, public["provenance"], channel, item["merge_sha"]):
        fail("existing installation ref differs from the verified release during reviewed rollback")
      git("fetch", "--no-tags", "origin", "+refs/heads/upstream:refs/remotes/origin/upstream",
          "refs/tags/narupilot/staging-ledger/*:refs/tags/narupilot/staging-ledger/*")
      branch = prebuilt_ref.deployment_branch(channel)
      if (verify_accepted_staging(item, discovery=True) != reviewed_stage
          or ref_sha(item["branch"]) != item["branch_tip_sha"]
          or ref_sha(branch) != git("rev-parse", f"refs/remotes/narupilot/deployment/{branch}")):
        fail("source, deployment or staging moved during read-only deployment verification")
    print(f"{channel}: verified existing release and installation ref under reviewed rollback; no writes")
    return None
  public = public_artifact_for(item)
  if public is not None:
    verify_candidate_patchset(item, public["trusted_workflow_sha"])
    item.update(artifact_source="release", release_id=public["release_id"],
                asset_digests=public["asset_digests"], artifact_run_id=public["workflow_run_id"],
                trusted_workflow_sha=public["trusted_workflow_sha"])
    return item
  artifact = artifact_for(item)
  item["artifact_source"] = "actions"
  verify_candidate_patchset(item, artifact["trusted_workflow_sha"])
  item["trusted_workflow_sha"] = artifact["trusted_workflow_sha"]
  item["artifact_run_id"] = str(artifact["workflow_run"]["id"])
  item["artifact_name"] = artifact["name"]
  return item


def validate_before_publication(directory: Path, provenance: dict[str, Any], channel: str) -> None:
  """Check complete model/runtime payload before any public release mutation."""
  archive = directory / "prebuilt.tar.gz"
  if provenance.get("artifact_sha256") != hashlib.sha256(archive.read_bytes()).hexdigest():
    fail("downloaded archive differs from its provenance SHA-256")
  prebuilt_ref.validate_model_build_contract(provenance)
  prebuilt_ref.validate_archive(archive, channel, provenance.get("required_payload_contract"))


def verify_download(target: dict[str, Any], directory: Path) -> None:
  target_now = candidate_for(target["channel"])
  if not target_now or any(target_now.get(key) != target.get(key) for key in
                           ("branch_tip_sha", "merge_sha", "candidate_sha", "source_sha", "staging_sha", "patchset_sha")):
    fail(f"{target['channel']} protected branch moved after release discovery")
  verify_accepted_staging(target)
  pr_number = verify_merged_pr_and_checks(target)
  if pr_number != target["pr_number"]:
    fail("candidate PR identity changed after release discovery")
  if target["artifact_source"] == "release":
    public = public_artifact_for(target, directory)
    if public is None or any(public[key] != target[key] for key in
                             ("release_id", "asset_digests", "trusted_workflow_sha")) or (
        public["workflow_run_id"] != target["artifact_run_id"]):
      fail("exact published release or provenance changed after discovery")
  elif target["artifact_source"] == "actions":
    artifact = artifact_for(target)
    if str(artifact["workflow_run"]["id"]) != target["artifact_run_id"]:
      fail("exact candidate artifact run changed after release discovery")
    if artifact.get("trusted_workflow_sha") != target["trusted_workflow_sha"]:
      fail("candidate artifact trusted workflow source changed after release discovery")
  else:
    fail("unknown release artifact source")
  verify_candidate_patchset(target, target["trusted_workflow_sha"])
  expected_files = {"prebuilt.tar.gz", "SHA256SUMS", "provenance.json"}
  if {path.name for path in directory.iterdir() if path.is_file()} != expected_files:
    fail("downloaded release artifact has missing or unexpected files")
  checksum = subprocess.run(["sha256sum", "-c", "SHA256SUMS"], cwd=directory, text=True, capture_output=True)
  if checksum.returncode:
    fail(f"release artifact SHA256SUMS verification failed: {checksum.stderr.strip()}")
  provenance = json.loads((directory / "provenance.json").read_text(encoding="utf-8"))
  expected = {
    "channel": target["channel"], "candidate_sha": target["candidate_sha"],
    "source_sha": target["source_sha"], "staging_sha": target["staging_sha"],
    "patchset_sha": target["patchset_sha"], "staging_version": target["staging_version"],
    "device_validation_status": "not_performed",
  }
  for key, value in expected.items():
    if provenance.get(key) != value:
      fail(f"artifact provenance mismatch for field {key}")
  if provenance.get("linux_ci") != "passed" or provenance.get("arm64_agnos_build") != "passed":
    fail("artifact provenance does not record both required channel builds as passed")
  validate_before_publication(directory, provenance, target["channel"])
  candidate_worktree = Path(os.environ["RUNNER_TEMP"]) / f"release-check-{target['channel']}"
  hooks = Path(os.environ["RUNNER_TEMP"]) / "release-resume-no-hooks"
  hooks.mkdir(exist_ok=True)
  subprocess.run(["git", "-c", f"core.hooksPath={hooks}", "worktree", "add", "--quiet",
                  "--detach", str(candidate_worktree), target["candidate_sha"]], check=True)
  try:
    patch_replay(candidate_worktree, target["channel"], target["source_sha"], target["candidate_sha"])
  finally:
    subprocess.run(["git", "-c", f"core.hooksPath={hooks}", "worktree", "remove", "--force",
                    str(candidate_worktree)], check=True)
  args = Namespace(
    channel=target["channel"], candidate_sha=target["candidate_sha"],
    source_sha=target["source_sha"], staging_version=target["staging_version"],
    patchset_sha=target["patchset_sha"], artifact_dir=str(directory),
  )
  publish_release(REPO, args, pr_number, target["merge_sha"])
  setup = subprocess.run(["gh", "auth", "setup-git"], text=True, capture_output=True)
  if setup.returncode:
    fail(f"could not configure the trusted GitHub credential for deployment-ref publication: {setup.stderr.strip()}")
  def recheck_before_deploy() -> None:
    verify_accepted_staging(target)
    if ref_sha(target["branch"]) != target["branch_tip_sha"]:
      fail(f"{target['branch']} moved before distribution-ref publication")
  deployment = prebuilt_ref.publish_distribution_ref(
    Path.cwd(), directory / "prebuilt.tar.gz", provenance, target["channel"], target["merge_sha"],
    before_push=recheck_before_deploy,
  )
  print(f"Verified distribution ref {deployment['branch']} at {deployment['commit_sha']} ({deployment['status']})")


def main() -> int:
  try:
    mode = sys.argv[1]
    if mode == "discover":
      targets, failures = discover()
      with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as output:
        output.write("failures=" + json.dumps(failures) + "\n")
        output.write("targets=" + json.dumps(targets, separators=(",", ":")) + "\n")
      print(f"Release resume discovered {len(targets)} already-merged verified channel candidate(s).")
    elif mode == "publish":
      target = json.loads(os.environ["TARGET_JSON"])
      verify_download(target, Path(os.environ["ARTIFACT_DIR"]))
      print(f"Resumed verified {target['channel']} release without rebuilding its product.")
    else:
      fail("mode must be discover or publish")
    return 0
  except (RuntimeError, OSError, ValueError, KeyError, json.JSONDecodeError, subprocess.CalledProcessError) as exc:
    print(f"release-resume: {exc}", file=sys.stderr)
    return 1


if __name__ == "__main__":
  raise SystemExit(main())
