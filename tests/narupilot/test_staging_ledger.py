"""Tests for the accepted staging provenance ledger."""
from pathlib import Path
import hashlib
import subprocess
import tempfile
import unittest
from scripts.narupilot import staging_ledger as m

PROV = {"workflow_ref": m.TRUSTED_WORKFLOW_REF, "workflow_sha": "a" * 40,
        "run_id": "123", "run_url": "https://github.com/narupilot/narupilot/actions/runs/123",
        "event": "workflow_dispatch"}
T0, T1, T2 = "2026-12-09T00:00:00Z", "2026-12-09T00:01:00Z", "2026-12-09T00:02:00Z"


def git(repo, *args):
  return subprocess.check_output(["git", *args], cwd=repo, text=True).strip()


class LedgerSummaryTests(unittest.TestCase):
  def test_shell_prints_literal_ledger_identity(self):
    root = Path(__file__).resolve().parents[2] / ".github/workflows"
    for name in ("staging", "rebuild"):
      text = (root / f"narupilot-{name}.yml").read_text()
      summaries = [line for line in text.splitlines() if "- State SHA-256:" in line]
      self.assertTrue(summaries)
      for line in summaries:
        with tempfile.NamedTemporaryFile() as summary:
          result = subprocess.run(["bash", "-eu", "-c", line], check=True, text=True, capture_output=True,
                                  env={"tag": "narupilot/staging-ledger/123-1-regression", "after": "a" * 64,
                                       "GITHUB_STEP_SUMMARY": summary.name})
          self.assertEqual(result.stderr, "")
          output = summary.read().decode()
          self.assertIn("`narupilot/staging-ledger/123-1-regression`", output)
          self.assertIn("`" + "a" * 64 + "`", output)


class LedgerTests(unittest.TestCase):
  def setUp(self):
    td = tempfile.TemporaryDirectory()
    self.addCleanup(td.cleanup)
    root = Path(td.name)
    self.repo, self.path = root / "repo", root / "ledger.json"
    self.repo.mkdir()
    git(self.repo, "init", "-q", "--initial-branch=main")
    git(self.repo, "config", "user.name", "test")
    git(self.repo, "config", "user.email", "test@example.invalid")
    (self.repo / "f").write_text("a\n")
    git(self.repo, "add", "f"); git(self.repo, "commit", "-q", "-m", "A")
    self.a = git(self.repo, "rev-parse", "HEAD")
    (self.repo / "f").write_text("b\n")
    git(self.repo, "commit", "-qam", "B"); self.b = git(self.repo, "rev-parse", "HEAD")
    (self.repo / "f").write_text("c\n")
    git(self.repo, "commit", "-qam", "C"); self.c = git(self.repo, "rev-parse", "HEAD")
    self.ref(m.MASTER_REF, self.c); self.ref(m.UPSTREAM_REF, self.a)
    self.staging(self.b, "v2026.003.000")

  def ref(self, name, sha):
    git(self.repo, "update-ref", name, sha)

  def staging(self, source, version):
    msg = (f"sunnypilot {version}\nversion: sunnypilot {version} (staging)\n"
           f"date: 2026-12-09T00:00:00\nmaster commit: {source}\n")
    sha = git(self.repo, "commit-tree", self.a + "^{tree}", "-m", msg)
    self.ref(m.STAGING_REF, sha)
    return sha

  def test_latest_rebuild_baseline_cli_parses_without_conflicting_options(self):
    script = Path(m.__file__).resolve()
    result = subprocess.run(["python3", str(script), "latest-rebuild-baseline", "--help"],
                            text=True, capture_output=True)
    self.assertEqual(result.returncode, 0, result.stderr)
    self.assertIn("--workflow-ref", result.stdout)
    self.assertIn("--workflow-sha", result.stdout)

  def test_accepts_current_verified_ref_and_idempotently_reuses_record(self):
    one = m.accept_current_staging(self.path, self.repo, PROV, T0)
    two = m.accept_current_staging(self.path, self.repo, PROV, T1)
    self.assertEqual(one, two)
    self.assertEqual(one["source_sha"], self.b)
    self.assertEqual(one["staging_sha"], git(self.repo, "rev-parse", m.STAGING_REF))
    self.assertEqual(m.latest_rebuild_baseline(self.path), one)
    self.assertEqual(len(m.load_ledger(self.path)["accepted_baselines"]), 1)

  def test_retry_accepts_after_mirror_advanced_without_ledger_write(self):
    first = m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.ref(m.UPSTREAM_REF, self.b)
    self.staging(self.c, "v2026.004.000")
    self.ref(m.UPSTREAM_REF, self.c)
    self.assertEqual(m.load_ledger(self.path)["accepted_baselines"], [first])
    with self.assertRaisesRegex(m.LedgerError, "verified intake must run first"):
      m.latest_rebuild_baseline(self.path, self.repo, PROV, T1)
    recovered = m.accept_current_staging(self.path, self.repo, PROV, T1)
    self.assertEqual(recovered["source_sha"], self.c)
    self.assertEqual(m.accept_current_staging(self.path, self.repo, PROV, T2), recovered)
    self.assertEqual(m.load_ledger(self.path)["accepted_baselines"], [first, recovered])

  def test_regression_is_append_only_idempotent_and_blocks_rebuild(self):
    accepted = m.accept_current_staging(self.path, self.repo, PROV, T0)
    # The production intake advances upstream before channel execution. A later
    # staging source can therefore be older than both the ledger and the mirror.
    self.ref(m.UPSTREAM_REF, self.b)
    old_stage = self.staging(self.a, "v2026.002.000")
    first = m.observe_current_staging(self.path, self.repo, PROV, T1)
    again = m.observe_current_staging(self.path, self.repo, PROV, T2)
    self.assertEqual(first, again)
    self.assertEqual(first["staging_sha"], old_stage)
    self.assertEqual(first["accepted_source_sha"], accepted["source_sha"])
    self.assertEqual(first["reason"], "staging_source_behind_accepted_baseline")
    with self.assertRaisesRegex(m.LedgerError, "possible staging safety rollback"):
      m.latest_rebuild_baseline(self.path)
    with self.assertRaisesRegex(m.LedgerError, "regression recorded"):
      m.accept_current_staging(self.path, self.repo, PROV, T2)
    data = m.load_ledger(self.path)
    self.assertEqual(len(data["regression_observations"]), 1)
    self.assertEqual(len(data["accepted_baselines"]), 1)

  def test_only_explicit_reviewed_resolution_can_clear_hold(self):
    m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.staging(self.a, "v2026.002.000")
    obs = m.observe_current_staging(self.path, self.repo, PROV, T1)
    digest = hashlib.sha256(b"investigation").hexdigest()
    m.resolve_regression(self.path, obs["observation_id"], "maintainer",
                         "https://github.com/narupilot/narupilot/issues/42",
                         digest, "keep_hold", T2, "investigation")
    with self.assertRaises(m.LedgerError):
      m.latest_rebuild_baseline(self.path)
    m.resolve_regression(self.path, obs["observation_id"], "maintainer",
                         "https://github.com/narupilot/narupilot/issues/43",
                         hashlib.sha256(b"reviewed clear").hexdigest(), m.SAFE_REVIEW,
                         "2026-12-09T00:03:00Z", "reviewed clear")
    self.assertEqual(m.latest_rebuild_baseline(self.path)["source_sha"], self.b)
    self.assertEqual([r["disposition"] for r in m.load_ledger(self.path)["regression_resolutions"]],
                     ["keep_hold", m.SAFE_REVIEW])

  def test_new_forward_baseline_is_recorded_without_erasing_old_hold(self):
    m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.staging(self.a, "v2026.002.000")
    old_hold = m.observe_current_staging(self.path, self.repo, PROV, T1)
    self.ref(m.UPSTREAM_REF, self.b)
    self.staging(self.c, "v2026.004.000")
    accepted = m.accept_current_staging(self.path, self.repo, PROV, T2)
    self.assertEqual(accepted["source_sha"], self.c)
    self.assertEqual(m.latest_rebuild_baseline(self.path)["source_sha"], self.c)
    self.assertEqual(m.load_ledger(self.path)["regression_observations"], [old_hold])

  def test_untrusted_provenance_and_sha_override_are_rejected(self):
    bad = dict(PROV, workflow_ref="fork/workflow.yml@refs/heads/main")
    with self.assertRaisesRegex(m.LedgerError, "trusted main"):
      m.accept_current_staging(self.path, self.repo, bad)
    with self.assertRaises(TypeError):
      m.accept_current_staging(self.path, self.repo, PROV, source_sha=self.c)
    with self.assertRaises(TypeError):
      m.latest_rebuild_baseline(self.path, source_sha=self.c)

  def test_historical_main_provenance_loads_but_cannot_append_new_records(self):
    current = m.accept_current_staging(self.path, self.repo, PROV, T0)
    legacy_ref = "narupilot/narupilot/.github/workflows/narupilot-staging.yml@refs/heads/main"
    legacy = dict(current, provenance=dict(PROV, workflow_ref=legacy_ref))
    loaded = m._validate({"schema_version": 1, "accepted_baselines": [legacy],
                          "regression_observations": [], "regression_resolutions": []})
    self.assertEqual(loaded["accepted_baselines"][0]["provenance"]["workflow_ref"], legacy_ref)
    with self.assertRaisesRegex(m.LedgerError, "current trusted main-source"):
      m.accept_current_staging(self.path, self.repo, dict(PROV, workflow_ref=legacy_ref), T1)

  def test_source_diverging_from_upstream_is_recorded_and_rejected(self):
    git(self.repo, "checkout", "-q", "--orphan", "other")
    (self.repo / "other").write_text("other\n"); git(self.repo, "add", "other")
    git(self.repo, "commit", "-q", "-m", "unrelated")
    unrelated = git(self.repo, "rev-parse", "HEAD")
    self.ref(m.MASTER_REF, unrelated)
    self.staging(unrelated, "v2026.005.000")
    with self.assertRaisesRegex(m.LedgerError, "regression recorded"):
      m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.assertEqual(m.load_ledger(self.path)["regression_observations"][0]["reason"],
                     "staging_source_behind_or_diverges_from_upstream_mirror")

  def test_ledger_snapshots_verify_hash_chain_latest_and_append_only_state(self):
    m.accept_current_staging(self.path, self.repo, PROV, T0)
    snapshot_path = self.repo / "narupilot" / "deployment" / "staging-baseline.json"
    snapshot_path.parent.mkdir(parents=True)
    snapshot_path.write_bytes(self.path.read_bytes())
    first = m.create_ledger_snapshot(snapshot_path, self.repo, "narupilot/staging-ledger/z-old")
    same = m.create_ledger_snapshot(snapshot_path, self.repo, "narupilot/staging-ledger/z-old")
    self.assertEqual(first, same)
    first_commit = git(self.repo, "rev-parse", f"{first}^{{commit}}")
    self.ref(m.UPSTREAM_REF, self.b)
    self.staging(self.a, "v2026.002.000")
    m.observe_current_staging(self.path, self.repo, PROV, T1)
    snapshot_path.write_bytes(self.path.read_bytes())
    second = m.create_ledger_snapshot(snapshot_path, self.repo, "narupilot/staging-ledger/a-new")
    second_commit = git(self.repo, "rev-parse", f"{second}^{{commit}}")
    self.assertNotEqual(first_commit, second_commit)
    self.assertEqual(git(self.repo, "rev-parse", f"{second_commit}^1"), first_commit)
    loaded_path = self.repo / "loaded.json"
    self.assertEqual(m.load_latest_ledger_snapshot(loaded_path, self.repo), "refs/tags/" + second)
    self.assertEqual(m.load_ledger(loaded_path), m.load_ledger(self.path))
    self.assertEqual(git(self.repo, "branch", "--list").splitlines(), ["* main"])

  def test_ledger_snapshot_tag_hash_mismatch_fails_closed(self):
    m.accept_current_staging(self.path, self.repo, PROV, T0)
    snapshot_path = self.repo / "narupilot" / "deployment" / "staging-baseline.json"
    snapshot_path.parent.mkdir(parents=True)
    snapshot_path.write_bytes(self.path.read_bytes())
    tag = m.create_ledger_snapshot(snapshot_path, self.repo, "narupilot/staging-ledger/hash-test")
    commit = git(self.repo, "rev-parse", f"{tag}^{{commit}}")
    git(self.repo, "tag", "-fa", tag, commit, "-m",
        '{"ledger_commit":"' + commit + '","ledger_sha256":"' + ("0" * 64) + '"}')
    with self.assertRaisesRegex(m.LedgerError, "SHA-256 mismatch"):
      m.load_latest_ledger_snapshot(snapshot_path, self.repo)

  def test_resolution_requires_reviewer_and_evidence(self):
    m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.staging(self.a, "v2026.002.000")
    obs = m.observe_current_staging(self.path, self.repo, PROV, T1)
    with self.assertRaises(m.LedgerError):
      m.resolve_regression(self.path, obs["observation_id"], "", "https://github.com/x/y",
                           "0" * 64, m.SAFE_REVIEW, T2, "invalid evidence")
    with self.assertRaises(m.LedgerError):
      m.resolve_regression(self.path, obs["observation_id"], "reviewer", "http://example.com",
                           "0" * 64, m.SAFE_REVIEW, T2, "invalid evidence")

  def test_reviewed_non_safety_rollback_allows_only_accepted_baseline_rebuild(self):
    accepted = m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.ref(m.UPSTREAM_REF, accepted["source_sha"])
    old_stage = self.staging(self.a, "v2026.002.000")
    obs = m.observe_current_staging(self.path, self.repo, PROV, T1)
    with self.assertRaisesRegex(m.LedgerError, "possible staging safety rollback"):
      m.latest_rebuild_baseline(self.path, self.repo, PROV)
    m.resolve_regression(self.path, obs["observation_id"], "reviewer",
                         "https://github.com/narupilot/narupilot/issues/43",
                         hashlib.sha256(b"reviewed safe rollback").hexdigest(),
                         m.SAFE_REVIEW, "2026-12-09T00:03:00Z", "reviewed safe rollback")
    baseline = m.latest_rebuild_baseline(self.path, self.repo, PROV)
    self.assertEqual(baseline["source_sha"], accepted["source_sha"])
    self.assertEqual(git(self.repo, "rev-parse", m.STAGING_REF), old_stage)

  def test_review_only_snapshot_blocks_partial_review_and_pins_model_tree(self):
    accepted = m.accept_current_staging(self.path, self.repo, PROV, T0)
    self.ref(m.UPSTREAM_REF, self.b)
    ledger = self.repo / "narupilot/deployment/staging-baseline.json"
    ledger.parent.mkdir(parents=True)
    observations = []
    for version in ("v2026.001.000", "v2026.002.000"):
      stage = self.staging(self.a, version)
      observations.append(m.observe_current_staging(self.path, self.repo, PROV, T1))
    ledger.write_bytes(self.path.read_bytes())
    m.create_ledger_snapshot(ledger, self.repo, "narupilot/staging-ledger/before")
    for index, observation in enumerate(observations):
      evidence = "review " + observation["observation_id"]
      m.resolve_regression(self.path, observation["observation_id"], "fixture",
                           "https://example.invalid/review", hashlib.sha256(evidence.encode()).hexdigest(),
                           m.SAFE_REVIEW, T2, evidence)
      self.assertEqual(m.import_reviewed_resolutions(ledger, self.path), 1)
      if not index:
        with self.assertRaises(m.LedgerError):
          m.latest_rebuild_baseline(ledger, self.repo, PROV)
    m.create_ledger_snapshot(ledger, self.repo, "narupilot/staging-ledger/after")
    m.load_latest_ledger_snapshot(ledger, self.repo)
    self.assertEqual(m.import_reviewed_resolutions(ledger, self.path), 0)
    self.assertEqual(m.latest_rebuild_baseline(ledger, self.repo, PROV), accepted)
    self.assertNotEqual(stage, accepted["staging_sha"])

    # Run the actual model fetch against local Git refs. No GitHub token or network.
    workflow = (Path(__file__).resolve().parents[2] / ".github/workflows/narupilot-channel.yml").read_text()
    start = workflow.index('[[ "$(git rev-parse refs/remotes/sunnypilot/staging)" == "$OBSERVED_STAGING_SHA"')
    commands = workflow[start:workflow.index('mkdir -p "$RUNNER_TEMP/prebuilt"', start)]
    git(self.repo, "remote", "add", "sunnypilot", str(self.repo))
    def fetch(observed):
      return subprocess.run(["bash", "-euo", "pipefail", "-c", commands], cwd=self.repo, capture_output=True,
                            env={"STAGING_SHA": accepted["staging_sha"], "OBSERVED_STAGING_SHA": observed})
    self.assertEqual(fetch(stage).returncode, 0)
    self.assertEqual(git(self.repo, "rev-parse", "FETCH_HEAD"), accepted["staging_sha"])
    self.assertNotEqual(fetch(self.c).returncode, 0)
    self.staging(self.a, "v2026.002.001")
    with self.assertRaises(m.LedgerError):
      m.latest_rebuild_baseline(ledger, self.repo, PROV)

  def test_strict_schema_rejects_mutation_and_duplicate_records(self):
    accepted = m.accept_current_staging(self.path, self.repo, PROV, T0)
    ledger = m.load_ledger(self.path)
    ledger["accepted_baselines"].append(dict(accepted))
    with self.assertRaisesRegex(m.LedgerError, "malformed|invalid shape|append-only|duplicated"):
      m._validate({**ledger, "extra": True})
    corrupted = m._empty()
    corrupted["accepted_baselines"] = [accepted, accepted]
    with self.assertRaises(m.LedgerError):
      m._validate(corrupted)


if __name__ == "__main__":
  unittest.main()

