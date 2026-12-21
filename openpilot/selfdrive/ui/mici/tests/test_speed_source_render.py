"""Render the real Mici speed settings in an isolated Linux subprocess."""
from __future__ import annotations

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from types import SimpleNamespace


def _run_render(language: str):
  if sys.platform != "linux":
    raise unittest.SkipTest("Linux headless raylib is required")
  root = Path(__file__).resolve().parents[5]
  with tempfile.TemporaryDirectory(prefix="mici-speed-render-") as tmp:
    env = os.environ.copy()
    env.update(HOME=tmp, PARAMS_ROOT=tmp + "/params", COMMA_CACHE=tmp + "/cache",
               LOG_ROOT=tmp + "/logs", XDG_CACHE_HOME=tmp + "/xdg-cache",
               RAYLIB_BACKEND="headless", OFFSCREEN="1", SCALE="1", BIG="0",
               PYTHONDONTWRITEBYTECODE="1")
    env["PYTHONPATH"] = os.pathsep.join(filter(None, (str(root), str(root / "opendbc_repo"), env.get("PYTHONPATH"))))
    capture = env.get("NARUPILOT_SPEED_UI_CAPTURE_DIR")
    output = Path(capture).resolve() / language if capture else None
    if output:
      output.mkdir(parents=True, exist_ok=True)
    result = subprocess.run([sys.executable, str(Path(__file__).resolve()), "--render", language,
                             str(output) if output else ""], cwd=root, env=env,
                            capture_output=True, text=True, timeout=120)
    assert result.returncode == 0, result.stdout + "\n" + result.stderr


class TestSpeedSourceRender(unittest.TestCase):
  def test_english(self):
    _run_render("en")

  def test_korean(self):
    _run_render("ko")


def _render(language: str, output: Path | None):
  import numpy as np
  import raylib_nb as rl
  import time
  from opendbc.car import structs
  from opendbc.car.hyundai.values import HyundaiFlags
  from openpilot.selfdrive.locationd.speed_data import observation_platform, supported
  from openpilot.selfdrive.ui.mici.layouts.settings import vehicle
  from openpilot.system.ui.lib.application import gui_app
  from openpilot.system.ui.lib.multilang import multilang

  multilang.change_language(language)
  assert multilang.language == language
  messages = ("Speed Source", "Wheel Sensors", "Instrument Cluster", "Instrument Cluster (Learning)",
              "Instrument Cluster (Default)", "Instrument Cluster (Partial)", "Instrument Cluster (Ready)", "Instrument Cluster (Unavailable)",
              "Selected: {}\nApplied: {}", "Choose wheel sensors or the instrument cluster. Disengage control to change.")
  if language == "ko":
    for msg in messages:
      assert multilang.tr(msg) != msg, f"Missing Korean translation: {msg!r}"

  class Params:
    def __init__(self):
      self.values = {vehicle.SPEED_SOURCE_PARAM: 0}

    def get(self, key, return_default=False):
      return self.values.get(key, 0 if return_default else None)

    def put(self, key, value, block=False):
      self.values[key] = value

    def remove(self, key):
      self.values.pop(key, None)

    def get_bool(self, key):
      return bool(self.values.get(key, False))

  class SubMaster(dict):
    def __init__(self):
      super().__init__(
        speedStateSP=SimpleNamespace(platform="HYUNDAI_IONIQ_5", supported=True, active=False,
                                     validated=False, observed=False, partial=False, ready=False, defaultModel=False),
        carControl=SimpleNamespace(latActive=False, longActive=False),
      )
      self.alive = {"speedStateSP": True}
      self.valid = {"speedStateSP": True}
      self.logMonoTime = {"speedStateSP": time.monotonic_ns()}

    def all_checks(self, services):
      return True

  params, sm = Params(), SubMaster()
  cp = SimpleNamespace(carFingerprint="HYUNDAI_IONIQ_5", brand="hyundai", pcmCruise=False, maxLateralAccel=3.,
                       flags=int(HyundaiFlags.CANFD | HyundaiFlags.CANFD_ALT_BUTTONS),
                       safetyConfigs=[SimpleNamespace(safetyModel=structs.CarParams.SafetyModel.hyundaiCanfd)])
  assert supported(observation_platform(cp)), "Ioniq 5 must be supported"
  state = SimpleNamespace(CP=cp, CP_SP=None, started=False, ignition=False, engaged=False, params=params, sm=sm,
                          is_onroad=lambda: state.started, is_offroad=lambda: not state.started,
                          received_since_started=lambda _: True, has_longitudinal_control=False,
                          has_icbm=False, is_metric=True, update_params=lambda: None)
  from unittest.mock import patch
  patch.object(vehicle, "ui_state", state).start()
  assert (gui_app.width, gui_app.height) == (536, 240)
  gui_app.init_window("Mici speed source regression")

  def glyph(char):
    from openpilot.system.ui.lib.application import FontWeight
    rl.clear_background(rl.BLACK)
    rl.draw_text_ex(gui_app.font(FontWeight.BOLD), char, rl.Vector2(5, 5), 36, 0, rl.WHITE)
    return rl.cpu.screen()[:,:,:3].copy()

  def check_label(label):
    lines = label._cached_wrapped_lines
    assert lines and "".join("".join(lines).split()) == "".join(label.text.split()), (label.text, lines)
    assert label._cached_total_height <= label.rect.height + 2, (label.text, label._cached_total_height, label.rect.height)

  try:
    if language == "ko":
      missing = glyph("?")
      for char in "또센태판휠부분적용기본":
        pixels = glyph(char)
        assert np.any(pixels) and not np.array_equal(pixels, missing), char
    page = vehicle.CruiseLayoutMici()
    gui_app.push_widget(page)
    source = next(w for w in page._scroller.items if getattr(w, "_key", None) == vehicle.SPEED_SOURCE_PARAM)
    assert isinstance(source, vehicle.SettingMultiChoice)
    notice = page._speed_source_notice
    phases = ("offroad", "learning", "partial", "ready", "default", "applied", "disengage", "unavailable", "unsupported", "wheel")
    frame = 0
    deadline = time.monotonic() + 90
    for rendered, _, _ in gui_app.render():
      if time.monotonic() > deadline:
        raise TimeoutError("Mici render timed out")
      if not rendered:
        continue
      sm.logMonoTime["speedStateSP"] = time.monotonic_ns()
      phase_index, step = divmod(frame, 24)
      if phase_index >= len(phases):
        break
      phase = phases[phase_index]
      button = phase not in ("applied", "disengage", "unsupported")
      if step == 2:
        target = source if button else notice
        panel = page._scroller.scroll_panel
        panel.set_offset(panel.get_offset() + 4 - target.rect.x)
      if step == 20:
        cluster = sm["speedStateSP"]
        if button:
          check_label(source._label)
          check_label(source._sub_label)
          assert source.text == multilang.tr("Speed Source")
          expected = "Wheel Sensors" if phase in ("offroad", "wheel") else f"Instrument Cluster ({phase.title()})"
          assert source.get_value() == multilang.tr(expected)
        else:
          check_label(notice._sub_label)
          assert notice.get_value() == vehicle.speed_source_status()
          if phase == "disengage":
            assert multilang.tr("Disengage control to change") in notice.get_value()
          elif phase == "unsupported":
            assert multilang.tr("Vehicle not supported") in notice.get_value()
        screen = np.asarray(rl.cpu.screen())
        assert screen.shape[:2] == (240, 536) and np.any(screen[..., :3])
        if output:
          from PIL import Image
          Image.fromarray(screen[::-1]).save(output / f"{phase}.png")
        if phase == "offroad":
          source._select(source._options[1])
          assert params.get(vehicle.SPEED_SOURCE_PARAM) == 1
          state.started = state.ignition = True
        elif phase == "learning":
          cluster.partial = True
        elif phase == "partial":
          cluster.partial, cluster.ready = False, True
        elif phase == "ready":
          cluster.defaultModel = True
        elif phase == "default":
          cluster.validated = cluster.observed = cluster.active = True
        elif phase == "applied":
          sm["carControl"].latActive = True
        elif phase == "disengage":
          sm["carControl"].latActive = False
          cluster.supported = cluster.active = cluster.ready = cluster.defaultModel = False
        elif phase == "unsupported":
          source._select(source._options[0])
          assert params.get(vehicle.SPEED_SOURCE_PARAM) == 0
          cluster.supported = True
      frame += 1
    assert frame >= len(phases) * 24
  finally:
    gui_app.close()


if __name__ == "__main__":
  assert len(sys.argv) == 4 and sys.argv[1] == "--render"
  from openpilot.common.prefix import OpenpilotPrefix
  with OpenpilotPrefix():
    _render(sys.argv[2], Path(sys.argv[3]) if sys.argv[3] else None)
