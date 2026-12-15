#!/usr/bin/env python3
"""Capture and verify branded Mici screens using upstream Linux raylib replay."""
from __future__ import annotations

import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.environ.get("NARUPILOT_REPLAY_ROOT", Path.cwd())).resolve()
OUT = Path(os.environ.get("NARUPILOT_UI_CAPTURE_DIR", "artifacts/ui-branding")).resolve()
REPLAY = ROOT / "openpilot/selfdrive/ui/tests/diff/replay.py"
SCREENSAVER = ROOT / "tests/narupilot/render_screensaver.py"
HOME_FRAME = 30
SCREENSAVER_FPS = 60
SCREENSAVER_SECONDS = 5
SCREENSAVER_FRAMES = SCREENSAVER_FPS * SCREENSAVER_SECONDS
SCREENSAVER_CAPTURE_FRAME = SCREENSAVER_FPS * 2 + SCREENSAVER_FPS // 2

HOME_CLASSES = {
  "default-home": "openpilot.selfdrive.ui.mici.layouts.home.MiciHomeLayout",
  "sunnypilot-home": "openpilot.selfdrive.ui.sunnypilot.mici.layouts.home.MiciHomeLayoutSP",
}
OPERATIONAL_PATTERNS = {
  "scripts/narupilot/**",
  "tests/narupilot/**",
  ".github/workflows/narupilot-*.yml",
}


def run(command: list[str], env: dict[str, str]) -> None:
  subprocess.run(command, cwd=ROOT, env=env, check=True)


def extract_frame(video: Path, png: Path, timestamp: float) -> None:
  run([
    "ffmpeg", "-v", "error", "-y", "-ss", f"{timestamp:.3f}", "-i", str(video),
    "-frames:v", "1", str(png),
  ], os.environ.copy())
  if not png.is_file() or png.stat().st_size < 1024:
    raise RuntimeError(f"raylib replay did not produce a usable screenshot: {png}")


def read_report(path: Path, source_sha: str) -> dict:
  try:
    report = json.loads(path.read_text(encoding="utf-8"))
  except (OSError, json.JSONDecodeError) as exc:
    raise RuntimeError(f"capture validation report missing or invalid: {path}") from exc
  if report.get("source_commit_sha") != source_sha:
    raise RuntimeError(f"capture source SHA mismatch in {path}")
  return report


REPLAY_BOOTSTRAP = """
import json
import os
import runpy
import sys
import types
from pathlib import Path

# Replay's own headless initialization and render loop are used unchanged.
# Never connect to a sender or offer these synthetic screens for capture.
from openpilot.narupilot.mirror_sender import capture
capture.capture = lambda *_: None
import importlib.util
spec = importlib.util.spec_from_file_location("mirror_ui_fixture", "tests/narupilot/mirror_ui_fixture.py")
panel = importlib.util.module_from_spec(spec)
spec.loader.exec_module(panel)
from openpilot.system.ui.lib.application import gui_app

class SyntheticClient:
  def __init__(self):
    self.busy = False
    self.pair_code = None
    self.pair_expires_seconds = 0
    self.data = {
      "ok": True, "service_ready": True, "enabled": True,
      "interface": "wlan0", "bind_address": "192.168.10.2:8769",
      "driver_enabled": False, "pairing_active": False,
      "devices": [
        {"id": "A" * 22, "label": "Front tablet", "scope": "road", "policy_revision": 1, "created_at": 1},
        {"id": "B" * 22, "label": "Phone", "scope": "road", "policy_revision": 1, "created_at": 2},
      ],
    }
  def poll(self): return self.data
  def issue_pairing(self):
    self.pair_code, self.pair_expires_seconds = "4827", 120
    self.data["pairing_active"] = True
  def close(self): pass

panel.MiciControlClient = SyntheticClient
replay_script = types.ModuleType("openpilot.selfdrive.ui.tests.diff.replay_script")
rendered = {}
report = Path(os.environ["NARUPILOT_MIRROR_REPORT"])

class Event:
  mouse_events = None
  send_fn = None
  def __init__(self, setup=None): self.setup = setup

def show(name, page):
  original_render = page._render
  def observe(rect):
    result = original_render(rect)
    if name not in rendered:
      rendered[name] = type(page).__name__
      report.write_text(json.dumps(rendered, indent=2) + "\\n")
    return result
  page._render = observe
  gui_app.push_widget(page)
  if isinstance(page, panel.DevicePage):
    page._scroller.scroll_to(420, smooth=False)
  if isinstance(page, panel.PairPage):
    page._client.issue_pairing()

def build_script(_pm, _main_layout, variant):
  if variant != "mici":
    raise RuntimeError("MICI replay required")
  return [
    (1, Event(lambda: show("mirror", panel.MirrorLayout()))),
    (91, Event(lambda: show("pair", panel.PairPage()))),
    (181, Event(lambda: show("devices", panel.DevicesPage()))),
    (271, Event(lambda: show("detail", panel.DevicePage("A" * 22)))),
    (361, Event()),
  ]

replay_script.build_script = build_script
sys.modules[replay_script.__name__] = replay_script
runpy.run_path("openpilot/selfdrive/ui/tests/diff/replay.py", run_name="__main__")
"""


def verify_operational_management() -> list[str]:
  path = ROOT / "narupilot/patches/operational-files.txt"
  patterns = {
    line.strip()
    for line in path.read_text(encoding="utf-8").splitlines()
    if line.strip() and not line.lstrip().startswith("#")
  }
  missing = OPERATIONAL_PATTERNS - patterns
  if missing:
    raise RuntimeError("UI capture automation is not preserved as operational files: " + ", ".join(sorted(missing)))
  return sorted(OPERATIONAL_PATTERNS)


def main() -> None:
  # Local synthetic replay only. Outputs must never contain real PINs or data.
  OUT.mkdir(parents=True, exist_ok=True)
  video = OUT / "synthetic-mici.mp4"
  report = OUT / "rendered.json"
  report.unlink(missing_ok=True)
  env = os.environ.copy()
  env.pop("ZOOMPILOT_RAW_UI_IPC", None)
  env.pop("ZOOMPILOT_RAW_UI_IPC_SOCKET", None)
  env.update({
    "CI": "1", "RECORD": "1", "RAYLIB_BACKEND": "headless",
    "SUNNYPILOT_UI": "1", "RECORD_OUTPUT": str(video),
    "RECORD_QUALITY": "0", "NARUPILOT_MIRROR_REPORT": str(report),
  })
  run([sys.executable, "-c", REPLAY_BOOTSTRAP], env)
  actual = json.loads(report.read_text())
  expected = {"mirror": "MirrorLayout", "pair": "PairPage", "devices": "DevicesPage", "detail": "DevicePage"}
  if actual != expected:
    raise RuntimeError(f"Unexpected rendered pages: {actual}")
  for label, frame in (("mirror", 60), ("pair", 150), ("devices", 240), ("detail", 330)):
    extract_frame(video, OUT / (label + ".png"), frame / 60)
  print(json.dumps(actual, indent=2))

if __name__ == "__main__":
  main()
