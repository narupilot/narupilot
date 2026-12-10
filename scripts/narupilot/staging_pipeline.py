"""Trust-boundary and provenance helpers for narupilot's staging pipeline.

This module intentionally does not mutate protected source refs or execute product code.
The trusted workflow owns temporary candidate refs and normal PR merges after all
required checks and final provenance validation succeed.
"""

from __future__ import annotations

import os
import argparse
from datetime import UTC, datetime
import hashlib
import json
import re
import subprocess
import sys
import time
from pathlib import Path
from typing import Any
from urllib.parse import urlsplit

SHA_RE = re.compile(r"^[0-9a-f]{40}$")
SOURCE_LINE = re.compile(r"^master commit: ([0-9a-f]{40})$", re.MULTILINE)
VERSION_LINE = re.compile(r"^version: (sunnypilot v[0-9]+\.[0-9]+\.[0-9]+ \(staging\))$", re.MULTILINE)


class PipelineError(RuntimeError):
  """An input or provenance condition that must block the pipeline."""


def _git(*args: str, cwd: Path | None = None, check: bool = True) -> str:
  result = subprocess.run(["git", *args], cwd=cwd, text=True, capture_output=True)
  if check and result.returncode:
    raise PipelineError(f"git {' '.join(args)} failed: {result.stderr.strip() or result.returncode}")
  return result.stdout.strip()


def _is_ancestor(ancestor: str, descendant: str, cwd: Path | None = None) -> bool:
  if not SHA_RE.fullmatch(ancestor) or not SHA_RE.fullmatch(descendant):
    return False
  if subprocess.run(["git", "cat-file", "-e", f"{ancestor}^{{commit}}"], cwd=cwd, capture_output=True).returncode:
    return False
  if subprocess.run(["git", "cat-file", "-e", f"{descendant}^{{commit}}"], cwd=cwd, capture_output=True).returncode:
    return False
  return subprocess.run(["git", "merge-base", "--is-ancestor", ancestor, descendant], cwd=cwd, capture_output=True).returncode == 0


def parse_staging_metadata(message: str) -> dict[str, str]:
  sources = SOURCE_LINE.findall(message)
  versions = VERSION_LINE.findall(message)
  if len(sources) != 1:
    raise PipelineError(f"expected exactly one official master commit mapping; found {len(sources)}")
  if len(versions) != 1:
    raise PipelineError(f"expected exactly one staging version line; found {len(versions)}")
  return {"source_sha": sources[0], "staging_version": versions[0]}


def inspect_staging(staging_sha: str, master_ref: str, mirror_ref: str, cwd: Path | None = None) -> dict[str, str]:
  if not SHA_RE.fullmatch(staging_sha):
    raise PipelineError("staging ref must resolve to a full 40-character commit SHA")
  message = _git("show", "-s", "--format=%B", staging_sha, cwd=cwd)
  metadata = parse_staging_metadata(message)
  source_sha = metadata["source_sha"]
  master_tip = _git("rev-parse", f"{master_ref}^{{commit}}", cwd=cwd)
  mirror_tip = _git("rev-parse", f"{mirror_ref}^{{commit}}", cwd=cwd)
  if not _is_ancestor(source_sha, master_tip, cwd):
    raise PipelineError(f"staging source {source_sha} is not reachable from official master {master_tip}")
  if not _is_ancestor(mirror_tip, source_sha, cwd):
    raise PipelineError(f"staging source {source_sha} rewinds or diverges from origin/upstream {mirror_tip}")
  return {
    "staging_sha": staging_sha,
    "source_sha": source_sha,
    "staging_version": metadata["staging_version"],
    "master_tip": master_tip,
    "mirror_sha": mirror_tip,
  }


def verify_current_staging(expected_staging_sha: str, expected_source_sha: str,
                           expected_version: str, staging_ref: str,
                           master_ref: str, cwd: Path | None = None) -> dict[str, str]:
  """Fail if the official staging snapshot or its mapped source changed during a build."""
  if not SHA_RE.fullmatch(expected_staging_sha) or not SHA_RE.fullmatch(expected_source_sha):
    raise PipelineError("expected staging/source SHA is malformed")
  current_stage = _git("rev-parse", f"{staging_ref}^{{commit}}", cwd=cwd)
  if current_stage != expected_staging_sha:
    raise PipelineError(f"official staging moved during the build ({expected_staging_sha} -> {current_stage})")
  metadata = parse_staging_metadata(_git("show", "-s", "--format=%B", current_stage, cwd=cwd))
  master_tip = _git("rev-parse", f"{master_ref}^{{commit}}", cwd=cwd)
  if not _is_ancestor(metadata["source_sha"], master_tip, cwd):
    raise PipelineError("official staging source is no longer reachable from master")
  if metadata["source_sha"] != expected_source_sha or metadata["staging_version"] != expected_version:
    raise PipelineError("official staging metadata changed after candidate validation")
  return {"staging_sha": current_stage, **metadata, "master_tip": master_tip}


def patchset_fingerprint(root: Path, channel: str, patch_root_override: Path | None = None) -> str:
  if channel not in {"dev", "stable"}:
    raise PipelineError(f"unknown channel: {channel}")
  checker = root / "scripts/narupilot/patch_stack.py"
  patch_root = (patch_root_override or Path(os.environ.get(
    "NARUPILOT_PATCH_ROOT", str(root / "narupilot/patches")
  ))).resolve()
  env = dict(os.environ, GIT_LFS_SKIP_SMUDGE="1", GIT_LFS_SKIP_PUSH="1",
             NARUPILOT_PATCH_ROOT=str(patch_root))
  result = subprocess.run([sys.executable, str(checker), "list", "--channel", channel],
                          cwd=root, env=env, text=True, capture_output=True)
  if result.returncode:
    raise PipelineError(f"{channel} patch catalog is invalid: {result.stderr.strip() or result.stdout.strip()}")
  catalog: dict[str, Any] = json.loads((patch_root / "catalog.json").read_text(encoding="utf-8"))
  versions = {item["id"]: {v["version"]: v for v in item["versions"]} for item in catalog["patches"]}
  series = (patch_root / f"{channel}.series").read_bytes()
  digest = hashlib.sha256()

  def add(data: bytes) -> None:
    digest.update(len(data).to_bytes(8, "big"))
    digest.update(data)

  add(channel.encode("ascii"))
  add(series)
  for raw in series.decode("utf-8").splitlines():
    ref = raw.strip()
    if not ref or ref.startswith("#"):
      continue
    patch_id, version = ref.split("@", 1)
    record = versions[patch_id][version]
    add(ref.encode("ascii"))
    add(json.dumps({"sha256": record["sha256"], "depends_on": record.get("depends_on", []),
                    "approval": record.get("approval", {})}, sort_keys=True, separators=(",", ":")).encode())
    add((patch_root / record["file"]).read_bytes())
  add((patch_root / "operational-files.txt").read_bytes())
  return digest.hexdigest()


def merged_candidate_from_tip(tip_sha: str, cwd: Path) -> dict[str, str] | None:
  """Return the exact candidate represented by a protected GitHub merge tip.

  GitHub's merge commit does not carry the candidate trailers. Its second
  parent does, and the published tree must still be byte-identical.
  """
  if not SHA_RE.fullmatch(tip_sha):
    raise PipelineError("channel tip is not a full commit SHA")
  parents = _git("rev-list", "--parents", "-n", "1", tip_sha, cwd=cwd).split()[1:]
  if len(parents) != 2:
    return None
  candidate_sha = parents[1]
  if _git("rev-parse", f"{tip_sha}^{{tree}}", cwd=cwd) != _git(
      "rev-parse", f"{candidate_sha}^{{tree}}", cwd=cwd):
    return None
  message = _git("show", "-s", "--format=%B", candidate_sha, cwd=cwd)
  values: dict[str, str] = {}
  for key in ("Source-SHA", "Staging-SHA", "Patchset-SHA", "Artifact-Built-At"):
    matches = re.findall(rf"^Narupilot-{re.escape(key)}: (.+)$", message, re.MULTILINE)
    if len(matches) != 1:
      return None
    values[key] = matches[0]
  if not SHA_RE.fullmatch(values["Source-SHA"]) or not SHA_RE.fullmatch(values["Staging-SHA"]):
    return None
  if not re.fullmatch(r"[0-9a-f]{64}", values["Patchset-SHA"]):
    return None
  if not values["Artifact-Built-At"].isdigit():
    return None
  return {
    "candidate_sha": candidate_sha,
    "source_sha": values["Source-SHA"],
    "staging_sha": values["Staging-SHA"],
    "patchset_sha": values["Patchset-SHA"],
    "artifact_built_at": values["Artifact-Built-At"],
  }


def candidate_is_idempotent(parent_message: str, source_sha: str, staging_sha: str,
                            patchset_sha: str, source_is_ancestor: bool,
                            product_tree_matches: bool) -> bool:
  return candidate_decision(parent_message, source_sha, staging_sha, patchset_sha,
                            source_is_ancestor, product_tree_matches) == "no-op"


def candidate_decision(parent_message: str, source_sha: str, staging_sha: str,
                       patchset_sha: str, source_is_ancestor: bool,
                       product_tree_matches: bool, artifact_epoch: int | None = None,
                       now_epoch: int | None = None, max_artifact_age_days: int = 70,
                       device_ref_matches: bool = True, artifact_exists: bool = True) -> str:
  required = (
    f"Narupilot-Source-SHA: {source_sha}",
    f"Narupilot-Staging-SHA: {staging_sha}",
    f"Narupilot-Patchset-SHA: {patchset_sha}",
  )
  lines = set(parent_message.splitlines())
  same_input = source_is_ancestor and all(line in lines for line in required)
  if not same_input:
    return "rebuild"
  if not product_tree_matches:
    return "integrity-error"
  if not device_ref_matches:
    return "refresh"
  if not artifact_exists:
    return "refresh"
  now_epoch = int(time.time()) if now_epoch is None else now_epoch
  if artifact_epoch is None or now_epoch - artifact_epoch >= max_artifact_age_days * 86400:
    return "refresh"
  return "no-op"


def verify_candidate_graph(candidate_sha: str, parent_sha: str, patched_sha: str,
                           source_sha: str, cwd: Path | None = None) -> dict[str, str]:
  for label, value in (("candidate", candidate_sha), ("parent", parent_sha),
                       ("patched", patched_sha), ("source", source_sha)):
    if not SHA_RE.fullmatch(value):
      raise PipelineError(f"{label} must be a full commit SHA")
  parents = _git("rev-list", "--parents", "-n", "1", candidate_sha, cwd=cwd).split()[1:]
  if parents != [parent_sha, patched_sha]:
    raise PipelineError(f"candidate parents must be channel base then patched upstream; got {parents}")
  if not _is_ancestor(source_sha, patched_sha, cwd):
    raise PipelineError("patched second parent does not retain the accepted source ancestry")
  if not _is_ancestor(source_sha, candidate_sha, cwd):
    raise PipelineError("candidate does not retain the accepted source ancestry")
  return {"candidate_sha": candidate_sha, "parent_sha": parent_sha, "patched_sha": patched_sha, "source_sha": source_sha}


def validate_dev_publish(repo: Path, candidate_sha: str, parent_sha: str,
                         dev_patch_sha: str, source_sha: str, patchset_sha: str,
                         snapshot: Path) -> dict[str, str]:
  """Run the exact read-only dev candidate checks immediately before publication."""
  repo = repo.resolve()
  for label, value in (("candidate", candidate_sha), ("parent", parent_sha),
                       ("dev patch source", dev_patch_sha), ("accepted source", source_sha)):
    if not SHA_RE.fullmatch(value):
      raise PipelineError(f"{label} must be a full commit SHA")
  if not re.fullmatch(r"[0-9a-f]{64}", patchset_sha):
    raise PipelineError("dev patch-set fingerprint must be a 64-character SHA-256")
  if parent_sha != dev_patch_sha:
    raise PipelineError("candidate parent differs from the dev patch source captured at intake")

  env = dict(os.environ, GIT_LFS_SKIP_SMUDGE="1", GIT_LFS_SKIP_PUSH="1")
  fetch = subprocess.run(
    ["git", "-c", "core.hooksPath=/dev/null", "fetch", "--no-tags", "origin",
     "+refs/heads/dev:refs/remotes/origin/dev"], cwd=repo, env=env,
    text=True, capture_output=True,
  )
  if fetch.returncode:
    raise PipelineError(f"could not recheck origin/dev before publication: {fetch.stderr.strip()}")
  current_dev = _git("rev-parse", "refs/remotes/origin/dev^{commit}", cwd=repo)
  if current_dev != dev_patch_sha:
    raise PipelineError(f"origin/dev moved before publication ({dev_patch_sha} -> {current_dev})")

  snapshot_check = subprocess.run(
    [sys.executable, str(repo / "scripts/narupilot/patch_snapshot.py"), "verify",
     "--destination", str(snapshot.resolve()), "--commit-sha", dev_patch_sha],
    cwd=repo, env=env, text=True, capture_output=True,
  )
  if snapshot_check.returncode:
    raise PipelineError(f"dev patch snapshot failed integrity validation: {snapshot_check.stderr.strip()}")

  graph = _git("rev-list", "--parents", "-n", "1", candidate_sha, cwd=repo).split()
  if len(graph) != 3:
    raise PipelineError("dev candidate must have exactly two parents")
  verify_candidate_graph(candidate_sha, graph[1], graph[2], source_sha, cwd=repo)
  if graph[1] != dev_patch_sha:
    raise PipelineError("dev candidate first parent differs from the exact captured dev patch source")
  metadata = _git("show", "-s", "--format=%B", candidate_sha, cwd=repo).splitlines()
  if f"Narupilot-Patchset-SHA: {patchset_sha}" not in metadata:
    raise PipelineError("candidate metadata does not bind the validated dev patch-set fingerprint")
  if f"Narupilot-Source-SHA: {source_sha}" not in metadata:
    raise PipelineError("candidate metadata does not bind the accepted upstream source SHA")

  patch_root = snapshot.resolve() / "narupilot/patches"
  env["NARUPILOT_PATCH_ROOT"] = str(patch_root)
  checker = repo / "scripts/narupilot/patch_stack.py"
  for command in (
    [sys.executable, str(checker), "list", "--channel", "dev"],
    [sys.executable, str(checker), "verify", "--channel", "dev", "--base", source_sha,
     "--expected", candidate_sha],
  ):
    result = subprocess.run(command, cwd=repo, env=env, text=True, capture_output=True)
    if result.returncode:
      detail = result.stderr.strip() or result.stdout.strip()
      raise PipelineError(f"canonical dev patch validation failed: {detail}")
  actual_fingerprint = patchset_fingerprint(repo, "dev", patch_root_override=patch_root)
  if actual_fingerprint != patchset_sha:
    raise PipelineError("downloaded dev patch snapshot fingerprint differs from candidate metadata")
  fetch = subprocess.run(
    ["git", "-c", "core.hooksPath=/dev/null", "fetch", "--no-tags", "origin",
     "+refs/heads/dev:refs/remotes/origin/dev"], cwd=repo, env=env,
    text=True, capture_output=True,
  )
  if fetch.returncode:
    raise PipelineError(f"could not recheck origin/dev after replay before publication: {fetch.stderr.strip()}")
  final_dev = _git("rev-parse", "refs/remotes/origin/dev^{commit}", cwd=repo)
  if final_dev != dev_patch_sha:
    raise PipelineError(f"origin/dev moved during publish validation ({dev_patch_sha} -> {final_dev})")
  return {"candidate_sha": candidate_sha, "dev_patch_sha": dev_patch_sha,
          "source_sha": source_sha, "patchset_sha": patchset_sha,
          "snapshot_manifest": snapshot_check.stdout.strip()}


def candidate_tree(candidate_sha: str, cwd: Path | None = None) -> str:
  tree = _git("rev-parse", f"{candidate_sha}^{{tree}}", cwd=cwd)
  if not re.fullmatch(r"[0-9a-f]{40,64}", tree):
    raise PipelineError("candidate tree did not resolve to a tree object")
  return tree


def verify_build_provenance(artifact_dir: Path, expected: dict[str, str]) -> dict[str, str]:
  metadata_path = artifact_dir / "build-input.json"
  archive = artifact_dir / "prebuilt.tar.gz"
  checksum_file = artifact_dir / "SHA256SUMS"
  if not metadata_path.is_file() or not archive.is_file() or not checksum_file.is_file():
    raise PipelineError("candidate prebuilt is missing input provenance, archive, or checksum file")
  actual = json.loads(metadata_path.read_text(encoding="utf-8"))
  for key in ("agnos_system_image_compressed_sha256", "agnos_system_image_raw_sha256"):
    if not isinstance(actual.get(key), str) or not re.fullmatch(r"[0-9a-f]{64}", actual[key]):
      raise PipelineError(f"candidate prebuilt {key} is missing or malformed")
  if not isinstance(actual.get("agnos_system_image_url"), str) or not actual["agnos_system_image_url"].startswith("https://"):
    raise PipelineError("candidate prebuilt AGNOS system image URL is missing or not HTTPS")
  if actual.get("build_runner_os") != "Linux" or actual.get("build_runner_arch") != "ARM64":
    raise PipelineError("candidate prebuilt was not built on the expected Linux ARM64 runner")
  if not isinstance(actual.get("workflow_run_id"), str) or not actual["workflow_run_id"].isdigit():
    raise PipelineError("candidate prebuilt workflow run ID is missing or malformed")
  for key, value in expected.items():
    if actual.get(key) != value:
      raise PipelineError(f"candidate prebuilt {key} mismatch: expected {value!r}, found {actual.get(key)!r}")
  digest = hashlib.sha256()
  with archive.open("rb") as stream:
    for chunk in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(chunk)
  expected_checksum = digest.hexdigest()
  checksum_line = checksum_file.read_text(encoding="ascii").strip().split()
  if len(checksum_line) != 2 or checksum_line[0] != expected_checksum or checksum_line[1] != "prebuilt.tar.gz":
    raise PipelineError("candidate prebuilt checksum does not match the archive bytes")
  return {**actual, "artifact_sha256": expected_checksum}


DEV_CI_WORKFLOW_ID = 445609327


def validate_dev_ci_event(event: dict[str, Any], repository: str, current_dev_sha: str) -> str:
  """Trust only the successful current push run of narupilot dev Linux CI."""
  run = event.get("workflow_run") if isinstance(event, dict) else None
  if not isinstance(run, dict):
    raise PipelineError("workflow_run event payload is malformed")
  expected = {
    "name": "narupilot dev Linux CI",
    "workflow_id": DEV_CI_WORKFLOW_ID,
    "event": "push",
    "head_branch": "dev",
    "conclusion": "success",
  }
  for key, value in expected.items():
    if run.get(key) != value:
      raise PipelineError(f"workflow_run {key} does not identify a successful trusted dev CI")
  head_repository = run.get("head_repository")
  if not isinstance(head_repository, dict) or head_repository.get("full_name") != repository:
    raise PipelineError("workflow_run did not originate from this repository")
  head_sha = run.get("head_sha")
  if not isinstance(head_sha, str) or not SHA_RE.fullmatch(head_sha):
    raise PipelineError("workflow_run head SHA is malformed")
  if current_dev_sha != head_sha:
    raise PipelineError("dev moved after CI succeeded; workflow_run is stale")
  return head_sha


def operational_source_branch(channel: str) -> str:
  """Return the matching permanent source branch for operational-file restoration."""
  if channel not in {"dev", "stable"}:
    raise PipelineError(f"unknown channel: {channel}")
  return "dev" if channel == "dev" else "main"


def validate_channel_patch_source(channel: str, dev_patch_sha: str | None) -> None:
  if channel not in {"dev", "stable"}:
    raise PipelineError(f"unknown channel: {channel}")
  if dev_patch_sha and channel != "dev":
    raise PipelineError("dev-only patch snapshots are forbidden in stable")
  if dev_patch_sha and not SHA_RE.fullmatch(dev_patch_sha):
    raise PipelineError("dev patch source SHA is malformed")


def channel_publishable(common_source_ok: bool, channel_gates: dict[str, str]) -> bool:
  """Evaluate only this channel's gates; the sibling channel is not an input."""
  return common_source_ok and bool(channel_gates) and all(status == "success" for status in channel_gates.values())


def device_distribution_eligible(evidence: dict[str, Any] | None = None,
                                 channel: str | None = None,
                                 source_sha: str | None = None,
                                 patchset_sha: str | None = None) -> bool:
  """Fail closed unless approval is evidence-backed for the exact source and patch set."""
  if not isinstance(evidence, dict):
    return False
  if (evidence.get("schema_version") != 1 or evidence.get("status") not in {"partial", "approved"}
      or evidence.get("target") != "comma-four" or channel not in {"dev", "stable"}):
    return False
  approvals = evidence.get("channel_approvals")
  approval = approvals.get(channel) if isinstance(approvals, dict) else None
  if not isinstance(approval, dict) or approval.get("status") != "approved":
    return False
  required = ("comma_four_tested", "agnos_compatibility", "installer_verified", "rollback_verified")
  if not all(approval.get(key) is True for key in required):
    return False

  # Bind vehicle eligibility to the exact source baseline and selected patches.
  # Any upstream or patch-set change expires this evidence automatically.
  if (not isinstance(source_sha, str) or not SHA_RE.fullmatch(source_sha)
      or approval.get("source_sha") != source_sha
      or not isinstance(patchset_sha, str) or not re.fullmatch(r"[0-9a-f]{64}", patchset_sha)
      or approval.get("patchset_sha") != patchset_sha):
    return False

  approver = approval.get("approved_by")
  if not isinstance(approver, str) or not re.fullmatch(r"@[A-Za-z0-9-]+(?:/[A-Za-z0-9-]+)?", approver):
    return False
  approved_at = approval.get("approved_at")
  if not isinstance(approved_at, str) or not re.fullmatch(r"\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z", approved_at):
    return False
  try:
    datetime.strptime(approved_at, "%Y-%m-%dT%H:%M:%SZ").replace(tzinfo=UTC)
  except ValueError:
    return False

  evidence_items = approval.get("evidence")
  if not isinstance(evidence_items, list) or not evidence_items:
    return False
  criteria: set[str] = set()
  for item in evidence_items:
    if not isinstance(item, dict):
      return False
    criterion = item.get("criterion")
    uri = item.get("uri")
    digest = item.get("sha256")
    parsed_uri = urlsplit(uri) if isinstance(uri, str) else None
    if (criterion not in required or parsed_uri is None or parsed_uri.scheme != "https"
        or not parsed_uri.netloc or not parsed_uri.path):
      return False
    if not isinstance(digest, str) or not re.fullmatch(r"[0-9a-f]{64}", digest):
      return False
    criteria.add(criterion)
  return criteria == set(required)


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  sub = parser.add_subparsers(dest="command", required=True)
  inspect = sub.add_parser("inspect-staging")
  inspect.add_argument("--staging-sha", required=True)
  inspect.add_argument("--master-ref", required=True)
  inspect.add_argument("--mirror-ref", required=True)
  fingerprint = sub.add_parser("patchset-fingerprint")
  fingerprint.add_argument("--root", type=Path, required=True)
  fingerprint.add_argument("--channel", choices=("dev", "stable"), required=True)
  idempotent = sub.add_parser("candidate-idempotent")
  idempotent.add_argument("--parent-message-file", type=Path, required=True)
  idempotent.add_argument("--source-sha", required=True)
  idempotent.add_argument("--staging-sha", required=True)
  idempotent.add_argument("--patchset-sha", required=True)
  idempotent.add_argument("--source-is-ancestor", choices=("true", "false"), required=True)
  idempotent.add_argument("--product-tree-matches", choices=("true", "false"), required=True)
  graph = sub.add_parser("verify-candidate-graph")
  graph.add_argument("--candidate-sha", required=True)
  graph.add_argument("--parent-sha", required=True)
  graph.add_argument("--patched-sha", required=True)
  graph.add_argument("--source-sha", required=True)
  publish_check = sub.add_parser("validate-dev-publish")
  publish_check.add_argument("--repo", type=Path, required=True)
  publish_check.add_argument("--candidate-sha", required=True)
  publish_check.add_argument("--parent-sha", required=True)
  publish_check.add_argument("--dev-patch-sha", required=True)
  publish_check.add_argument("--source-sha", required=True)
  publish_check.add_argument("--patchset-sha", required=True)
  publish_check.add_argument("--snapshot", type=Path, required=True)
  gate = sub.add_parser("device-gate")
  gate.add_argument("--evidence", type=Path)
  gate.add_argument("--channel", choices=("dev", "stable"))
  gate.add_argument("--source-sha")
  gate.add_argument("--patchset-sha")
  channel_gate = sub.add_parser("channel-gate")
  channel_gate.add_argument("--common-source-ok", choices=("true", "false"), required=True)
  channel_gate.add_argument("--gate-status", action="append", default=[], help="independent required gate as name=status")
  decision = sub.add_parser("candidate-decision")
  decision.add_argument("--parent-message-file", type=Path, required=True)
  decision.add_argument("--source-sha", required=True)
  decision.add_argument("--staging-sha", required=True)
  decision.add_argument("--patchset-sha", required=True)
  decision.add_argument("--source-is-ancestor", choices=("true", "false"), required=True)
  decision.add_argument("--product-tree-matches", choices=("true", "false"), required=True)
  decision.add_argument("--artifact-epoch", type=int)
  decision.add_argument("--now-epoch", type=int)
  decision.add_argument("--device-ref-matches", choices=("true", "false"), default="true")
  decision.add_argument("--artifact-exists", choices=("true", "false"), default="true")
  channel_tip = sub.add_parser("channel-tip-candidate")
  channel_tip.add_argument("--repo", type=Path, required=True)
  channel_tip.add_argument("--tip-sha", required=True)
  verify_dev = sub.add_parser("verify-dev-ci-event")
  verify_dev.add_argument("--event-file", type=Path, required=True)
  verify_dev.add_argument("--repository", required=True)
  verify_dev.add_argument("--current-dev-sha", required=True)
  ops_branch = sub.add_parser("operational-source-branch")
  ops_branch.add_argument("--channel", choices=("dev", "stable"), required=True)
  patch_source = sub.add_parser("validate-channel-patch-source")
  patch_source.add_argument("--channel", choices=("dev", "stable"), required=True)
  patch_source.add_argument("--dev-patch-sha", default="")
  recheck = sub.add_parser("verify-current-staging")
  recheck.add_argument("--expected-staging-sha", required=True)
  recheck.add_argument("--expected-source-sha", required=True)
  recheck.add_argument("--expected-version", required=True)
  recheck.add_argument("--staging-ref", required=True)
  recheck.add_argument("--master-ref", required=True)
  artifact = sub.add_parser("verify-build-provenance")
  artifact.add_argument("--artifact-dir", type=Path, required=True)
  for key in ("channel", "candidate-sha", "source-sha", "staging-sha", "patchset-sha"):
    artifact.add_argument(f"--{key}", required=True)
  args = parser.parse_args(argv)
  try:
    if args.command == "operational-source-branch":
      print(operational_source_branch(args.channel))
    elif args.command == "validate-channel-patch-source":
      validate_channel_patch_source(args.channel, args.dev_patch_sha or None)
      print("ok")
    elif args.command == "verify-current-staging":
      print(json.dumps(verify_current_staging(args.expected_staging_sha, args.expected_source_sha,
                                              args.expected_version, args.staging_ref, args.master_ref), sort_keys=True))
    elif args.command == "channel-tip-candidate":
      print(json.dumps(merged_candidate_from_tip(args.tip_sha, args.repo), sort_keys=True))
    elif args.command == "verify-dev-ci-event":
      event = json.loads(args.event_file.read_text(encoding="utf-8"))
      print(validate_dev_ci_event(event, args.repository, args.current_dev_sha))
    elif args.command == "inspect-staging":
      result = inspect_staging(args.staging_sha, args.master_ref, args.mirror_ref)
      print(json.dumps(result, sort_keys=True))
    elif args.command == "patchset-fingerprint":
      print(patchset_fingerprint(args.root, args.channel))
    elif args.command == "candidate-idempotent":
      message = args.parent_message_file.read_text(encoding="utf-8")
      result = candidate_is_idempotent(message, args.source_sha, args.staging_sha, args.patchset_sha,
                                       args.source_is_ancestor == "true", args.product_tree_matches == "true")
      print("true" if result else "false")
    elif args.command == "candidate-decision":
      message = args.parent_message_file.read_text(encoding="utf-8")
      result = candidate_decision(message, args.source_sha, args.staging_sha, args.patchset_sha,
                                   args.source_is_ancestor == "true", args.product_tree_matches == "true",
                                   artifact_epoch=args.artifact_epoch, now_epoch=args.now_epoch,
                                   device_ref_matches=args.device_ref_matches == "true",
                                   artifact_exists=args.artifact_exists == "true")
      print(result)
    elif args.command == "verify-candidate-graph":
      print(json.dumps(verify_candidate_graph(args.candidate_sha, args.parent_sha, args.patched_sha, args.source_sha), sort_keys=True))
    elif args.command == "validate-dev-publish":
      print(json.dumps(validate_dev_publish(args.repo, args.candidate_sha, args.parent_sha,
                                            args.dev_patch_sha, args.source_sha,
                                            args.patchset_sha, args.snapshot), sort_keys=True))
    elif args.command == "verify-build-provenance":
      expected = {
        "channel": args.channel,
        "candidate_sha": args.candidate_sha,
        "source_sha": args.source_sha,
        "staging_sha": args.staging_sha,
        "patchset_sha": args.patchset_sha,
      }
      print(json.dumps(verify_build_provenance(args.artifact_dir, expected), sort_keys=True))
    else:
      if args.command == "device-gate":
        evidence = json.loads(args.evidence.read_text()) if args.evidence else None
        print("true" if device_distribution_eligible(
          evidence, args.channel, args.source_sha, args.patchset_sha
        ) else "false")
      elif args.command == "channel-gate":
        statuses: dict[str, str] = {}
        for item in args.gate_status:
          if "=" not in item:
            raise PipelineError(f"invalid gate status {item!r}; expected name=status")
          key, value = item.split("=", 1)
          if not key or key in statuses:
            raise PipelineError(f"empty or duplicate gate status name: {key!r}")
          statuses[key] = value
        print("true" if channel_publishable(args.common_source_ok == "true", statuses) else "false")
  except (PipelineError, OSError, KeyError, ValueError, json.JSONDecodeError) as exc:
    print(f"staging-pipeline: failed: {exc}", file=sys.stderr)
    return 1
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
