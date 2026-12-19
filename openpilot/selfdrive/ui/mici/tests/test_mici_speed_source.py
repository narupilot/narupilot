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
