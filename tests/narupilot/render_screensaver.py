#!/usr/bin/env python3
"""Render the existing sunnypilot screensaver widget for Linux UI capture."""
from __future__ import annotations

import os
import random
from pathlib import Path

os.environ.setdefault("RAYLIB_BACKEND", "headless")
os.environ["OFFSCREEN"] = "1"
os.environ["WINDOWED"] = "0"

import raylib_nb as rl

from openpilot.common.prefix import OpenpilotPrefix
from openpilot.selfdrive.ui.tests.diff.replay import FPS, setup_state

random.seed(0)
rl.set_config_flags(rl.ConfigFlags.FLAG_WINDOW_HIDDEN)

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

    for frame, _ in enumerate(gui_app.render()):
      ui_state.update()
      if frame >= 1:
        break
  finally:
    gui_app.close()
