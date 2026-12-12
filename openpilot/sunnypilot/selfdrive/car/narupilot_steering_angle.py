import math
from collections import deque

from opendbc.car import Bus
from opendbc.car.hyundai.values import HyundaiFlags
from opendbc.car.structs import car


# Experimental limits: require bench/replay and vehicle validation before release.
MAX_SAMPLE_AGE_NS = 50_000_000
MAX_ALIGNMENT_DEG = 10.0
MAX_ALIGNMENT_SPREAD_DEG = 0.5
MAX_SOURCE_DELTA_DEG = 2.0
ALIGNMENT_SAMPLES = 50


def is_hyundai_steering_angle_car(car_params) -> bool:
  """Initial implementation: Hyundai-family CAN FD torque steering only."""
  return (car_params is not None and car_params.brand == "hyundai"
          and bool(car_params.flags & HyundaiFlags.CANFD)
          and car_params.steerControlType == car.CarParams.SteerControlType.torque)


def read_mdps_angle(car_interface, now_nanos: int) -> tuple[float | None, int]:
  """Read the already checksum/counter-checked MDPS frame without adding a CAN check."""
  parser = car_interface.can_parsers.get(Bus.pt)
  if parser is None:
    return None, 0
  signal = "MDPS_EstStrAnglVal"
  stamp = parser.ts_nanos.get("MDPS", {}).get(signal, 0)
  angle = parser.vl.get("MDPS", {}).get(signal)
  if (not stamp or not 0 <= now_nanos - stamp <= MAX_SAMPLE_AGE_NS
      or angle is None or not math.isfinite(angle) or not -3276.8 <= angle <= 3276.5):
    return None, 0
  return float(angle), stamp


class MdpsAngleSelector:
  """Select one route-local source for the published vehicle state.

  Keep the original interface state for vehicle-specific fault prevention.
  Never enable the alternate measurement after lateral engagement or movement.
  """
  def __init__(self, requested: bool):
    self.requested = requested
    self.samples = deque(maxlen=ALIGNMENT_SAMPLES)
    self.last_stamp = 0
    self.offset: float | None = None
    self.failed = False
    self.engaged_once = False
    self.active_once = False
    self.feedback_fault = False
    self.previous_angle: float | None = None
    self.previous_stamp = 0
    self.rate = 0.0

  def _fail(self):
    self.failed = True
    self.feedback_fault = self.active_once and self.engaged_once

  def update(self, angle: float | None, stamp: int, state, lat_active: bool) -> float | None:
    self.engaged_once |= lat_active
    if not self.requested or self.failed:
      return None

    if self.offset is None and (self.engaged_once or not state.standstill):
      self._fail()
      return None

    sas = state.steeringAngleDeg
    valid = (angle is not None and state.canValid and not state.steerFaultTemporary
             and not state.steerFaultPermanent and math.isfinite(sas))
    if not valid:
      if self.offset is not None:
        self._fail()
      else:
        self.samples.clear()
      return None

    if self.offset is None:
      if state.steeringPressed or abs(state.steeringRateDeg) > 1.0:
        self.samples.clear()
        return None
      if stamp != self.last_stamp:
        self.last_stamp = stamp
        delta = angle - sas
        if abs(delta) > MAX_ALIGNMENT_DEG:
          self.samples.clear()
          return None
        self.samples.append(delta)
      if len(self.samples) < ALIGNMENT_SAMPLES or max(self.samples) - min(self.samples) > MAX_ALIGNMENT_SPREAD_DEG:
        return None
      self.offset = sum(self.samples) / len(self.samples)

    aligned = angle - self.offset
    if abs(aligned - sas) > MAX_SOURCE_DELTA_DEG:
      self._fail()
      return None
    if stamp != self.previous_stamp:
      if self.previous_angle is not None:
        dt = (stamp - self.previous_stamp) * 1e-9
        if not 0 < dt <= MAX_SAMPLE_AGE_NS * 1e-9:
          self._fail()
          return None
        self.rate = (aligned - self.previous_angle) / dt
      self.previous_stamp = stamp
      self.previous_angle = aligned
    self.active_once = True
    return float(aligned)


class EngagementMdpsSelector:
  """Prepare MDPS in the background; commit preferences only while lateral is inactive.

  The original stationary alignment, sensor bounds and fault checks are retained.
  A failed selected source during lateral control remains a route fault.
  """
  def __init__(self):
    self.candidate = MdpsAngleSelector(True)
    self.selected = False
    self.feedback_fault = False
    self.ever_selected = False

  @property
  def rate(self) -> float:
    return self.candidate.rate

  def update(self, angle: float | None, stamp: int, state, lat_active: bool,
             control_known: bool, requested: bool) -> float | None:
    if self.feedback_fault:
      return None

    inactive = control_known and not lat_active
    # Unknown control state must never authorize a source transition.
    if self.candidate.failed and not self.selected and inactive and state.standstill:
      self.candidate = MdpsAngleSelector(True)

    aligned = None
    # Do not discard the opportunity to align later when first seen moving.
    # Once aligned, keep validating both sensors even while SAS is selected.
    if self.candidate.offset is not None or (inactive and state.standstill):
      aligned = self.candidate.update(angle, stamp, state, not inactive)

    if self.selected and aligned is None:
      if not inactive:
        self.feedback_fault = True
      self.selected = False
      return None

    if inactive:
      if not requested:
        self.selected = False
      elif aligned is not None:
        self.selected = True
        self.ever_selected = True

    return aligned if self.selected else None


def publish_steering_state(state, aligned: float | None, rate: float, fault: bool):
  """Return a separate CarState; preserve the original interface/Panda safety inputs."""
  if aligned is None and not fault:
    return state
  result = state.as_reader().as_builder()
  if aligned is not None:
    result.steeringAngleDeg = aligned
    result.steeringRateDeg = rate
  if fault:
    result.steerFaultTemporary = True
  return result
