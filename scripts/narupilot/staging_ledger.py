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
TRUSTED_WORKFLOW_REF = "narupilot/narupilot/.github/workflows/narupilot-staging.yml@refs/heads/main"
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
  if not isinstance(ledger, dict) or ledger.get("schema_version") != SCHEMA_VERSION:
    raise LedgerError("unsupported or malformed ledger schema")
  for key in ("accepted_baselines", "regression_observations", "regression_resolutions"):
    if not isinstance(ledger.get(key), list):
      raise LedgerError(f"{key} must be an append-only list")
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


def _provenance(value: dict[str, Any]) -> dict[str, str]:
  keys = ("workflow_ref", "workflow_sha", "run_id", "run_url", "event")
  if not isinstance(value, dict) or any(not isinstance(value.get(k), str) or not value[k].strip() for k in keys):
    raise LedgerError("complete trusted workflow provenance is required")
  if value["workflow_ref"] != TRUSTED_WORKFLOW_REF:
    raise LedgerError("only the trusted main staging workflow may update accepted state")
  if not SHA_RE.fullmatch(value["workflow_sha"]):
    raise LedgerError("workflow_sha must be a full lowercase commit SHA")
  if not value["run_id"].isdigit() or not RUN_URL_RE.fullmatch(value["run_url"]):
    raise LedgerError("workflow run ID/URL is malformed")
  if value["event"] not in {"schedule", "workflow_dispatch"}:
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
               or resolutions[o["observation_id"]]["disposition"] != "clear")]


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


def latest_rebuild_baseline(path: Path) -> dict[str, Any]:
  """Return the last accepted baseline, unless that exact source has an unresolved hold."""
  ledger = load_ledger(path)
  latest = _latest(ledger)
  if latest is None:
    raise LedgerError("no accepted staging baseline is recorded")
  holds = _holds_for(ledger, latest["source_sha"])
  if holds:
    raise LedgerError("rebuild blocked by unresolved possible staging safety rollback: "
                      + ", ".join(item["observation_id"] for item in holds))
  return deepcopy(latest)


def resolve_regression(path: Path, observation_id: str, reviewed_by: str,
                       evidence_url: str, evidence_sha256: str, disposition: str,
                       reviewed_at: str) -> dict[str, Any]:
  """Append a reviewed disposition; only clear lifts the corresponding rebuild hold."""
  ledger = load_ledger(path)
  if not any(o["observation_id"] == observation_id for o in ledger["regression_observations"]):
    raise LedgerError("unknown regression observation")
  if not isinstance(reviewed_by, str) or not reviewed_by.strip():
    raise LedgerError("reviewer identity is required")
  if not isinstance(evidence_url, str) or not re.fullmatch(r"https://\S+", evidence_url):
    raise LedgerError("review evidence must be an HTTPS URL")
  if not isinstance(evidence_sha256, str) or not re.fullmatch(r"[0-9a-f]{64}", evidence_sha256):
    raise LedgerError("review evidence SHA-256 is malformed")
  if disposition not in {"clear", "keep_hold"}:
    raise LedgerError("disposition must be clear or keep_hold")
  if not _timestamp(reviewed_at):
    raise LedgerError("reviewed_at must be ISO-8601 UTC")
  item = {"observation_id": observation_id, "reviewed_by": reviewed_by,
          "evidence_url": evidence_url, "evidence_sha256": evidence_sha256,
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
                       item["disposition"], item["reviewed_at"])
    ledger = load_ledger(path)
    count += len(ledger["regression_resolutions"]) - before
  return count

def create_ledger_snapshot(path: Path, repo: Path, tag_name: str) -> str:
  """Create an immutable tag pointing to an append-only ledger-only commit."""
  if not re.fullmatch(r"narupilot/staging-ledger/[A-Za-z0-9._-]+", tag_name):
    raise LedgerError("snapshot tag name is outside the narupilot staging-ledger namespace")
  payload = path.read_bytes()
  existing_ref = subprocess.run(
    ["git", "rev-parse", "--verify", f"refs/tags/{tag_name}"], cwd=repo,
    text=True, capture_output=True)
  if existing_ref.returncode == 0:
    existing = subprocess.check_output(["git", "show", f"refs/tags/{tag_name}:{path.resolve().relative_to(repo.resolve())}"],
                                       cwd=repo)
    if existing != payload:
      raise LedgerError("snapshot tag already exists with different ledger contents")
    return tag_name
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
    latest = subprocess.check_output(
      ["git", "for-each-ref", "--sort=-refname", "--format=%(refname)",
       "refs/tags/narupilot/staging-ledger"], cwd=repo, text=True).splitlines()
    parents = []
    if latest:
      parents = ["-p", _git(repo, "rev-parse", f"{latest[0]}^{{commit}}")]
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
  for name in ("accept-current", "observe-current", "latest-rebuild-baseline"):
    command = sub.add_parser(name)
    command.add_argument("--path", type=Path, required=True)
    command.add_argument("--repo", type=Path, required=True)
  import_review = sub.add_parser("import-reviewed-resolutions")
  import_review.add_argument("--path", type=Path, required=True)
  import_review.add_argument("--review-file", type=Path, required=True)
  snapshot = sub.add_parser("snapshot")
  snapshot.add_argument("--path", type=Path, required=True)
  snapshot.add_argument("--repo", type=Path, required=True)
  snapshot.add_argument("--tag", required=True)
  resolve = sub.add_parser("resolve-regression")
  resolve.add_argument("--path", type=Path, required=True)
  resolve.add_argument("--observation-id", required=True)
  resolve.add_argument("--reviewed-by", required=True)
  resolve.add_argument("--evidence-url", required=True)
  resolve.add_argument("--evidence-sha256", required=True)
  resolve.add_argument("--disposition", choices=("clear", "keep_hold"), required=True)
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
    elif args.command == "resolve-regression":
      result = resolve_regression(args.path, args.observation_id, args.reviewed_by,
                                  args.evidence_url, args.evidence_sha256,
                                  args.disposition, args.reviewed_at)
    elif args.command == "latest-rebuild-baseline":
      result = latest_rebuild_baseline(args.path)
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
