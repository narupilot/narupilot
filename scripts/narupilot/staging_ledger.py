"""Append-only accepted-staging provenance and safety-regression ledger."""
from __future__ import annotations
from copy import deepcopy
import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile
from typing import Any

SCHEMA_VERSION = 1
STAGING_REF = "refs/remotes/sunnypilot/staging"
MASTER_REF = "refs/remotes/sunnypilot/master"
UPSTREAM_REF = "refs/remotes/origin/upstream"
STAGING_WORKFLOW_REF = "narupilot/narupilot/.github/workflows/narupilot-staging.yml@refs/heads/main-source"
REBUILD_WORKFLOW_REF = "narupilot/narupilot/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source"
TRUSTED_WORKFLOW_REF = STAGING_WORKFLOW_REF
TRUSTED_WORKFLOW_REFS = {STAGING_WORKFLOW_REF, REBUILD_WORKFLOW_REF}
HISTORICAL_WORKFLOW_REFS = {
  "narupilot/narupilot/.github/workflows/narupilot-staging.yml@refs/heads/main",
  "narupilot/narupilot/.github/workflows/narupilot-rebuild.yml@refs/heads/main",
}
SAFE_REVIEW = "reviewed_not_safety_rollback"
SHA_RE = re.compile(r"^[0-9a-f]{40}$")
SOURCE_RE = re.compile(r"^master commit: ([0-9a-f]{40})$", re.MULTILINE)
VERSION_RE = re.compile(r"^version: (sunnypilot v[0-9]+\.[0-9]+\.[0-9]+ \(staging\))$", re.MULTILINE)
RUN_URL_RE = re.compile(r"^https://github\.com/narupilot/narupilot/actions/runs/[0-9]+$")


class LedgerError(RuntimeError):
  """Fail-closed ledger, provenance, or Git ancestry error."""


def _git(repo: Path, *args: str) -> str:
  result = subprocess.run(["git", *args], cwd=repo, text=True, capture_output=True)
  if result.returncode:
    raise LedgerError(f"git {' '.join(args)} failed: {result.stderr.strip() or result.returncode}")
  return result.stdout.strip()


def _ancestor(repo: Path, older: str, newer: str) -> bool:
  return subprocess.run(
    ["git", "merge-base", "--is-ancestor", older, newer], cwd=repo, capture_output=True
  ).returncode == 0


def _timestamp(value: Any) -> bool:
  if not isinstance(value, str) or not value.endswith("Z"):
    return False
  try:
    datetime.strptime(value, "%Y-%m-%dT%H:%M:%SZ").replace(tzinfo=timezone.utc)
  except ValueError:
    return False
  return True


def _now() -> str:
  return datetime.now(timezone.utc).replace(microsecond=0).isoformat().replace("+00:00", "Z")


def _empty() -> dict[str, Any]:
  return {"schema_version": SCHEMA_VERSION, "accepted_baselines": [],
          "regression_observations": [], "regression_resolutions": []}


def _validate(ledger: Any) -> dict[str, Any]:
  keys = {"schema_version", "accepted_baselines", "regression_observations", "regression_resolutions"}
  if not isinstance(ledger, dict) or set(ledger) != keys or ledger.get("schema_version") != SCHEMA_VERSION:
    raise LedgerError("unsupported or malformed ledger schema")
  if any(not isinstance(ledger.get(key), list) for key in keys - {"schema_version"}):
    raise LedgerError("ledger records must be append-only lists")
  accepted_seen = set()
  for item in ledger["accepted_baselines"]:
    fields = {"staging_sha", "source_sha", "staging_version", "official_master_sha", "accepted_at", "provenance"}
    if not isinstance(item, dict) or set(item) != fields:
      raise LedgerError("accepted baseline record has an invalid shape")
    if any(not isinstance(item[k], str) or not SHA_RE.fullmatch(item[k]) for k in ("staging_sha", "source_sha", "official_master_sha")):
      raise LedgerError("accepted baseline SHA is malformed")
    if not isinstance(item["staging_version"], str) or not VERSION_RE.fullmatch("version: " + item["staging_version"]) or not _timestamp(item["accepted_at"]):
      raise LedgerError("accepted baseline version or timestamp is malformed")
    key = (item["staging_sha"], item["source_sha"])
    if key in accepted_seen:
      raise LedgerError("accepted baseline is duplicated")
    accepted_seen.add(key)
    # Historical entries are immutable facts from the pre-migration trusted
    # source branch. New mutations below must always use main-source.
    _provenance(item["provenance"], allow_historical=True)
  observations = set()
  for item in ledger["regression_observations"]:
    fields = {"observation_id", "staging_sha", "source_sha", "accepted_source_sha", "reason", "staging_version", "official_master_sha", "observed_at", "provenance"}
    if not isinstance(item, dict) or set(item) != fields:
      raise LedgerError("regression observation has an invalid shape")
    identity = {k: item[k] for k in ("staging_sha", "source_sha", "accepted_source_sha", "reason")}
    digest = hashlib.sha256(json.dumps(identity, sort_keys=True, separators=(",", ":")).encode()).hexdigest()
    if digest != item["observation_id"] or digest in observations:
      raise LedgerError("regression observation identity/hash is invalid or duplicated")
    observations.add(digest)
    if any(not isinstance(item[k], str) or not SHA_RE.fullmatch(item[k]) for k in ("staging_sha", "source_sha", "accepted_source_sha", "official_master_sha")):
      raise LedgerError("regression observation SHA is malformed")
    if not isinstance(item["reason"], str) or not item["reason"] or not _timestamp(item["observed_at"]):
      raise LedgerError("regression observation reason or timestamp is malformed")
    _provenance(item["provenance"], allow_historical=True)
  for item in ledger["regression_resolutions"]:
    fields = {"observation_id", "reviewed_by", "evidence_url", "evidence_text", "evidence_sha256", "disposition", "reviewed_at"}
    if not isinstance(item, dict) or set(item) != fields or item["observation_id"] not in observations:
      raise LedgerError("regression resolution has an invalid shape or unknown observation")
    if not isinstance(item["reviewed_by"], str) or not item["reviewed_by"].strip():
      raise LedgerError("resolution reviewer is required")
    if not isinstance(item["evidence_url"], str) or not re.fullmatch(r"https://\S+", item["evidence_url"]):
      raise LedgerError("resolution evidence URL is malformed")
    if not isinstance(item["evidence_text"], str) or not item["evidence_text"].strip():
      raise LedgerError("resolution evidence snapshot is missing")
    if not isinstance(item["evidence_sha256"], str) or hashlib.sha256(item["evidence_text"].encode("utf-8")).hexdigest() != item["evidence_sha256"]:
      raise LedgerError("resolution evidence SHA-256 does not match its recorded content")
    if item["disposition"] not in {SAFE_REVIEW, "keep_hold"} or not _timestamp(item["reviewed_at"]):
      raise LedgerError("resolution disposition must explicitly review safety risk or keep the hold")
  return ledger


def load_ledger(path: Path) -> dict[str, Any]:
  if not path.exists():
    return _empty()
  try:
    return _validate(json.loads(path.read_text(encoding="utf-8")))
  except (OSError, json.JSONDecodeError) as exc:
    raise LedgerError(f"cannot read ledger: {exc}") from exc


def _save(path: Path, ledger: dict[str, Any]) -> None:
  _validate(ledger)
  path.parent.mkdir(parents=True, exist_ok=True)
  payload = json.dumps(ledger, ensure_ascii=False, indent=2, sort_keys=True) + "\n"
  temp_name = None
  try:
    with tempfile.NamedTemporaryFile("w", encoding="utf-8", dir=path.parent,
                                     prefix=f".{path.name}.", delete=False) as stream:
      temp_name = stream.name
      stream.write(payload)
      stream.flush()
      os.fsync(stream.fileno())
    os.replace(temp_name, path)
  finally:
    if temp_name and os.path.exists(temp_name):
      os.unlink(temp_name)


def _provenance(value: dict[str, Any], *, allow_historical: bool = False) -> dict[str, str]:
  keys = ("workflow_ref", "workflow_sha", "run_id", "run_url", "event")
  if not isinstance(value, dict) or any(not isinstance(value.get(k), str) or not value[k].strip() for k in keys):
    raise LedgerError("complete trusted workflow provenance is required")
  allowed_refs = TRUSTED_WORKFLOW_REFS | (HISTORICAL_WORKFLOW_REFS if allow_historical else set())
  if value["workflow_ref"] not in allowed_refs:
    raise LedgerError("only the current trusted main-source workflows may update accepted state")
  if not SHA_RE.fullmatch(value["workflow_sha"]):
    raise LedgerError("workflow_sha must be a full lowercase commit SHA")
  if not value["run_id"].isdigit() or not RUN_URL_RE.fullmatch(value["run_url"]):
    raise LedgerError("workflow run ID/URL is malformed")
  is_staging = value["workflow_ref"].endswith("narupilot-staging.yml@refs/heads/main-source") or \
      value["workflow_ref"].endswith("narupilot-staging.yml@refs/heads/main")
  allowed = {"schedule", "workflow_dispatch"} if is_staging else {"push", "workflow_dispatch", "workflow_run"}
  if value["event"] not in allowed:
    raise LedgerError("unsupported accepted-staging provenance event")
  return {k: value[k] for k in keys}


def _current(repo: Path) -> dict[str, str]:
  stage = _git(repo, "rev-parse", "--verify", f"{STAGING_REF}^{{commit}}")
  master = _git(repo, "rev-parse", "--verify", f"{MASTER_REF}^{{commit}}")
  upstream = _git(repo, "rev-parse", "--verify", f"{UPSTREAM_REF}^{{commit}}")
  message = _git(repo, "show", "-s", "--format=%B", stage)
  sources, versions = SOURCE_RE.findall(message), VERSION_RE.findall(message)
  if len(sources) != 1 or len(versions) != 1:
    raise LedgerError("official staging metadata must contain one master SHA and one version")
  return {"staging_sha": stage, "source_sha": sources[0], "staging_version": versions[0],
          "official_master_sha": master, "upstream_sha": upstream}


def _latest(ledger: dict[str, Any]) -> dict[str, Any] | None:
  items = ledger["accepted_baselines"]
  return items[-1] if items else None


def _holds_for(ledger: dict[str, Any], source_sha: str) -> list[dict[str, Any]]:
  resolutions = {r["observation_id"]: r for r in ledger["regression_resolutions"]}
  return [o for o in ledger["regression_observations"]
          if o["accepted_source_sha"] == source_sha
          and (o["observation_id"] not in resolutions
               or resolutions[o["observation_id"]]["disposition"] != SAFE_REVIEW)]


def _append_observation(path: Path, ledger: dict[str, Any], current: dict[str, str],
                        accepted_source_sha: str, reason: str, provenance: dict[str, str],
                        observed_at: str) -> dict[str, Any]:
  if not _timestamp(observed_at):
    raise LedgerError("observed_at must be ISO-8601 UTC")
  identity = {"staging_sha": current["staging_sha"], "source_sha": current["source_sha"],
              "accepted_source_sha": accepted_source_sha, "reason": reason}
  oid = hashlib.sha256(json.dumps(identity, sort_keys=True, separators=(",", ":")).encode()).hexdigest()
  for existing in ledger["regression_observations"]:
    if existing["observation_id"] == oid:
      return existing
  item = {"observation_id": oid, **identity, "staging_version": current["staging_version"],
          "official_master_sha": current["official_master_sha"], "observed_at": observed_at,
          "provenance": provenance}
  ledger["regression_observations"].append(item)
  _save(path, ledger)
  return item


def _regression_reason(repo: Path, current: dict[str, str], previous_source: str) -> str | None:
  if not _ancestor(repo, current["source_sha"], current["official_master_sha"]):
    return "staging_source_not_reachable_from_official_master"
  if current["source_sha"] == previous_source or _ancestor(repo, previous_source, current["source_sha"]):
    return (None if _ancestor(repo, current["upstream_sha"], current["source_sha"])
            else "staging_source_behind_or_diverges_from_upstream_mirror")
  if _ancestor(repo, current["source_sha"], previous_source):
    return "staging_source_behind_accepted_baseline"
  if previous_source != current["upstream_sha"]:
    return "staging_source_diverges_from_accepted_baseline"
  return "staging_source_behind_or_diverges_from_upstream_mirror"


def observe_current_staging(path: Path, repo: Path, provenance: dict[str, Any],
                            observed_at: str | None = None) -> dict[str, Any] | None:
  """Read fixed official refs and append a rollback/divergence observation once."""
  prov, current, ledger = _provenance(provenance), _current(repo), load_ledger(path)
  latest = _latest(ledger)
  previous_source = latest["source_sha"] if latest else current["upstream_sha"]
  reason = _regression_reason(repo, current, previous_source)
  if reason is None:
    return None
  return _append_observation(path, ledger, current, previous_source, reason, prov, observed_at or _now())


def accept_current_staging(path: Path, repo: Path, provenance: dict[str, Any],
                           accepted_at: str | None = None) -> dict[str, Any]:
  """Accept only current official staging metadata after ancestry checks; no SHA override exists."""
  prov, current, ledger = _provenance(provenance), _current(repo), load_ledger(path)
  timestamp = accepted_at or _now()
  if not _timestamp(timestamp):
    raise LedgerError("accepted_at must be ISO-8601 UTC")
  latest = _latest(ledger)
  previous_source = latest["source_sha"] if latest else current["upstream_sha"]
  reason = _regression_reason(repo, current, previous_source)
  if reason:
    _append_observation(path, ledger, current, previous_source, reason, prov, timestamp)
    raise LedgerError(f"staging acceptance blocked and regression recorded: {reason}")
  for existing in ledger["accepted_baselines"]:
    if existing["staging_sha"] == current["staging_sha"] and existing["source_sha"] == current["source_sha"]:
      return existing
  record = {"staging_sha": current["staging_sha"], "source_sha": current["source_sha"],
            "staging_version": current["staging_version"],
            "official_master_sha": current["official_master_sha"], "accepted_at": timestamp,
            "provenance": prov}
  ledger["accepted_baselines"].append(record)
  _save(path, ledger)
  return record


def latest_rebuild_baseline(path: Path, repo: Path | None = None,
                            provenance: dict[str, Any] | None = None,
                            observed_at: str | None = None) -> dict[str, Any]:
  """Use the intake classifier and require explicit non-safety review for a rollback."""
  ledger = load_ledger(path)
  latest = _latest(ledger)
  if latest is None:
    raise LedgerError("no accepted staging baseline is recorded")
  if repo is not None:
    if provenance is None:
      raise LedgerError("trusted rebuild provenance is required to classify current staging")
    prov, current = _provenance(provenance), _current(repo)
    reason = _regression_reason(repo, current, latest["source_sha"])
    if reason is None and current["source_sha"] != latest["source_sha"]:
      raise LedgerError("official staging advanced beyond the accepted baseline; verified intake must run first")
    if reason:
      identity = {"staging_sha": current["staging_sha"], "source_sha": current["source_sha"],
                  "accepted_source_sha": latest["source_sha"], "reason": reason}
      oid = hashlib.sha256(json.dumps(identity, sort_keys=True, separators=(",", ":")).encode()).hexdigest()
      observation = next((x for x in ledger["regression_observations"] if x["observation_id"] == oid), None)
      if observation is None:
        observation = _append_observation(path, ledger, current, latest["source_sha"], reason, prov, observed_at or _now())
        ledger = load_ledger(path)
      resolution = next((r for r in reversed(ledger["regression_resolutions"]) if r["observation_id"] == oid), None)
      if resolution is None or resolution["disposition"] != SAFE_REVIEW:
        raise LedgerError("rebuild blocked by unresolved possible staging safety rollback: " + oid)
  holds = _holds_for(ledger, latest["source_sha"])
  if holds:
    raise LedgerError("rebuild blocked by unresolved possible staging safety rollback: "
                      + ", ".join(item["observation_id"] for item in holds))
  return deepcopy(latest)


def resolve_regression(path: Path, observation_id: str, reviewed_by: str,
                       evidence_url: str, evidence_sha256: str, disposition: str,
                       reviewed_at: str, evidence_text: str = "") -> dict[str, Any]:
  """Append a reviewed disposition; only explicit non-safety review lifts the rebuild hold."""
  ledger = load_ledger(path)
  if not any(o["observation_id"] == observation_id for o in ledger["regression_observations"]):
    raise LedgerError("unknown regression observation")
  if not isinstance(reviewed_by, str) or not reviewed_by.strip():
    raise LedgerError("reviewer identity is required")
  if not isinstance(evidence_url, str) or not re.fullmatch(r"https://\S+", evidence_url):
    raise LedgerError("review evidence must be an HTTPS URL")
  if not isinstance(evidence_text, str) or not evidence_text.strip():
    raise LedgerError("review evidence snapshot is required")
  if not isinstance(evidence_sha256, str) or hashlib.sha256(evidence_text.encode("utf-8")).hexdigest() != evidence_sha256:
    raise LedgerError("review evidence SHA-256 does not match its content")
  if disposition not in {SAFE_REVIEW, "keep_hold"}:
    raise LedgerError(f"disposition must be {SAFE_REVIEW} or keep_hold")
  if not _timestamp(reviewed_at):
    raise LedgerError("reviewed_at must be ISO-8601 UTC")
  item = {"observation_id": observation_id, "reviewed_by": reviewed_by,
          "evidence_url": evidence_url, "evidence_text": evidence_text,
          "evidence_sha256": evidence_sha256,
          "disposition": disposition, "reviewed_at": reviewed_at}
  if item not in ledger["regression_resolutions"]:
    ledger["regression_resolutions"].append(item)
    _save(path, ledger)
  return item



def import_reviewed_resolutions(path: Path, review_path: Path) -> int:
  """Apply reviewed resolutions carried by a trusted main-branch change."""
  ledger = load_ledger(path)
  try:
    review = _validate(json.loads(review_path.read_text(encoding="utf-8")))
  except (OSError, json.JSONDecodeError) as exc:
    raise LedgerError(f"cannot read reviewed resolution records: {exc}") from exc
  count = 0
  for item in review["regression_resolutions"]:
    before = len(ledger["regression_resolutions"])
    resolve_regression(path, item["observation_id"], item["reviewed_by"],
                       item["evidence_url"], item["evidence_sha256"],
                       item["disposition"], item["reviewed_at"], item["evidence_text"])
    ledger = load_ledger(path)
    count += len(ledger["regression_resolutions"]) - before
  return count

def _assert_append_only(previous: dict[str, Any], current: dict[str, Any]) -> None:
  _validate(previous); _validate(current)
  for key in ("accepted_baselines", "regression_observations", "regression_resolutions"):
    old = previous[key]
    if current[key][:len(old)] != old:
      raise LedgerError(f"ledger {key} was edited, reordered, or removed")


def _ledger_snapshot_entries(repo: Path) -> list[dict[str, Any]]:
  refs = _git(repo, "for-each-ref", "--format=%(refname)", "refs/tags/narupilot/staging-ledger").splitlines()
  entries = []
  ledger_path = "narupilot/deployment/staging-baseline.json"
  for ref in refs:
    if _git(repo, "cat-file", "-t", ref) != "tag":
      raise LedgerError(f"ledger ref is not an annotated immutable tag: {ref}")
    commit = _git(repo, "rev-parse", f"{ref}^{{commit}}")
    raw = _git(repo, "cat-file", "-p", ref)
    if "\n\n" not in raw:
      raise LedgerError(f"ledger tag annotation is malformed: {ref}")
    annotation = json.loads(raw.split("\n\n", 1)[1])
    if annotation.get("ledger_commit") != commit:
      raise LedgerError(f"ledger tag target does not match its annotation: {ref}")
    payload = subprocess.check_output(["git", "show", f"{commit}:{ledger_path}"], cwd=repo)
    digest = hashlib.sha256(payload).hexdigest()
    if annotation.get("ledger_sha256") != digest:
      raise LedgerError(f"ledger snapshot SHA-256 mismatch: {ref}")
    paths = _git(repo, "ls-tree", "-r", "--name-only", commit).splitlines()
    if paths != [ledger_path]:
      raise LedgerError(f"ledger snapshot contains unrelated files: {ref}")
    data = _validate(json.loads(payload))
    entries.append({"ref": ref, "commit": commit, "payload": payload, "ledger": data})
  for older in entries:
    for newer in entries:
      if older is newer:
        continue
      if _ancestor(repo, older["commit"], newer["commit"]):
        _assert_append_only(older["ledger"], newer["ledger"])
  tips = [entry for entry in entries
          if not any(entry is not other and _ancestor(repo, entry["commit"], other["commit"])
                     for other in entries)]
  if entries and len(tips) != 1:
    raise LedgerError("ledger tags do not form one append-only history")
  if entries:
    latest = tips[0]
    if any(not _ancestor(repo, entry["commit"], latest["commit"]) for entry in entries):
      raise LedgerError("ledger history contains an unmerged or rewritten tag")
    return entries
  return entries


def load_latest_ledger_snapshot(path: Path, repo: Path) -> str | None:
  entries = _ledger_snapshot_entries(repo)
  if not entries:
    return None
  latest_commit = next(entry["commit"] for entry in entries
                       if not any(entry is not other and _ancestor(repo, entry["commit"], other["commit"])
                                  for other in entries))
  latest = next(entry for entry in entries if entry["commit"] == latest_commit)
  _save(path, latest["ledger"])
  return latest["ref"]


def create_ledger_snapshot(path: Path, repo: Path, tag_name: str) -> str:
  """Create an immutable tag pointing to an append-only ledger-only commit."""
  if not re.fullmatch(r"narupilot/staging-ledger/[A-Za-z0-9._-]+", tag_name):
    raise LedgerError("snapshot tag name is outside the narupilot staging-ledger namespace")
  payload = path.read_bytes()
  current = _validate(json.loads(payload))
  existing_ref = subprocess.run(
    ["git", "rev-parse", "--verify", f"refs/tags/{tag_name}"], cwd=repo,
    text=True, capture_output=True)
  if existing_ref.returncode == 0:
    for entry in _ledger_snapshot_entries(repo):
      if entry["ref"] == f"refs/tags/{tag_name}" and entry["payload"] == payload:
        return tag_name
    raise LedgerError("snapshot tag already exists with different or invalid contents")
  entries = _ledger_snapshot_entries(repo)
  latest = next((entry for entry in entries
                 if not any(entry is not other and _ancestor(repo, entry["commit"], other["commit"])
                            for other in entries)), None)
  previous = latest["ledger"] if latest else _empty()
  _assert_append_only(previous, current)
  index_path = None
  try:
    with tempfile.NamedTemporaryFile(prefix="narupilot-ledger-index-", delete=False) as stream:
      index_path = stream.name
    env = dict(os.environ, GIT_INDEX_FILE=index_path)
    subprocess.run(["git", "read-tree", "--empty"], cwd=repo, env=env, check=True,
                   capture_output=True, text=True)
    relative = path.resolve().relative_to(repo.resolve())
    subprocess.run(["git", "add", "--", str(relative)], cwd=repo, env=env, check=True,
                   capture_output=True, text=True)
    tree = subprocess.check_output(["git", "write-tree"], cwd=repo, env=env, text=True).strip()
    parents = ["-p", latest["commit"]] if latest else []
    author_env = dict(os.environ, GIT_AUTHOR_NAME="github-actions[bot]",
                      GIT_AUTHOR_EMAIL="41898282+github-actions[bot]@users.noreply.github.com",
                      GIT_COMMITTER_NAME="github-actions[bot]",
                      GIT_COMMITTER_EMAIL="41898282+github-actions[bot]@users.noreply.github.com")
    commit = subprocess.check_output(["git", "commit-tree", tree, *parents, "-m",
                                      f"narupilot: staging ledger snapshot {tag_name.rsplit('/',1)[-1]}"],
                                     cwd=repo, env=author_env, text=True).strip()
    subprocess.run(["git", "tag", "-a", tag_name, commit, "-m",
                    json.dumps({"ledger_commit": commit, "ledger_sha256": hashlib.sha256(payload).hexdigest()},
                               sort_keys=True)],
                   cwd=repo, env=author_env, check=True, capture_output=True, text=True)
    return tag_name
  except (OSError, subprocess.CalledProcessError, ValueError) as exc:
    raise LedgerError(f"could not create immutable ledger snapshot: {exc}") from exc
  finally:
    if index_path and os.path.exists(index_path):
      os.unlink(index_path)

def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  sub = parser.add_subparsers(dest="command", required=True)
  for name in ("accept-current", "observe-current"):
    command = sub.add_parser(name)
    command.add_argument("--path", type=Path, required=True)
    command.add_argument("--repo", type=Path, required=True)
  rebuild = sub.add_parser("latest-rebuild-baseline")
  rebuild.add_argument("--path", type=Path, required=True)
  rebuild.add_argument("--repo", type=Path)
  rebuild.add_argument("--workflow-ref")
  rebuild.add_argument("--workflow-sha")
  rebuild.add_argument("--run-id")
  rebuild.add_argument("--run-url")
  rebuild.add_argument("--event")
  import_review = sub.add_parser("import-reviewed-resolutions")
  import_review.add_argument("--path", type=Path, required=True)
  import_review.add_argument("--review-file", type=Path, required=True)
  snapshot = sub.add_parser("snapshot")
  snapshot.add_argument("--path", type=Path, required=True)
  snapshot.add_argument("--repo", type=Path, required=True)
  snapshot.add_argument("--tag", required=True)
  load_snapshot = sub.add_parser("load-latest-snapshot")
  load_snapshot.add_argument("--path", type=Path, required=True)
  load_snapshot.add_argument("--repo", type=Path, required=True)
  resolve = sub.add_parser("resolve-regression")
  resolve.add_argument("--path", type=Path, required=True)
  resolve.add_argument("--observation-id", required=True)
  resolve.add_argument("--reviewed-by", required=True)
  resolve.add_argument("--evidence-url", required=True)
  resolve.add_argument("--evidence-sha256", required=True)
  resolve.add_argument("--evidence-text-file", type=Path, required=True)
  resolve.add_argument("--disposition", choices=(SAFE_REVIEW, "keep_hold"), required=True)
  resolve.add_argument("--reviewed-at", required=True)
  for name in ("accept-current", "observe-current"):
    command = sub.choices[name]
    command.add_argument("--workflow-ref", required=True)
    command.add_argument("--workflow-sha", required=True)
    command.add_argument("--run-id", required=True)
    command.add_argument("--run-url", required=True)
    command.add_argument("--event", required=True)
  args = parser.parse_args(argv)
  try:
    if args.command == "import-reviewed-resolutions":
      result = {"imported": import_reviewed_resolutions(args.path, args.review_file)}
    elif args.command == "snapshot":
      result = {"tag": create_ledger_snapshot(args.path, args.repo, args.tag)}
    elif args.command == "load-latest-snapshot":
      result = {"tag": load_latest_ledger_snapshot(args.path, args.repo)}
    elif args.command == "resolve-regression":
      result = resolve_regression(args.path, args.observation_id, args.reviewed_by,
                                  args.evidence_url, args.evidence_sha256,
                                  args.disposition, args.reviewed_at,
                                  args.evidence_text_file.read_text(encoding="utf-8"))
    elif args.command == "latest-rebuild-baseline":
      prov = None
      if args.workflow_ref:
        prov = {"workflow_ref": args.workflow_ref, "workflow_sha": args.workflow_sha,
                "run_id": args.run_id, "run_url": args.run_url, "event": args.event}
      result = latest_rebuild_baseline(args.path, args.repo, prov)
    else:
      provenance = {"workflow_ref": args.workflow_ref, "workflow_sha": args.workflow_sha,
                    "run_id": args.run_id, "run_url": args.run_url, "event": args.event}
      if args.command == "accept-current":
        result = accept_current_staging(args.path, args.repo, provenance)
      else:
        result = observe_current_staging(args.path, args.repo, provenance)
    print(json.dumps(result, ensure_ascii=False, sort_keys=True))
  except (LedgerError, OSError, ValueError) as exc:
    print(f"staging-ledger: failed: {exc}", file=__import__("sys").stderr)
    return 1
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
