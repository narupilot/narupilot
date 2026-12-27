import math
from collections import deque

from opendbc.car import Bus
from opendbc.car.hyundai.values import HyundaiFlags
from opendbc.car.structs import car


# Experimental limits: require bench/replay and vehicle validation before release.
MAX_SAMPLE_AGE_NS = 50_000_000
MAX_ALIGNMENT_SPREAD_DEG = 0.5
# Upper representable physical rate in the pinned Hyundai CAN FD DBC (deg/s).
MAX_RATE_DEG_S = 1016.0
ALIGNMENT_SAMPLES = 50


def is_hyundai_steering_angle_car(car_params) -> bool:
  """Initial implementation: Hyundai-family CAN FD torque steering only."""
  return (car_params is not None and car_params.brand == "hyundai"
          and bool(car_params.flags & HyundaiFlags.CANFD)
          and car_params.steerControlType == car.CarParams.SteerControlType.torque)


def _valid_mdps_angle(angle: float) -> bool:
  # Signed 0.1 degree signal. Positive 0x7ffe/0x7fff are not measurements.
  return math.isfinite(angle) and -3276.8 <= angle <= 3276.5


def read_mdps_angle(car_interface, now_nanos: int) -> tuple[float | None, int]:
  """Read the already checksum/counter-checked MDPS frame without adding a CAN check."""
  parser = car_interface.can_parsers.get(Bus.pt)
  if parser is None:
    return None, 0
  signal = "MDPS_EstStrAnglVal"
  stamp = parser.ts_nanos.get("MDPS", {}).get(signal, 0)
  angle = parser.vl.get("MDPS", {}).get(signal)
  if (not stamp or not 0 <= now_nanos - stamp <= MAX_SAMPLE_AGE_NS
      or angle is None or not _valid_mdps_angle(angle)):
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
    self.ready = False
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

    if not self.ready and (self.engaged_once or not state.standstill):
      self._fail()
      return None

    # EPS faults already inhibit lateral control in controlsd. They do not by
    # themselves make an independently valid angle stale or corrupt.
    blocked = state.steerFaultTemporary or state.steerFaultPermanent or state.steeringPressed
    if (angle is None or not _valid_mdps_angle(angle) or stamp <= 0 or not state.canValid
        or (not self.ready and blocked)):
      if self.ready:
        self._fail()
      else:
        self.samples.clear()
        self.previous_angle = None
        self.rate = 0.0
      return None

    if self.previous_angle is not None:
      elapsed = stamp - self.previous_stamp
      if elapsed == 0 and angle == self.previous_angle:
        return angle if self.ready else None
      if not 0 < elapsed <= MAX_SAMPLE_AGE_NS:
        self._fail()
        return None
      self.rate = (angle - self.previous_angle) / (elapsed * 1e-9)
      if not math.isfinite(self.rate) or abs(self.rate) > MAX_RATE_DEG_S:
        self._fail()
        return None
    self.previous_stamp = stamp
    self.previous_angle = angle

    if not self.ready:
      # A stationary wheel need not be centered. Never zero or offset it against SAS.
      if abs(self.rate) > 1.0:
        self.samples.clear()
        return None
      self.samples.append(angle)
      if len(self.samples) < ALIGNMENT_SAMPLES or max(self.samples) - min(self.samples) > MAX_ALIGNMENT_SPREAD_DEG:
        return None
      self.ready = True
    self.active_once = True
    return float(angle)


class EngagementMdpsSelector:
  """Prepare MDPS in the background; commit preferences only while lateral is inactive.

  The stationary MDPS stability check, sensor bounds and fault checks are retained.
  Only independent feedback failure during active or unknown control latches.
  """
  def __init__(self):
    self.candidate = MdpsAngleSelector(True)
    self.selected = False
    self.feedback_fault = False
    self.ever_selected = False
    self.route_fault = False

  @property
  def rate(self) -> float:
    return self.candidate.rate

  def update(self, angle: float | None, stamp: int, state, lat_active: bool,
             control_known: bool, requested: bool) -> float | None:
    inactive = control_known and not lat_active
    if self.route_fault:
      # Restore native SAS fault semantics only after a confirmed disengagement.
      # Never re-enable a failed MDPS source during this route.
      if inactive and not requested:
        self.feedback_fault = False
      return None
    # Unknown control state must never authorize a source transition.
    if self.candidate.failed and not self.selected and inactive and state.standstill:
      self.candidate = MdpsAngleSelector(True)

    measurement = None
    # Do not discard the opportunity to qualify later when first seen moving.
    # Warm up only the independent MDPS measurement while SAS is selected.
    if self.candidate.ready or (inactive and state.standstill):
      measurement = self.candidate.update(angle, stamp, state, not inactive)

    if self.selected and measurement is None:
      if not inactive:
        self.route_fault = True
        self.feedback_fault = True
      self.selected = False
      return None

    if inactive:
      if not requested:
        self.selected = False
      elif measurement is not None and not state.steerFaultTemporary and not state.steerFaultPermanent:
        self.selected = True
        self.ever_selected = True

    return measurement if self.selected else None


def publish_steering_state(state, measurement: float | None, rate: float, fault: bool):
  """Return a separate CarState; preserve the original interface/Panda safety inputs."""
  if measurement is None and not fault:
    return state
  result = state.as_reader().as_builder()
  if measurement is not None:
    result.steeringAngleDeg = measurement
    result.steeringRateDeg = rate
  if fault:
    result.steerFaultTemporary = True
  return result
