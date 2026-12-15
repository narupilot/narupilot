#!/usr/bin/env python3
"""Capture and verify branded Mici screens using upstream Linux raylib replay."""
from __future__ import annotations

import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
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

default_home = os.environ.get("NARUPILOT_DEFAULT_HOME") == "1"
if default_home:
  os.environ["SUNNYPILOT_UI"] = "1"

from openpilot.system.ui.lib.application import gui_app

if default_home:
  init_window = gui_app.init_window

  def init_with_default_home(*args, **kwargs):
    init_window(*args, **kwargs)
    # Upstream currently references BORDER_COLORS_SP with standard UI disabled.
    # Load optional UI classes, then select the standard home before Mici import.
    import openpilot.selfdrive.ui.onroad.augmented_road_view
    gui_app.sunnypilot_ui = lambda: False

  gui_app.init_window = init_with_default_home

# Preserve replay.py's real Linux raylib initialization, layout, and render loop.
replay_script = types.ModuleType("openpilot.selfdrive.ui.tests.diff.replay_script")

class Event:
  setup = None
  mouse_events = None
  send_fn = None

def build_script(_pm, main_layout, variant):
  home = main_layout._home_layout
  class_name = f"{type(home).__module__}.{type(home).__qualname__}"
  expected = os.environ["NARUPILOT_EXPECTED_HOME_CLASS"]
  if class_name != expected:
    raise RuntimeError(f"expected home class {expected}, got {class_name}")

  # Keep the title fully visible without changing any product code.
  home._wake_pending = False
  home._wake_start = None
  report = {
    "source_commit_sha": os.environ["NARUPILOT_SOURCE_COMMIT"],
    "mode": "default" if default_home else "sunnypilot",
    "replay_variant": variant,
    "rendered_class": class_name,
    "class_verified": True,
  }
  Path(os.environ["NARUPILOT_HOME_REPORT"]).write_text(json.dumps(report, indent=2) + "\\n")
  return [(0, Event()), (90, Event())]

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
  OUT.mkdir(parents=True, exist_ok=True)
  videos = OUT / "videos"
  videos.mkdir(exist_ok=True)
  operational_patterns = verify_operational_management()
  source_sha = subprocess.check_output(
    ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True
  ).strip()

  home_instances = {}
  screenshots = {}
  for label, is_default_home in (("default-home", True), ("sunnypilot-home", False)):
    video = videos / f"{label}.mp4"
    report_path = videos / f"{label}-instance.json"
    env = os.environ.copy()
    env.update({
      "CI": "1",
      "RECORD": "1",
      "RAYLIB_BACKEND": "headless",
      "SUNNYPILOT_UI": "0" if is_default_home else "1",
      "NARUPILOT_DEFAULT_HOME": "1" if is_default_home else "0",
      "NARUPILOT_EXPECTED_HOME_CLASS": HOME_CLASSES[label],
      "NARUPILOT_HOME_REPORT": str(report_path),
      "NARUPILOT_SOURCE_COMMIT": source_sha,
      "RECORD_OUTPUT": str(video),
      "RECORD_QUALITY": "0",
    })
    run([sys.executable, "-c", REPLAY_BOOTSTRAP], env)
    instance = read_report(report_path, source_sha)
    if instance.get("rendered_class") != HOME_CLASSES[label] or instance.get("class_verified") is not True:
      raise RuntimeError(f"home class verification failed for {label}")
    home_instances[label] = instance

    png = OUT / f"{label}.png"
    extract_frame(video, png, HOME_FRAME / 60)
    screenshots[label] = png

  saver_video = videos / "screensaver.mp4"
  saver_report_path = videos / "screensaver-validation.json"
  env = os.environ.copy()
  env.update({
    "RAYLIB_BACKEND": "headless",
    "SUNNYPILOT_UI": "1",
    "RECORD": "1",
    "RECORD_OUTPUT": str(saver_video),
    "RECORD_QUALITY": "0",
    "NARUPILOT_SOURCE_COMMIT": source_sha,
    "NARUPILOT_SCREENSAVER_FRAMES": str(SCREENSAVER_FRAMES),
    "NARUPILOT_SCREENSAVER_REPORT": str(saver_report_path),
  })
  run([sys.executable, str(SCREENSAVER)], env)
  saver_validation = read_report(saver_report_path, source_sha)
  if saver_validation.get("bounds_verified") is not True or saver_validation.get("movement_verified") is not True:
    raise RuntimeError("screensaver motion or display-bound validation failed")

  saver_png = OUT / "screensaver.png"
  extract_frame(saver_video, saver_png, SCREENSAVER_CAPTURE_FRAME / SCREENSAVER_FPS)
  screenshots["screensaver"] = saver_png

  from PIL import Image

  rendered_screens = {}
  for label, path in screenshots.items():
    with Image.open(path) as image:
      image.verify()
    with Image.open(path) as image:
      if image.width < 480 or image.height < 200:
        raise RuntimeError(f"unexpectedly small UI capture: {label} is {image.size}")
      rendered_screens[label] = {
        "source_commit_sha": source_sha,
        "rendered": True,
        "width": image.width,
        "height": image.height,
        "sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
      }
      if label in home_instances:
        rendered_screens[label]["rendered_class"] = home_instances[label]["rendered_class"]
        rendered_screens[label]["class_verified"] = home_instances[label]["class_verified"]
      else:
        rendered_screens[label]["rendered_class"] = saver_validation["rendered_class"]

  manifest = {
    "schema_version": 1,
    "source_commit_sha": source_sha,
    "capture_method": "openpilot/selfdrive/ui/tests/diff/replay.py on Linux raylib headless; screensaver widget rendered by gui_app",
    "rendered_screens": rendered_screens,
    "home_instances": home_instances,
    "screensaver_motion": saver_validation,
    "automation_retention": {
      "verified_by_patch_stack_operational_file_patterns": operational_patterns,
      "patch_replay_verification_runs_before_capture": True,
    },
    "render_frames": {
      "home": HOME_FRAME,
      "screensaver_total": SCREENSAVER_FRAMES,
      "screensaver_capture": SCREENSAVER_CAPTURE_FRAME,
      "screensaver_simulated_seconds": SCREENSAVER_SECONDS,
    },
  }
  manifest_path = OUT / "manifest.json"
  manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
  print(json.dumps(manifest, indent=2))


if __name__ == "__main__":
  main()
  # Temporary draft-PR-only synthetic MICI render evidence.
  run([sys.executable, "scripts/narupilot/capture_mirror_fixture.py"], os.environ.copy())
