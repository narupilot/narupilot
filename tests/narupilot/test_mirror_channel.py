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
