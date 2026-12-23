"""Steady-state inverse of speedd models. No control feedback or display delay."""
import math
from itertools import pairwise

VERSION = 1
TRIP, PERSONAL = 1, 2
WINDOW = 80


def project(key, band, setting, quantum):
  """At constant wheel speed all 41 deviations vanish. Solve the previous-code fixed point."""
  weights = band.active
  if weights is None or band.proof.rejected(quantum) or band.saved is not None:
    return None
  a, b, p = map(float, (weights[0], weights[1], weights[-1]))
  # Quantization of the previous digit perturbs the fixed point by at most
  # q/2 * |p|/(1-|p|). Reject more than a quarter display unit of uncertainty.
  if not abs(p) <= 1/3 or not .8 <= 1 + b/(5*(1-p)) <= 1.2:
    return None
  lo, hi = band.bounds
  if not key*10 <= lo < hi <= key*10+10:
    return None

  def forward(wheel):
    return wheel + (a + b*(wheel-key*10-5)/5)/(1-p)

  left, right = forward(lo), forward(hi)
  if not (0 <= left-lo <= 5 and 0 <= right-hi <= 5 and left <= setting <= right):
    return None
  wheel = lo + (setting-left)*(hi-lo)/(right-left)
  return setting-wheel, left, right


class StaticMap:
  def __init__(self):
    self.revision = 0
    self.reset()

  def reset(self):
    self.last = self.steady_since = -1.
    self.previous = None

  def publish(self, state, cs, now, stamp, learner, trip):
    state.staticVersion = VERSION
    state.staticValid = state.staticConfirmed = state.staticChanged = False
    state.staticKind = state.staticSamples = state.staticTime = 0
    state.staticSetKph = state.staticBiasKph = state.staticMinKph = state.staticMaxKph = 0.
    state.staticRevision = self.revision
    wheel, raw, setting = state.wheelKph, state.observedKph, cs.vCruise
    if not (state.platform == "HYUNDAI_IONIQ_5" and state.supported and state.observed and cs.canValid
            and 0 < stamp and 0 <= now-stamp < .08 and 0 <= raw < 255 and abs(wheel-cs.vEgo*3.6) <= .5):
      self.reset()
      return
    if stamp < self.last:
      self.reset()
      return
    steady = (not (cs.standstill or cs.gasPressed or cs.brakePressed) and abs(cs.aEgo) <= .15 and
              0 <= raw-wheel <= 5 and 24 <= wheel <= 136)
    if not steady:
      self.steady_since = -1.
    elif self.steady_since < 0 or stamp-self.last > .15:
      self.steady_since = stamp
    self.last = stamp
    if not (state.active and state.clusterRequested and 30 <= setting <= 130):
      return

    # Reuse the delay-aligned fitted translation, never the instantaneous
    # display residual, five-sample fallback, or a point from a previous speed.
    fit = trip.fitted
    local = None
    if (steady and fit is not None and 0 <= fit <= 5 and len(trip.rows) >= WINDOW and
        0 <= stamp-trip.fit_time <= 1. and 0 <= stamp-trip.rows[-1][0] < .08 and
        abs(setting-wheel) <= 6 and abs(setting-wheel-fit) <= 5 and abs(raw-wheel-fit) <= 1):
      local = fit
    matches = []
    for key in {int(setting//10), int((setting-5)//10)}:
      band = learner.bands.get(key)
      if band is not None:
        inverse = project(key, band, setting, learner.quantum)
        if inverse is not None:
          matches.append((band, inverse))
    if len(matches) == 1 and (local is None or abs(matches[0][1][0]-local) <= .5):
      band, (bias, low, high) = matches[0]
      kind, samples, token = PERSONAL, band.proof.n, band.active
    elif local is not None:
      x, bias = wheel, local
      low, high = max(30., x+bias-5, x-6), min(130., x+bias+5, x+6)
      kind, samples, token = TRIP, len(trip.rows), trip
    else:
      return
    if not math.isfinite(bias) or not 0 <= bias <= 5:
      return
    if token is not self.previous:
      self.previous = token
      self.revision = self.revision % 0xffffffff + 1
      state.staticChanged = True
    state.staticValid = True
    state.staticRevision = self.revision
    state.staticKind, state.staticSamples = kind, samples
    state.staticTime = int(stamp*1e9)
    state.staticSetKph, state.staticBiasKph = setting, bias
    # Advertise only the intersection with supported settings. A validated
    # 20-30 wheel band can map to a valid 30 km/h display request.
    state.staticMinKph, state.staticMaxKph = max(30., low), min(130., high)
    # Releasing an existing ceiling requires a settled vehicle, even when
    # the fitted relation is available immediately on approach to a setpoint.
    if local is not None and abs(local-bias) <= .5 and abs(raw-wheel-bias) <= 1:
      rows = list(trip.rows)[-WINDOW:]
      speeds = [x for _, x, _ in rows]
      state.staticConfirmed = (rows[0][0] >= self.steady_since and max(speeds)-min(speeds) <= .6 and
                               all(.025 <= b[0]-a[0] <= .15 for a, b in pairwise(rows)) and
                               all(abs(y-x-local) <= 1 for _, x, y in rows))
