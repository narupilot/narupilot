"""Steady-state cruise ceiling. All internal speeds are km/h, planner I/O is m/s."""
import math

from openpilot.selfdrive.locationd.speed_data.static import VERSION, PERSONAL, TRIP, WINDOW

# The Dev series permits an experimental ceiling only with software authority.
# This is not vehicle qualification for Stable.
DEV_PLATFORMS = frozenset({"HYUNDAI_IONIQ_5"})


class ClusterCruise:
  def __init__(self, cp):
    self.platform = cp.carFingerprint
    self.software = cp.openpilotLongitudinalControl and not cp.pcmCruise and self.platform in DEV_PLATFORMS
    self.last_time = 0
    self.offset = 0.
    self.source = None

  def update(self, sm, target: float) -> float:
    if not self.software:
      return target
    if not sm['selfdriveState'].enabled:
      self.source = None
      # A default/invalid selfdriveState on restart is not a disengagement.
      if not sm['carControl'].longActive and all(sm.valid[k] and sm.alive[k] for k in ('selfdriveState', 'carControl')):
        self.last_time = 0
        self.offset = 0.
        return target
      return max(0., target - self.offset / 3.6) if target > 0 else target
    if not math.isfinite(target) or target <= 0:
      return target

    cs, state, control = sm['carState'], sm['speedStateSP'], sm['carControl']
    setting = cs.vCruise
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
            and abs(display - cluster) <= 1 and 0 <= cluster - wheel <= 5 and 0 <= display - wheel <= 5
            and state.staticValid and state.staticVersion == VERSION and state.staticRevision > 0
            and state.staticKind in (TRIP, PERSONAL) and state.staticSamples >= (256 if state.staticKind == PERSONAL else WINDOW)
            and 0 < state.staticTime and 0 <= stamp-state.staticTime <= 100_000_000
            and abs(setting-state.staticSetKph) < .01 and 24 <= state.staticMinKph <= setting <= state.staticMaxKph <= 145
            and 0 <= state.staticBiasKph <= 5):
      self.source = None
      return ceiling
    if state.staticTime <= self.last_time:
      if state.staticTime < self.last_time:
        self.source = None
      return ceiling

    dt = (state.staticTime-self.last_time)*1e-9 if self.last_time else .05
    self.last_time = state.staticTime
    source = (state.staticRevision, state.staticKind, setting, state.validated)
    previous, self.source = self.source, source
    if not .025 <= dt <= .15:
      return ceiling
    # Never release a ceiling on model withdrawal, packet loss or driver
    # intervention. A decrease requires live steady corroboration, an actual
    # display deficit and a settled vehicle, not just a lower model value.
    bias = state.staticBiasKph
    if abs(cluster-wheel-bias) > 1 or abs(display-wheel-bias) > 1:
      self.source = None
      return ceiling
    if bias > self.offset:
      self.offset = min(bias, self.offset + .36 * dt)
    elif (previous == source and not state.staticChanged and state.staticConfirmed
          and max(display, cluster) <= setting-.5 and abs(wheel+self.offset-setting) <= .5
          and abs(cs.aEgo) <= .05):
      self.offset = max(bias, self.offset - .09 * dt)
    return max(0., target - self.offset / 3.6)
