"""Select only the speed feedback for the driver's cruise error, in m/s."""
import math


class ClusterCruise:
  def __init__(self, cp):
    self.platform = cp.carFingerprint
    self.software = cp.openpilotLongitudinalControl and not cp.pcmCruise and self.platform == "HYUNDAI_IONIQ_5"
    self.last_delta: float | None = None
    self.last_stamp = 0

  def select(self, sm, cs, now: int) -> float | None:
    """card selects one speed for SET, pedal SET and the planner, even before engagement."""
    if not self.software:
      return None
    state = sm['speedStateSP']
    stamp = sm.logMonoTime['speedStateSP']
    fresh = (sm.valid['speedStateSP'] and sm.alive['speedStateSP'] and stamp > 0 and stamp >= self.last_stamp
             and -50_000_000 <= now-stamp <= 150_000_000)
    if fresh:
      newer = stamp > self.last_stamp
      self.last_stamp = stamp
      if state.platform != self.platform or not state.clusterRequested:
        self.last_delta = None
        return None
      delta = state.clusterSpeed - cs.vEgo
      if (cs.canValid and not cs.brakePressed and not cs.standstill
          and state.supported and state.observed and state.active and state.validated != state.temporary
          and abs(state.wheelKph-cs.vEgo*3.6) <= .5 and 0 <= state.observedKph < 255
          and abs(state.displayKph-state.clusterSpeed*3.6) < .01 and abs(state.displayKph-state.observedKph) <= 1
          and 0 <= state.displayKph-state.wheelKph <= 5 and 0 <= delta*3.6 <= 5):
        if newer or self.last_delta is None:
          self.last_delta = delta
        return state.clusterSpeed
    # This instance lives only for the current car session.
    return None if self.last_delta is None else cs.vEgo + self.last_delta

  def update(self, sm, target: float) -> float | None:
    """Planner consumes card's selection. Bridge a lost carStateSP packet as well."""
    if not self.software:
      return None
    cs = sm['carState']
    if (not 30 <= cs.vCruise <= 130 or not abs(cs.vCruise-cs.vCruiseCluster) < .01
        or not 0 < target*3.6 <= cs.vCruise + .001 or sm['controlsState'].forceDecel
        or not math.isfinite(cs.vEgo) or cs.vEgo < 0):
      return None
    if (not sm['selfdriveState'].enabled and not sm['carControl'].longActive
        and all(sm.valid[k] and sm.alive[k] for k in ('selfdriveState', 'carControl'))):
      self.last_delta = None
      return None
    stamp = sm.logMonoTime['carStateSP']
    if (sm.valid['carStateSP'] and sm.alive['carStateSP'] and stamp > 0 and stamp >= self.last_stamp
        and -50_000_000 <= sm.logMonoTime['modelV2']-stamp <= 150_000_000):
      self.last_stamp = stamp
      current = sm['carStateSP'].cruiseClusterSpeed
      if current == -1.:
        self.last_delta = None
        return None
      control = sm['carControl']
      if (all(sm.valid[k] and sm.alive[k] for k in ('selfdriveState', 'carControl'))
          and sm['selfdriveState'].enabled and control.longActive and not control.cruiseControl.override
          and cs.canValid and not (cs.gasPressed or cs.brakePressed or cs.standstill)
          and 0 <= (current - cs.vEgo)*3.6 <= 5.001):
        self.last_delta = current - cs.vEgo
        return current
    return None if self.last_delta is None else cs.vEgo + self.last_delta
