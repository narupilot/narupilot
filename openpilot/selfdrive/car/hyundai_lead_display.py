"""Offline SCC_CONTROL display hypothesis. No CAN sender, control or radar input hooks."""
from dataclasses import dataclass
from math import expm1, floor, isfinite

MAX_AGE_NS = 150_000_000
# Candidate layout only. Bits 108..110 are not safe to change as display data.
POSITION_MASK = ((1 << 32) - 1) << 24


@dataclass(frozen=True)
class Lead:
  present: bool
  distance: float
  lateral_left: float
  speed: float
  track: int
  radar: bool = False


@dataclass(frozen=True)
class Display:
  distance_dm: int
  speed_dms: int
  right_dm: int

  @property
  def position_bits(self) -> int:
    if not (1 <= self.distance_dm <= 2045 and -1700 <= self.speed_dms <= 2393 and -456 <= self.right_dm <= 55):
      raise ValueError("unrepresentable lead")
    return (self.distance_dm << 24) | ((self.speed_dms + 1700) << 35) | (((self.right_dm + 200) & 511) << 47)


NO_TARGET_BITS = (2046 << 24) | (4094 << 35) | (200 << 47)


def inspect_scc(data: bytes) -> tuple[int, int, int, int]:
  """Raw dm, dm/s, dm and untouched object state, including reserved codes."""
  if len(data) != 32:
    raise ValueError("expected 32-byte SCC_CONTROL")
  raw = int.from_bytes(data, "little")
  lat = (raw >> 47) & 511
  return (raw >> 24) & 2047, ((raw >> 35) & 4095) - 1700, (lat if lat < 256 else lat - 512) - 200, (raw >> 108) & 7


class LeadDisplayProcessor:
  """Use timestamped leadOne only. A missing result clears all display fields together."""
  def __init__(self, mode: str = "adaptive"):
    if mode not in ("raw", "fixed", "adaptive"):
      raise ValueError(mode)
    self.mode = mode
    self._distance = 0.0
    self.reset = True
    self._time = -1
    self._lead: Lead | None = None
    self._right = 0.0

  def clear(self) -> None:
    self._lead = None
    self.reset = True

  def _gain(self, dt: float, innovation: float, scale: float) -> float:
    if self.mode == "raw":
      return 1.0
    tau = 0.15 if self.mode == "fixed" else 0.025 + 0.155 / (1 + (innovation / scale) ** 2)
    return -expm1(-dt / tau)

  def observe(self, stamp_ns: int, lead: Lead, *, valid: bool = True) -> None:
    self.reset = True
    if stamp_ns <= self._time or stamp_ns < 0:
      self._lead = None
      return
    dt = (stamp_ns - self._time) / 1e9
    self._time = stamp_ns
    old, self._lead = self._lead, None
    if not valid or not lead.present or not all(map(isfinite, (lead.distance, lead.speed, lead.lateral_left))):
      return
    right = -lead.lateral_left
    if not (0.1 <= lead.distance <= 204.5 and -170 <= lead.speed <= 239.3 and -45.6 <= right <= 5.5):
      return
    # Reset on gaps, reassociation or a discontinuity, including anonymous vision tracks.
    if (old is not None and dt <= MAX_AGE_NS / 1e9 and old.track == lead.track and old.radar == lead.radar
        and abs(lead.distance - old.distance - old.speed * dt) < 2.0 and abs(lead.speed - old.speed) < 4.0
        and abs(lead.lateral_left - old.lateral_left) < 0.8):
      self.reset = False
      predicted = self._distance + old.speed * dt
      residual = lead.distance - predicted
      self._distance = predicted + self._gain(dt, residual, 0.35) * residual
      delta = right - self._right
      self._right += self._gain(dt, delta, 0.035) * delta
    else:
      self._distance = lead.distance
      self._right = right
    self._lead = lead

  def sample(self, now_ns: int, *, conflicting_target: bool = False) -> Display | None:
    age = now_ns - self._time
    lead = self._lead
    if lead is None or conflicting_target or not 0 <= age <= MAX_AGE_NS:
      return None
    distance = self._distance + lead.speed * (age / 1e9)
    if not 0.1 <= distance <= 204.5:
      return None
    # Round like the DBC packer, including half steps after applying the physical offset.
    return Display(floor(distance / 0.1 + 0.5), floor((lead.speed + 170) / 0.1 + 0.5) - 1700,
                   floor((self._right + 20) / 0.1 + 0.5) - 200)
