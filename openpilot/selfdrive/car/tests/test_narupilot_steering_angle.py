from types import SimpleNamespace

from openpilot.sunnypilot.selfdrive.car.narupilot_steering_angle import (
  ALIGNMENT_SAMPLES, EngagementMdpsSelector, MdpsAngleSelector, publish_steering_state, read_mdps_angle,
)
from opendbc.car import Bus
from opendbc.car.structs import car


def state(angle=0.0):
  return SimpleNamespace(steeringAngleDeg=angle, steeringRateDeg=0.0, canValid=True,
                         steerFaultTemporary=False, steerFaultPermanent=False,
                         standstill=True, steeringPressed=False)


def test_mdps_source_selects_aligned_measurement_and_latches_loss():
  selector = MdpsAngleSelector(True)
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    selected = selector.update(0.4, i * 10_000_000, state(), False)
  assert selected is not None
  assert abs(selected) < 1e-6
  selected = selector.update(1.4, (ALIGNMENT_SAMPLES + 1) * 10_000_000, state(0.5), True)
  assert selected is not None
  assert abs(selected - 1.0) < 1e-6
  assert abs(selector.rate - 100.0) < 1e-6
  assert selector.update(None, 0, state(), True) is None
  assert selector.feedback_fault
  assert selector.update(0.4, 101, state(), False) is None


def test_sas_default_and_no_late_activation():
  assert MdpsAngleSelector(False).update(0.0, 1, state(), False) is None
  selector = MdpsAngleSelector(True)
  selector.update(0.0, 1, state(), True)
  for i in range(2, ALIGNMENT_SAMPLES + 2):
    assert selector.update(0.0, i, state(), False) is None


def test_mdps_parser_rejects_sentinels_and_stale_samples():
  signal = "MDPS_EstStrAnglVal"
  parser = SimpleNamespace(ts_nanos={"MDPS": {signal: 100_000_000}},
                           vl={"MDPS": {signal: -12.3}})
  interface = SimpleNamespace(can_parsers={Bus.pt: parser})
  assert read_mdps_angle(interface, 120_000_000) == (-12.3, 100_000_000)
  assert read_mdps_angle(interface, 200_000_000) == (None, 0)
  for bad in (3276.6, 3276.7, float("nan")):
    parser.vl["MDPS"][signal] = bad
    assert read_mdps_angle(interface, 120_000_000) == (None, 0)


def test_published_state_uses_mdps_without_mutating_raw_state():
  raw = car.CarState.new_message(steeringAngleDeg=12.0, steeringRateDeg=3.0)
  output = publish_steering_state(raw, 12.5, 4.0, False)
  assert output.steeringAngleDeg == 12.5
  assert output.steeringRateDeg == 4.0
  assert raw.steeringAngleDeg == 12.0
  assert raw.steeringRateDeg == 3.0
  assert publish_steering_state(raw, None, 0.0, False) is raw
  failed = publish_steering_state(raw, None, 0.0, True)
  assert failed.steerFaultTemporary and not raw.steerFaultTemporary
  assert failed.steeringAngleDeg == raw.steeringAngleDeg


def test_no_activation_after_moving_without_mdps():
  selector = MdpsAngleSelector(True)
  moving = state()
  moving.standstill = False
  assert selector.update(None, 0, moving, False) is None
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(0.0, i * 10_000_000, state(), False) is None


def test_engagement_switch_while_moving_after_alignment():
  selector = EngagementMdpsSelector()
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(0.4, i * 10_000_000, state(), False, True, False) is None
  moving = state()
  moving.standstill = False
  stamp = (ALIGNMENT_SAMPLES + 1) * 10_000_000
  assert selector.update(0.4, stamp, moving, True, True, True) is None
  assert selector.update(0.4, stamp + 10_000_000, moving, False, False, True) is None
  assert selector.update(0.4, stamp + 20_000_000, moving, False, True, True) is not None
  assert selector.update(0.4, stamp + 30_000_000, moving, True, True, False) is not None
  assert selector.update(0.4, stamp + 40_000_000, moving, False, True, False) is None
  assert selector.ever_selected


def test_engagement_switch_requires_stationary_alignment():
  selector = EngagementMdpsSelector()
  moving = state()
  moving.standstill = False
  for i in range(1, ALIGNMENT_SAMPLES + 1):
    assert selector.update(0.4, i * 10_000_000, moving, False, True, True) is None
  for i in range(ALIGNMENT_SAMPLES + 1, 2 * ALIGNMENT_SAMPLES + 1):
    aligned = selector.update(0.4, i * 10_000_000, state(), False, True, True)
  assert aligned is not None
  assert selector.update(None, 0, moving, True, True, False) is None
  assert selector.feedback_fault
  assert selector.update(0.4, 1, moving, False, True, True) is None
