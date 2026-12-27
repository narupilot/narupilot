import importlib.util
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

SPEC = importlib.util.spec_from_file_location(
  "opendbc_update", Path(__file__).resolve().parents[2] / "scripts/narupilot/opendbc_update.py")
update = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(update)


class UpdateTests(unittest.TestCase):
  def test_workflow_checks_and_writes_exact_gitlink(self):
    root = Path(__file__).resolve().parents[2] / ".github/workflows"
    workflow = (root/"narupilot-opendbc.yml").read_text()
    self.assertTrue('git update-index --cacheinfo "160000,$pin,opendbc_repo"' in workflow)
    self.assertTrue("narupilot-opendbc-*)" in (root/"narupilot-pr-automerge.yml").read_text())
    self.assertEqual((root/"narupilot-main-ops-pr.yml").read_text().count("narupilot-opendbc.yml"), 2)

  def manifest(self):
    m = dict(channel="dev", source="1" * 40, base="2" * 40, parent_source="7" * 40,
             patchset="3" * 64, tree="4" * 40, commit="5" * 40, schema=1)
    m["tag"] = "narupilot-dev-" + update.digest(update.canonical({k: m[k] for k in update.KEYS}))
    return m

  def test_manifest_binds_channel_and_inputs(self):
    m = self.manifest()
    update.validate_manifest(m)
    for key, value in (("channel", "stable"), ("base", "6" * 40), ("tag", "wrong"),
                       ("commit", "short"), ("patchset", "bad")):
      with self.subTest(key=key), self.assertRaises(ValueError):
        update.validate_manifest(dict(m, **{key: value}))

  def test_full_patch_replacement_without_checkout(self):
    import os
    with tempfile.TemporaryDirectory() as tmp:
      old_cwd = os.getcwd()
      os.chdir(tmp)
      try:
        def git(*args, data=None):
          return subprocess.run(["git", *args], input=data, stdout=subprocess.PIPE,
                                stderr=subprocess.PIPE, check=True).stdout
        git("init", "-q")
        git("config", "user.name", "Test")
        git("config", "user.email", "test@example.org")
        Path("base").write_text("base")
        git("add", "base")
        git("update-index", "--add", "--cacheinfo", "160000," + "1" * 40 + ",opendbc_repo")
        git("commit", "-qm", "upstream")
        upstream = git("rev-parse", "HEAD").decode().strip()
        git("update-ref", "refs/remotes/origin/upstream", upstream)
        git("update-index", "--cacheinfo", "160000," + "2" * 40 + ",opendbc_repo")
        git("commit", "-qm", "integration")
        original = git("format-patch", "-1", "--stdout", "--full-index")
        root = Path("narupilot/patches")
        (root / "versions/opendbc-integration").mkdir(parents=True)
        (root / "versions/opendbc-integration/1.0.0.patch").write_bytes(original)
        (root / "dev.series").write_text("opendbc-integration@1.0.0\n")
        catalog = {"patches": [{"id": update.ID, "versions": [{
          "version": "1.0.0", "file": "versions/opendbc-integration/1.0.0.patch",
          "sha256": update.digest(original), "source_commit": "2" * 40,
          "depends_on": [], "approval": {"status": "experimental"}}]}]}
        (root / "catalog.json").write_text(json.dumps(catalog))
        doc = Path("docs/patches/opendbc-integration.md")
        doc.parent.mkdir(parents=True)
        doc.write_text("Original documentation\n")
        Path("README.md").write_text("| `opendbc-integration` | detail | summary | — | [1.0.0](docs/patches/opendbc-integration.md#version-1-0-0) |\n")
        # Exercise both direct and transitive dependencies with real format-patches.
        previous = "opendbc-integration@1.0.0"
        for id_, version in (("speed-source-selection", "1.1.0"), ("hyundai-cruise-engagement", "1.0.0"),
                             ("hyundai-lead-display", "1.0.2"),
                             ("maneuver-linked-turn-signals", "1.0.2")):
          Path(id_).write_text(id_ + "\n")
          git("add", id_)
          git("commit", "-qm", id_)
          data = git("format-patch", "-1", "--stdout", "--full-index", "--binary", "--no-signature")
          directory = root / "versions" / id_
          directory.mkdir()
          (directory / (version + ".patch")).write_bytes(data)
          catalog["patches"].append({"id": id_, "versions": [{
            "version": version, "file": f"versions/{id_}/{version}.patch", "sha256": update.digest(data),
            "source_commit": git("rev-parse", "HEAD").decode().strip(), "depends_on": [previous],
            "approval": {"status": "experimental"}}]})
          with (root / "dev.series").open("a") as f:
            f.write(f"{id_}@{version}\n")
          (doc.parent / f"{id_}.md").write_text("Original documentation\n")
          with Path("README.md").open("a") as f:
            f.write(f"| `{id_}` | detail | summary | — | [{version}](docs/patches/{id_}.md#version-{version.replace('.', '-')}) |\n")
          previous = f"{id_}@{version}" if id_ == "speed-source-selection" else "opendbc-integration@1.0.0"
        (root / "catalog.json").write_text(json.dumps(catalog))
        git("add", "narupilot", "docs", "README.md")
        git("commit", "-qm", "source")
        git("update-ref", "refs/remotes/origin/dev-source", "HEAD")
        with patch.object(update, "verify_release", return_value={"commit": "3" * 40, "tag": "test"}):
          self.assertEqual(update.prepare(Path("out")), "1.0.1")
          self.assertEqual(update.prepare(Path("out2")), "1.0.1")
        self.assertEqual(update.fingerprint(Path("out")), update.fingerprint(Path("out2")))
        self.assertEqual(Path("out/pin").read_text().strip(), "3"*40)
        out = Path("out/narupilot/patches")
        patch_bytes = (out / "versions/opendbc-integration/1.0.1.patch").read_bytes()
        self.assertIn(b"-Subproject commit " + b"1" * 40, patch_bytes)
        self.assertIn(b"+Subproject commit " + b"3" * 40, patch_bytes)
        self.assertEqual((out / "dev.series").read_text().splitlines(), [
          "opendbc-integration@1.0.1", "speed-source-selection@1.1.1", "hyundai-cruise-engagement@1.0.1",
          "hyundai-lead-display@1.0.3", "maneuver-linked-turn-signals@1.0.3",
        ])
        paths = update.validated_paths(Path("out"))
        self.assertEqual(len(paths), 13)
        updated = json.loads((out / "catalog.json").read_text())["patches"]
        self.assertEqual(updated[2]["versions"][-1]["depends_on"], ["speed-source-selection@1.1.1"])
        for entry in updated[1:]:
          old, new = entry["versions"]
          before = (root / old["file"]).read_bytes().split(b"\ndiff --git ", 1)[1]
          after = (out / new["file"]).read_bytes().split(b"\ndiff --git ", 1)[1]
          self.assertEqual(before, after)
        (Path("out") / "paths.json").write_text('["../escape"]')
        with self.assertRaises(ValueError):
          update.validated_paths(Path("out"))
        new = json.loads((out / "catalog.json").read_text())["patches"][0]["versions"][-1]
        self.assertEqual(new["sha256"], update.digest(patch_bytes))
        self.assertEqual(new["approval"]["status"], "experimental")
        self.assertEqual((root / "versions/opendbc-integration/1.0.0.patch").read_bytes(), original)
        # Only a dependency refresh through the exact speed patch is reviewed.
        catalog["patches"][2]["versions"][0]["depends_on"] = ["opendbc-integration@1.0.0"]
        (root / "catalog.json").write_text(json.dumps(catalog))
        git("add", "narupilot")
        git("commit", "-qm", "unexpected cruise dependency")
        git("update-ref", "refs/remotes/origin/dev-source", "HEAD")
        with patch.object(update, "verify_release", return_value={"commit": "3" * 40, "tag": "test"}):
          with self.assertRaisesRegex(ValueError, "cruise dependency"):
            update.prepare(Path("invalid"))
        self.assertFalse(Path("invalid").exists())
      finally:
        os.chdir(old_cwd)


if __name__ == "__main__":
  unittest.main()
