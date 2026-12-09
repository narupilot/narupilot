#!/usr/bin/env python3
"""Capture branded Mici screens using upstream's Linux raylib replay."""
from __future__ import annotations

import hashlib
import json
import os
import subprocess
import sys
import textwrap
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(os.environ.get("NARUPILOT_UI_CAPTURE_DIR", "artifacts/ui-branding")).resolve()
REPLAY = ROOT / "openpilot/selfdrive/ui/tests/diff/replay.py"
SCREENSAVER = ROOT / "tests/narupilot/render_screensaver.py"
FRAME = 30  # Capture well inside the replay after forcing the home title fully visible.


def run(command: list[str], env: dict[str, str]) -> None:
  subprocess.run(command, cwd=ROOT, env=env, check=True)


def extract_frame(video: Path, png: Path, timestamp: float = FRAME / 60) -> None:
  run([
    "ffmpeg", "-v", "error", "-y", "-ss", f"{timestamp:.3f}", "-i", str(video),
    "-frames:v", "1", str(png),
  ], os.environ.copy())
  if not png.is_file() or png.stat().st_size < 1024:
    raise RuntimeError(f"raylib replay did not produce a usable screenshot: {png}")


REPLAY_BOOTSTRAP = textwrap.dedent("""
  import os
  import runpy
  import sys
  import types

  default_home = os.environ.get("NARUPILOT_DEFAULT_HOME") == "1"
  if default_home:
    os.environ["SUNNYPILOT_UI"] = "1"

  from openpilot.system.ui.lib.application import gui_app

  if default_home:
    init_window = gui_app.init_window

    def init_with_default_home(*args, **kwargs):
      init_window(*args, **kwargs)
      # Upstream currently references BORDER_COLORS_SP even with SP UI disabled.
      # Load those optional UI classes first, then select the standard home only.
      import openpilot.selfdrive.ui.onroad.augmented_road_view
      gui_app.sunnypilot_ui = lambda: False

    gui_app.init_window = init_with_default_home

  # Keep replay.py's real Linux raylib setup, app layout and render loop, while
  # replacing only its interaction sequence so capture stays on the home screen.
  replay_script = types.ModuleType("openpilot.selfdrive.ui.tests.diff.replay_script")

  class Event:
    setup = None
    mouse_events = None
    send_fn = None

  def build_script(_pm, main_layout, _variant):
    # Suppress only the home widget's boot greeting animation so the capture
    # shows the actual rendered wordmark at full opacity on frame one.
    home = main_layout._home_layout
    home._wake_pending = False
    home._wake_start = None
    return [(0, Event()), (90, Event())]

  replay_script.build_script = build_script
  sys.modules[replay_script.__name__] = replay_script
  runpy.run_path("openpilot/selfdrive/ui/tests/diff/replay.py", run_name="__main__")
""")


def main() -> None:
  OUT.mkdir(parents=True, exist_ok=True)
  videos = OUT / "videos"
  videos.mkdir(exist_ok=True)

  for label, is_default_home in (("default-home", True), ("sunnypilot-home", False)):
    video = videos / f"{label}.mp4"
    env = os.environ.copy()
    env.update({
      "CI": "1",
      "RECORD": "1",
      "RAYLIB_BACKEND": "headless",
      "SUNNYPILOT_UI": "0" if is_default_home else "1",
      "NARUPILOT_DEFAULT_HOME": "1" if is_default_home else "0",
      "RECORD_OUTPUT": str(video),
      "RECORD_QUALITY": "0",
    })
    run([sys.executable, "-c", REPLAY_BOOTSTRAP], env)
    extract_frame(video, OUT / f"{label}.png")

  screensaver_video = videos / "screensaver.mp4"
  env = os.environ.copy()
  env.update({
    "RAYLIB_BACKEND": "headless",
    "SUNNYPILOT_UI": "1",
    "RECORD": "1",
    "RECORD_OUTPUT": str(screensaver_video),
    "RECORD_QUALITY": "0",
  })
  run([sys.executable, str(SCREENSAVER)], env)
  extract_frame(screensaver_video, OUT / "screensaver.png", timestamp=0.0)

  from PIL import Image

  images = {}
  for name in ("default-home.png", "sunnypilot-home.png", "screensaver.png"):
    path = OUT / name
    with Image.open(path) as image:
      image.verify()
    with Image.open(path) as image:
      if image.width < 480 or image.height < 200:
        raise RuntimeError(f"unexpectedly small UI capture: {name} is {image.size}")
      images[name] = {
        "width": image.width,
        "height": image.height,
        "sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
      }

  source_sha = subprocess.check_output(
    ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True
  ).strip()
  manifest = {
    "source_sha": source_sha,
    "screens": images,
    "capture_method": "openpilot/selfdrive/ui/tests/diff/replay.py on Linux raylib headless backend; screensaver widget rendered through the same gui_app",
    "home_frame": FRAME,
  }
  (OUT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
  print(json.dumps(manifest, indent=2))


if __name__ == "__main__":
  main()
