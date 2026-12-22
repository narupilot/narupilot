"""Causal display learning. No controller feedback or platform-specific calibration."""
from collections import deque
from dataclasses import dataclass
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


# Independent refusal bits. A short, accurate but steady run is not evidence
# of response at digit changes. Keep collecting rather than reset every 256.
SAMPLES, EDGES, EXACT, MAE, MAXIMUM, RESPONSE, DRIFT, BASELINE, LATENCY = (1 << i for i in range(9))
HISTORY, RANGE, SIGNAL, RECHECK, WITHDRAWN, TRAINING, NO_PAIR = (1 << i for i in range(9, 16))


@dataclass
class Evidence:
  n: int = 0
  misses: int = 0
  total: int = 0
  worst: int = 0
  edges: int = 0
  late: int = 0
  baseline: int = 0
  incumbent: int = 0
  delta: float = 0.
  lag: float = 0.
  edge_time: float = 0.

  def __len__(self):
    return self.n

  def add(self, err, edge, temp, inc, delta, dt):
    self.n += 1
    self.total += err
    self.misses += int(err > 0)
    self.worst = max(self.worst, err)
    self.edges += int(edge)
    self.late += int(edge and err > 0)
    self.baseline += temp
    self.incumbent += inc
    self.delta = max(delta, self.delta)
    # One-frame response cost, weighted by the observed sampling interval.
    if edge:
      self.lag += dt * (err > 0)
      self.edge_time += dt

  def rejected(self, q, recheck=False):
    return ((SAMPLES if self.n < (64 if recheck else VALIDATION) else 0)
            | (EDGES if self.edges < (4 if recheck else 12) else 0)
            | (EXACT if self.misses > .05*self.n else 0)
            | (MAE if self.total*q > .05*self.n else 0)
            | (MAXIMUM if self.worst*q > 1 else 0)
            | (RESPONSE if self.late > .4*self.edges else 0)
            | (DRIFT if self.delta > .25*q else 0)
            | (BASELINE if self.total > self.baseline else 0)
            | (LATENCY if self.lag > .4*self.edge_time else 0))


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
    self.test = Evidence()
    self.live = Evidence()
    self.proof = Evidence()
    self.saved: np.ndarray | None = None
    self.wins = self.losses = self.resumed = 0
    self.last_rejection = 0
    self.reason = TRAINING
    self.health: deque[tuple[int, int]] = deque(maxlen=80)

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
      self.test = Evidence()

  def score(self, x, error, changed, temporary_error, q, dt, incumbent):
    if self.probe is None:
      return
    # Keep the tested weights and their training envelope fixed.
    delta = abs(float(x@(self.probe-self.solve()))) if len(self.test) % 16 == 0 else 0.
    e = self.test
    e.add(error, changed, temporary_error, incumbent, delta, dt)
    self.reason = e.rejected(q)
    if e.n < VALIDATION or (e.edges < 12 and e.n < 4096 and not self.reason & (MAXIMUM | DRIFT)):
      return
    self.last_rejection = self.reason
    extends = self.probe_bounds[0] <= self.bounds[0] and self.probe_bounds[1] >= self.bounds[1] and self.probe_bounds != self.bounds
    if not self.reason and (self.active is None or e.total < e.incumbent or (extends and e.total == e.incumbent)):
      self.active = self.probe
      self.bounds = self.probe_bounds
      self.saved = None
      self.proof = e
      self.health.clear()
      self.wins += 1
    self.probe = None
    self.test = Evidence()

  def check_saved(self, x, wheel, raw, q, edge, temp, dt):
    if self.saved is None or not self.bounds[0] <= wheel <= self.bounds[1]:
      return
    e = self.live
    err = abs(code(wheel+float(x@self.saved), q)-code(raw, q))
    delta = abs(float(x@(self.saved-self.solve()))) if e.n % 16 == 0 else 0.
    e.add(err, edge, temp, 0, delta, dt)
    self.reason = RECHECK | e.rejected(q, True)
    if self.reason == RECHECK:
      self.active = self.saved
      self.saved = None
      self.reason = 0
      self.resumed += 1
      self.test = Evidence()
    elif e.worst*q > 1 or e.delta > .25*q or (e.n >= 64 and e.edges >= 4) or e.n >= 4096:
      self.saved = None
      self.reason |= WITHDRAWN
      self.last_rejection = self.reason

  def snapshot(self):
    model = self.active if self.active is not None else self.saved
    proof = None if model is None else [model.tolist(), list(self.bounds), vars(self.proof)]
    return [self.count, self.low, self.high, self.gram.tolist(), self.rhs.tolist(),
            {'version': 2, 'approved': proof, 'wins': self.wins, 'losses': self.losses, 'resumed': self.resumed}]

  @classmethod
  def load(cls, row, quantum=1.):
    b = cls()
    n, lo, hi, gram, rhs, *extra = row
    if extra:
      meta, = extra
      if meta['version'] != 2 or any(type(meta[k]) is not int or meta[k] < 0 for k in ('wins', 'losses', 'resumed')):
        raise ValueError('invalid speed evidence version')
      b.wins, b.losses, b.resumed = meta['wins'], meta['losses'], meta['resumed']
      if meta['approved'] is not None:
        weights, bounds, stats = meta['approved']
        b.saved = np.asarray(weights, dtype=float)
        left, right = bounds
        b.bounds = left, right
        e = Evidence(**stats)
        if (b.saved.shape != (SIZE,) or not np.isfinite(b.saved).all() or np.max(abs(b.saved)) > 100
            or not lo <= left < right <= hi or right-left < 2*quantum or n < 2*BATCH
            or not all(math.isfinite(v) and v >= 0 for v in vars(e).values())
            or e.n > 4096 or e.edges > e.n or e.late > e.misses or e.misses > e.total or e.rejected(quantum)):
          raise ValueError('invalid speed evidence')
        b.proof = e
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
    self.identity_scope = 'unknown'
    self.restore_status = 'new'
    self.save_status = 'idle'
    self.reason = SIGNAL
    self.band = -1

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
    self.reason = SIGNAL
    self.band = -1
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
    self.band = int(wheel//10)
    self.reason = HISTORY
    dt = t-self.window[-1][0] if self.window else 0.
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
    key = self.band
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
    paired = temporary is not None and math.isfinite(temporary)
    baseline = abs(code(temporary, q)-code(raw, q)) if paired else 0
    if paired:
      b.check_saved(x, wheel, raw, q, raw != prev, baseline, dt)
    incumbent = baseline
    if b.active is not None and b.bounds[0] <= wheel <= b.bounds[1]:
      estimate = wheel+float(x@b.active)
      err = abs(code(estimate, q)-code(raw, q))
      incumbent = err
      if paired:
        b.health.append((err, baseline))
      losses = sum(a for a, _ in b.health)
      lagging = len(b.health) == 80 and losses >= 5 and losses > sum(v for _, v in b.health)+3
      if err*q > 1.5 or lagging or (len(b.health) >= 20 and losses > .1*len(b.health)):
        b.active = None
        b.probe = None
        b.test = Evidence()
        b.last_rejection = b.reason = WITHDRAWN
        b.losses += 1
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
      if paired:
        b.score(x, error, raw != prev, baseline, q, dt, incumbent)
    self.reason = b.reason
    if b.saved is not None:
      self.reason |= RECHECK
    if not paired:
      self.reason |= NO_PAIR
    if b.active is not None and not b.bounds[0] <= wheel <= b.bounds[1]:
      self.reason |= RANGE
    elif b.probe is not None and self.prediction is None:
      self.reason |= RANGE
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
    bands = {int(k): Band.load(row, self.quantum) for k, row in data['bands'].items()}
    if not all(0 <= k <= 25 and 10*k <= b.low <= b.high < 10*k+10 for k, b in bands.items()):
      raise ValueError("invalid speed band")
    for b in bands.values():
      if b.high-b.low < 2*self.quantum:
        b.probe = None
    self.trips, self.bands = list(dict.fromkeys(trips)), bands
    self.interrupt()
