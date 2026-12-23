"""Steady-state inverse of speedd models. No control feedback or display delay."""
import math
from itertools import pairwise
from statistics import median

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
    self.previous = None
    self.reset()

  def reset(self):
    self.points: dict[int, tuple[float, float, float]] = {}
    self.start = self.last = -1.
    self.previous = None

  def observe(self, trip, t, wheel, steady):
    # Reuse TripCorrection's paired samples and delay-aware fit. Never fit a
    # second bias from cruise feedback or from a delayed display at acceleration.
    if not steady or not trip.rows:
      self.start = -1.
      return
    if self.start < 0:
      self.start = t
    if len(trip.rows) < WINDOW or trip.rows[-WINDOW][0] < self.start or not 0 <= t-trip.fit_time <= 1.:
      return
    fit = trip.fitted
    if fit is None or not 0 <= fit <= 5:
      return
    rows = list(trip.rows)[-WINDOW:]
    if not 0 <= t-rows[-1][0] < .08 or any(not .025 <= v[0]-u[0] <= .15 for u, v in pairwise(rows)):
      return
    speeds = [x for _, x, _ in rows]
    if max(speeds)-min(speeds) > .6:
      return
    errors = [y-x for _, x, y in rows]
    if (abs(median(errors[:40])-median(errors[40:])) > .25 or
        abs(median(errors[40:])-fit) > .25 or any(abs(e-fit) > 1 for e in errors)):
      return
    self.points[round(wheel)] = (t, median(speeds), fit)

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
    if stamp < self.last or stamp-self.last > .15:
      self.reset()
    steady = (not (cs.standstill or cs.gasPressed or cs.brakePressed) and abs(cs.aEgo) <= .15 and
              0 <= raw-wheel <= 5 and 24 <= wheel <= 136)
    if stamp > self.last:
      self.observe(trip, stamp, wheel, steady)
      self.last = stamp
    if not (state.active and state.clusterRequested and 30 <= setting <= 130):
      return
    # A point is local, never a global offset. Prefer a fresh point close
    # to the requested display speed, not a remote current-speed estimate.
    points = [(t, x, bias) for t, x, bias in self.points.values()
              if 0 <= now-t <= 30 and abs(setting-(x+bias)) <= 5 and abs(setting-x) <= 6]
    local = max(points, default=None)
    matches = []
    for key in {int(setting//10), int((setting-5)//10)}:
      band = learner.bands.get(key)
      if band is not None:
        inverse = project(key, band, setting, learner.quantum)
        if inverse is not None:
          matches.append((band, inverse))
    if len(matches) == 1 and (local is None or abs(matches[0][1][0]-local[2]) <= .5):
      band, (bias, low, high) = matches[0]
      kind, samples, token = PERSONAL, band.proof.n, band.active
    elif local is not None:
      _, x, bias = local
      low, high = max(30., x+bias-5, x-6), min(130., x+bias+5, x+6)
      kind, samples, token = TRIP, WINDOW, trip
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
    state.staticConfirmed = bool(steady and local and now-local[0] < .15 and abs(wheel-local[1]) <= .6
                                 and abs(local[2]-bias) <= .5 and abs(raw-wheel-bias) <= 1)
