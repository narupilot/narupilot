"""Render the real Mici driver-side setting in isolated Linux subprocesses."""
from __future__ import annotations

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


def _run_render(language: str):
  if sys.platform != "linux":
    raise unittest.SkipTest("Linux headless raylib is required")
  root = Path(__file__).resolve().parents[5]
  with tempfile.TemporaryDirectory(prefix="mici-seat-render-") as tmp:
    env = os.environ.copy()
    env.update(HOME=tmp, PARAMS_ROOT=tmp + "/params", COMMA_CACHE=tmp + "/cache",
               LOG_ROOT=tmp + "/logs", XDG_CACHE_HOME=tmp + "/xdg-cache",
               RAYLIB_BACKEND="headless", OFFSCREEN="1", SCALE="1", BIG="0",
               PYTHONDONTWRITEBYTECODE="1")
    env["PYTHONPATH"] = os.pathsep.join(filter(None, (str(root), str(root / "opendbc_repo"), env.get("PYTHONPATH"))))
    capture = env.get("NARUPILOT_DRIVER_SIDE_UI_CAPTURE_DIR")
    output = Path(capture).resolve() / language if capture else None
    if output:
      output.mkdir(parents=True, exist_ok=True)
    result = subprocess.run([sys.executable, str(Path(__file__).resolve()), "--render", language,
                             str(output) if output else ""], cwd=root, env=env,
                            capture_output=True, text=True, timeout=120)
    assert result.returncode == 0, result.stdout + "\n" + result.stderr


class TestDriverSideRender(unittest.TestCase):
  def test_english(self):
    _run_render("en")

  def test_korean(self):
    _run_render("ko")


def _render(language: str, output: Path | None):
  import time
  from types import SimpleNamespace
  from unittest.mock import patch

  import numpy as np
  import raylib_nb as rl
  from opendbc.car.structs import car
  from openpilot.common.params import Params
  from openpilot.selfdrive.monitoring.driver_side import read_side
  from openpilot.selfdrive.ui.mici.layouts.settings import vehicle
  from openpilot.system.ui.lib.application import gui_app
  from openpilot.system.ui.lib.multilang import multilang

  multilang.change_language(language)
  assert multilang.language == language
  if language == "ko":
    for label in ("Driver Side", "Driver Side\n(this drive)", "Left", "Right", "Not selected", "Vehicle unavailable"):
      assert multilang.tr(label) != label, f"Missing Korean translation: {label!r}"

  params = Params()
  params.put_bool("IsOffroad", True, block=True)
  params.put_bool("ControlsReady", False, block=True)
  for name in ("CarParams", "CarParamsCache", "CarParamsPersistent"):
    params.remove(name)

  class SubMaster(dict):
    def __init__(self):
      super().__init__(
        carState=SimpleNamespace(standstill=True, vEgo=0.),
        carControl=SimpleNamespace(latActive=False, longActive=False),
        selfdriveState=SimpleNamespace(enabled=False),
        selfdriveStateSP=SimpleNamespace(mads=SimpleNamespace(enabled=False)),
      )
      self.logMonoTime = {s: time.monotonic_ns() for s in self}

    def all_checks(self, services):
      return True

  sm = SubMaster()
  state = SimpleNamespace(CP=None, CP_SP=None, has_longitudinal_control=False, has_icbm=False, is_metric=True,
                          params=params, sm=sm, started=False, ignition=False, engaged=False,
                          is_onroad=lambda: state.started, is_offroad=lambda: not state.started,
                          received_since_started=lambda _: True, update_params=lambda: None)
  assert (gui_app.width, gui_app.height) == (536, 240)
  with patch.object(vehicle, "ui_state", state):
    gui_app.init_window("Mici driver side regression")
    try:
      page = vehicle.VehicleLayoutMici()
      gui_app.push_widget(page)
      toggle = next(w for w in page._scroller.items if isinstance(w, vehicle.DriverSideToggle))
      phases = ("no-vin", "unselected", "left", "right", "locked")
      expected = ("Vehicle unavailable", "Not selected", "Left", "Right", "Right")
      frame = 0
      deadline = time.monotonic() + 90
      key = None
      for rendered, _, _ in gui_app.render():
        if time.monotonic() > deadline:
          raise TimeoutError("Mici driver-side render timed out")
        if not rendered:
          continue
        for service in sm:
          sm.logMonoTime[service] = time.monotonic_ns()
        index, step = divmod(frame, 24)
        if index >= len(phases):
          break
        phase = phases[index]
        if step == 0:
          if phase == "unselected":
            cp = car.CarParams.new_message(carVin="", carFingerprint="test", brand="hyundai")
            raw = cp.to_bytes()
            for name in ("CarParams", "CarParamsCache", "CarParamsPersistent"):
              params.put(name, raw, block=True)
            params.put("CurrentRoute", "01234567--0123456789", block=True)
            params.put_bool("IsOffroad", False, block=True)
            params.put_bool("ControlsReady", True, block=True)
            state.CP = cp
            state.started = state.ignition = True
            key, side = read_side(params)
            assert key and side is None
          elif phase in ("left", "right"):
            assert toggle.enabled
            toggle._handle_mouse_release(None)
            assert read_side(params) == (key, phase == "right")
          elif phase == "locked":
            sm["selfdriveState"].enabled = True
        if step == 2:
          panel = page._scroller.scroll_panel
          panel.set_offset(panel.get_offset() + 4 - toggle.rect.x)
        if step == 20:
          assert toggle.text == multilang.tr("Driver Side" if phase == "no-vin" else "Driver Side\n(this drive)")
          assert toggle.get_value() == multilang.tr(expected[index]), (phase, toggle.get_value())
          assert toggle.enabled == (phase not in ("no-vin", "locked")), phase
          for label in (toggle._label, toggle._sub_label):
            lines = label._cached_wrapped_lines
            assert lines and "".join("".join(lines).split()) == "".join(label.text.split()), (label.text, lines)
            assert label._cached_total_height is not None
            assert label._cached_total_height <= label.rect.height + 2, (label.text, label._cached_total_height, label.rect.height)
          screen = np.asarray(rl.cpu.screen())
          if sys.platform == "darwin" and screen.shape[:2] == (480, 1072):
            # Retina supplies two physical pixels per logical Mici pixel.
            screen = screen[::2, ::2]
          assert screen.shape[:2] == (240, 536) and np.any(screen[..., :3])
          if output:
            from PIL import Image
            Image.fromarray(screen[::-1]).save(output / f"{phase}.png")
          if phase == "locked":
            toggle._handle_mouse_release(None)
            assert read_side(params) == (key, True)
        frame += 1
      assert frame >= len(phases) * 24
    finally:
      gui_app.close()


if __name__ == "__main__":
  assert len(sys.argv) == 4 and sys.argv[1] == "--render"
  from openpilot.common.prefix import OpenpilotPrefix
  with OpenpilotPrefix():
    _render(sys.argv[2], Path(sys.argv[3]) if sys.argv[3] else None)
