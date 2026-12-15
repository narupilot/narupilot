import os
from pathlib import Path
import subprocess
import tempfile
import textwrap
import unittest


ROOT = Path(__file__).resolve().parents[2]
WORKFLOW = ROOT / ".github/workflows/narupilot-channel.yml"
SENDER = Path("openpilot/narupilot/mirror_sender")
VENDOR = Path("openpilot/third_party/naru_mirror")


class MirrorChannelTests(unittest.TestCase):
  def setUp(self):
    arm64 = WORKFLOW.read_text().split("\n  arm64-agnos-build:\n", 1)[1].split("\n  publish-channel:", 1)[0]
    self.steps = {block.splitlines()[0]: block for block in arm64.split("      - name: ")[1:]}
    self.detect = self.steps["Identify the dev Mirror sender source"]
    self.command = textwrap.dedent(self.detect.split("        run: |\n", 1)[1])
    self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
    self.output = self.root / "github-output"

  def check_source(self):
    return subprocess.run(["bash", "-c", self.command], cwd=self.root,
                          env={**os.environ, "GITHUB_OUTPUT": str(self.output)}, capture_output=True, text=True)

  def test_pre_mirror_dev_candidate_skips_build(self):
    result = self.check_source()
    self.assertEqual(result.returncode, 0, result.stderr)
    self.assertEqual(self.output.read_text(), "enabled=false\n")

  def test_partial_payload_fails_before_build(self):
    (self.root / VENDOR).mkdir(parents=True)
    result = self.check_source()
    self.assertNotEqual(result.returncode, 0)
    self.assertIn("service.py", result.stdout)
    self.assertFalse(self.output.exists())

  def test_complete_sender_enables_build(self):
    (self.root / VENDOR).mkdir(parents=True)
    for relative in ("service.py", "webrtc/go.mod", "webrtc/go.sum", "native/v4l2_encoder_helper.cc"):
      file = self.root / SENDER / relative
      file.parent.mkdir(parents=True, exist_ok=True)
      file.touch()
    result = self.check_source()
    self.assertEqual(result.returncode, 0, result.stderr)
    self.assertEqual(self.output.read_text(), "enabled=true\n")

  def test_mirror_build_requires_dev_channel_and_source(self):
    self.assertIn("if: inputs.channel == 'dev'\n", self.detect)
    for name in ("Set up the pinned Mirror Go toolchain", "Build the static ARM64 Mirror sender from the candidate",
                 "Build the Mirror encoder in AGNOS and install both helpers"):
      with self.subTest(step=name):
        self.assertIn("if: inputs.channel == 'dev' && steps.mirror-source.outputs.enabled == 'true'\n", self.steps[name])

  def test_go_install_uses_verified_archive_without_extra_actions(self):
    setup = self.steps["Set up the pinned Mirror Go toolchain"]
    self.assertNotIn("uses:", setup)
    self.assertIn("https://go.dev/dl/go1.27.1.linux-arm64.tar.gz", setup)
    self.assertLess(setup.index("sha256sum --check"), setup.index("tar -xzf"))

  def test_clean_candidate_checkout_ignores_unrelated_dirty_fixtures(self):
    step = self.steps["Build the static ARM64 Mirror sender from the candidate"]
    command = textwrap.dedent(step.split("        run: |\n", 1)[1]).split('binary="$build')[0]
    source = self.root / "repo"
    module = source / SENDER / "webrtc"
    module.mkdir(parents=True)
    native = source / SENDER / "native"
    native.mkdir()
    (native / "v4l2_encoder_helper.cc").write_text("original")
    (module / "go.mod").write_text("module example.com/test")
    (source / "fixture.npz").write_text("original")

    def git(*args):
      return subprocess.check_output(["git", *args], cwd=source, text=True).strip()

    git("init", "-q")
    git("add", ".")
    git("-c", "user.name=Fixture", "-c", "user.email=test@example.org", "commit", "-qm", "candidate")
    candidate = git("rev-parse", "HEAD")
    (source / "fixture.npz").write_text("modified")
    (module / "go.mod").write_text("modified")
    (native / "v4l2_encoder_helper.cc").write_text("modified")
    subprocess.run(["bash", "-c", command], cwd=source, check=True,
                   env={**os.environ, "RUNNER_TEMP": str(self.root), "CANDIDATE_SHA": candidate})
    staged = self.root / "mirror-source"
    self.assertFalse((staged / "fixture.npz").exists())
    self.assertEqual((staged / SENDER / "webrtc/go.mod").read_text(), "module example.com/test")
    self.assertEqual((self.root / "mirror-native/v4l2_encoder_helper.cc").read_text(), "original")
    self.assertIn("vcs.modified=false", step)
