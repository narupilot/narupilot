import json
import io
import os
from pathlib import Path
import shutil
import tarfile
import tempfile
import unittest
from unittest import mock

from scripts.narupilot import artifact_cache


class ArtifactCacheTests(unittest.TestCase):
  def test_linux_restore_waits_for_both_and_separates_results(self):
    import subprocess
    import textwrap

    workflows = Path(__file__).resolve().parents[2] / ".github/workflows"
    for name in ("dev-ci", "channel"):
      path = workflows / f"narupilot-{name}.yml"
      # Only main-source owns the active channel workflow.
      if name == "channel" and not (workflows / "narupilot-rebuild.yml").exists():
        continue
      step = path.read_text().split("name: Restore independent Linux LFS and uv caches", 1)[1].split("\n      - name:", 1)[0]
      script = textwrap.dedent(step.split("run: |\n", 1)[1])
      with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        output = root / "output"
        tools = "narupilot-cache-tools" if name == "dev-ci" else "narupilot-build-tools"
        helper = root / tools / "scripts/narupilot/artifact_cache.py"
        helper.parent.mkdir(parents=True)
        helper.write_text(textwrap.dedent("""
          import os, time
          from pathlib import Path
          root = Path(os.environ["RUNNER_TEMP"])
          key = os.environ["CACHE_KEY"]
          (root / key).touch()
          for _ in range(100):
            if (root / "lfs").exists() and (root / "uv").exists():
              break
            time.sleep(.02)
          else:
            raise SystemExit(1)
          with open(os.environ["GITHUB_OUTPUT"], "a") as report:
            print("cache-hit=true", file=report)
          if key == "uv":
            raise SystemExit(1)
          time.sleep(.05)
          (root / "finished").touch()
        """))
        env = dict(os.environ, RUNNER_TEMP=directory, GITHUB_OUTPUT=str(output), LFS_KEY="lfs", UV_KEY="uv")
        subprocess.run(["bash", "-c", script], env=env, check=True, timeout=10)
        self.assertTrue((root / "finished").exists())
        self.assertEqual(output.read_text(), "lfs=true\n")

  def test_lfs_is_shared_across_trusted_runner_scopes(self):
    key = "nrp-lfs-v2-" + "a" * 64
    linux = artifact_cache.identity(key, "dev-ci")
    channel_linux = artifact_cache.identity(key, "channel-dev-linux")
    arm64 = artifact_cache.identity(key, "channel-dev-arm64")
    self.assertEqual(linux, channel_linux)
    self.assertEqual(linux, arm64)

  def test_uv_cache_identity_preserves_arch_and_arm_image(self):
    linux_key = "nrp-uv-v2-X64-" + "a" * 64
    arm_key = "nrp-uv-v2-ARM64-" + "a" * 64 + "-" + "b" * 64
    self.assertEqual(artifact_cache.identity(linux_key, "dev-ci"),
                     artifact_cache.identity(linux_key, "channel-dev-linux"))
    self.assertNotEqual(artifact_cache.identity(linux_key, "dev-ci"),
                        artifact_cache.identity(arm_key, "channel-dev-arm64"))
    with self.assertRaises(ValueError):
      artifact_cache.identity(linux_key, "channel-dev-arm64")
    with self.assertRaises(ValueError):
      artifact_cache.identity(arm_key, "channel-dev-linux")

  def test_scons_compatible_tree_keys_share_only_when_toolchain_and_inputs_match(self):
    prefix = "nrp-scons-v2-X64-" + "a" * 64 + "-" + "b" * 64 + "-"
    a = artifact_cache.identity(prefix + "c" * 40, "dev-ci")
    b = artifact_cache.identity(prefix + "d" * 40, "channel-dev-linux")
    self.assertEqual(a, b)
    changed_build = artifact_cache.identity("nrp-scons-v2-X64-" + "a" * 64 + "-" + "e" * 64 + "-" + "d" * 40, "channel-dev-linux")
    self.assertNotEqual(a, changed_build)
    arm_prefix = "nrp-scons-v2-ARM64-" + "a" * 64 + "-" + "f" * 64 + "-" + "b" * 64 + "-"
    self.assertNotEqual(a, artifact_cache.identity(arm_prefix + "c" * 40, "channel-dev-arm64"))
    with self.assertRaises(ValueError):
      artifact_cache.identity(prefix + "c" * 40, "channel-dev-arm64")

  def test_scons_compatible_hit_can_refresh_cache_with_nodes_from_new_tree(self):
    prefix = "nrp-scons-v2-X64-" + "a" * 64 + "-" + "b" * 64 + "-"
    old_key, new_key = prefix + "c" * 40, prefix + "d" * 40
    scope = "dev-ci"
    kind, compatibility, name = artifact_cache.identity(new_key, scope)
    old_kind, _, old_name = artifact_cache.identity(old_key, scope)
    self.assertEqual((old_kind, old_name), (kind, name))
    run_id, workflow_id, head_sha = 501, 51, "e" * 40
    run = {"id": run_id, "workflow_id": workflow_id, "head_sha": head_sha,
           "status": "completed", "conclusion": "success",
           "head_repository": {"full_name": artifact_cache.REPO}, "head_branch": "dev-source",
           "event": "push", "path": ".github/workflows/narupilot-dev-ci.yml"}
    workflow = {"id": workflow_id, "state": "active", "path": run["path"]}

    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      prior_payload = base / "prior-scons-cache"
      prior_payload.mkdir()
      (prior_payload / "old-node.o").write_bytes(b"previous compatible node")
      env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": str(run_id),
             "GITHUB_EVENT_NAME": "push", "GITHUB_REF": "refs/heads/dev-source",
             "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(base / "pack-old-output")}
      with mock.patch.dict(os.environ, env, clear=True):
        artifact_cache.pack(old_key, scope, old_name, old_kind, prior_payload)
      old_archive = Path((base / "pack-old-output").read_text().split("archive=", 1)[1].splitlines()[0])
      artifact = {"expired": False, "name": name, "size_in_bytes": old_archive.stat().st_size,
                  "workflow_run": {"id": run_id, "head_branch": "dev-source", "head_sha": head_sha,
                                   "workflow_id": workflow_id}}
      target = base / "restored-scons-cache"
      restore_env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": "502",
                     "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(base / "restore-output")}

      def download(args, **_kwargs):
        destination = Path(args[args.index("--dir") + 1])
        shutil.copy(old_archive, destination / "cache.tar.gz")

      with mock.patch.dict(os.environ, restore_env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[{"artifacts": [artifact]}, run, workflow]), \
           mock.patch.object(artifact_cache.subprocess, "run", side_effect=download):
        artifact_cache.restore(new_key, scope, kind, compatibility, name, target)
      restore_output = (base / "restore-output").read_text()
      self.assertIn("cache-hit=true", restore_output)
      self.assertIn("cache-exact=false", restore_output)
      self.assertEqual((target / "old-node.o").read_bytes(), b"previous compatible node")

      # A different tree can restore this compatibility bucket without adding
      # anything. The pack step should remain a no-op in that case.
      unchanged_pack_output = base / "pack-unchanged-output"
      pack_env = {**restore_env, "GITHUB_EVENT_NAME": "push", "GITHUB_REF": "refs/heads/dev-source",
                  "GITHUB_OUTPUT": str(unchanged_pack_output)}
      with mock.patch.dict(os.environ, pack_env, clear=True):
        artifact_cache.pack(new_key, scope, name, kind, target)
      self.assertFalse(unchanged_pack_output.exists())
      with mock.patch.dict(os.environ, restore_env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[{"artifacts": [artifact]}, run, workflow]), \
           mock.patch.object(artifact_cache.subprocess, "run", side_effect=download):
        artifact_cache.restore(new_key, scope, kind, compatibility, name, target)

      # Model SCons producing nodes absent from the older source tree.
      (target / "new-node.o").write_bytes(b"new source node")
      pack_env["GITHUB_OUTPUT"] = str(base / "pack-new-output")
      with mock.patch.dict(os.environ, pack_env, clear=True):
        artifact_cache.pack(new_key, scope, name, kind, target)
      new_archive = Path((base / "pack-new-output").read_text().split("archive=", 1)[1].splitlines()[0])
      with tarfile.open(new_archive, "r:gz") as tar:
        manifest = tar.extractfile("manifest.json")
        assert manifest is not None
        refreshed_manifest = json.load(manifest)
        self.assertEqual(refreshed_manifest["key"], new_key)
        self.assertIn("payload/new-node.o", tar.getnames())

  def test_model_cache_shares_only_exact_linux_contract_within_linux_scopes(self):
    dev = artifact_cache.identity("nrp-model-v1-dev-ci-X64-" + "a" * 64, "dev-ci")
    channel = artifact_cache.identity("nrp-model-v1-channel-dev-linux-X64-" + "a" * 64, "channel-dev-linux")
    self.assertEqual(dev, channel)
    self.assertEqual(dev, channel)
    with self.assertRaises(ValueError):
      artifact_cache.identity("nrp-model-v1-dev-ci-X64-" + "a" * 64, "channel-dev-linux")
    with self.assertRaises(ValueError):
      artifact_cache.identity("nrp-model-v1-channel-dev-linux-X64-" + "a" * 64, "channel-dev-arm64")

  def test_only_protected_successful_sources_are_accepted(self):
    trusted = {"status": "completed", "conclusion": "success", "head_repository": {"full_name": artifact_cache.REPO},
               "head_branch": "main-source", "event": "push", "path": ".github/workflows/narupilot-rebuild.yml"}
    self.assertTrue(artifact_cache.trusted_run(trusted, "channel-dev-arm64"))
    self.assertTrue(artifact_cache.trusted_run({**trusted, "event": "workflow_run"}, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**trusted, "event": "workflow_run", "path": ".github/workflows/narupilot-staging.yml"}, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**trusted, "conclusion": "failure"}, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**trusted, "head_branch": "dev-source"}, "channel-dev-arm64"))
    dev = {**trusted, "head_branch": "dev-source", "path": ".github/workflows/narupilot-dev-ci.yml"}
    self.assertTrue(artifact_cache.trusted_run(dev, "dev-ci"))
    self.assertTrue(artifact_cache.trusted_run(dev, "channel-dev-linux"))
    self.assertTrue(artifact_cache.trusted_run({**dev, "path": "/.github/workflows/narupilot-dev-ci.yml"}, "channel-dev-arm64"))
    self.assertFalse(artifact_cache.trusted_run({**dev, "event": "pull_request"}, "dev-ci"))
    self.assertFalse(artifact_cache.trusted_run({**dev, "head_repository": {"full_name": "attacker/fork"}}, "channel-dev-linux"))

  def test_workflow_run_cache_refresh_fails_closed_without_trusted_context(self):
    with mock.patch.dict(os.environ, {
      "CACHE_ORIGIN_SHA": "a" * 40,
      "GITHUB_REPOSITORY": artifact_cache.REPO,
      "GITHUB_REF": "refs/heads/main-source",
      "GITHUB_WORKFLOW_REF": f"{artifact_cache.REPO}/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source",
    }, clear=True):
      self.assertFalse(artifact_cache.verified_dev_push_origin())

  def test_workflow_run_cache_refresh_checks_api_and_origin_sha(self):
    source_sha = "a" * 40
    run_id = 123
    run = {"status": "completed", "conclusion": "success", "head_repository": {"full_name": artifact_cache.REPO},
           "id": run_id, "head_sha": source_sha, "workflow_id": 42,
           "head_branch": "dev-source", "event": "push", "path": ".github/workflows/narupilot-dev-ci.yml"}
    workflow = {"id": 42, "state": "active", "path": ".github/workflows/narupilot-dev-ci.yml"}
    payload = {"workflow_run": {"id": run_id, "head_sha": source_sha, "head_branch": "dev-source",
                                 "head_repository": {"full_name": artifact_cache.REPO}, "event": "push",
                                 "workflow_id": 42, "conclusion": "success"}}
    with tempfile.TemporaryDirectory() as temp:
      event_path = Path(temp) / "event.json"
      event_path.write_text(json.dumps(payload))
      env = {
        "CACHE_ORIGIN_SHA": source_sha,
        "GITHUB_REPOSITORY": artifact_cache.REPO,
        "GITHUB_REF": "refs/heads/main-source",
        "GITHUB_WORKFLOW_REF": f"{artifact_cache.REPO}/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source",
        "GITHUB_EVENT_PATH": str(event_path),
      }
      with mock.patch.dict(os.environ, env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[run, workflow]) as api, \
           mock.patch.object(artifact_cache.subprocess, "check_output", side_effect=[
             "https://github.com/narupilot/narupilot.git", f"{source_sha}\trefs/heads/dev-source\n",
           ]) as check_output:
        self.assertTrue(artifact_cache.verified_dev_push_origin())
        self.assertEqual([call.args[0] for call in api.call_args_list], [
          f"repos/{artifact_cache.REPO}/actions/runs/{run_id}",
          f"repos/{artifact_cache.REPO}/actions/workflows/42",
        ])
        self.assertEqual(check_output.call_count, 2)
      with mock.patch.dict(os.environ, env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[run, workflow]), \
           mock.patch.object(artifact_cache.subprocess, "check_output", side_effect=[
             "https://github.com/narupilot/narupilot.git", f"{'b' * 40}\trefs/heads/dev-source\n",
           ]):
        self.assertFalse(artifact_cache.verified_dev_push_origin())

  def test_restore_binds_producer_scope_and_shares_verified_artifact(self):
    key = "nrp-lfs-v2-" + "a" * 64
    producer_scope, consumer_scope = "dev-ci", "channel-dev-arm64"
    kind, compatibility, name = artifact_cache.identity(key, producer_scope)
    run_id, workflow_id, head_sha = 101, 7, "b" * 40
    item = {"expired": False, "name": name, "size_in_bytes": 1024,
            "workflow_run": {"id": run_id, "head_branch": "dev-source", "head_sha": head_sha}}
    run = {"id": run_id, "workflow_id": workflow_id, "head_sha": head_sha,
           "status": "completed", "conclusion": "success", "head_repository": {"full_name": artifact_cache.REPO},
           "head_branch": "dev-source", "event": "push", "path": ".github/workflows/narupilot-dev-ci.yml"}
    workflow = {"id": workflow_id, "state": "active", "path": ".github/workflows/narupilot-dev-ci.yml"}

    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      payload_source = base / "payload"
      payload_source.mkdir()
      (payload_source / "object.bin").write_bytes(b"valid-lfs-object")
      env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": "999",
             "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(base / "output"),
             "GITHUB_EVENT_NAME": "push", "GITHUB_REF": "refs/heads/dev-source"}

      with mock.patch.dict(os.environ, env, clear=True):
        artifact_cache.pack(key, producer_scope, name, kind, payload_source)
      packed = (base / "output").read_text().splitlines()
      archive_source = Path(next(line.split("=", 1)[1] for line in packed if line.startswith("archive=")))
      target = base / "objects"

      def download(args, **_kwargs):
        destination = Path(args[args.index("--dir") + 1])
        shutil.copy(archive_source, destination / "cache.tar.gz")

      with mock.patch.dict(os.environ, env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[{"artifacts": [item]}, run, workflow]), \
           mock.patch.object(artifact_cache.subprocess, "run", side_effect=download):
        artifact_cache.restore(key, consumer_scope, kind, compatibility, name, target)
      self.assertEqual((target / "object.bin").read_bytes(), b"valid-lfs-object")
      self.assertIn("cache-hit=true", (base / "output").read_text())

  def test_corrupt_restore_never_replaces_existing_cache(self):
    key = "nrp-lfs-v2-" + "a" * 64
    kind, compatibility, name = artifact_cache.identity(key, "channel-dev-linux")
    item = {"expired": False, "name": name, "size_in_bytes": 10,
            "workflow_run": {"id": 12, "head_branch": "dev-source", "head_sha": "c" * 40,
                             "workflow_id": 8}}
    run = {"id": 12, "workflow_id": 8, "head_sha": "c" * 40, "status": "completed", "conclusion": "success",
           "head_repository": {"full_name": artifact_cache.REPO}, "head_branch": "dev-source",
           "event": "push", "path": ".github/workflows/narupilot-dev-ci.yml"}
    workflow = {"id": 8, "state": "active", "path": ".github/workflows/narupilot-dev-ci.yml"}
    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      target = base / "objects"
      target.mkdir()
      (target / "existing.bin").write_bytes(b"preserve")
      env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": "999",
             "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(base / "output")}

      with mock.patch.dict(os.environ, env | {"GITHUB_EVENT_NAME": "push", "GITHUB_REF": "refs/heads/dev-source"}, clear=True):
        artifact_cache.pack(key, "dev-ci", name, kind, target)
      archive = Path(next(line.removeprefix("archive=") for line in (base / "output").read_text().splitlines()
                          if line.startswith("archive=")))
      truncated_stream = archive.read_bytes()[:-8]

      for corruption in (b"broken archive", truncated_stream):
        with self.subTest(corruption=corruption[:12]):
          def download(args, payload=corruption, **_kwargs):
            destination = Path(args[args.index("--dir") + 1])
            (destination / "cache.tar.gz").write_bytes(payload)

          with mock.patch.dict(os.environ, env, clear=True), \
               mock.patch.object(artifact_cache, "api", side_effect=[{"artifacts": [item]}, run, workflow]), \
               mock.patch.object(artifact_cache.subprocess, "run", side_effect=download):
            with self.assertRaises(tarfile.TarError):
              artifact_cache.restore(key, "channel-dev-linux", kind, compatibility, name, target)
          self.assertEqual((target / "existing.bin").read_bytes(), b"preserve")

  def test_uv_cache_without_downloaded_files_is_not_packed(self):
    key = "nrp-uv-v2-X64-" + "a" * 64
    kind, _, name = artifact_cache.identity(key, "dev-ci")
    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      target = base / "uv"
      target.mkdir()
      (target / "CACHEDIR.TAG").write_bytes(b"uv cache marker")
      (target / ".gitignore").write_bytes(b"*")
      (target / ".lock").touch()
      output = base / "output"
      env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(output),
             "GITHUB_EVENT_NAME": "push", "GITHUB_REF": "refs/heads/dev-source"}
      with mock.patch.dict(os.environ, env, clear=True):
        artifact_cache.pack(key, "dev-ci", name, kind, target)
        self.assertFalse(output.exists())
        (target / "cached.whl").write_bytes(b"package")
        artifact_cache.pack(key, "dev-ci", name, kind, target)
      self.assertIn("archive=", output.read_text())

  def test_streamed_uv_payload_rejects_old_marker_only_archives(self):
    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      target = base / "uv"
      target.mkdir()
      (target / "CACHEDIR.TAG").write_bytes(b"uv cache marker")
      blob = io.BytesIO()
      with tarfile.open(fileobj=blob, mode="w") as tar:
        tar.add(target, arcname="payload")

      with tarfile.open(fileobj=io.BytesIO(blob.getvalue()), mode="r|") as tar:
        with self.assertRaisesRegex(ValueError, "missing or empty"):
          artifact_cache._extract_payload(tar, base / "stage", "uv")

  def test_verified_workflow_run_can_refresh_and_cross_scope_restore(self):
    key = "nrp-lfs-v2-" + "d" * 64
    dev_sha, main_sha = "e" * 40, "f" * 40
    dev_run_id, main_run_id = 301, 302
    dev_workflow_id, main_workflow_id = 31, 32
    dev_run = {"id": dev_run_id, "workflow_id": dev_workflow_id, "head_sha": dev_sha,
               "status": "completed", "conclusion": "success", "head_repository": {"full_name": artifact_cache.REPO},
               "head_branch": "dev-source", "event": "push", "path": ".github/workflows/narupilot-dev-ci.yml"}
    dev_workflow = {"id": dev_workflow_id, "state": "active", "path": ".github/workflows/narupilot-dev-ci.yml"}
    main_run = {"id": main_run_id, "workflow_id": main_workflow_id, "head_sha": main_sha,
                "status": "completed", "conclusion": "success", "head_repository": {"full_name": artifact_cache.REPO},
                "head_branch": "main-source", "event": "workflow_run", "path": ".github/workflows/narupilot-rebuild.yml"}
    main_workflow = {"id": main_workflow_id, "state": "active", "path": ".github/workflows/narupilot-rebuild.yml"}

    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      event_path = base / "event.json"
      event_path.write_text(json.dumps({"workflow_run": {"id": dev_run_id, "workflow_id": dev_workflow_id,
        "head_sha": dev_sha, "head_branch": "dev-source", "head_repository": {"full_name": artifact_cache.REPO},
        "event": "push", "conclusion": "success"}}))
      cache = base / "lfs-objects"
      cache.mkdir()
      (cache / "object.bin").write_bytes(b"lfs-cache")
      channel_key = key
      kind, _, artifact_name = artifact_cache.identity(channel_key, "channel-dev-linux")
      output_path = base / "pack-output"
      pack_env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": str(main_run_id),
        "GITHUB_EVENT_NAME": "workflow_run", "GITHUB_REF": "refs/heads/main-source",
        "GITHUB_WORKFLOW_REF": f"{artifact_cache.REPO}/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source",
        "GITHUB_EVENT_PATH": str(event_path), "CACHE_ORIGIN_SHA": dev_sha,
        "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(output_path)}
      with mock.patch.dict(os.environ, pack_env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[dev_run, dev_workflow]), \
           mock.patch.object(artifact_cache.subprocess, "check_output", side_effect=[
             f"https://github.com/{artifact_cache.REPO}.git", f"{dev_sha}\trefs/heads/dev-source\n"]):
        artifact_cache.pack(channel_key, "channel-dev-linux", artifact_name, kind, cache)
      packed = output_path.read_text().splitlines()
      archive_source = Path(next(line.split("=", 1)[1] for line in packed if line.startswith("archive=")))

      artifact = {"expired": False, "name": artifact_name, "size_in_bytes": archive_source.stat().st_size,
                  "workflow_run": {"id": main_run_id, "head_branch": "main-source", "head_sha": main_sha}}
      target = base / "arm-lfs-objects"
      restore_env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": "999",
                     "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(base / "restore-output")}

      def download(args, **_kwargs):
        destination = Path(args[args.index("--dir") + 1])
        shutil.copy(archive_source, destination / "cache.tar.gz")

      with mock.patch.dict(os.environ, restore_env, clear=True), \
           mock.patch.object(artifact_cache, "api", side_effect=[{"artifacts": [artifact]}, main_run, main_workflow]), \
           mock.patch.object(artifact_cache.subprocess, "run", side_effect=download):
        arm_kind, compatibility, name = artifact_cache.identity(key, "channel-dev-arm64")
        artifact_cache.restore(key, "channel-dev-arm64", arm_kind, compatibility, name, target)
      self.assertEqual((target / "object.bin").read_bytes(), b"lfs-cache")

  def test_forged_workflow_run_never_downloads_cache(self):
    key = "nrp-lfs-v2-" + "d" * 64
    dev_sha = "e" * 40
    dev_run_id = 401
    with tempfile.TemporaryDirectory() as temp:
      base = Path(temp)
      event_path = base / "event.json"
      event_path.write_text(json.dumps({"workflow_run": {"id": dev_run_id, "workflow_id": 41,
        "head_sha": dev_sha, "head_branch": "dev-source", "head_repository": {"full_name": "attacker/fork"},
        "event": "push", "conclusion": "success"}}))
      cache = base / "payload"
      cache.mkdir()
      (cache / "object.bin").write_bytes(b"unsafe")
      _, _, name = artifact_cache.identity(key, "channel-dev-linux")
      env = {"GITHUB_REPOSITORY": artifact_cache.REPO, "GITHUB_RUN_ID": "402",
        "GITHUB_EVENT_NAME": "workflow_run", "GITHUB_REF": "refs/heads/main-source",
        "GITHUB_WORKFLOW_REF": f"{artifact_cache.REPO}/.github/workflows/narupilot-rebuild.yml@refs/heads/main-source",
        "GITHUB_EVENT_PATH": str(event_path), "CACHE_ORIGIN_SHA": dev_sha,
        "RUNNER_TEMP": temp, "GITHUB_OUTPUT": str(base / "output")}
      with mock.patch.dict(os.environ, env, clear=True), \
           mock.patch.object(artifact_cache, "api") as api, \
           mock.patch.object(artifact_cache.subprocess, "check_output") as check_output:
        with self.assertRaises(ValueError):
          artifact_cache.pack(key, "channel-dev-linux", name, "lfs", cache)
        api.assert_not_called()
        check_output.assert_not_called()


if __name__ == "__main__":
  unittest.main()
