from types import SimpleNamespace

from openpilot.sunnypilot.selfdrive.car.narupilot_steering_angle import (
  ALIGNMENT_SAMPLES, EngagementMdpsSelector, MdpsAngleSelector, publish_steering_state, read_mdps_angle,
)
from opendbc.car import Bus
from opendbc.car.structs import car


def state(angle=0.0, rate=0.0, **overrides):
  values = {"steeringAngleDeg": angle, "steeringRateDeg": rate, "canValid": True,
            "steerFaultTemporary": False, "steerFaultPermanent": False,
            "standstill": True, "steeringPressed": False}
  values.update(overrides)
  return SimpleNamespace(**values)


def prime_selector(selector, angle=-12.3, sas=float("nan"), sas_rate=float("nan")):
  result = None
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    result = selector.update(angle, i * 10_000_000, state(sas, sas_rate), False)
  return result


def test_mdps_selection_uses_absolute_native_angle_and_ignores_sas_values():
  selector = MdpsAngleSelector(True)
  selected = prime_selector(selector)
  assert selected == -12.3
  assert selector.rate == 0.0

  # A nonsensical SAS value and rate must not offset or veto MDPS feedback.
  selected = selector.update(-11.8, (ALIGNMENT_SAMPLES + 1) * 10_000_000,
                             state(float("nan"), float("nan")), True)
  assert selected == -11.8
  assert abs(selector.rate - 50.0) < 1e-6
  selected = selector.update(-12.0, (ALIGNMENT_SAMPLES + 2) * 10_000_000,
                             state(500.0, -500.0), True)
  assert selected == -12.0
  assert abs(selector.rate - (-20.0)) < 1e-6


def test_mdps_requires_fifty_stable_stationary_samples():
  selector = MdpsAngleSelector(True)
  for i in range(1, ALIGNMENT_SAMPLES):
    assert selector.update(4.25, i * 10_000_000, state(100.0), False) is None
  assert selector.update(4.25, ALIGNMENT_SAMPLES * 10_000_000, state(-100.0), False) == 4.25

  unstable = MdpsAngleSelector(True)
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    angle = 1.0 if i % 2 else 1.6
    assert unstable.update(angle, i * 10_000_000, state(), False) is None

  within_spread = MdpsAngleSelector(True)
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    angle = 4.0 if i % 2 else 4.4
    selected = within_spread.update(angle, i * 10_000_000, state(), False)
  # Even within the spread, rapid motion is not a stationary wheel.
  assert selected is None

  moving = MdpsAngleSelector(True)
  assert moving.update(0.0, 10_000_000, state(standstill=False), False) is None
  for i in range(2, ALIGNMENT_SAMPLES + 2):
    assert moving.update(0.0, i * 10_000_000, state(), False) is None


def test_mdps_derivative_uses_signed_native_angle_difference():
  selector = MdpsAngleSelector(True)
  prime_selector(selector, angle=0.0, sas=0.0, sas_rate=0.0)
  stamp = ALIGNMENT_SAMPLES * 10_000_000
  assert selector.update(0.4, stamp + 10_000_000, state(), True) == 0.4
  assert abs(selector.rate - 40.0) < 1e-6
  assert selector.update(-0.1, stamp + 20_000_000, state(), True) == -0.1
  assert abs(selector.rate - (-50.0)) < 1e-6


def test_mdps_rejects_nonfinite_values_and_bad_source_state():
  for bad_angle in (float("nan"), float("inf"), float("-inf")):
    selector = MdpsAngleSelector(True)
    for i in range(1, ALIGNMENT_SAMPLES):
      selector.update(0.0, i * 10_000_000, state(), False)
    assert selector.update(bad_angle, ALIGNMENT_SAMPLES * 10_000_000, state(), False) is None

  for bad_state in (state(canValid=False), state(steerFaultTemporary=True),
                    state(steerFaultPermanent=True)):
    selector = MdpsAngleSelector(True)
    assert prime_selector(selector, angle=1.0) == 1.0
    assert selector.update(1.0, (ALIGNMENT_SAMPLES + 1) * 10_000_000,
                           bad_state, True) is None
    assert selector.feedback_fault


def test_mdps_rejects_repeated_or_discontinuous_timestamps_and_excessive_rate():
  # Reusing a timestamp with a changed measurement is inconsistent feedback.
  repeated = MdpsAngleSelector(True)
  prime_selector(repeated, angle=2.0)
  stamp = ALIGNMENT_SAMPLES * 10_000_000
  assert repeated.update(2.5, stamp, state(), True) is None
  assert repeated.feedback_fault

  # An exact duplicate is ignored without changing the derivative baseline.
  duplicate = MdpsAngleSelector(True)
  prime_selector(duplicate, angle=2.0)
  assert duplicate.update(2.0, stamp, state(), True) == 2.0
  assert duplicate.rate == 0.0
  assert duplicate.update(2.1, stamp + 10_000_000, state(), True) == 2.1
  assert abs(duplicate.rate - 10.0) < 1e-6

  # A timestamp gap beyond the accepted sample interval breaks continuity.
  discontinuous = MdpsAngleSelector(True)
  prime_selector(discontinuous, angle=2.0)
  assert discontinuous.update(2.0, stamp + 60_000_000, state(), True) is None
  assert discontinuous.feedback_fault

  # 10.17 degrees in 10 ms is greater than the 1016 deg/s limit.
  fast = MdpsAngleSelector(True)
  prime_selector(fast, angle=0.0)
  assert fast.update(10.17, stamp + 10_000_000, state(), True) is None
  assert fast.feedback_fault


def test_mdps_parser_rejects_sentinels_nonfinite_and_stale_samples():
  signal = "MDPS_EstStrAnglVal"
  parser = SimpleNamespace(ts_nanos={"MDPS": {signal: 100_000_000}},
                           vl={"MDPS": {signal: -12.3}})
  interface = SimpleNamespace(can_parsers={Bus.pt: parser})
  assert read_mdps_angle(interface, 120_000_000) == (-12.3, 100_000_000)
  assert read_mdps_angle(interface, 200_000_000) == (None, 0)
  for bad in (3276.6, 3276.7, float("nan"), float("inf"), float("-inf")):
    parser.vl["MDPS"][signal] = bad
    assert read_mdps_angle(interface, 120_000_000) == (None, 0)


def test_engagement_never_changes_source_while_active_or_control_unknown():
  for lat_active, control_known in ((True, True), (False, False)):
    selector = EngagementMdpsSelector()
    for i in range(1, ALIGNMENT_SAMPLES + 1):
      assert selector.update(3.0, i * 10_000_000, state(), lat_active,
                             control_known, True) is None
    assert not selector.selected
    assert not selector.ever_selected

  # A background candidate prepared while inactive cannot be committed after
  # control becomes active or unknown.
  selector = EngagementMdpsSelector()
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    result = selector.update(3.0, i * 10_000_000, state(), False, True, False)
  assert result is None
  stamp = (ALIGNMENT_SAMPLES + 1) * 10_000_000
  assert selector.update(3.0, stamp, state(), True, True, True) is None
  assert not selector.selected
  assert selector.update(3.0, stamp + 10_000_000, state(), False, False, True) is None
  assert not selector.selected


def test_sas_default_and_no_late_activation():
  assert MdpsAngleSelector(False).update(0.0, 10_000_000, state(), False) is None
  selector = MdpsAngleSelector(True)
  assert selector.update(0.0, 10_000_000, state(), True) is None
  for i in range(2, ALIGNMENT_SAMPLES + 2):
    assert selector.update(0.0, i * 10_000_000, state(), False) is None


def test_no_activation_after_moving_without_mdps():
  selector = MdpsAngleSelector(True)
  moving = state(standstill=False)
  assert selector.update(None, 0, moving, False) is None
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(0.0, i * 10_000_000, state(), False) is None


def test_engagement_switch_while_moving_after_stationary_qualification():
  selector = EngagementMdpsSelector()
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(0.4, i * 10_000_000, state(), False, True, False) is None
  moving = state(standstill=False)
  stamp = (ALIGNMENT_SAMPLES + 1) * 10_000_000
  # Active and unknown control states cannot commit the warmed MDPS source.
  assert selector.update(0.4, stamp, moving, True, True, True) is None
  assert selector.update(0.4, stamp + 10_000_000, moving, False, False, True) is None
  assert not selector.selected
  assert selector.update(0.4, stamp + 20_000_000, moving, False, True, True) == 0.4
  assert selector.selected and selector.ever_selected
  # Once selected, MDPS remains selected while lateral control is active.
  assert selector.update(0.4, stamp + 30_000_000, moving, True, True, False) == 0.4
  assert selector.selected


def test_engagement_switch_requires_stationary_qualification():
  selector = EngagementMdpsSelector()
  moving = state(standstill=False)
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(0.4, i * 10_000_000, moving, False, True, True) is None
  for i in range(ALIGNMENT_SAMPLES + 1, 2 * ALIGNMENT_SAMPLES + 1):
    aligned = selector.update(0.4, i * 10_000_000, state(), False, True, True)
  assert aligned == 0.4
  assert selector.selected
  stamp = 2 * ALIGNMENT_SAMPLES * 10_000_000
  assert selector.update(None, 0, moving, True, True, False) is None
  assert selector.feedback_fault
  assert selector.update(0.4, stamp + 10_000_000, moving, False, True, True) is None
  assert selector.feedback_fault


def test_active_mdps_failure_latches_until_known_inactive_sas_request():
  raw = car.CarState.new_message(steeringAngleDeg=1.25, steeringRateDeg=-2.0)
  selector = EngagementMdpsSelector()
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    result = selector.update(0.0, i * 10_000_000, state(), False, True, True)
  assert result == 0.0
  assert selector.selected

  stamp = (ALIGNMENT_SAMPLES + 1) * 10_000_000
  assert selector.update(None, 0, state(), True, True, True) is None
  assert selector.feedback_fault
  failed_state = publish_steering_state(raw, None, 0.0, selector.feedback_fault)
  assert failed_state.steerFaultTemporary
  assert failed_state.steeringAngleDeg == raw.steeringAngleDeg
  assert failed_state.steeringRateDeg == raw.steeringRateDeg
  assert selector.update(0.0, stamp, state(), False, False, True) is None
  assert selector.feedback_fault
  assert selector.update(0.0, stamp + 10_000_000, state(), False, True, True) is None
  assert selector.feedback_fault

  # Confirmed inactive SAS restores native feedback. MDPS stays locked for the route.
  assert selector.update(0.0, stamp + 20_000_000, state(), False, True, False) is None
  assert not selector.feedback_fault
  assert not selector.selected
  assert publish_steering_state(raw, None, 0.0, selector.feedback_fault) is raw
  assert selector.update(0.0, stamp + 30_000_000, state(), False, True, True) is None
  assert selector.update(0.0, stamp + 40_000_000, state(), False, True, True) is None
  assert not selector.selected


def test_published_state_preserves_raw_sas_identity_and_fault_inputs():
  clean = car.CarState.new_message(steeringAngleDeg=-2.0, steeringRateDeg=1.5)
  clean_output = publish_steering_state(clean, -2.5, -1.0, False)
  assert clean_output.steeringAngleDeg == -2.5
  assert clean_output.steeringRateDeg == -1.0
  assert clean.steeringAngleDeg == -2.0
  assert clean.steeringRateDeg == 1.5
  assert not clean.steerFaultTemporary and not clean.steerFaultPermanent

  raw = car.CarState.new_message(steeringAngleDeg=12.0, steeringRateDeg=3.0,
                                 steerFaultTemporary=True, steerFaultPermanent=True)
  assert publish_steering_state(raw, None, 0.0, False) is raw

  output = publish_steering_state(raw, -12.5, -4.0, False)
  assert output.steeringAngleDeg == -12.5
  assert output.steeringRateDeg == -4.0
  assert output.steerFaultTemporary and output.steerFaultPermanent
  assert raw.steeringAngleDeg == 12.0
  assert raw.steeringRateDeg == 3.0

  failed = publish_steering_state(raw, None, 0.0, True)
  assert failed.steerFaultTemporary and failed.steerFaultPermanent
  assert failed.steeringAngleDeg == raw.steeringAngleDeg
  assert failed.steeringRateDeg == raw.steeringRateDeg


def test_unselected_mdps_loss_never_changes_native_sas_state():
  selector = EngagementMdpsSelector()
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(12.0, i * 10_000_000, state(), False, True, False) is None
  assert selector.candidate.ready
  for temporary, permanent in ((False, False), (True, False), (False, True)):
    raw = car.CarState.new_message(steeringAngleDeg=-8.75, steeringRateDeg=4.0,
                                   steerFaultTemporary=temporary, steerFaultPermanent=permanent)
    value = selector.update(None, 0, raw, True, True, False)
    assert value is None and not selector.feedback_fault and not selector.ever_selected
    assert publish_steering_state(raw, value, selector.rate, selector.feedback_fault) is raw
