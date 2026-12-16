from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


class BuildCacheContractTests(unittest.TestCase):
  def test_arm64_workflow_key_binds_compiler_prefix_only(self):
    from scripts.narupilot.artifact_cache import identity

    workflow = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    command = workflow.split('workflow=$(git show "$GITHUB_SHA:.github/workflows/narupilot-channel.yml" |', 1)[1]
    ruby = command.split("ruby -ryaml -rjson -rdigest -e '", 1)[1].split("')", 1)[0]

    def fingerprint(text):
      return subprocess.check_output(["ruby", "-ryaml", "-rjson", "-rdigest", "-e", ruby], input=text, text=True).strip()

    digest = fingerprint(workflow)
    key = "-".join(["nrp-scons-v2-ARM64", "a" * 64, digest, "b" * 64, "c" * 40])
    self.assertEqual(identity(key, "channel-dev-arm64")[0], "scons")
    for old, new, compatible in (
      ("ubuntu-24.04-arm", "ubuntu-26.04-arm", False),
      ("tinymesa==25.2.7.2", "tinymesa==25.2.7.3", False),
      ("SKIP_TINYGRAD_COMPILE=1", "SKIP_TINYGRAD_COMPILE=0", False),
      ("cache_dir=/data/scons_cache --minimal", "cache_dir=/data/scons_cache --minimal debug=1", False),
      ("Linux checks for", "Linux verification for", True),
      ("pigz -n -1", "pigz -n -3", True),
      ("Publish validated", "Publish verified", True),
    ):
      with self.subTest(old=old):
        self.assertIn(old, workflow)
        self.assertEqual(fingerprint(workflow.replace(old, new)) == digest, compatible)
    self.assertNotEqual(fingerprint("env: {CC: clang}\n" + workflow), digest)

  def test_temporary_worktree_cleanup_does_not_fail_on_dirty_lfs_checkout(self):
    workflow = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    self.assertIn('worktree remove --force "$docs_tree"', workflow)
    with tempfile.TemporaryDirectory() as temp:
      repo = Path(temp) / "repo"
      docs = Path(temp) / "docs"
      repo.mkdir()
      def git(*args):
        return subprocess.run(["git", "-C", str(repo), *args], check=True, capture_output=True)
      git("init", "-q")
      git("config", "user.name", "fixture")
      git("config", "user.email", "fixture@example.invalid")
      (repo / "file").write_text("tracked")
      git("add", "file")
      git("commit", "-qm", "fixture")
      git("worktree", "add", "--detach", str(docs), "HEAD")
      (docs / "file").write_text("dirty filter result")
      git("worktree", "remove", "--force", str(docs))
      self.assertFalse(docs.exists())
      self.assertEqual((repo / "file").read_text(), "tracked")

  def test_cache_actions_do_not_enter_publisher(self):
    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    publisher = channel.split("\n  publish-channel:", 1)[1]
    self.assertNotIn("artifact_cache.py", publisher)
    self.assertNotIn("uses: actions/cache/", channel)
    self.assertNotIn("cache-mode: write", channel)
    pack_steps = [block.split("\n", 1)[0] for block in channel.split("      - name: Pack ")[1:]]
    self.assertEqual(sum("lfs build cache" in step for step in pack_steps), 1)
    for block in channel.split("      - name: Pack ")[1:]:
      if "artifact_cache.py\" pack" not in block.split("\n      - name:", 1)[0]:
        continue
      header = block.split("\n      - name:", 1)[0]
      self.assertIn("inputs.channel == 'dev'", header)
      self.assertIn("inputs.dev_patch_commit_sha != ''", header)
      self.assertIn("CACHE_ORIGIN_SHA: ${{ inputs.dev_patch_commit_sha }}", header)
    cache_source = (ROOT / "scripts/narupilot/artifact_cache.py").read_text()
    self.assertIn('event == "push" and ref == "refs/heads/dev-source"', cache_source)
    self.assertIn("verified_dev_push_origin()", cache_source)
    self.assertIn('run.get("event") == "push"', cache_source)
    self.assertIn("git lfs fsck --objects", channel)
    self.assertIn('echo "$hash_raw  $RUNNER_TEMP/system.img" | sha256sum -c', channel)
    self.assertIn('echo "$hash  $RUNNER_TEMP/system.sparse.img" | sha256sum -c', channel)

  def test_infrastructure_retry_does_not_request_stable(self):
    rebuild = (ROOT / ".github/workflows/narupilot-rebuild.yml").read_text()
    self.assertIn("- .github/workflows/narupilot-channel.yml", rebuild)
    stable = rebuild.split("  stable-channel:", 1)[1].split("  publish-dev-source:", 1)[0]
    self.assertIn("needs.classify-dev-push.outputs.stable_requested == 'true'", stable)

  def test_arm_workers_join_without_hiding_submodule_failure(self):
    import os
    import textwrap

    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    step = channel.split("      - name: Restore independent ARM64 caches", 1)[1].split("      - name:", 1)[0]
    script = textwrap.dedent(step.split("        run: |\n", 1)[1])
    with tempfile.TemporaryDirectory() as temp:
      root = Path(temp)
      git = root / "git"
      git.write_text('#!/bin/bash\n[[ -z "$GH_TOKEN" ]] || exit 90\nexit "$MODULE_STATUS"\n')
      git.chmod(0o755)
      worker = root / "python3"
      worker.write_text("""#!/bin/bash
case "$CACHE_KEY" in
  scons) exit 2 ;;
  *) echo cache-hit=true ;;
esac >> "$GITHUB_OUTPUT"
""")
      worker.chmod(0o755)
      for restore, status in (("true", 0), ("true", 37), ("false", 37), ("false", 0)):
        with self.subTest(restore=restore, module=status):
          output = root / "outputs"
          output.write_text("")
          env = dict(os.environ, RUNNER_TEMP=temp, PATH=temp + os.pathsep + os.environ["PATH"], GH_TOKEN="fixture",
                     RESTORE=restore, MODULE_STATUS=str(status), GITHUB_OUTPUT=str(output),
                     ARM_WORKFLOW="a" * 64, UV_KEY="uv", SCONS_KEY="scons", AGNOS_KEY="agnos")
          proc = subprocess.run(["bash", "-c", script], env=env, cwd=root, capture_output=True, text=True)
          self.assertEqual(proc.returncode, status, proc.stderr)
          self.assertEqual(sorted(output.read_text().splitlines()), ["agnos=true", "uv=true"] if restore == "true" else [])

      env.update(ARM_WORKFLOW="", RESTORE="true", SCONS_KEY="invalid")
      output.write_text("")
      subprocess.run(["bash", "-c", script], env=env, cwd=root, check=True)
      self.assertEqual(sorted(output.read_text().splitlines()), ["agnos=true", "uv=true"])

  def test_missing_arm_fingerprint_is_only_a_cache_miss(self):
    import os

    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    script = "workflow=$(git show" + channel.split("workflow=$(git show", 1)[1].split("      - name:", 1)[0]
    with tempfile.NamedTemporaryFile() as output:
      env = dict(os.environ, GITHUB_OUTPUT=output.name, GITHUB_SHA="HEAD")
      proc = subprocess.run(["bash", "-euc", "ruby() { return 127; }\n" + script], cwd=ROOT, env=env,
                            check=True, capture_output=True, text=True)
      self.assertIn("::warning::", proc.stdout)
      self.assertEqual(output.read(), b"")
    self.assertIn("steps.cache-policy.outputs.workflow != ''", channel)

  def test_arm_direct_lfs_fallback_never_overrides_pull_or_fsck_failure(self):
    import os
    import textwrap

    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    step = channel.split("      - name: Materialize pinned submodules and verify LFS objects", 1)[1].split("      - name:", 1)[0]
    script = textwrap.dedent(step.split("        run: |\n", 1)[1])
    image = channel.split("      - name: Import the pinned AGNOS system image", 1)[1].split("      - name:", 1)[0]
    self.assertNotIn("GH_TOKEN:", image)
    start = image[image.index("          GIT_LFS_SKIP_PUSH=1"):image.index("          image_cache=")]
    join = image[image.index('          if wait "$lfs"'):image.index("          sudo mkdir -p /mnt/agnos")]
    direct = textwrap.dedent(start + join)
    self.assertLess(image.index('lfs=$!'), image.index('wait "$sparse_tools"'))
    self.assertLess(image.index('wait "$sparse_tools"'), image.index('wait "$lfs"'))
    with tempfile.TemporaryDirectory() as temp:
      root = Path(temp)
      for name, body in {
        "lfs.py": '[[ -z "$GH_TOKEN" && "$GIT_LFS_SKIP_PUSH" = 1 ]] || exit 77\necho pull >> trace\n'
                  + '[[ "$FIRST" = 0 || ( -f restored && "$RETRY" = 0 ) ]]',
        "python3": '[[ "$CACHE_SCOPE" = channel-dev-arm64 && "$CACHE_KEY" = "$LFS_KEY" ]] || exit 1\n'
                   + 'touch restored\necho cache >> trace',
        "git": 'if [[ "$1" == lfs && "$2" == fsck ]]; then echo fsck >> trace; exit "$FSCK"; fi',
      }.items():
        (root / name).write_text("#!/bin/bash\n" + body + "\n")
        (root / name).chmod(0o755)
      for first, retry, fsck, trace in ((0, 0, 0, "pull fsck"), (1, 0, 0, "pull cache pull fsck"),
                                        (1, 1, 0, "pull cache pull"), (1, 0, 1, "pull cache pull fsck")):
        with self.subTest(first=first, retry=retry, fsck=fsck):
          (root / "restored").unlink(missing_ok=True)
          (root / "trace").write_text("")
          env = dict(os.environ, PATH=temp + os.pathsep + os.environ["PATH"], GH_TOKEN="fixture",
                     LFS_KEY="nrp-lfs-v2-" + "1" * 64, RUNNER_TEMP=temp, FIRST=str(first), RETRY=str(retry), FSCK=str(fsck))
          output = root / "output"
          output.write_text("")
          image_env = dict(env, GITHUB_OUTPUT=str(output))
          del image_env["GH_TOKEN"]
          subprocess.run(["bash", "-ec", direct], env=image_env, cwd=root, check=True)
          env["PULL_RESULT"] = output.read_text().strip().split("=")[1]
          proc = subprocess.run(["bash", "-c", script], env=env, cwd=root, capture_output=True, text=True)
          self.assertEqual(proc.returncode, retry or fsck, proc.stderr)
          self.assertEqual((root / "trace").read_text().split(), trace.split())

  def test_evidence_only_replaces_proven_equivalent_linux_steps(self):
    channel = (ROOT / ".github/workflows/narupilot-channel.yml").read_text()
    linux = channel.split("  linux-validation:", 1)[1].split("  arm64-agnos-build:", 1)[0]
    steps = {step.splitlines()[0]: step for step in linux.split("      - name: ")[1:]}
    for name in ("Linux build", "Unit and integration tests", "Install pinned pytest for safety regressions",
                 "Safety and vehicle regression tests"):
      self.assertIn("steps.evidence.outcome != 'success' || steps.evidence.outputs.reuse != 'true'", steps[name])
    for name in ("Verify pinned submodules and read-only LFS assets", "Static analysis", "narupilot patch and automation regression tests"):
      self.assertNotIn("steps.evidence", steps[name])
    self.assertNotIn("steps.evidence", channel.split("  arm64-agnos-build:", 1)[1])


if __name__ == "__main__":
  unittest.main()
