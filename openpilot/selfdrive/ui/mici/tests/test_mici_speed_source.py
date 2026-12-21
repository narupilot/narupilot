import time
import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.mici.layouts.settings import vehicle


class FakeSubMaster(dict):
  def __init__(self):
    super().__init__(speedStateSP=SimpleNamespace(platform="TEST", supported=True, active=False, validated=False, observed=True,
                                                  partial=False, ready=False, defaultModel=False),
                     carControl=SimpleNamespace(latActive=False, longActive=False))
    self.alive = {"speedStateSP": True}
    self.valid = {"speedStateSP": True}
    self.logMonoTime = {"speedStateSP": time.monotonic_ns()}
    self.all_checks = Mock(return_value=True)


class TestMiciSpeedSource(unittest.TestCase):
  def setUp(self):
    self.sm = FakeSubMaster()
    self.params = Mock()
    self.params.get.return_value = 1
    self.state = SimpleNamespace(CP=SimpleNamespace(carFingerprint="TEST"), sm=self.sm, params=self.params,
                                 ignition=True, is_onroad=lambda: True, is_offroad=lambda: False,
                                 received_since_started=lambda _: True)
    self.patcher = patch.object(vehicle, "ui_state", self.state)
    self.patcher.start()
    self.addCleanup(self.patcher.stop)
    translate = patch.object(vehicle, "tr", side_effect=lambda text: text)
    translate.start()
    self.addCleanup(translate.stop)

  def test_selected_and_applied_are_separate(self):
    assert "Selected: Instrument Cluster" in vehicle.speed_source_status()
    assert "Applied: Wheel Sensors" in vehicle.speed_source_status()
    self.sm["speedStateSP"].validated = self.sm["speedStateSP"].active = True
    assert "Applied: Instrument Cluster" in vehicle.speed_source_status()

  def test_stale_invalid_or_wrong_vehicle_status_is_unavailable(self):
    for field in ("alive", "valid", "age", "platform", "received"):
      with self.subTest(field=field):
        self.sm.alive["speedStateSP"] = field != "alive"
        self.sm.valid["speedStateSP"] = field != "valid"
        self.sm.logMonoTime["speedStateSP"] = time.monotonic_ns() - (1000000000 if field == "age" else 0)
        self.sm["speedStateSP"].platform = "OTHER" if field == "platform" else "TEST"
        self.state.received_since_started = lambda _, f=field: f != "received"
        self.assertIsNone(vehicle.speed_source_state())
        assert "Speed source status unavailable" in vehicle.speed_source_status()

  def test_interlock_and_unsupported_reversion(self):
    self.sm["speedStateSP"].supported = False
    self.assertTrue(vehicle.speed_source_change_allowed())
    self.params.get.return_value = 0
    self.assertFalse(vehicle.speed_source_change_allowed())
    self.params.get.return_value = 1
    self.sm["carControl"].latActive = True
    self.assertFalse(vehicle.speed_source_change_allowed())
    self.sm["carControl"].latActive = False
    self.sm["carControl"].longActive = True
    self.assertFalse(vehicle.speed_source_change_allowed())
    self.sm["carControl"].longActive = False
    self.sm.all_checks.return_value = False
    self.assertFalse(vehicle.speed_source_change_allowed())

  def test_offroad_uses_platform_support_without_service(self):
    self.state.ignition = False
    self.state.is_onroad = lambda: False
    self.state.is_offroad = lambda: True
    with patch("openpilot.selfdrive.locationd.speed_data.supported", return_value=True) as supported:
      self.assertTrue(vehicle.speed_source_change_allowed())
      assert "Applied: Unavailable" in vehicle.speed_source_status()
      supported.assert_called_with("TEST")

  def test_selection_rechecks_interlock(self):
    control = Mock(_allowed=lambda: False, _refresh=Mock())
    vehicle.SettingMultiChoice._select(control, "Instrument Cluster")
    self.params.put.assert_not_called()

  def test_hud_only_uses_fresh_qualified_observation(self):
    from openpilot.selfdrive.ui.ui_state import UIState
    sm = FakeSubMaster()
    sm['carState'] = SimpleNamespace(vEgo=10.)
    sm.alive['carState'] = sm.valid['carState'] = True
    state = sm['speedStateSP']
    state.validated, state.observed, state.clusterSpeed = True, True, 11.
    ui = Mock(spec=UIState, started=True, sm=sm, CP=SimpleNamespace(carFingerprint='TEST'), received_since_started=lambda _: True)
    assert UIState.display_speed(ui, 10.5) == 10.
    state.active = True
    assert UIState.display_speed(ui, 10.5) == 11.
    for key in ('validated', 'observed', 'active'):
      setattr(state, key, False)
      assert UIState.display_speed(ui, 10.5) == 10.
      setattr(state, key, True)
    state.active = state.validated = False
    state.returnOffset = .2
    assert UIState.display_speed(ui, 10.5) == 10.2
    state.observed = False
    assert UIState.display_speed(ui, 10.5) == 10.
    state.observed = True
    state.returnOffset = float("nan")
    assert UIState.display_speed(ui, 10.5) == 10.
    state.returnOffset = .2
    sm.logMonoTime['speedStateSP'] -= 500000000
    assert UIState.display_speed(ui, 10.5) == 10.5

  def test_ioniq5_selection_with_cached_vehicle_and_inactive_learner(self):
    from opendbc.car.hyundai.values import HyundaiFlags
    self.state.CP = SimpleNamespace(carFingerprint="HYUNDAI_IONIQ_5", flags=int(HyundaiFlags.CANFD), safetyConfigs=[1])
    self.params.get.return_value = 0
    self.state.ignition = False
    self.state.is_offroad = lambda: True
    self.state.is_onroad = lambda: False
    assert vehicle.speed_source_supported() and vehicle.speed_source_change_allowed()
    self.state.CP.flags = 0
    assert not vehicle.speed_source_supported() and not vehicle.speed_source_change_allowed()
    self.state.CP.flags = int(HyundaiFlags.CANFD)
    self.state.ignition = True
    self.state.is_offroad = lambda: False
    self.state.is_onroad = lambda: True
    self.sm["speedStateSP"].platform = self.state.CP.carFingerprint
    self.params.get.return_value = 1
    self.sm.logMonoTime["speedStateSP"] = time.monotonic_ns()
    assert vehicle.speed_source_change_allowed()
    assert "Applied: Wheel Sensors" in vehicle.speed_source_status()
    self.sm["carControl"].longActive = True
    assert not vehicle.speed_source_change_allowed()

  def test_original_mici_hud_never_draws_an_extra_speed(self):
    from openpilot.selfdrive.ui.mici.onroad import hud_renderer
    assert hud_renderer.FONT_SIZES.current_speed == 176 and hud_renderer.FONT_SIZES.speed_unit == 66
    for cruise in (False, True):
      hud = Mock(is_cruise_set=cruise)
      hud_renderer.HudRenderer._render(hud, Mock())
      hud._draw_current_speed.assert_not_called()
      assert hud._draw_set_speed.called == cruise
      hud._draw_model_source.assert_called_once()

  def test_live_labels_keep_numeric_preference_and_interlock(self):
    state = self.sm["speedStateSP"]
    self.params.get.return_value = 0
    with patch.object(vehicle.gui_app, "texture", return_value=Mock(width=64, height=64)), patch.object(vehicle.gui_app, "font", return_value=Mock()):
      widget = vehicle.SettingMultiChoice("Speed Source", vehicle.SPEED_SOURCE_PARAM, vehicle.speed_source_choices(),
                                         vehicle.speed_source_change_allowed,
                                         option_allowed=lambda value: value == 0 or vehicle.speed_source_supported())
      assert widget.get_value() == "Wheel Sensors"
      widget._select("Instrument Cluster (Learning)")
      self.params.put.assert_called_once_with("SpeedSource", 1, block=True)
      self.params.get.return_value = 1
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Learning)"
      state.partial = True
      state.observed = False
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Partial)"
      state.ready = True
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Ready)"
      state.defaultModel = True
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Default)"
      assert "Applied: Wheel Sensors" in vehicle.speed_source_status()
      state.validated = state.observed = state.active = True
      assert "Applied: Instrument Cluster" in vehicle.speed_source_status()
      state.observed = False
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Default)"
      assert "Applied: Wheel Sensors" in vehicle.speed_source_status()
      state.ready = state.partial = state.defaultModel = False
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Learning)"
      self.sm.valid["speedStateSP"] = False
      widget._refresh()
      assert widget.get_value() == "Instrument Cluster (Unavailable)"
      self.sm["carControl"].latActive = True
      widget._select("Wheel Sensors")
      self.params.put.assert_called_once()

  def test_default_availability_is_separate_from_applied_and_preference(self):
    state = self.sm["speedStateSP"]
    state.defaultModel = True
    state.ready = True
    self.params.get.return_value = 1
    assert vehicle.speed_source_choices()[1][0] == "Instrument Cluster (Default)"
    assert "Applied: Wheel Sensors" in vehicle.speed_source_status()
    state.active = state.validated = True
    assert "Applied: Instrument Cluster" in vehicle.speed_source_status()
    state.observed = False
    assert "Applied: Wheel Sensors" in vehicle.speed_source_status()
    state.supported = False
    assert vehicle.speed_source_choices()[1][0] == "Instrument Cluster (Unavailable)"
    state.supported = True
    self.sm.valid["speedStateSP"] = False
    assert vehicle.speed_source_choices()[1][0] == "Instrument Cluster (Unavailable)"
    self.params.put.assert_not_called()

  def test_default_and_cluster_preference_survive_manager_restart(self):
    import tempfile
    from openpilot.common.params import Params, ParamKeyFlag
    with tempfile.TemporaryDirectory() as directory:
      params = Params(directory)
      key = vehicle.SPEED_SOURCE_PARAM
      assert params.get(key, return_default=True) == 0
      params.put(key, 1, block=True)
      reopened = Params(directory)
      reopened.clear_all(ParamKeyFlag.CLEAR_ON_MANAGER_START | ParamKeyFlag.CLEAR_ON_IGNITION_ON)
      assert reopened.get(key, return_default=True) == 1


class TestSpeedLanguage(unittest.TestCase):
  def test_speed_catalog_and_language_restart(self):
    import tempfile
    with tempfile.TemporaryDirectory() as tmp_path:
      check_speed_catalog_and_language_restart(tmp_path)


def check_speed_catalog_and_language_restart(tmp_path):
  from pathlib import Path
  from openpilot.common.params import Params
  from openpilot.selfdrive.ui.translations.potools import extract_strings, parse_po
  from openpilot.system.ui.lib.multilang import Multilang, TRANSLATIONS_DIR

  src = Path(vehicle.__file__)
  messages = {entry.msgid for entry in extract_strings([src.name], str(src.parent))}
  catalog = Path(str(TRANSLATIONS_DIR))
  expected = {
    "Speed Source": "속도 소스", "Wheel Sensors": "휠 센서", "Instrument Cluster": "계기판",
    "Instrument Cluster (Default)": "계기판 (기본)", "Instrument Cluster (Learning)": "계기판 (학습 중)", "Instrument Cluster (Partial)": "계기판 (부분 적용)",
    "Instrument Cluster (Ready)": "계기판 (준비됨)", "Instrument Cluster (Unavailable)": "계기판 (확인 불가)",
    "Selected: {}\nApplied: {}": "선택: {}\n적용: {}", "Unavailable": "확인 불가",
    "Start vehicle to identify": "차량 시동 후 확인", "Vehicle not supported": "지원하지 않는 차량",
    "Speed source status unavailable": "속도 소스 상태 확인 불가", "Disengage control to change": "제어 해제 후 변경 가능",
    "scroll for details": "밀어서 세부 내용 보기",
    "Choose wheel sensors or the instrument cluster. Disengage control to change.":
      "휠 센서 또는 계기판을 선택합니다. 제어 해제 후 변경할 수 있습니다.",
  }
  assert expected.keys() <= messages
  for name in ("app.pot", "app_ko.po"):
    ids = [entry.msgid for entry in parse_po(catalog/name)[1]]
    assert all(ids.count(key) == 1 for key in expected)
  params = Params(str(tmp_path))
  params.put(vehicle.SPEED_SOURCE_PARAM, 1, block=True)
  sm = FakeSubMaster()
  ui = SimpleNamespace(CP=SimpleNamespace(carFingerprint="TEST"), sm=sm, params=params, ignition=True,
                       is_onroad=lambda: True, received_since_started=lambda _: True)
  with (patch("openpilot.system.ui.lib.multilang.Params", side_effect=lambda: Params(str(tmp_path))),
        patch.object(vehicle, "ui_state", ui), patch.object(vehicle.gui_app, "texture", return_value=Mock(width=64, height=64)),
        patch.object(vehicle.gui_app, "font", return_value=Mock()), patch.object(vehicle.gui_app, "push_widget"),
        patch("openpilot.selfdrive.ui.mici.widgets.dialog.SettingDescriptionDialog") as dialog):
    lang = Multilang()
    lang.change_language("en")
    with patch.object(vehicle, "tr", lang.tr):
      widget = vehicle.SettingMultiChoice("Speed Source", vehicle.SPEED_SOURCE_PARAM, vehicle.speed_source_choices())
      for code in ("ko", "en", "ko"):
        lang.change_language(code)
        restarted = Multilang()
        restarted.setup()
        assert restarted.language == code and restarted.requires_font_fallback() == (code == "ko")
        for key, translated in expected.items():
          assert restarted.tr(key) == lang.tr(key) == (translated if code == "ko" else key)
        sm.logMonoTime["speedStateSP"] = time.monotonic_ns()
        widget._refresh()
        assert widget.text == lang.tr("Speed Source")
        assert widget.get_value() == lang.tr("Instrument Cluster (Learning)")
        assert vehicle.speed_source_status() == lang.tr("Selected: {}\nApplied: {}").format(
          lang.tr("Instrument Cluster"), lang.tr("Wheel Sensors"))
        assert widget._long_press_callback is not None
        widget._long_press_callback()
        title, description = dialog.call_args.args
        assert title == widget.text and description == lang.tr("Choose wheel sensors or the instrument cluster. Disengage control to change.")
        assert dialog.call_args.kwargs["hint"] == lang.tr("scroll for details")
        assert params.get(vehicle.SPEED_SOURCE_PARAM) == 1
