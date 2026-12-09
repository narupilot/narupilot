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
FRAME = 15  # build_mici_script waits 30 frames before the first touch event


def run(command: list[str], env: dict[str, str]) -> None:
  subprocess.run(command, cwd=ROOT, env=env, check=True)


def extract_frame(video: Path, png: Path, timestamp: float = FRAME / 60) -> None:
  run([
    "ffmpeg", "-v", "error", "-y", "-ss", f"{timestamp:.3f}", "-i", str(video),
    "-frames:v", "1", str(png),
  ], os.environ.copy())
  if not png.is_file() or png.stat().st_size < 1024:
    raise RuntimeError(f"raylib replay did not produce a usable screenshot: {png}")


def main() -> None:
  OUT.mkdir(parents=True, exist_ok=True)
  videos = OUT / "videos"
  videos.mkdir(exist_ok=True)

  for label, sunny_ui in (("default-home", "0"), ("sunnypilot-home", "1")):
    video = videos / f"{label}.mp4"
    env = os.environ.copy()
    env.update({
      "RECORD": "1",
      "RAYLIB_BACKEND": "headless",
      # The upstream default-UI import path references SP border colors even
      # when SUNNYPILOT_UI=0. Preload its optional extension, then select the
      # standard Mici home screen after the replay initializes raylib.
      "SUNNYPILOT_UI": "1" if sunny_ui == "0" else sunny_ui,
      "RECORD_OUTPUT": str(video),
      "RECORD_QUALITY": "0",
    })
    command = [sys.executable, str(REPLAY)]
    if sunny_ui == "0":
      bootstrap = textwrap.dedent("""
        import os
        import runpy

        os.environ["SUNNYPILOT_UI"] = "1"
        from openpilot.system.ui.lib.application import gui_app

        init_window = gui_app.init_window

        def init_with_default_home(*args, **kwargs):
          init_window(*args, **kwargs)
          import openpilot.selfdrive.ui.onroad.augmented_road_view
          gui_app.sunnypilot_ui = lambda: False

        gui_app.init_window = init_with_default_home
        runpy.run_path("openpilot/selfdrive/ui/tests/diff/replay.py", run_name="__main__")
      """)
      command = [sys.executable, "-c", bootstrap]
    run(command, env)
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
      if image.width < 800 or image.height < 400:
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
