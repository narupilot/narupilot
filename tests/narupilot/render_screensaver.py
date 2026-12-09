#!/usr/bin/env python3
"""Render and validate the existing sunnypilot screensaver widget on Linux."""
from __future__ import annotations

import json
import os
import random
import subprocess
from pathlib import Path

os.environ.setdefault("RAYLIB_BACKEND", "headless")
os.environ["OFFSCREEN"] = "1"
os.environ["WINDOWED"] = "0"

import raylib_nb as rl

from openpilot.common.prefix import OpenpilotPrefix
from openpilot.selfdrive.ui.tests.diff.replay import FPS, setup_state

random.seed(0)
rl.set_config_flags(rl.ConfigFlags.FLAG_WINDOW_HIDDEN)
FRAME_COUNT = int(os.environ.get("NARUPILOT_SCREENSAVER_FRAMES", str(FPS * 5)))
REPORT_PATH = Path(os.environ.get("NARUPILOT_SCREENSAVER_REPORT", "artifacts/ui-branding/screensaver-validation.json"))
SOURCE_SHA = subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
if FRAME_COUNT < FPS * 5:
  raise RuntimeError(f"screensaver validation needs at least five seconds, got {FRAME_COUNT} frames")

with OpenpilotPrefix():
  setup_state()
  from openpilot.selfdrive.ui.mici.layouts.main import MiciMainLayout
  from openpilot.selfdrive.ui.ui_state import ui_state
  from openpilot.system.ui.lib.application import gui_app

  gui_app.init_window("narupilot screensaver render", fps=FPS)
  try:
    MiciMainLayout()
    screensaver = ui_state.screensaver
    screensaver.initialize()
    gui_app.push_widget(screensaver)

    samples = []
    original_update_state = screensaver._update_state

    def observe_screensaver_state():
      original_update_state()
      sample = {
        "x": float(screensaver.x),
        "y": float(screensaver.y),
        "logo_width": float(screensaver.logo_width),
        "logo_height": float(screensaver.logo_height),
        "screen_width": float(gui_app.width),
        "screen_height": float(gui_app.height),
      }
      in_bounds = (
        sample["x"] >= 0
        and sample["y"] >= 0
        and sample["x"] + sample["logo_width"] <= sample["screen_width"] + 1e-6
        and sample["y"] + sample["logo_height"] <= sample["screen_height"] + 1e-6
      )
      if not in_bounds:
        raise RuntimeError(f"screensaver left the visible bounds at frame {len(samples)}: {sample}")
      sample["in_bounds"] = True
      samples.append(sample)

    screensaver._update_state = observe_screensaver_state
    vars(rl).update(get_frame_time=lambda: 1.0 / FPS)
    for frame, _ in enumerate(gui_app.render()):
      ui_state.update()
      if frame + 1 >= FRAME_COUNT:
        break

    if len(samples) < FRAME_COUNT:
      raise RuntimeError(f"screensaver rendered only {len(samples)} of {FRAME_COUNT} required frames")

    x_values = [sample["x"] for sample in samples]
    y_values = [sample["y"] for sample in samples]
    moved = max(x_values) - min(x_values) >= 20 and max(y_values) - min(y_values) >= 20
    contacts = sum(
      sample["x"] <= 1e-6
      or sample["x"] + sample["logo_width"] >= sample["screen_width"] - 1e-6
      or sample["y"] <= 1e-6
      or sample["y"] + sample["logo_height"] >= sample["screen_height"] - 1e-6
      for sample in samples
    )
    if not moved:
      raise RuntimeError("screensaver did not move in both axes during validation")
    if contacts == 0:
      raise RuntimeError("screensaver validation did not observe a screen-edge bounce")

    REPORT_PATH.parent.mkdir(parents=True, exist_ok=True)
    report = {
      "source_commit_sha": SOURCE_SHA,
      "rendered_class": f"{type(screensaver).__module__}.{type(screensaver).__qualname__}",
      "frame_count": len(samples),
      "simulated_seconds": len(samples) / FPS,
      "screen_size": [int(gui_app.width), int(gui_app.height)],
      "logo_size": [samples[0]["logo_width"], samples[0]["logo_height"]],
      "movement_verified": True,
      "bounds_verified": all(sample["in_bounds"] for sample in samples),
      "boundary_contact_samples": contacts,
      "x_range": [min(x_values), max(x_values)],
      "y_range": [min(y_values), max(y_values)],
      "first_position": [samples[0]["x"], samples[0]["y"]],
      "last_position": [samples[-1]["x"], samples[-1]["y"]],
    }
    REPORT_PATH.write_text(json.dumps(report, indent=2) + "\\n", encoding="utf-8")
    print(json.dumps(report, indent=2))
  finally:
    gui_app.close()
