"""Focused fail-closed tests for validation reuse decisions."""
from __future__ import annotations

import argparse
import datetime as dt
import importlib.util
import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path
from unittest import mock


ROOT = Path(__file__).resolve().parents[2]
SPEC = importlib.util.spec_from_file_location("validation_reuse", ROOT / "scripts/narupilot/validation_reuse.py")
assert SPEC and SPEC.loader
validation_reuse = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = validation_reuse
SPEC.loader.exec_module(validation_reuse)


class LinuxPreparationTests(unittest.TestCase):
  def test_policy_snapshot_matches_individual_git_objects(self):
    paths = (validation_reuse.WORKFLOW_PATH, "scripts/narupilot/build_cache.py", "missing-policy")
    result = validation_reuse._blob_map("HEAD", paths)
    for path in paths[:2]:
      self.assertEqual(result[path], validation_reuse._git("HEAD:" + path))
    self.assertIsNone(result[paths[-1]])

  def test_identical_tree_transport_never_approves_evidence(self):
    import textwrap

    workflow = (ROOT / validation_reuse.WORKFLOW_PATH).read_text()
    steps = {block.splitlines()[0]: block for block in workflow.split("      - name: ")[1:]}
    for label in ("Restore independent Linux LFS and uv caches", "Pack lfs build cache", "Pack uv build cache"):
      self.assertIn("steps.preparation.outputs.direct != 'true'", steps[label])
    for label in ("Static analysis", "Verify pinned submodules and read-only LFS assets",
                  "Verify complete Linux checks for the identical merged tree", "Build Linux targets"):
      self.assertNotIn("steps.preparation", steps[label])
    select = textwrap.dedent(steps["Select preparation for identical Linux trees"].split("        run: |\n", 1)[1])
    with tempfile.NamedTemporaryFile() as output:
      env = dict(os.environ, GITHUB_EVENT_NAME="pull_request", GITHUB_OUTPUT=output.name, COMPARE_SHA=validation_reuse._git("HEAD"))
      paths = ("tools/op.sh", "tools/setup_dependencies.sh", "tools/lfs.sh", "lfs.py")
      pins = dict(re.findall(r'HEAD:([a-z_./]+)\)" == ([a-f0-9]{40})', select))
      self.assertEqual(set(pins), set(paths))
      current = {name: validation_reuse._git("HEAD:" + name) for name in paths}
      subprocess.run(["bash", "-c", select], cwd=ROOT, env=env, check=True)
      self.assertEqual(output.read(), b"direct=true\n" if current == pins else b"")
      for name in paths:
        changed = select.replace(validation_reuse._git("HEAD:" + name), "0" * 40)
        subprocess.run(["bash", "-c", changed], cwd=ROOT, env=env, check=True)
        self.assertEqual(output.read(), b"")
    install = steps["Install Linux build dependencies"]
    script = textwrap.dedent(install[install.index('          if [[ "$DIRECT"'):])
    with tempfile.TemporaryDirectory() as directory:
      root = Path(directory)
      (root / "tools").mkdir()
      (root / ".venv/bin").mkdir(parents=True)
      for name, body in {
        "sleep": "exit 0", "git": "exit $MODULE", "sudo": "exit $SYSTEM",
        "tools/setup_dependencies.sh": "echo deps >> trace; exit $DEPS",
        "tools/lfs.sh": "echo lfs >> trace; exit $LFS",
        "tools/op.sh": 'echo "$1" >> trace; exit $CHECK',
        ".venv/bin/python3": "exit 0",
      }.items():
        (root / name).write_text("#!/bin/bash\n" + body + "\n")
        (root / name).chmod(0o755)
      for fail in ("", "SYSTEM", "MODULE", "LFS", "DEPS", "CHECK", "ordinary"):
        (root / "trace").write_text("")
        env = dict(os.environ, PATH=directory, DIRECT="false" if fail == "ordinary" else "true",
                   SYSTEM="0", MODULE="0", LFS="0", DEPS="0", CHECK="0")
        if fail in {"SYSTEM", "MODULE", "LFS", "DEPS", "CHECK"}:
          env[fail] = "17"
        result = subprocess.run(["/bin/bash", "-e", "-c", script], cwd=root, env=env, capture_output=True)
        self.assertEqual(result.returncode, 0 if fail in ("", "ordinary") else 17, (fail, result.stderr))
        trace = (root / "trace").read_text().splitlines()
        if not fail:
          self.assertEqual(sorted(trace), ["check", "deps", "lfs"])
        if fail == "ordinary":
          self.assertEqual(trace, ["setup"])


class EvaluateReuseTests(unittest.TestCase):
  def setUp(self) -> None:
    now = dt.datetime(2026, 12, 12, 12, 0, tzinfo=dt.timezone.utc)
    self.now = now
    self.evidence = {
      "schema": 1,
      "repo": "narupilot/narupilot",
      "run_id": 101,
      "attempt": 1,
      "workflow_id": 445609327,
      "workflow_path": ".github/workflows/narupilot-dev-ci.yml",
      "event": "pull_request",
      "pr_number": 80,
      "base_ref": "dev-source",
      "base_sha": "base-commit",
      "head_sha": "source-head",
      "test_tree_sha": "product-tree",
      "workflow_blob": "workflow-blob",
      "policy_base_hashes": {"workflow": "policy-blob"},
      "policy_test_hashes": {"workflow": "policy-blob"},
      "runner_image": {"os": "ubuntu24", "version": "20261201.1"},
      "toolchain_digest": "toolchain-hash",
      "dependency_digest": "deps-hash",
      "render_required": True,
    }
    self.source_run = {
      "id": 101,
      "run_attempt": 1,
      "status": "completed",
      "conclusion": "success",
      "event": "pull_request",
      "head_sha": "source-head",
      "workflow_id": 445609327,
      "path": ".github/workflows/narupilot-dev-ci.yml",
      "created_at": "2026-12-12T11:30:00Z",
      "repository": {"full_name": "narupilot/narupilot"},
      "head_repository": {"full_name": "narupilot/narupilot"},
      # GitHub can clear this compact association after the source branch is deleted.
      # GitHub can clear the compact association after a PR head branch is deleted.
      "pull_requests": [],
    }
    self.source_job = {
      "name": "Linux build, patch replay and regression tests",
      "status": "completed",
      "conclusion": "success",
      "steps": [
        {"name": "Static analysis", "conclusion": "success"},
        {"name": "Build Linux targets", "conclusion": "success"},
        {"name": "Run unit and integration tests", "conclusion": "success"},
        {"name": "Run safety and vehicle regression tests", "conclusion": "success"},
        {"name": "Run narupilot documentation and automation regression checks", "conclusion": "success"},
        {"name": "Render Mici branding screens with upstream replay", "conclusion": "success"},
      ],
    }
    self.artifact = {"name": "linux-evidence-101-1", "workflow_run": {"id": 101}, "expired": False}
    self.target = {
      "event": "push",
      "repository": {"full_name": "narupilot/narupilot"},
      "workflow_id": 445609327,
      "workflow_path": ".github/workflows/narupilot-dev-ci.yml",
      "source_head_sha": "source-head",
      "test_tree_sha": "product-tree",
      "workflow_blob": "workflow-blob",
      "policy_base_hashes": {"workflow": "policy-blob"},
      "trusted_base_ref": "dev-source",
      "target_base_ref": "dev-source",
      "trusted_source_base_sha": "base-commit",
      "image_os": "ubuntu24",
      "image_version": "20261201.1",
      "toolchain_digest": "toolchain-hash",
      "dependency_digest": "deps-hash",
      "render_required": True,
      "source_pr": {
        "number": 80,
        "merged_at": "2026-12-12T11:50:00Z",
        "merge_commit_sha": "merge-commit",
        "head": {
          "sha": "source-head",
          "repo": {"full_name": "narupilot/narupilot"},
        },
        # GitHub's live PR base SHA can advance after merge; evidence records
        # the exact event base SHA used by the source run.
        "base": {"ref": "dev-source", "sha": "later-base-tip"},
      },
    }

  def evaluate(self):
    return validation_reuse.evaluate_reuse(
      evidence=self.evidence,
      source_run=self.source_run,
      source_job=self.source_job,
      artifact=self.artifact,
      target=self.target,
      now=self.now,
    )

  def test_reuses_exact_successful_full_pr_run_with_deleted_branch_association_shape(self):
    self.assertTrue(self.evaluate().reuse)

  def test_rejects_skipped_required_step(self):
    self.source_job["steps"][1]["conclusion"] = "skipped"
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_failed_required_step(self):
    self.source_job["steps"][3]["conclusion"] = "failure"
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_stale_evidence(self):
    self.source_run["created_at"] = "2026-12-10T11:00:00Z"
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_wrong_attempt_or_artifact(self):
    self.artifact["name"] = "linux-evidence-101-2"
    self.assertFalse(self.evaluate().reuse)

  def test_requires_real_artifact_workflow_run_id(self):
    self.artifact = {"name": "linux-evidence-101-1", "expired": False, "workflow_run": {}}
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_workflow_run_chain(self):
    self.source_run["event"] = "workflow_run"
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_fork_origin(self):
    self.source_run["head_repository"]["full_name"] = "contributor/narupilot"
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_changed_policy(self):
    self.evidence["policy_test_hashes"]["workflow"] = "attacker-change"
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_different_tree_image_or_toolchain(self):
    for key, value in (("test_tree_sha", "other-tree"), ("toolchain_digest", "other-toolchain")):
      with self.subTest(key=key):
        self.target[key] = value
        self.assertFalse(self.evaluate().reuse)
    self.target["test_tree_sha"] = "product-tree"
    self.target["toolchain_digest"] = "toolchain-hash"
    self.target["image_version"] = "new-runner"
    self.assertFalse(self.evaluate().reuse)

  def test_requires_render_when_current_run_requires_it(self):
    self.target["render_required"] = False
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_unmerged_or_wrong_pr_mapping(self):
    self.target["source_pr"]["merged_at"] = None
    self.assertFalse(self.evaluate().reuse)

  def test_rejects_duplicate_required_step_name(self):
    self.source_job["steps"].append({"name": "Build Linux targets", "conclusion": "success"})
    self.assertFalse(self.evaluate().reuse)

  def test_resolves_source_pr_without_run_pull_requests_association(self):
    pr = self.target["source_pr"]
    with mock.patch.object(validation_reuse, "_gh_api", side_effect=[pr, [pr]]) as api:
      resolved = validation_reuse._source_pr_from_evidence("narupilot/narupilot", self.evidence)
    self.assertEqual(resolved["number"], 80)
    self.assertEqual(api.call_args_list[0].args[0], "repos/narupilot/narupilot/pulls/80")
    self.assertEqual(api.call_args_list[1].args[0], "repos/narupilot/narupilot/commits/merge-commit/pulls?per_page=100")


class ChannelReuseTests(unittest.TestCase):
  def setUp(self) -> None:
    self.main_sha, self.candidate, self.snapshot = "1" * 40, "2" * 40, "3" * 40
    self.repo = "narupilot/narupilot"
    self.policy = {path: f"blob:{path}" for path in validation_reuse.POLICY_PATHS}
    self.env = {
      "GITHUB_REPOSITORY": self.repo, "GITHUB_REF": "refs/heads/main-source", "GITHUB_SHA": self.main_sha,
      "GITHUB_WORKFLOW_REF": f"{self.repo}/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source",
      "NARUPILOT_CHANNEL": "dev", "ImageOS": "ubuntu24", "ImageVersion": "20261201.1",
      "NARUPILOT_TOOLCHAIN": "toolchain-hash", "NARUPILOT_DEPS": "deps-hash", "NARUPILOT_RENDER": "false",
    }

  def test_newer_pending_or_failed_attempt_cannot_resurrect_older_success(self):
    previous = dict(id=1, created_at="2026-01-01", status="completed", conclusion="success",
                    event="pull_request", head_sha=self.snapshot)
    for status, conclusion in (("in_progress", None), ("completed", "failure")):
      latest = dict(previous, id=2, status=status, conclusion=conclusion)
      with mock.patch.object(validation_reuse, "_gh_api", return_value={"workflow_runs": [previous, latest]}):
        with self.assertRaisesRegex(RuntimeError, "latest dev CI"):
          validation_reuse._channel_source_run(self.repo, self.snapshot, "pull_request")

  def test_exact_channel_candidate_accepts_full_push_or_original_pr_proof(self):
    for event_name in ("push", "pull_request"):
      with self.subTest(event=event_name):
        self.consume_source(event_name)

  def test_channel_rejects_missing_render_and_skipped_safety_gate(self):
    with self.assertRaisesRegex(RuntimeError, "render scope"):
      self.consume_source("pull_request", required_render=True, recorded_render=False)
    with self.assertRaisesRegex(RuntimeError, "complete full Linux validation"):
      self.consume_source("push", skipped="Run safety and vehicle regression tests")
    with self.assertRaisesRegex(RuntimeError, "did not complete required step"):
      self.consume_source("push", skipped="Store Linux verification inputs")

  def consume_source(self, event_name, required_render=True, recorded_render=True, skipped=None):
    fixture = EvaluateReuseTests()
    fixture.setUp()
    base = "base-commit"
    head = self.snapshot if event_name == "push" else "source-head"
    pr = fixture.target["source_pr"]
    fixture.source_run.update(event=event_name, head_sha=head, head_branch="dev-source",
                              created_at=dt.datetime.now(dt.timezone.utc).isoformat())
    fixture.evidence.update(event=event_name, head_sha=head, test_sha=head, head_tree_sha="product-tree",
                            base_tree_sha="base-tree", target_base_sha=base, render_required=recorded_render,
                            workflow_blob=self.policy[validation_reuse.WORKFLOW_PATH],
                            policy_base_hashes=self.policy, policy_test_hashes=self.policy)
    if event_name == "push":
      fixture.evidence["pr_number"] = None
    names = ({step["name"] for step in fixture.source_job["steps"]}
             | {dev for dev, _ in validation_reuse.CHANNEL_STEP_PAIRS} | set(validation_reuse.CHANNEL_SOURCE_STEPS)
             | {"Install headless raylib and screenshot dependencies"})
    fixture.source_job["steps"] = [
      {"name": name, "status": "completed", "conclusion": "skipped" if name == skipped else "success"} for name in names
    ]
    refs = {f"{head}^{{tree}}": "product-tree", f"{base}^{{tree}}": "base-tree", f"{self.snapshot}^1": base}
    with (mock.patch.dict(os.environ, self.env, clear=True),
          mock.patch.object(validation_reuse, "_git", side_effect=refs.__getitem__),
          mock.patch.object(validation_reuse, "_blob_map", return_value=self.policy),
          mock.patch.object(validation_reuse, "_channel_source_pr", return_value=(pr, base)),
          mock.patch.object(validation_reuse, "_channel_source_run", return_value=fixture.source_run),
          mock.patch.object(validation_reuse, "_artifact_record", return_value=(fixture.evidence, fixture.artifact)),
          mock.patch.object(validation_reuse, "_channel_render_required", return_value=required_render),
          mock.patch.object(validation_reuse, "_gh_api", return_value={"jobs": [fixture.source_job]}) as api):
      validation_reuse._validate_channel_source(self.repo, self.main_sha, self.snapshot, "product-tree", self.policy, event_name)
    api.assert_called_once_with(f"repos/{self.repo}/actions/runs/101/attempts/1/jobs?per_page=100")

  def test_channel_rejects_moved_dev_ref_and_different_full_git_tree(self):
    args = argparse.Namespace(candidate_sha=self.candidate, dev_snapshot_sha=self.snapshot)
    refs = {f"{sha}^{{commit}}": sha for sha in (self.main_sha, self.candidate, self.snapshot)}
    refs.update({"HEAD": self.candidate, f"{self.candidate}^{{tree}}": "a", f"{self.snapshot}^{{tree}}": "b"})
    branch = {"protected": True, "commit": {"sha": "new-tip"}}
    with (mock.patch.dict(os.environ, self.env, clear=True),
          mock.patch.object(validation_reuse, "_git", side_effect=refs.__getitem__),
          mock.patch.object(validation_reuse, "_gh_api", return_value=branch)):
      with self.assertRaisesRegex(RuntimeError, "no longer the protected"):
        validation_reuse._validate_channel(args)
      branch["commit"]["sha"] = self.snapshot
      with self.assertRaisesRegex(RuntimeError, "full tree"):
        validation_reuse._validate_channel(args)
      refs[f"{self.snapshot}^{{tree}}"] = "a"
      with mock.patch.object(validation_reuse, "_blob_map", side_effect=[{"tool": "dev"}, {"tool": "changed"}]):
        with self.assertRaisesRegex(RuntimeError, "shared validation inputs differ"):
          validation_reuse._validate_channel(args)

  def test_push_failure_or_missing_full_evidence_never_falls_back_to_older_pr(self):
    args = argparse.Namespace(candidate_sha=self.candidate, dev_snapshot_sha=self.snapshot)
    refs = {f"{sha}^{{commit}}": sha for sha in (self.main_sha, self.candidate, self.snapshot)}
    refs.update({"HEAD": self.candidate, f"{self.candidate}^{{tree}}": "a", f"{self.snapshot}^{{tree}}": "a"})
    push = dict(id=42, run_attempt=1, head_branch="dev-source", workflow_id=validation_reuse.DEV_WORKFLOW_ID,
                path=validation_reuse.WORKFLOW_PATH, head_repository={"full_name": self.repo})
    steps = [{"name": "Build Linux targets", "conclusion": "success"}]
    api = {"protected": True, "commit": {"sha": self.snapshot},
           "jobs": [{"name": validation_reuse.FULL_JOB_NAME, "conclusion": "success", "steps": steps}]}
    with (mock.patch.dict(os.environ, self.env, clear=True),
          mock.patch.object(validation_reuse, "_git", side_effect=refs.__getitem__),
          mock.patch.object(validation_reuse, "_gh_api", return_value=api),
          mock.patch.object(validation_reuse, "_blob_map", return_value=self.policy),
          mock.patch.object(validation_reuse, "_verify_channel_commands"),
          mock.patch.object(validation_reuse, "_channel_source_run", side_effect=RuntimeError("failed push")) as lookup,
          mock.patch.object(validation_reuse, "_validate_channel_source", side_effect=RuntimeError("missing proof")) as verify):
      with self.assertRaisesRegex(RuntimeError, "failed push"):
        validation_reuse._validate_channel(args)
      verify.assert_not_called()
      lookup.side_effect = None
      lookup.return_value = push
      with self.assertRaisesRegex(RuntimeError, "missing proof"):
        validation_reuse._validate_channel(args)
      verify.assert_called_once_with(self.repo, self.main_sha, self.snapshot, "a", self.policy, "push")
      steps[0]["conclusion"] = "skipped"
      with self.assertRaisesRegex(RuntimeError, "expected exactly one"):
        validation_reuse._validate_channel(args)
      for name in ("Verify complete Linux checks for the identical merged tree", "Static analysis",
                   "Run narupilot documentation and automation regression checks"):
        steps.append({"name": name, "conclusion": "success"})
      for name in ("Record full Linux verification inputs", "Run unit and integration tests", "Run safety and vehicle regression tests"):
        steps.append({"name": name, "conclusion": "skipped"})
      verify.side_effect = None
      self.assertTrue(validation_reuse._validate_channel(args))
      self.assertEqual(verify.call_args.args[-1], "pull_request")

  def test_channel_rejects_different_linux_test_command(self):
    dev = {"runs-on": "ubuntu-24.04", "steps": [{"name": name, "run": "command"} for name, _ in validation_reuse.CHANNEL_STEP_PAIRS]}
    main = {"runs-on": "ubuntu-24.04", "steps": [{"name": name, "run": "command"} for _, name in validation_reuse.CHANNEL_STEP_PAIRS]}
    with mock.patch.object(validation_reuse, "_channel_workflow_job", side_effect=[({}, dev), ({}, main)]):
      validation_reuse._verify_channel_commands(self.snapshot, self.main_sha)
    main["steps"][-1]["run"] = "changed command"
    with mock.patch.object(validation_reuse, "_channel_workflow_job", side_effect=[({}, dev), ({}, main)]):
      with self.assertRaisesRegex(RuntimeError, "validation commands differ"):
        validation_reuse._verify_channel_commands(self.snapshot, self.main_sha)

  def test_channel_resolves_only_one_identical_publisher_merge(self):
    publisher = {"head": {"sha": "candidate", "ref": "narupilot-publish-dev-candidate"}, "base": {"ref": "dev-source"}}
    original = {"head": {"sha": "source", "ref": "codex/source"}, "base": {"ref": "dev-source"}}
    with (mock.patch.object(validation_reuse, "_run", side_effect=["original-merge candidate", "base source"]),
          mock.patch.object(validation_reuse, "_pull_request_for_commit", side_effect=[publisher, original]),
          mock.patch.object(validation_reuse, "_git", return_value="tree")):
      self.assertEqual(validation_reuse._channel_source_pr(self.repo, self.snapshot, "tree"), (original, "base"))
    with (mock.patch.object(validation_reuse, "_run", return_value="original-merge candidate"),
          mock.patch.object(validation_reuse, "_pull_request_for_commit", return_value=publisher),
          mock.patch.object(validation_reuse, "_git", return_value="changed-tree")):
      with self.assertRaisesRegex(RuntimeError, "publisher PR changed"):
        validation_reuse._channel_source_pr(self.repo, self.snapshot, "tree")

  def test_record_accepts_only_exact_protected_push(self):
    branch = "refs/heads/dev-source"
    event = {"ref": branch, "before": "base", "after": self.snapshot}
    run = {
      "event": "push", "head_branch": "dev-source", "head_sha": self.snapshot, "run_attempt": 1,
      "repository": {"full_name": self.repo}, "head_repository": {"full_name": self.repo},
      "workflow_id": validation_reuse.DEV_WORKFLOW_ID, "path": validation_reuse.WORKFLOW_PATH,
    }
    refs = {"HEAD": self.snapshot, "HEAD^1": "base", f"{self.snapshot}^{{tree}}": "tree", "base^{tree}": "base-tree"}
    env = {**self.env, "GITHUB_EVENT_NAME": "push", "GITHUB_EVENT_PATH": "event.json", "GITHUB_RUN_ID": "101",
           "GITHUB_RUN_ATTEMPT": "1", "GITHUB_REF": branch, "GITHUB_SHA": self.snapshot}
    with (tempfile.TemporaryDirectory() as tmp,
          mock.patch.dict(os.environ, env, clear=True),
          mock.patch.object(validation_reuse, "_event", return_value=event),
          mock.patch.object(validation_reuse, "_gh_api", return_value=run),
          mock.patch.object(validation_reuse, "_git", side_effect=refs.__getitem__),
          mock.patch.object(validation_reuse, "_blob_map", return_value=self.policy)):
      output = Path(tmp) / "evidence.json"
      validation_reuse._record(argparse.Namespace(output=output))
      evidence = json.loads(output.read_text())
      self.assertEqual((evidence["event"], evidence["pr_number"], evidence["head_sha"]), ("push", None, self.snapshot))
      event["before"] = "not-first-parent"
      with self.assertRaisesRegex(RuntimeError, "first parent"):
        validation_reuse._record(argparse.Namespace(output=output))


class TargetCommitTests(unittest.TestCase):
  def git(self, repo: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=repo, check=True, text=True, capture_output=True).stdout.strip()

  def run_in_repo(self, repo: Path, command: list[str], *, check: bool = True, binary: bool = False):
    proc = subprocess.run(command, cwd=repo, check=False, capture_output=True, text=not binary)
    if check and proc.returncode:
      stderr = proc.stderr.decode(errors="replace") if isinstance(proc.stderr, bytes) else proc.stderr
      raise RuntimeError(stderr.strip() or "command failed")
    return proc.stdout if binary else proc.stdout.strip()

  def test_push_and_publisher_pr_use_full_git_tree_identity(self):
    with tempfile.TemporaryDirectory(prefix="validation-reuse-git-") as temp:
      repo = Path(temp)
      self.git(repo, "init", "-q")
      self.git(repo, "config", "user.name", "Test")
      self.git(repo, "config", "user.email", "test@example.invalid")
      (repo / "content").write_text("base\n", encoding="utf-8")
      self.git(repo, "add", "content")
      self.git(repo, "commit", "-qm", "base")
      base = self.git(repo, "rev-parse", "HEAD")
      (repo / "content").write_text("tested product tree\n", encoding="utf-8")
      self.git(repo, "commit", "-qam", "source PR head")
      source = self.git(repo, "rev-parse", "HEAD")
      source_tree = self.git(repo, "rev-parse", "HEAD^{tree}")
      merge = self.git(repo, "commit-tree", source_tree, "-p", base, "-p", source)
      self.git(repo, "checkout", "-q", "--detach", merge)
      pr = {"number": 80, "merged_at": "2026-12-12T11:50:00Z", "merge_commit_sha": merge,
            "head": {"sha": source}, "base": {"ref": "dev-source"}}
      with (mock.patch.object(validation_reuse, "_run", side_effect=lambda command, **kwargs: self.run_in_repo(repo, command, **kwargs)),
            mock.patch.object(validation_reuse, "_git", side_effect=lambda ref: self.git(repo, "rev-parse", "--verify", ref)),
            mock.patch.object(validation_reuse, "_pull_request_for_commit", return_value=pr) as lookup):
        push = validation_reuse._source_head_for_target("push", {}, merge, "narupilot/narupilot")
      self.assertEqual(push, (source, base, "dev-source", source_tree))
      lookup.assert_called_once_with("narupilot/narupilot", merge, source)

      # The publisher PR's head is checked out directly. It must preserve the
      # protected base merge's complete Git tree before it may reuse evidence.
      pub_head = self.git(repo, "commit-tree", source_tree, "-p", merge)
      self.git(repo, "checkout", "-q", "--detach", pub_head)
      event = {"pull_request": {"base": {"sha": merge}, "head": {"sha": pub_head}}}
      with (mock.patch.object(validation_reuse, "_run", side_effect=lambda command, **kwargs: self.run_in_repo(repo, command, **kwargs)),
            mock.patch.object(validation_reuse, "_git", side_effect=lambda ref: self.git(repo, "rev-parse", "--verify", ref)),
            mock.patch.object(validation_reuse, "_pull_request_for_commit", return_value=pr)):
        publisher = validation_reuse._source_head_for_target("pull_request", event, pub_head, "narupilot/narupilot")
      self.assertEqual(publisher, (source, base, "dev-source", source_tree))

      published = self.git(repo, "commit-tree", source_tree, "-p", merge, "-p", pub_head)
      publisher_pr = {"number": 81, "merge_commit_sha": published, "base": {"ref": "dev-source"},
                      "head": {"sha": pub_head, "ref": "narupilot-publish-dev-" + pub_head}}
      with (mock.patch.object(validation_reuse, "_run", side_effect=lambda command, **kwargs: self.run_in_repo(repo, command, **kwargs)),
            mock.patch.object(validation_reuse, "_pull_request_for_commit",
                              side_effect=lambda _, sha, head: {published: publisher_pr, merge: pr}[sha])):
        context = validation_reuse._target_context("narupilot/narupilot", {"path": validation_reuse.WORKFLOW_PATH},
                                                  "push", {}, published)
      self.assertEqual(context["source_head_sha"], source)
      self.assertEqual(context["source_pr"], pr)
      self.assertEqual(context["trusted_source_base_sha"], base)

      self.git(repo, "checkout", "-q", "--detach", pub_head)
      (repo / "publisher-change").write_text("must not be reused\n", encoding="utf-8")
      self.git(repo, "add", "publisher-change")
      self.git(repo, "commit", "-qm", "publisher change")
      changed_head = self.git(repo, "rev-parse", "HEAD")
      event["pull_request"]["head"]["sha"] = changed_head
      with (mock.patch.object(validation_reuse, "_run", side_effect=lambda command, **kwargs: self.run_in_repo(repo, command, **kwargs)),
            mock.patch.object(validation_reuse, "_git", side_effect=lambda ref: self.git(repo, "rev-parse", "--verify", ref)),
            mock.patch.object(validation_reuse, "_pull_request_for_commit", return_value=pr),
            self.assertRaisesRegex(RuntimeError, "differs from its protected base tree")):
        validation_reuse._source_head_for_target("pull_request", event, changed_head, "narupilot/narupilot")

  def test_cli_writes_fail_closed_output_without_credentials(self):
    with tempfile.TemporaryDirectory(prefix="validation-reuse-cli-") as temp:
      root = Path(temp)
      event_path = root / "event.json"
      output_path = root / "output.txt"
      event_path.write_text(json.dumps({"pull_request": {"head": {"sha": "not-checked-out"}}}), encoding="utf-8")
      env = {key: value for key, value in os.environ.items() if key not in {"GH_TOKEN", "GITHUB_TOKEN"}}
      env.update({"GITHUB_REPOSITORY": "narupilot/narupilot", "GITHUB_RUN_ID": "201",
                  "GITHUB_EVENT_NAME": "pull_request", "GITHUB_EVENT_PATH": str(event_path),
                  "GITHUB_OUTPUT": str(output_path)})
      result = subprocess.run([sys.executable, "-I", str(ROOT / "scripts/narupilot/validation_reuse.py"), "validate"],
                              cwd=ROOT, env=env, text=True, capture_output=True, check=True)
      self.assertIn("reuse=false:", result.stdout)
      self.assertEqual(output_path.read_text(encoding="utf-8"), "reuse=false\n")

  def test_cli_reuses_real_run_artifact_schema_without_credentials_or_pushes(self):
    with tempfile.TemporaryDirectory(prefix="validation-reuse-cli-success-") as temp:
      root = Path(temp)
      repo = root / "repo"
      repo.mkdir()
      self.git(repo, "init", "-q")
      self.git(repo, "config", "user.name", "Test")
      self.git(repo, "config", "user.email", "test@example.invalid")
      (repo / "content").write_text("base\n", encoding="utf-8")
      workflow = repo / validation_reuse.WORKFLOW_PATH
      workflow.parent.mkdir(parents=True, exist_ok=True)
      workflow.write_text("name: CI\n")
      self.git(repo, "add", "content", validation_reuse.WORKFLOW_PATH)
      self.git(repo, "commit", "-qm", "base")
      blob = self.git(repo, "rev-parse", "HEAD:" + validation_reuse.WORKFLOW_PATH)
      base_sha = self.git(repo, "rev-parse", "HEAD")
      (repo / "content").write_text("verified source tree\n", encoding="utf-8")
      self.git(repo, "commit", "-qam", "source head")
      head_sha = self.git(repo, "rev-parse", "HEAD")
      tree_sha = self.git(repo, "rev-parse", "HEAD^{tree}")
      merge_sha = self.git(repo, "commit-tree", tree_sha, "-p", base_sha, "-p", head_sha)
      self.git(repo, "checkout", "-q", "--detach", merge_sha)

      workflow_path = validation_reuse.WORKFLOW_PATH
      now = dt.datetime.now(dt.timezone.utc)
      pr = {"number": 80, "merged_at": now.isoformat(), "merge_commit_sha": merge_sha,
            "head": {"sha": head_sha, "repo": {"full_name": "narupilot/narupilot"}},
            "base": {"ref": "dev-source", "sha": base_sha}}
      source_run = {"id": 101, "run_attempt": 1, "status": "completed", "conclusion": "success",
                    "event": "pull_request", "head_sha": head_sha, "workflow_id": 445609327,
                    "path": workflow_path, "created_at": (now - dt.timedelta(minutes=20)).isoformat(),
                    "repository": {"full_name": "narupilot/narupilot"},
                    "head_repository": {"full_name": "narupilot/narupilot"}, "pull_requests": []}
      archive_path = root / "evidence.zip"
      artifact = {"name": "linux-evidence-101-1", "expired": False, "size_in_bytes": 1024,
                  "workflow_run": {"id": 101},
                  "archive_download_url": "https://api.github.com/repos/narupilot/narupilot/actions/artifacts/9/zip"}
      full_job = {"name": validation_reuse.FULL_JOB_NAME, "status": "completed", "conclusion": "success",
                  "steps": [{"name": name, "conclusion": "success"} for name in validation_reuse.REQUIRED_STEPS]}
      api = {
        "repos/narupilot/narupilot/actions/runs/101": source_run,
        "repos/narupilot/narupilot/actions/runs/202": {"id": 202, "workflow_id": 445609327,
          "path": workflow_path, "repository": {"full_name": "narupilot/narupilot"}},
        "repos/narupilot/narupilot/commits/" + merge_sha + "/pulls?per_page=100": [pr],
        f"repos/narupilot/narupilot/actions/workflows/445609327/runs?event=pull_request&head_sha={head_sha}&per_page=100":
          {"workflow_runs": [source_run]},
        "repos/narupilot/narupilot/actions/runs/101/artifacts?per_page=100": {"artifacts": [artifact]},
        "repos/narupilot/narupilot/pulls/80": pr,
        "repos/narupilot/narupilot/actions/runs/101/attempts/1/jobs?per_page=100": {"jobs": [full_job]},
      }
      fixture_path = root / "api.json"
      fixture_path.write_text(json.dumps(api), encoding="utf-8")
      bin_dir = root / "bin"
      bin_dir.mkdir()
      fake_gh = bin_dir / "gh"
      fake_gh.write_text(
        "#!/usr/bin/env python3\n"
        "import json, os, pathlib, sys\n"
        "endpoint = sys.argv[-1]\n"
        "if endpoint.endswith('/zip'):\n"
        "  sys.stdout.buffer.write(pathlib.Path(os.environ['EVIDENCE_ARCHIVE']).read_bytes())\n"
        "else:\n"
        "  data = json.loads(pathlib.Path(os.environ['GH_FIXTURE']).read_text())\n"
        "  if endpoint not in data: raise SystemExit('unexpected gh api endpoint: ' + endpoint)\n"
        "  print(json.dumps(data[endpoint]))\n", encoding="utf-8")
      fake_gh.chmod(0o755)
      event_path = root / "event.json"
      event_path.write_text("{}", encoding="utf-8")
      output_path = root / "output.txt"
      env = {key: value for key, value in os.environ.items() if key not in {"GH_TOKEN", "GITHUB_TOKEN"}}
      env.update({"PATH": f"{bin_dir}:{env.get('PATH', '')}", "GH_FIXTURE": str(fixture_path),
                  "EVIDENCE_ARCHIVE": str(archive_path), "GITHUB_REPOSITORY": "narupilot/narupilot",
                  "GITHUB_RUN_ID": "202", "GITHUB_EVENT_NAME": "push", "GITHUB_EVENT_PATH": str(event_path),
                  "GITHUB_SHA": merge_sha, "GITHUB_OUTPUT": str(output_path), "NARUPILOT_TRUSTED_BASE": "dev-source",
                  "ImageOS": "ubuntu24", "ImageVersion": "20261201.1", "NARUPILOT_TOOLCHAIN": "toolchain-hash",
                  "NARUPILOT_DEPS": "deps-hash", "NARUPILOT_RENDER": "false"})
      self.git(repo, "checkout", "-q", "--detach", head_sha)
      event_path.write_text(json.dumps({"pull_request": pr}), encoding="utf-8")
      record = root / "record.json"
      for render in ("true", "false"):
        record_env = dict(env, GITHUB_EVENT_NAME="pull_request", GITHUB_RUN_ID="101", GITHUB_RUN_ATTEMPT="1",
                          NARUPILOT_RENDER=render)
        subprocess.run([sys.executable, "-I", str(ROOT / "scripts/narupilot/validation_reuse.py"), "record",
                        "--output", str(record)], cwd=repo, env=record_env, check=True)
        evidence = json.loads(record.read_text())
        self.assertEqual(evidence["render_required"], render == "true")
        self.assertEqual(evidence["test_tree_sha"], tree_sha)
        self.assertEqual(evidence["workflow_blob"], blob)
      with zipfile.ZipFile(archive_path, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        archive.write(record, "evidence.json")
      self.git(repo, "checkout", "-q", "--detach", merge_sha)
      event_path.write_text("{}", encoding="utf-8")
      result = subprocess.run([sys.executable, "-I", str(ROOT / "scripts/narupilot/validation_reuse.py"), "validate"],
                              cwd=repo, env=env, text=True, capture_output=True, check=True)
      self.assertIn("reuse=true:", result.stdout)
      self.assertEqual(output_path.read_text(encoding="utf-8"), "reuse=true\n")

      # A later green retry must not qualify evidence from a failed attempt.
      run = "repos/narupilot/narupilot/actions/runs/101"
      api[f"{run}/jobs?per_page=100"] = {"jobs": [full_job]}
      api[f"{run}/attempts/1/jobs?per_page=100"] = {"jobs": [{**full_job, "conclusion": "failure"}]}
      fixture_path.write_text(json.dumps(api), encoding="utf-8")
      output_path.write_text("", encoding="utf-8")
      result = subprocess.run([sys.executable, "-I", str(ROOT / "scripts/narupilot/validation_reuse.py"), "validate"],
                              cwd=repo, env=env, text=True, capture_output=True, check=True)
      self.assertIn("reuse=false: full Linux CI job is missing", result.stdout)
      self.assertEqual(output_path.read_text(encoding="utf-8"), "reuse=false\n")


if __name__ == "__main__":
  unittest.main()
