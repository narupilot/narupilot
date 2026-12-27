from types import SimpleNamespace

from opendbc.car.structs import car
from openpilot.selfdrive.ui.mici.layouts.settings import vehicle_policy as policy


def state(**kwargs):
  values = {"CP": None, "CP_SP": None, "has_longitudinal_control": False, "has_icbm": False,
                "is_sp_release": False, "is_offroad": lambda: True}
  values.update(kwargs)
  return SimpleNamespace(**values)


def cp(**kwargs):
  values = {"brand": "toyota", "pcmCruise": False, "steerControlType": car.CarParams.SteerControlType.torque}
  values.update(kwargs)
  return SimpleNamespace(**values)


def test_cruise_capability_and_assist_restrictions():
  sp = SimpleNamespace(intelligentCruiseButtonManagementAvailable=True)
  s = state(CP=cp(), CP_SP=sp)
  assert not policy.has_cruise_control(s)
  assert policy.icbm_allowed(s)
  s.has_icbm = True
  assert policy.custom_acc_allowed(s)
  assert policy.assist_allowed(s)
  s.CP.brand = "rivian"
  assert not policy.assist_allowed(s)
  s.CP.brand = "tesla"
  s.is_sp_release = True
  assert not policy.assist_allowed(s)
  s.is_sp_release = False
  assert policy.assist_allowed(s)


def test_pcm_cruise_and_torque_restrictions():
  s = state(CP=cp(pcmCruise=True), CP_SP=SimpleNamespace(), has_longitudinal_control=True)
  assert not policy.custom_acc_allowed(s)
  assert not policy.initial_speed_allowed(s)
  assert policy.torque_allowed(s)
  s.is_offroad = lambda: False
  assert not policy.torque_values_allowed(s, True, False)
  assert policy.torque_values_allowed(s, True, True)
  assert not policy.torque_values_allowed(s, False, True)
  s.CP.steerControlType = car.CarParams.SteerControlType.angle
  assert not policy.torque_values_allowed(s, True, True)


def test_bsm_delay_for_nudgeless_and_timed_lane_changes(monkeypatch):
  monkeypatch.setattr(policy, "has_bsm", lambda cp, sp: True)
  s = state(CP=cp())
  assert not policy.bsm_delay_allowed(s, 0)
  assert policy.bsm_delay_allowed(s, 1)
  assert policy.bsm_delay_allowed(s, 2)
