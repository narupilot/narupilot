#!/usr/bin/env python3
"""Validate durable, already-published channel build assets."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile
from typing import Any

try:
  from .runtime_channel import channel_from_archive
  from . import prebuilt_ref
except ImportError:  # direct script execution from scripts/narupilot
  from runtime_channel import channel_from_archive
  import prebuilt_ref

RELEASE_LINE = re.compile(r"^- (.+): `([^`]+)`(?: \(#\d+\))?$", re.MULTILINE)
SHA_RE = re.compile(r"^[0-9a-f]{40}$")
DIGEST_RE = re.compile(r"^sha256:[0-9a-f]{64}$")
ASSET_NAMES = {"prebuilt.tar.gz", "SHA256SUMS", "provenance.json"}


class PublishedArtifactError(RuntimeError):
  pass


def _run(args: list[str], *, check: bool = True) -> subprocess.CompletedProcess[str]:
  result = subprocess.run(args, text=True, capture_output=True)
  if check and result.returncode:
    raise PublishedArtifactError(result.stderr.strip() or f"command failed: {args[0]}")
  return result


def _sha(path: Path) -> str:
  digest = hashlib.sha256()
  with path.open("rb") as stream:
    for chunk in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(chunk)
  return digest.hexdigest()


def _release_fields(body: str) -> dict[str, str]:
  return {key: value for key, value in RELEASE_LINE.findall(body)}


def verify_publication(repo: str, channel: str, candidate_sha: str, merge_sha: str,
                       source_sha: str, staging_sha: str, patchset_sha: str,
                       staging_version: str, artifact_dir: Path | None = None) -> dict[str, Any] | None:
  """Return verified release identity and provenance, or None when no exact release exists.

  API errors and malformed or mismatched existing releases raise. ``artifact_dir``
  receives verified public assets for the trusted release-resume workflow.
  """
  if channel not in {"dev", "stable"} or not SHA_RE.fullmatch(candidate_sha) or not SHA_RE.fullmatch(merge_sha):
    raise PublishedArtifactError("invalid channel or candidate/merge SHA")
  version_match = re.fullmatch(r"sunnypilot (v[A-Za-z0-9][A-Za-z0-9.+_-]*) \(staging\)", staging_version)
  if not version_match:
    raise PublishedArtifactError("cannot derive inherited version from staging metadata")
  version = version_match.group(1)
  tag = f"{version}-{channel}-{candidate_sha}"
  listing = _run(["gh", "api", "--paginate", "--slurp", f"repos/{repo}/releases?per_page=100"])
  try:
    pages = json.loads(listing.stdout)
    matches = [entry for page in pages for entry in page if entry.get("tag_name") == tag]
  except (ValueError, TypeError, AttributeError) as exc:
    raise PublishedArtifactError("release list response was malformed") from exc
  if not matches:
    return None
  if len(matches) != 1:
    raise PublishedArtifactError("multiple releases exist for the exact candidate tag")
  release = matches[0]
  if release.get("draft") is True:
    return None
  if release.get("draft") is not False or bool(release.get("prerelease")) != (channel == "dev"):
    raise PublishedArtifactError("candidate release has the wrong channel visibility")
  expected_title = f"narupilot {version} ({channel})"
  fields = _release_fields(str(release.get("body", "")))
  expected_fields = {
    "Inherited sunnypilot version": version,
    "Channel": channel,
    "Upstream source": source_sha,
    "Candidate": candidate_sha,
    "Protected merge": merge_sha,
    "Patch set SHA-256": patchset_sha,
  }
  if release.get("name") != expected_title or any(fields.get(key) != value for key, value in expected_fields.items()):
    raise PublishedArtifactError("public release metadata differs from the verified candidate inputs")
  ref_result = _run(["gh", "api", f"repos/{repo}/git/ref/tags/{tag}"])
  try:
    ref = json.loads(ref_result.stdout)
  except ValueError as exc:
    raise PublishedArtifactError("release tag response was malformed") from exc
  if ref.get("object", {}).get("type") != "commit" or ref.get("object", {}).get("sha") != merge_sha:
    raise PublishedArtifactError("public release tag does not point to the protected merge")
  assets = release.get("assets")
  if not isinstance(assets, list) or {item.get("name") for item in assets} != ASSET_NAMES or len(assets) != len(ASSET_NAMES):
    raise PublishedArtifactError("public release assets are missing or unexpected")
  asset_digests = {item["name"]: item.get("digest") for item in assets}
  if any(not isinstance(value, str) or not DIGEST_RE.fullmatch(value) for value in asset_digests.values()):
    raise PublishedArtifactError("public release asset digest is missing or malformed")
  if artifact_dir is None:
    with tempfile.TemporaryDirectory(prefix="narupilot-public-release-") as temp:
      return _verify_assets(repo, release, tag, asset_digests, Path(temp), channel, candidate_sha,
                            merge_sha, source_sha, staging_sha, patchset_sha, staging_version)
  return _verify_assets(repo, release, tag, asset_digests, artifact_dir, channel, candidate_sha,
                        merge_sha, source_sha, staging_sha, patchset_sha, staging_version)


def _verify_assets(repo: str, release: dict, tag: str, asset_digests: dict, directory: Path,
                   channel: str, candidate_sha: str, merge_sha: str, source_sha: str,
                   staging_sha: str, patchset_sha: str, staging_version: str) -> dict[str, Any] | None:
  directory.mkdir(parents=True, exist_ok=True)
  _run(["gh", "release", "download", tag, "--repo", repo, "--dir", str(directory)])
  actual_names = {path.name for path in directory.iterdir() if path.is_file()}
  if actual_names != ASSET_NAMES:
    raise PublishedArtifactError("downloaded public release contains missing or unexpected assets")
  for name, expected in asset_digests.items():
    if f"sha256:{_sha(directory / name)}" != expected:
      raise PublishedArtifactError(f"public release asset digest mismatch: {name}")
  provenance = json.loads((directory / "provenance.json").read_text(encoding="utf-8"))
  # Historical releases without the v1 payload contract are not safe resume
  # inputs. Treat them as absent so the caller takes the rebuild path.
  payload_contract = provenance.get("required_payload_contract")
  if not isinstance(payload_contract, dict) or payload_contract.get("schema_version") != prebuilt_ref.REQUIRED_PAYLOAD_CONTRACT_SCHEMA:
    return None
  model_contract = provenance.get("model_build_contract")
  if not isinstance(model_contract, dict) or model_contract.get("schema_version") != prebuilt_ref.MODEL_BUILD_CONTRACT_SCHEMA:
    return None
  expected_provenance = {
    "channel": channel, "candidate_sha": candidate_sha,
    "source_sha": source_sha, "staging_sha": staging_sha, "patchset_sha": patchset_sha,
    "staging_version": staging_version, "device_validation_status": "not_performed",
    "linux_ci": "passed", "arm64_agnos_build": "passed",
  }
  if (any(provenance.get(key) != value for key, value in expected_provenance.items())
      or provenance.get("published_merge_sha", merge_sha) != merge_sha):
    raise PublishedArtifactError("public release provenance differs from current verification inputs")
  try:
    prebuilt_ref.validate_model_build_contract(provenance)
  except (OSError, ValueError, RuntimeError) as exc:
    raise PublishedArtifactError(f"public model build contract is invalid: {exc}") from exc
  if provenance.get("artifact_sha256") != _sha(directory / "prebuilt.tar.gz"):
    raise PublishedArtifactError("public prebuilt digest differs from its provenance")
  runtime_schema = provenance.get("runtime_channel_schema")
  if runtime_schema is not None:
    if runtime_schema != 1:
      raise PublishedArtifactError("public prebuilt has an unsupported runtime channel schema")
    try:
      runtime_channel = channel_from_archive(directory / "prebuilt.tar.gz")
    except ValueError as exc:
      raise PublishedArtifactError(str(exc)) from exc
    if runtime_channel != channel or runtime_channel != provenance.get("channel"):
      raise PublishedArtifactError("public prebuilt runtime channel marker differs from its provenance")
  try:
    prebuilt_ref.validate_archive(directory / "prebuilt.tar.gz", channel, payload_contract)
  except (OSError, ValueError, RuntimeError) as exc:
    raise PublishedArtifactError(f"public prebuilt runtime payload is invalid: {exc}") from exc
  if not str(provenance.get("workflow_run_id", "")).isdigit():
    raise PublishedArtifactError("public provenance is missing its original workflow run ID")
  checksum_line = (directory / "SHA256SUMS").read_text(encoding="ascii").strip().split()
  if checksum_line != [provenance["artifact_sha256"], "prebuilt.tar.gz"]:
    raise PublishedArtifactError("public SHA256SUMS does not identify the verified prebuilt")
  return {"release_id": release["id"], "tag": tag, "workflow_run_id": str(provenance["workflow_run_id"]),
          "provenance": provenance, "asset_digests": asset_digests}


def main() -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("verify", choices=["verify"])
  for arg in ("repo", "channel", "candidate-sha", "merge-sha", "source-sha", "staging-sha", "patchset-sha", "staging-version"):
    parser.add_argument("--" + arg, required=True)
  parser.add_argument("--artifact-dir", type=Path)
  args = parser.parse_args()
  try:
    result = verify_publication(args.repo, args.channel, args.candidate_sha, args.merge_sha,
                                args.source_sha, args.staging_sha, args.patchset_sha,
                                args.staging_version, args.artifact_dir)
    if result is None:
      print(json.dumps({"published": False}))
    else:
      print(json.dumps({"published": True, **result}, sort_keys=True))
    return 0
  except (PublishedArtifactError, OSError, ValueError, KeyError, subprocess.CalledProcessError) as exc:
    print(f"published-artifact: {exc}", file=sys.stderr)
    return 1


if __name__ == "__main__":
  raise SystemExit(main())
