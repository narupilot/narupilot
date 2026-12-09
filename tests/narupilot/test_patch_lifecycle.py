from __future__ import annotations

import hashlib
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from scripts.narupilot.stable_approval import validate_transition

PATCH_STACK_SOURCE = Path(__file__).resolve().parents[2] / "scripts" / "narupilot" / "patch_stack.py"


class PatchLifecycleTests(unittest.TestCase):
  """Run the real patch-stack CLI in a disposable Git repository."""

  def setUp(self) -> None:
    self.temp = tempfile.TemporaryDirectory(prefix="narupilot-patch-lifecycle-")
    self.root = Path(self.temp.name) / "fixture"
    self.root.mkdir()
    self.patches = self.root / "narupilot" / "patches"
    self.patch_stack = self.root / "scripts" / "narupilot" / "patch_stack.py"
    self.patch_stack.parent.mkdir(parents=True)
    # This fixture creates a deliberately minimal catalog, so remove only the
    # repository-specific immutable migration pins from its temporary copy.
    # The production migration manifest is exercised directly by test_patch_stack.
    source = PATCH_STACK_SOURCE.read_text(encoding="utf-8")
    start = source.index("OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {")
    end = source.index("\n\n\nclass PatchStackError", start)
    source = source[:start] + "OPERATIONAL_MIGRATION_MANIFEST: dict[str, dict[str, str]] = {}" + source[end:]
    self.patch_stack.write_text(source, encoding="utf-8")

    self.git("init", "-q", "-b", "upstream")
    self.git("config", "user.name", "Patch Lifecycle Test")
    self.git("config", "user.email", "patch-lifecycle@example.invalid")
    self.write("product.txt", "mode=stock\nassist=stock\n")
    self.git("add", "product.txt")
    self.git("commit", "-qm", "upstream baseline")
    self.base = self.rev("HEAD")

    self.v1_patch, self.v1_source = self.make_patch(
      "source-feature-v1",
      {
        "product.txt": "mode=stock\nassist=narupilot-v1\n",
        "feature-v1.txt": "first implementation\n",
      },
      "feature v1.0.0",
    )
    self.v11_patch, self.v11_source = self.make_patch(
      "source-feature-v1-1",
      {
        "product.txt": "mode=stock\nassist=narupilot-v1.1\n",
        "feature-v1.txt": "cumulative replacement implementation\n",
      },
      "feature v1.1.0 cumulative replacement",
    )
    self.v1_candidate = self.make_candidate("stable-v1", self.base, self.v1_patch)
    self.v11_candidate = self.make_candidate("dev-v1-1", self.base, self.v11_patch)

    self.git("checkout", "-q", "-b", "fixture-catalog", self.base)
    self.write("narupilot/patches/versions/example-feature/1.0.0.patch", self.v1_patch.decode())
    (self.patches / "catalog.json").parent.mkdir(parents=True, exist_ok=True)
    self.write_json("narupilot/patches/catalog.json", {
      "schema_version": 1,
      "patches": [{
        "id": "example-feature",
        "versions": [self.version("1.0.0", "versions/example-feature/1.0.0.patch", self.v1_patch,
                                  self.v1_source, "approved")],
      }],
    })
    self.write("narupilot/patches/dev.series", "example-feature@1.0.0\n")
    self.write("narupilot/patches/stable.series", "example-feature@1.0.0\n")
    self.write("narupilot/patches/operational-files.txt", "narupilot/patches/**\nscripts/narupilot/**\n")
    self.write_json("narupilot/patches/suppressed-upstream-workflows.json", {
      "schema_version": 1,
      "suppressed": [],
    })
    self.git("add", "narupilot/patches", "scripts/narupilot/patch_stack.py")
    self.git("commit", "-qm", "fixture patch catalog v1")

    # A clean, forward-only upstream refresh that does not touch the patch.
    self.git("checkout", "-q", "upstream")
    self.write("upstream-note.txt", "new upstream source\n")
    self.git("add", "upstream-note.txt")
    self.git("commit", "-qm", "upstream advances independently")
    self.upstream_v2 = self.rev("HEAD")
    self.assertEqual(self.git("merge-base", "--is-ancestor", self.base, self.upstream_v2,
                              check=False).returncode, 0)
    self.git("checkout", "-q", "fixture-catalog")

  def tearDown(self) -> None:
    self.temp.cleanup()

  def git(self, *args: str, check: bool = True, cwd: Path | None = None) -> subprocess.CompletedProcess[bytes]:
    env = os.environ.copy()
    env["GIT_LFS_SKIP_SMUDGE"] = "1"
    result = subprocess.run(["git", *args], cwd=cwd or self.root, env=env, capture_output=True)
    if check and result.returncode:
      self.fail(f"git {' '.join(args)} failed: {result.stderr.decode(errors='replace')}")
    return result

  def write(self, name: str, content: str) -> None:
    path = self.root / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")

  def write_json(self, name: str, value: dict) -> None:
    self.write(name, json.dumps(value, indent=2, sort_keys=True) + "\n")

  def rev(self, ref: str) -> str:
    return self.git("rev-parse", ref).stdout.decode().strip()

  def make_patch(self, branch: str, files: dict[str, str], subject: str) -> tuple[bytes, str]:
    self.git("checkout", "-q", "-b", branch, self.base)
    for name, content in files.items():
      self.write(name, content)
    self.git("add", *files)
    self.git("commit", "-qm", subject)
    source = self.rev("HEAD")
    data = self.git("format-patch", "-1", "--binary", "--full-index", "--no-signature", "--stdout", source).stdout
    self.git("checkout", "-q", "upstream")
    return data, source

  def make_candidate(self, branch: str, base: str, patch: bytes) -> str:
    patch_file = Path(self.temp.name) / f"{branch}.patch"
    patch_file.write_bytes(patch)
    original_branch = self.git("symbolic-ref", "--short", "HEAD").stdout.decode().strip()
    self.git("checkout", "-q", "-b", branch, base)
    self.git("am", "--no-gpg-sign", str(patch_file))
    candidate = self.rev("HEAD")
    self.git("checkout", "-q", original_branch)
    return candidate

  def version(self, number: str, file: str, patch: bytes, source_commit: str, status: str) -> dict:
    approval = {"status": status}
    if status == "approved":
      approval.update({"approved_by": "fixture-maintainer", "approved_at": "2026-12-09",
                       "evidence": "isolated lifecycle fixture approval"})
    return {
      "version": number,
      "file": file,
      "sha256": hashlib.sha256(patch).hexdigest(),
      "source_commit": source_commit,
      "depends_on": [],
      "approval": approval,
    }

  def cli(self, *args: str, check: bool = True) -> subprocess.CompletedProcess[bytes]:
    return subprocess.run([sys.executable, str(self.patch_stack), *args], cwd=self.root,
                          capture_output=True, check=check)

  def add_expected_candidate_ref(self, branch: str, base: str, patch: bytes) -> str:
    return self.make_candidate(branch, base, patch)

  def make_series_candidate(self, branch: str, base: str, refs: list[str]) -> str:
    original_branch = self.git("symbolic-ref", "--short", "HEAD").stdout.decode().strip()
    catalog = json.loads((self.patches / "catalog.json").read_text(encoding="utf-8"))
    versions = {
      (item["id"], version["version"]): version["file"]
      for item in catalog["patches"] for version in item["versions"]
    }
    patch_inputs = {
      ref: (self.patches / relpath).read_bytes()
      for ref, relpath in ((ref, versions[tuple(ref.split("@", 1))]) for ref in refs)
    }
    self.git("checkout", "-q", "-b", branch, base)
    for index, ref in enumerate(refs):
      patch_path = Path(self.temp.name) / f"{branch}-{index}.patch"
      patch_path.write_bytes(patch_inputs[ref])
      self.git("am", "--no-gpg-sign", str(patch_path))
    candidate = self.rev("HEAD")
    self.git("checkout", "-q", original_branch)
    return candidate

  def artifact_snapshot(self, catalog_bytes: bytes, patch_bytes: dict[str, bytes]) -> dict[str, bytes]:
    catalog = json.loads(catalog_bytes)
    result: dict[str, bytes] = {}
    for item in catalog["patches"]:
      for version in item["versions"]:
        path = f"narupilot/patches/{version['file']}"
        result[path] = patch_bytes[path]
    return result

  def validate_fixture_stable_transition(self, old_catalog: bytes, new_catalog: bytes,
                                         old_series: bytes, new_series: bytes,
                                         dev_catalog: bytes, dev_series: bytes,
                                         patch_bytes: dict[str, bytes], changed: set[str],
                                         dev_sha: str) -> list[str]:
    return validate_transition(
      old_catalog=old_catalog, new_catalog=new_catalog,
      old_series=old_series, new_series=new_series,
      old_artifacts=self.artifact_snapshot(old_catalog, patch_bytes),
      new_artifacts=self.artifact_snapshot(new_catalog, patch_bytes),
      dev_catalog=dev_catalog, dev_series=dev_series,
      dev_artifacts=self.artifact_snapshot(dev_catalog, patch_bytes),
      changed_files=changed, approver="fixture-maintainer", dev_ci_succeeded=True,
      dev_ci_sha=dev_sha, dev_ci_run_id="12345",
    )

  def test_patch_version_and_upstream_lifecycle_is_isolated_and_recoverable(self) -> None:
    old_patch_path = self.patches / "versions/example-feature/1.0.0.patch"
    old_patch_bytes = old_patch_path.read_bytes()
    old_patch_hash = hashlib.sha256(old_patch_bytes).hexdigest()

    # Existing v1.0.0 is a registered, approved patch. Register the new
    # experimental cumulative replacement without touching the old artifact.
    v11_path = "versions/example-feature/1.1.0.patch"
    new_patch_path = self.patches / v11_path
    new_patch_path.parent.mkdir(parents=True, exist_ok=True)
    new_patch_path.write_bytes(self.v11_patch)
    catalog_path = self.patches / "catalog.json"
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    catalog["patches"][0]["versions"].append(
      self.version("1.1.0", v11_path, self.v11_patch, self.v11_source, "experimental")
    )
    self.write_json("narupilot/patches/catalog.json", catalog)
    self.write("narupilot/patches/dev.series", "example-feature@1.1.0\n")
    self.git("add", "narupilot/patches")
    self.git("commit", "-qm", "register experimental v1.1.0")

    self.assertEqual(self.cli("list", "--channel", "dev").returncode, 0)
    self.assertEqual(self.cli("verify", "--channel", "dev", "--base", self.base,
                              "--expected", self.v11_candidate).returncode, 0)
    self.assertEqual(self.cli("list", "--channel", "stable").returncode, 0)
    self.assertEqual(self.cli("verify", "--channel", "stable", "--base", self.base,
                              "--expected", self.v1_candidate).returncode, 0)
    self.assertEqual((self.patches / "stable.series").read_text(), "example-feature@1.0.0\n")
    self.assertEqual(old_patch_path.read_bytes(), old_patch_bytes)
    self.assertEqual(hashlib.sha256(old_patch_path.read_bytes()).hexdigest(), old_patch_hash)
    self.assertEqual(self.git("show", f"{self.v1_candidate}:product.txt").stdout.decode(),
                     "mode=stock\nassist=narupilot-v1\n")
    self.assertEqual(self.git("show", f"{self.v11_candidate}:product.txt").stdout.decode(),
                     "mode=stock\nassist=narupilot-v1.1\n")

    # A stable-series selection of the experimental artifact is rejected.
    self.write("narupilot/patches/stable.series", "example-feature@1.1.0\n")
    rejected = self.cli("list", "--channel", "stable", check=False)
    self.assertNotEqual(rejected.returncode, 0)
    self.assertIn("stable 채널은 승인된 패치만", rejected.stderr.decode())

    # Only fixture-only approval metadata plus the exact stable ref unlocks it.
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    approval = catalog["patches"][0]["versions"][1]["approval"]
    approval.update({"status": "approved", "approved_by": "fixture-maintainer",
                     "approved_at": "2026-12-09", "evidence": "isolated lifecycle fixture approval"})
    self.write_json("narupilot/patches/catalog.json", catalog)
    self.git("add", "narupilot/patches/catalog.json", "narupilot/patches/stable.series")
    self.git("commit", "-qm", "fixture approves v1.1.0 for stable")
    self.assertEqual(self.cli("list", "--channel", "stable").returncode, 0)
    self.assertEqual(self.cli("verify", "--channel", "stable", "--base", self.base,
                              "--expected", self.v11_candidate).returncode, 0)

    # Replay both isolated channel series on a clean, forward-only new baseline.
    dev_v2 = self.add_expected_candidate_ref("dev-v2", self.upstream_v2, self.v11_patch)
    stable_v2 = self.add_expected_candidate_ref("stable-v2", self.upstream_v2, self.v11_patch)
    dev_v2_result = self.cli("verify", "--channel", "dev", "--base", self.upstream_v2,
                             "--expected", dev_v2, check=False)
    self.assertEqual(dev_v2_result.returncode, 0, dev_v2_result.stderr.decode())
    stable_v2_result = self.cli("verify", "--channel", "stable", "--base", self.upstream_v2,
                                "--expected", stable_v2, check=False)
    self.assertEqual(stable_v2_result.returncode, 0, stable_v2_result.stderr.decode())

    # A conflicting upstream is tested only in a side branch. The verifier's
    # real CLI must report git-am failure; an explicit scratch replay/abort
    # proves the failed attempt leaves the clean published ref/tree untouched.
    self.git("checkout", "-q", "-b", "upstream-conflict", self.upstream_v2)
    self.write("product.txt", "mode=stock\nassist=upstream-conflicting-value\n")
    self.git("add", "product.txt")
    self.git("commit", "-qm", "upstream conflicting edit")
    conflict_source = self.rev("HEAD")
    self.git("commit", "--allow-empty", "-qm", "candidate placeholder")
    conflict_expected = self.rev("HEAD")
    self.git("checkout", "-q", "fixture-catalog")
    good_upstream_before = self.rev("upstream")
    good_tree_before = self.git("rev-parse", f"{stable_v2}^{{tree}}").stdout.decode().strip()

    failed = self.cli("verify", "--channel", "dev", "--base", conflict_source,
                      "--expected", conflict_expected, check=False)
    self.assertNotEqual(failed.returncode, 0)
    self.assertIn("패치 적용 충돌/실패", failed.stderr.decode())

    scratch = Path(self.temp.name) / "failed-replay"
    self.git("clone", "-q", "--shared", str(self.root), str(scratch))
    subprocess.run(["git", "-C", str(scratch), "config", "user.name", "Fixture Replayer"], check=True)
    subprocess.run(["git", "-C", str(scratch), "config", "user.email", "replayer@example.invalid"], check=True)
    subprocess.run(["git", "-C", str(scratch), "checkout", "-q", "--detach", conflict_source], check=True)
    conflict_patch = Path(self.temp.name) / "v11-conflict-replay.patch"
    conflict_patch.write_bytes(self.v11_patch)
    replay = subprocess.run(["git", "-C", str(scratch), "am", "--no-gpg-sign", str(conflict_patch)],
                            capture_output=True)
    self.assertNotEqual(replay.returncode, 0)
    aborted = subprocess.run(["git", "-C", str(scratch), "am", "--abort"], capture_output=True)
    self.assertEqual(aborted.returncode, 0, aborted.stderr.decode(errors="replace"))
    self.assertEqual(subprocess.check_output(["git", "-C", str(scratch), "rev-parse", "HEAD"]).decode().strip(),
                     conflict_source)
    self.assertEqual(subprocess.check_output(["git", "-C", str(scratch), "status", "--porcelain"]).decode(), "")
    self.assertEqual(self.rev("upstream"), good_upstream_before)
    self.assertEqual(self.git("rev-parse", f"{stable_v2}^{{tree}}").stdout.decode().strip(), good_tree_before)

    # Retry the same stable input after the failed isolated check: it succeeds.
    self.assertEqual(self.cli("verify", "--channel", "stable", "--base", self.upstream_v2,
                              "--expected", stable_v2).returncode, 0)

  def test_nonbranding_patch_full_dev_stable_lifecycle_on_moving_upstream(self) -> None:
    """Exercise a second product patch ID without touching the real catalog."""
    lane_v1, lane_source_v1 = self.make_patch(
      "source-lane-monitoring-v1", {"lane-monitoring.txt": "monitor=enabled-v1\n"},
      "lane-monitoring v1.0.0",
    )
    self.git("checkout", "-q", "fixture-catalog")
    lane_v1_rel = "versions/lane-monitoring/1.0.0.patch"
    lane_v1_path = f"narupilot/patches/{lane_v1_rel}"
    self.write(lane_v1_path, lane_v1.decode())
    core_ref = "example-feature@1.0.0"
    lane_v1_ref = "lane-monitoring@1.0.0"
    original_catalog_bytes = (self.patches / "catalog.json").read_bytes()
    original_catalog = json.loads(original_catalog_bytes)
    core_entry = original_catalog["patches"][0]
    lane_v1_record = self.version("1.0.0", lane_v1_rel, lane_v1, lane_source_v1, "experimental")
    lane_v1_record["depends_on"] = [core_ref]
    dev_catalog = {"schema_version": 1, "patches": [core_entry, {"id": "lane-monitoring", "versions": [lane_v1_record]}]}
    self.write_json("narupilot/patches/catalog.json", dev_catalog)
    dev_series_v1 = f"{core_ref}\n{lane_v1_ref}\n"
    stable_series_core = f"{core_ref}\n"
    self.write("narupilot/patches/dev.series", dev_series_v1)
    self.git("add", "narupilot/patches")
    self.git("commit", "-qm", "register non-branding lane-monitoring@1.0.0 in dev")

    # The exact dev head passes the real patch-stack list/replay verifier.
    dev_candidate_v1 = self.make_series_candidate("lane-dev-v1", self.base, [core_ref, lane_v1_ref])
    verified_dev_v1 = self.cli("verify", "--channel", "dev", "--base", self.base,
                               "--expected", dev_candidate_v1, check=False)
    self.assertEqual(verified_dev_v1.returncode, 0, verified_dev_v1.stderr.decode())
    dev_sha_v1 = self.rev("fixture-catalog")
    self.assertEqual(self.cli("list", "--channel", "dev").returncode, 0)

    patch_bytes = {
      "narupilot/patches/versions/example-feature/1.0.0.patch": self.v1_patch,
      lane_v1_path: lane_v1,
    }
    approved_lane_v1 = dict(lane_v1_record)
    approved_lane_v1["approval"] = {
      "status": "approved", "approved_by": "fixture-maintainer", "approved_at": "2026-12-09",
      "evidence": "isolated second-patch lifecycle approval", "dev_ci_sha": dev_sha_v1,
      "dev_ci_run_id": "12345",
    }
    approved_catalog_v1 = {"schema_version": 1, "patches": [
      core_entry, {"id": "lane-monitoring", "versions": [approved_lane_v1]},
    ]}
    approved_catalog_v1_bytes = json.dumps(approved_catalog_v1, indent=2, sort_keys=True).encode() + b"\n"
    stable_series_v1 = f"{core_ref}\n{lane_v1_ref}\n".encode()
    approved_refs = self.validate_fixture_stable_transition(
      original_catalog_bytes, approved_catalog_v1_bytes, stable_series_core.encode(), stable_series_v1,
      json.dumps(dev_catalog, sort_keys=True).encode(), dev_series_v1.encode(), patch_bytes,
      {"narupilot/patches/catalog.json", "narupilot/patches/stable.series", lane_v1_path}, dev_sha_v1,
    )
    self.assertEqual(approved_refs, [core_ref, lane_v1_ref])
    self.write_json("narupilot/patches/catalog.json", approved_catalog_v1)
    self.write("narupilot/patches/stable.series", stable_series_v1.decode())
    self.git("add", "narupilot/patches")
    self.git("commit", "-qm", "fixture approves lane-monitoring@1.0.0")
    stable_candidate_v1 = self.make_series_candidate("lane-stable-v1", self.base, [core_ref, lane_v1_ref])
    stable_v1_check = self.cli("verify", "--channel", "stable", "--base", self.base,
                               "--expected", stable_candidate_v1, check=False)
    self.assertEqual(stable_v1_check.returncode, 0, stable_v1_check.stderr.decode())

    # New bytes are registered under a new immutable version; v1.0.0 stays intact.
    lane_v11, lane_source_v11 = self.make_patch(
      "source-lane-monitoring-v1-1", {"lane-monitoring.txt": "monitor=enabled-v1.1\n"},
      "lane-monitoring v1.1.0",
    )
    self.git("checkout", "-q", "fixture-catalog")
    lane_v11_rel = "versions/lane-monitoring/1.1.0.patch"
    lane_v11_path = f"narupilot/patches/{lane_v11_rel}"
    self.write(lane_v11_path, lane_v11.decode())
    current_dev_catalog = json.loads((self.patches / "catalog.json").read_text(encoding="utf-8"))
    lane_v11_record = self.version("1.1.0", lane_v11_rel, lane_v11, lane_source_v11, "experimental")
    lane_v11_record["depends_on"] = [core_ref]
    current_dev_catalog["patches"][1]["versions"].append(lane_v11_record)
    self.write_json("narupilot/patches/catalog.json", current_dev_catalog)
    dev_series_v11 = f"{core_ref}\nlane-monitoring@1.1.0\n"
    self.write("narupilot/patches/dev.series", dev_series_v11)
    self.git("add", "narupilot/patches")
    self.git("commit", "-qm", "register lane-monitoring@1.1.0 in dev")
    dev_candidate_v11 = self.make_series_candidate("lane-dev-v11", self.upstream_v2, [core_ref, "lane-monitoring@1.1.0"])
    dev_v11_check = self.cli("verify", "--channel", "dev", "--base", self.upstream_v2,
                             "--expected", dev_candidate_v11, check=False)
    self.assertEqual(dev_v11_check.returncode, 0, dev_v11_check.stderr.decode())
    dev_sha_v11 = self.rev("fixture-catalog")

    # Stable imports only that dev-tested version, preserving v1 bytes and deps.
    stable_before_v11 = json.dumps(approved_catalog_v1, indent=2, sort_keys=True).encode() + b"\n"
    stable_v11_record = dict(lane_v11_record)
    stable_v11_record["approval"] = {
      "status": "approved", "approved_by": "fixture-maintainer", "approved_at": "2026-12-09",
      "evidence": "isolated second-patch v1.1 approval", "dev_ci_sha": dev_sha_v11,
      "dev_ci_run_id": "12345",
    }
    stable_after_v11 = {"schema_version": 1, "patches": [core_entry,
      {"id": "lane-monitoring", "versions": [approved_lane_v1, stable_v11_record]}]}
    stable_after_v11_bytes = json.dumps(stable_after_v11, indent=2, sort_keys=True).encode() + b"\n"
    stable_series_v11 = f"{core_ref}\nlane-monitoring@1.1.0\n".encode()
    patch_bytes[lane_v11_path] = lane_v11
    update_refs = self.validate_fixture_stable_transition(
      stable_before_v11, stable_after_v11_bytes, stable_series_v1, stable_series_v11,
      json.dumps(current_dev_catalog, sort_keys=True).encode(), dev_series_v11.encode(), patch_bytes,
      {"narupilot/patches/catalog.json", "narupilot/patches/stable.series", lane_v11_path}, dev_sha_v11,
    )
    self.assertEqual(update_refs, [core_ref, "lane-monitoring@1.1.0"])
    self.write_json("narupilot/patches/catalog.json", stable_after_v11)
    self.write("narupilot/patches/stable.series", stable_series_v11.decode())
    self.git("add", "narupilot/patches")
    self.git("commit", "-qm", "fixture approves lane-monitoring@1.1.0")
    stable_candidate_v11 = self.make_series_candidate("lane-stable-v11", self.upstream_v2,
                                                       [core_ref, "lane-monitoring@1.1.0"])
    stable_v11_check = self.cli("verify", "--channel", "stable", "--base", self.upstream_v2,
                                "--expected", stable_candidate_v11, check=False)
    self.assertEqual(stable_v11_check.returncode, 0, stable_v11_check.stderr.decode())

    # A later forward-only upstream source commit does not remove or downgrade dev patches.
    self.git("checkout", "-q", "upstream")
    self.write("upstream-v3-note.txt", "upstream v3\n")
    self.git("add", "upstream-v3-note.txt")
    self.git("commit", "-qm", "upstream advances to v3")
    upstream_v3 = self.rev("HEAD")
    self.git("checkout", "-q", "fixture-catalog")
    dev_after_upstream = self.make_series_candidate("lane-dev-after-upstream", upstream_v3,
                                                     [core_ref, "lane-monitoring@1.1.0"])
    dev_after_upstream_check = self.cli("verify", "--channel", "dev", "--base", upstream_v3,
                                        "--expected", dev_after_upstream, check=False)
    self.assertEqual(dev_after_upstream_check.returncode, 0, dev_after_upstream_check.stderr.decode())
    stable_after_upstream = self.make_series_candidate("lane-stable-after-upstream", upstream_v3,
                                                        [core_ref, "lane-monitoring@1.1.0"])
    stable_after_upstream_check = self.cli("verify", "--channel", "stable", "--base", upstream_v3,
                                           "--expected", stable_after_upstream, check=False)
    self.assertEqual(stable_after_upstream_check.returncode, 0, stable_after_upstream_check.stderr.decode())
    self.assertEqual((self.patches / "dev.series").read_text(), dev_series_v11)

    # Restoring v1 requires dev to select and verify that exact prior version first.
    dev_restore_series = f"{core_ref}\n{lane_v1_ref}\n"
    self.write("narupilot/patches/dev.series", dev_restore_series)
    self.git("add", "narupilot/patches/dev.series")
    self.git("commit", "-qm", "fixture selects prior lane-monitoring version for dev")
    dev_restore_candidate = self.make_series_candidate("lane-dev-restore", upstream_v3, [core_ref, lane_v1_ref])
    dev_restore_check = self.cli("verify", "--channel", "dev", "--base", upstream_v3,
                                 "--expected", dev_restore_candidate, check=False)
    self.assertEqual(dev_restore_check.returncode, 0, dev_restore_check.stderr.decode())
    dev_sha_restore = self.rev("fixture-catalog")
    restore_series = f"{core_ref}\n{lane_v1_ref}\n".encode()
    restore_refs = self.validate_fixture_stable_transition(
      stable_after_v11_bytes, stable_after_v11_bytes, stable_series_v11, restore_series,
      json.dumps(current_dev_catalog, sort_keys=True).encode(), dev_restore_series.encode(), patch_bytes,
      {"narupilot/patches/stable.series"}, dev_sha_restore,
    )
    self.assertEqual(restore_refs, [core_ref, lane_v1_ref])
    self.write("narupilot/patches/stable.series", restore_series.decode())
    self.git("add", "narupilot/patches/stable.series")
    self.git("commit", "-qm", "fixture restores approved lane-monitoring@1.0.0")
    stable_restore = self.make_series_candidate("lane-stable-restore", upstream_v3, [core_ref, lane_v1_ref])
    stable_restore_check = self.cli("verify", "--channel", "stable", "--base", upstream_v3,
                                    "--expected", stable_restore, check=False)
    self.assertEqual(stable_restore_check.returncode, 0, stable_restore_check.stderr.decode())

    # Removal changes channel membership only; approved catalog and artifact bytes remain.
    remove_refs = self.validate_fixture_stable_transition(
      stable_after_v11_bytes, stable_after_v11_bytes, restore_series, stable_series_core.encode(),
      json.dumps(current_dev_catalog, sort_keys=True).encode(), dev_restore_series.encode(), patch_bytes,
      {"narupilot/patches/stable.series"}, dev_sha_restore,
    )
    self.assertEqual(remove_refs, [core_ref])
    self.write("narupilot/patches/stable.series", stable_series_core)
    self.git("add", "narupilot/patches/stable.series")
    self.git("commit", "-qm", "fixture removes lane-monitoring from stable")
    stable_removed = self.make_series_candidate("lane-stable-removed", upstream_v3, [core_ref])
    stable_remove_check = self.cli("verify", "--channel", "stable", "--base", upstream_v3,
                                   "--expected", stable_removed, check=False)
    self.assertEqual(stable_remove_check.returncode, 0, stable_remove_check.stderr.decode())
    self.assertTrue((self.patches / lane_v1_rel).is_file())
    self.assertTrue((self.patches / lane_v11_rel).is_file())


if __name__ == "__main__":
  unittest.main()
