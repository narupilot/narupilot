import time
import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.mici.layouts.settings import vehicle


class FakeSubMaster(dict):
  def __init__(self):
    super().__init__(speedStateSP=SimpleNamespace(platform="TEST", supported=True, active=False),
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
    self.sm["speedStateSP"].active = True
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

  def test_ioniq5_hud_yields_to_alerts_navigation_and_set_speed(self):
    from opendbc.car.hyundai.values import HyundaiFlags
    from openpilot.selfdrive.ui.mici.onroad import hud_renderer
    ui = self.state
    ui.CP = SimpleNamespace(carFingerprint="HYUNDAI_IONIQ_5", flags=int(HyundaiFlags.CANFD), safetyConfigs=[1])
    ui.hide_v_ego_ui = ui.navigation_enabled = False
    ui.nav_destination_set = True
    hud = Mock(_can_draw_top_icons=True, is_cruise_set=False)
    with patch.object(hud_renderer, "ui_state", ui):
      for visible, hide, nav, temporary in ((True, False, False, False), (False, False, False, False),
                                           (True, True, False, False), (True, False, True, False), (True, False, False, True)):
        hud._can_draw_top_icons, hud.is_cruise_set = visible, temporary
        ui.hide_v_ego_ui, ui.navigation_enabled = hide, nav
        hud._draw_current_speed.reset_mock()
        hud_renderer.HudRenderer._render(hud, Mock())
        assert hud._draw_current_speed.called == (visible and not (hide or nav or temporary))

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
