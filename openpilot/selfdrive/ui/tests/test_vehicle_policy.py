from types import SimpleNamespace
from unittest import TestCase
from unittest.mock import Mock, patch

from opendbc.car.structs import car

from openpilot.selfdrive.ui.mici.layouts.settings import vehicle_policy as policy


def make_state(*, brand="toyota", longitudinal=True, icbm=False, pcm=False, release=False,
               offroad=True, ignition=False, engaged=False, torque=True, cp=True, cp_sp=True):
  params = SimpleNamespace(brand=brand, pcmCruise=pcm,
                           steerControlType=car.CarParams.SteerControlType.torque if torque
                           else car.CarParams.SteerControlType.angle, flags=0) if cp else None
  sp = SimpleNamespace(intelligentCruiseButtonManagementAvailable=True, flags=0) if cp_sp else None
  return SimpleNamespace(CP=params, CP_SP=sp, has_longitudinal_control=longitudinal, has_icbm=icbm,
                         is_sp_release=release, ignition=ignition, engaged=engaged, is_offroad=lambda: offroad)


class TestVehiclePolicy(TestCase):
  def test_offroad_interlocks(self):
    for offroad, ignition, engaged, expected in [
      (True, False, False, True), (False, False, False, False),
      (True, True, False, True), (True, False, True, True), (False, True, True, False),
    ]:
      assert policy.offroad(make_state(offroad=offroad, ignition=ignition, engaged=engaged)) is expected

  def test_assist_capabilities(self):
    for brand, longitudinal, icbm, release, expected in [
      ("toyota", True, False, False, True), ("toyota", False, True, False, True),
      ("toyota", False, False, False, False), ("rivian", True, False, False, False),
      ("tesla", True, False, True, False), ("tesla", True, False, False, True),
    ]:
      state = make_state(brand=brand, longitudinal=longitudinal, icbm=icbm, release=release)
      assert policy.assist_allowed(state) is expected

  def test_missing_car_or_sp_never_grants_cruise(self):
    for state in (make_state(cp=False), make_state(cp_sp=False)):
      assert not policy.has_cruise_control(state)
      assert not policy.custom_acc_allowed(state)
      assert not policy.assist_allowed(state)
      assert not policy.icbm_allowed(state)

  def test_cruise_modes(self):
    assert policy.custom_acc_allowed(make_state())
    assert not policy.custom_acc_allowed(make_state(pcm=True))
    assert policy.custom_acc_allowed(make_state(longitudinal=False, icbm=True, pcm=True))
    assert policy.initial_speed_allowed(make_state())
    assert not policy.initial_speed_allowed(make_state(pcm=True))
    assert not policy.initial_speed_allowed(make_state(longitudinal=False, icbm=True))
    assert policy.icbm_allowed(make_state(longitudinal=False))
    assert not policy.icbm_allowed(make_state())

  def test_torque_values(self):
    for offroad, custom, override, torque, expected in [
      (True, True, False, True, True), (False, True, True, True, True),
      (False, True, False, True, False), (False, False, True, True, False),
      (True, True, True, False, False),
    ]:
      state = make_state(offroad=offroad, torque=torque)
      assert policy.torque_values_allowed(state, custom, override) is expected

  def test_bsm_requires_supported_vehicle_and_non_nudge_timer(self):
    assert not policy.bsm_delay_allowed(make_state(), 1)
    state = make_state(brand="tesla")
    assert not policy.bsm_delay_allowed(state, -1)
    assert not policy.bsm_delay_allowed(state, 0)
    assert policy.bsm_delay_allowed(state, 1)
    assert not policy.bsm_delay_allowed(make_state(cp=False), 1)

  def test_picker_rechecks_permission_and_unit_after_push(self):
    for enabled, unit, expected in [(False, "%", []), (True, " mph", []), (True, "%", [3])]:
      from openpilot.selfdrive.ui.mici.layouts.settings import vehicle

      writes, dialogs = [], []
      state = SimpleNamespace(allowed=True, unit="%")
      control = Mock(_key="SpeedLimitValueOffset", _low=-30, _high=30, _step=1, _scale=1,
                     _allowed=lambda state=state: state.allowed, _suffix=lambda state=state: state.unit, _number=lambda: 1,
                     _refresh=lambda: None, text="offset")
      params = SimpleNamespace(put=lambda key, value, block, writes=writes: writes.append(value))
      self.enterContext(patch.object(vehicle, "ui_state", SimpleNamespace(params=params)))
      self.enterContext(patch.object(vehicle, "gui_app", SimpleNamespace(push_widget=dialogs.append)))
      self.enterContext(patch.object(vehicle, "InitialCruiseSpeedPicker", lambda callback, **opts: opts))
      vehicle.SettingRange._open(control)
      dialog, = dialogs
      values, index = dialog["options"]()
      assert values[index] == 1
      state.allowed, state.unit = enabled, unit
      assert dialog["allowed"]() == bool(expected)
      dialog["save"](3)
      assert writes == expected

  def test_initial_speed_dialog_tracks_capability_and_original_unit(self):
    from openpilot.selfdrive.ui.mici.layouts.settings import initial_cruise_speed as speed

    state = make_state()
    state.is_metric = False
    dialogs = []
    self.enterContext(patch.object(speed, "ui_state", state))
    self.enterContext(patch.object(speed, "gui_app", SimpleNamespace(push_widget=dialogs.append)))
    self.enterContext(patch.object(speed, "InitialCruiseSpeedPicker", lambda callback, allowed: allowed))
    speed.InitialCruiseSpeedButton._open(Mock())
    allowed, = dialogs
    assert allowed()
    state.is_metric = True
    assert not allowed()
    state.is_metric = False
    state.CP.pcmCruise = True
    assert not allowed()
