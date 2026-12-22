"""Causal display learning. No controller feedback or platform-specific calibration."""
from collections import deque
import math

import numpy as np

from openpilot.selfdrive.locationd.speed_data import supported

TIMES = np.arange(41)*.02
# Bias, local slope, 41 wheel deviations and the previous displayed code.
SIZE = 44
BATCH = 128
VALIDATION = 256


def code(speed, q):
  return math.floor(speed/q+.5)


class Band:
  def __init__(self):
    self.gram = np.zeros((SIZE, SIZE))
    self.rhs = np.zeros(SIZE)
    self.count = 0
    self.low, self.high = 255., 0.
    self.rows: list[tuple[np.ndarray, float, float]] = []
    self.probe: np.ndarray | None = None
    self.linear: np.ndarray | None = None
    self.active: np.ndarray | None = None
    self.bounds = self.probe_bounds = (0., 0.)
    self.test: list[tuple[int, bool, int, float]] = []
    self.health: deque[int] = deque(maxlen=80)
    self.last_score: tuple[int, float, float] | None = None

  def solve(self):
    # Shrink the lag taps and prior-code coefficient toward zero.
    gram = self.gram + np.diag([.01, 1.] + [4.]*41 + [12.])
    self.linear = np.linalg.solve(gram[:-1, :-1], self.rhs[:-1])
    fit = np.linalg.solve(gram, self.rhs)
    # Limit dependence on the previous code at transitions. The wheel-only
    # regression supplies most of the estimate even during steady cruising.
    fit[:-1] = .8*self.linear + .2*fit[:-1]
    fit[-1] *= .2
    return fit

  def train(self, features, y, wheel, q):
    self.rows.append((features, y, wheel))
    if len(self.rows) < BATCH:
      return
    self.flush(q)

  def flush(self, q):
    if not self.rows:
      return
    x, targets, speeds = map(np.asarray, zip(*self.rows, strict=True))
    self.rows.clear()
    # Exponentially age sufficient statistics, never store a raw drive.
    age = .96**(len(x)/BATCH)
    self.gram *= age
    self.rhs *= age
    self.low = min(self.low, float(min(speeds)))
    self.high = max(self.high, float(max(speeds)))
    origin = self.gram.copy(), self.rhs.copy()
    z = targets
    for _ in range(4):
      self.gram = origin[0] + x.T@x
      self.rhs = origin[1] + x.T@z
      fit = self.solve()
      # Soft interval loss. Inside the rounding cell retain sub-code motion.
      z = targets + .96*np.clip(x@fit-targets, -.45*q, .45*q)
    self.count += len(x)
    if self.probe is None and self.count >= 2*BATCH and self.high-self.low >= 2*q:
      self.probe_bounds = self.low, self.high
      self.probe = fit
      self.test.clear()

  def score(self, x, error, changed, temporary_error, q):
    # Probe weights stay frozen throughout this forward-only test block.
    if self.probe is None:
      return
    delta = abs(float(x@(self.probe-self.solve()))) if not self.test or len(self.test) % 16 == 0 else self.test[-1][3]
    self.test.append((error, changed, temporary_error, delta))
    if len(self.test) < VALIDATION:
      return
    n = len(self.test)
    misses = sum(e > 0 for e, _, _, _ in self.test)
    total = sum(e for e, _, _, _ in self.test)
    edges = [e for e, edge, _, _ in self.test if edge]
    self.last_score = n, 1-misses/n, total*q/n
    if (len(edges) >= 12 and misses <= .05*n and total*q <= .05*n and max(e[0] for e in self.test)*q <= 1.
        and edges.count(0) >= .6*len(edges) and max(e[3] for e in self.test) <= .25*q
        and total <= sum(e[2] for e in self.test)):
      self.active = self.probe
      self.health.clear()
      self.bounds = self.probe_bounds
    self.probe = None
    self.test.clear()

  def snapshot(self):
    return [self.count, self.low, self.high, self.gram.tolist(), self.rhs.tolist()]

  @classmethod
  def load(cls, row):
    b = cls()
    n, lo, hi, gram, rhs = row
    b.gram = np.asarray(gram, dtype=float)
    b.rhs = np.asarray(rhs, dtype=float)
    if (type(n) is not int or not 0 < n <= 10**10 or not 0 <= lo <= hi <= 255 or
        b.gram.shape != (SIZE, SIZE) or b.rhs.shape != (SIZE,) or
        not np.isfinite(b.gram).all() or not np.isfinite(b.rhs).all() or
        np.max(abs(b.gram)) > 1e8 or np.max(abs(b.rhs)) > 1e8 or not np.allclose(b.gram, b.gram.T)
        or np.linalg.eigvalsh(b.gram).min() < -1e-5):
      raise ValueError("invalid speed fit")
    b.count, b.low, b.high = n, lo, hi
    if n >= 2*BATCH:
      b.probe_bounds = lo, hi
      b.probe = b.solve()
    return b


class Learner:
  def __init__(self, platform: str, drive: str, quantum: float = 1.):
    self._speed_session: tuple | None = None
    self.platform, self.drive, self.quantum = platform, drive, quantum
    self.bands: dict[int, Band] = {}
    self.trips: list[str] = []
    self.window: deque[tuple[float, float, float]] = deque(maxlen=48)
    self.prediction: float | None = None
    self.linear: float | None = None
    self.output: float | None = None
    self.count = self.matches = self.worst = 0
    self.total = 0.
    self.shifted = False

  @property
  def qualified(self):
    return any(b.active is not None for b in self.bands.values())

  @property
  def coverage(self):
    return sum(b.count >= 2*BATCH for b in self.bands.values())/26

  @property
  def progress(self):
    return sum(b.active is not None for b in self.bands.values())/max(1, len(self.bands))

  def interrupt(self):
    self.window.clear()
    self.output = self.prediction = self.linear = None

  def observe(self, t, wheel, raw, temporary=None, history=None):
    self.output = self.prediction = self.linear = None
    q = self.quantum
    if not (math.isfinite(t) and 3 <= wheel <= 255 and 0 <= raw <= 255 and abs(raw-wheel) < 15
            and (q != 1. or raw < 255) and supported(self.platform)):
      self.interrupt()
      return
    if self.window and not 0 < t-self.window[-1][0] <= .25:
      self.interrupt()
    prev = self.window[-1][2] if self.window else None
    self.window.append((t, wheel, raw))
    if prev is None or t-self.window[0][0] < .8:
      return
    pairs = history if history is not None else self.window
    stamps, values, *_ = zip(*pairs, strict=True)
    if stamps[0] > t-.8 or t-stamps[-1] > .03:
      return
    series = np.interp(t-TIMES, stamps, values)
    if np.ptp(series) > 13 or abs(prev-wheel) > 15:
      return
    key = int(wheel//10)
    if key not in self.bands:
      self.bands[key] = Band()
    b = self.bands[key]
    x = np.empty(SIZE)
    x[:2] = 1., (wheel-key*10-5)/5
    x[2:-1] = series-wheel
    x[-1] = prev-wheel
    # No current target in x. Score the prediction before updating any weights.
    if b.low <= wheel <= b.high and b.linear is not None:
      self.linear = wheel+float(x[:-1]@b.linear)
    if b.active is not None and b.bounds[0] <= wheel <= b.bounds[1]:
      estimate = wheel+float(x@b.active)
      err = abs(code(estimate, q)-code(raw, q))
      b.health.append(err)
      if err*q > 1.5 or (len(b.health) >= 20 and sum(b.health) > .1*len(b.health)):
        b.active = None
        b.probe = None
        b.test.clear()
        self.shifted = True
      elif 0 <= estimate <= 255 and abs(estimate-wheel) <= 12:
        self.output = estimate
    if b.probe is not None and b.probe_bounds[0] <= wheel <= b.probe_bounds[1]:
      self.prediction = wheel+float(x@b.probe)
      error = abs(code(self.prediction, q)-code(raw, q))
      self.count += 1
      self.matches += int(error == 0)
      self.total += error*q
      self.worst = max(self.worst, error)
      if temporary is not None:
        b.score(x, error, raw != prev, abs(code(temporary, q)-code(raw, q)), q)
    if abs(raw-wheel) <= 12:
      b.train(x, raw-wheel, wheel, q)
      if self.drive not in self.trips:
        self.trips = (self.trips+[self.drive])[-64:]

  def snapshot(self):
    # Fold partial batches into a copy for short trips and crash recovery.
    # Saving must not affect the in-flight candidate or its holdout window.
    from copy import copy
    def packed(b):
      saved = copy(b)
      saved.rows = b.rows.copy()
      saved.gram, saved.rhs = b.gram.copy(), b.rhs.copy()
      saved.flush(self.quantum)
      return saved.snapshot()
    return {'trips': self.trips, 'bands': {str(k): packed(b) for k, b in self.bands.items() if b.count or b.rows}}

  def restore_data(self, data):
    trips = data['trips']
    if not isinstance(trips, list) or len(trips) > 64 or not all(isinstance(t, str) and len(t) <= 128 for t in trips):
      raise ValueError("invalid trips")
    bands = {int(k): Band.load(row) for k, row in data['bands'].items()}
    if not all(0 <= k <= 25 and 10*k <= b.low <= b.high < 10*k+10 for k, b in bands.items()):
      raise ValueError("invalid speed band")
    for b in bands.values():
      if b.high-b.low < 2*self.quantum:
        b.probe = None
    self.trips, self.bands = list(dict.fromkeys(trips)), bands
    self.interrupt()
