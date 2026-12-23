"""Steady-state cruise ceiling. All internal speeds are km/h, planner I/O is m/s."""
from collections import deque
import math
from statistics import median

# No vehicle has completed the independent bench and vehicle checks yet.
# Never infer longitudinal eligibility from display support or learning status.
QUALIFIED_PLATFORMS: frozenset[str] = frozenset()


class ClusterCruise:
  def __init__(self, cp):
    self.platform = cp.carFingerprint
    self.software = cp.openpilotLongitudinalControl and not cp.pcmCruise and self.platform == "HYUNDAI_IONIQ_5"
    self.observations: deque[tuple[float, float, float]] = deque(maxlen=80)
    self.last_time = 0
    self.personal: bool | None = None
    self.setting = self.offset = self.goal = 0.

  def update(self, sm, target: float) -> float:
    if not self.software:
      return target
    cs = sm['carState']
    if not sm['selfdriveState'].enabled:
      self.observations.clear()
      self.setting = self.offset = self.goal = 0.
      self.last_time = 0
      self.personal = None
      return target

    # Latch the last applied reduction until a genuine disengagement. A source
    # restart, override or stale packet must never release the ceiling.
    setting = cs.vCruise
    state = sm['speedStateSP']
    control = sm['carControl']
    if setting != self.setting or self.personal != state.validated:
      # Never certify a mixture of estimates or finish a ramp from a retired model.
      self.personal = state.validated
      self.observations.clear()
      self.setting, self.goal = setting, self.offset
    if not math.isfinite(target) or target <= 0:
      self.observations.clear()
      self.goal = self.offset
      return target
    ceiling = max(0., target - self.offset / 3.6)
    stamp = sm.logMonoTime['speedStateSP']
    age = sm.logMonoTime['modelV2'] - stamp
    wheel, cluster, display = state.wheelKph, state.observedKph, state.displayKph
    if not (sm.valid['speedStateSP'] and sm.alive['speedStateSP'] and 0 < stamp and -50_000_000 <= age <= 150_000_000
            and control.longActive and not control.cruiseControl.override
            and state.validated != state.temporary
            and state.platform == self.platform and state.supported and state.clusterRequested and state.observed and state.active
            and cs.canValid and not (cs.gasPressed or cs.brakePressed or cs.standstill or sm['controlsState'].forceDecel)
            and 30 <= setting <= 130 and abs(setting - cs.vCruiseCluster) < .01 and abs(3.6 * target - setting) < .01
            and abs(cs.aEgo) <= .15 and abs(wheel - cs.vEgo * 3.6) <= .5 and abs(wheel - setting) <= 6
            and abs(display - cluster) <= 1 and 0 <= cluster - wheel <= 5 and 0 <= display - wheel <= 5):
      self.observations.clear()
      self.goal = self.offset
      return ceiling
    if stamp <= self.last_time:
      if stamp < self.last_time:
        self.observations.clear()
        self.goal = self.offset
      return ceiling
    dt = (stamp - self.last_time) * 1e-9
    self.last_time = stamp
    if not .025 <= dt <= .15:
      self.observations.clear()
      self.goal = self.offset
      dt = 0.

    # Use the active speedd output only at steady speed. The raw cluster code
    # cross-checks that correction but never supplies a second conversion.
    self.observations.append((wheel, display - wheel, cluster - wheel))
    if len(self.observations) == self.observations.maxlen:
      speeds, errors, observed = zip(*self.observations, strict=True)
      bias = median(errors[:40])
      if (max(speeds) - min(speeds) <= .6 and abs(median(errors[40:]) - bias) <= .25
          and all(abs(error - bias) <= 1. for error in errors[40:])
          and all(abs(error - bias) <= 1. for error in observed[40:])):
        self.goal = max(self.offset, bias)
      self.observations.clear()
    self.offset = min(self.goal, self.offset + .36 * dt)
    return max(0., target - self.offset / 3.6)
