"""Bounded, observation-only calibration. A learned curve cannot grant display eligibility."""
import hashlib
import itertools
import json
import math
import os
import tempfile
from collections import deque
from pathlib import Path

import numpy as np

from openpilot.selfdrive.locationd.speed_data import Curve, MAX_KPH, priors

from openpilot.selfdrive.locationd.speed_data.defaults import identify, load_defaults

VERSION = 5
CENTERS = tuple(range(5, MAX_KPH+1, 10))
LAGS = np.arange(0, 601, 10)
WINDOW = 300  # about 30 seconds at 10 Hz


def compose(spans: list[tuple[float, float, Curve]], base: Curve | None = None) -> Curve:
  """Identity outside approved spans. Bound correction by distance to each edge.

  At each knot, clip the frozen target between two increasing envelopes.
  Joining the resulting strictly increasing knots preserves monotonicity.
  Include half-band points so even an isolated end band has an interior.
  """
  values = dict(zip(base.wheel, base.cluster, strict=True)) if base else {0.: 0., float(MAX_KPH): float(MAX_KPH)}
  for lo, hi, frozen in spans:
    for x in np.arange(lo, hi+.01, .5):
      y = frozen.forward(x)
      if y is None:
        raise ValueError("unsupported display span")
      # Distance in the fallback curve's range keeps both envelopes increasing.
      b = base.forward(x) if base else x
      left = base.forward(lo) if base else lo
      right = base.forward(hi) if base else hi
      if b is None or left is None or right is None:
        raise ValueError("incomplete fallback")
      width = min(b-left, right-b if hi < MAX_KPH else MAX_KPH)
      values[float(x)] = float(b + np.clip(y-b, -.9*width, .9*width))
  knots = tuple(sorted(values))
  return Curve(knots, tuple(values[k] for k in knots))


def estimate_lag(t, w, y, quantum):
  idx = t > t[0] + .65
  dynamic = idx & (np.abs(np.gradient(w, t)) > 1.3)
  if dynamic.sum() >= 40 and np.ptp(w[dynamic]) > 10:
    errors = []
    for delay in LAGS:
      x = np.interp(t[dynamic] - delay/1000, t, w)
      groups = (x // 10).astype(int)
      residual = y[dynamic] - x
      bias = np.bincount(groups, weights=residual) / np.maximum(np.bincount(groups), 1)
      errors.append(np.minimum(1., (residual - bias[groups])**2).mean())
    best = int(LAGS[np.argmin(errors)])
    if best < 600 and min(errors) < .22*quantum**2:
      return best
  return None


class Learner:
  def __init__(self, platform: str, drive: str, prior: Curve | None = None, quantum: float = 1., firmware: str = ""):
    self.platform = platform
    self.drive = drive
    self.prior = prior
    self.models = priors(platform, quantum)
    self.firmware = firmware
    self.defaults = load_defaults(platform, quantum)
    self.default_curve: Curve | None = None
    self.default_base: Curve | None = None
    self.default_hint: str | None = None
    self.vote: str | None = None
    self.seed = "local"
    self.quantum = quantum
    self.validated_bins: dict[int, int] = {}
    self.initialized = prior is not None
    self.window: deque[tuple[float, float, float]] = deque(maxlen=WINDOW)
    self.bins: dict[int, list[float]] = {}
    self.trips: list[str] = []
    self.lags: list[int] = []
    self.candidate: Curve | None = None
    self.previous: Curve | None = None
    self.independent: Curve | None = None
    self.matches = self.count = self.worst = self.total = 0
    self.validation_lag = 0.
    self.qualified = False
    self.monitors: dict[int, deque[int]] = {}
    self.drifts: dict[int, int] = {}
    self.quarantined: set[int] = set()
    self.approved: set[int] = set()
    self.stats: dict[int, list[float]] = {}
    self.reasons: dict[int, str] = {}
    self.last_evidence: dict[int, list[float]] = {}
    self.last_approved: set[int] = set()
    self.fragments: list[Curve] = []
    self.frozen: list[Curve] = []
    self.composite: Curve | None = None
    self.ready = False
    self.decisions: set[int] = set()
    self.shifted = False
    self.delta = 100.
    self.written = -1e6

  @property
  def coverage(self):
    return sum(1 for _, weight in self.bins.values() if weight >= 20) / len(CENTERS)

  @property
  def progress(self):
    return min(1., len(self.trips)/3, len(self.lags)/4, self.count/300, 1./(1.+self.delta))

  def interrupt(self):
    self.window.clear()
    self.vote = None
    self.default_curve = self.default_base = None
    self.suspend()

  def suspend(self):
    self.approved.clear()
    self.composite = None
    self.ready = self.qualified = False

  def observe(self, t: float, speed: float, raw: float):
    if not (math.isfinite(t) and 3 <= speed <= MAX_KPH and 0 <= raw <= MAX_KPH
            and (self.quantum != 1. or raw < 255) and abs(speed-raw) < 15):
      self.interrupt()
      return
    if self.window:
      dt = t - self.window[-1][0]
      if dt < 0 or dt > .25:
        self.interrupt()
      elif dt < .085:
        return
    self.window.append((t, speed, raw))
    if len(self.window) == WINDOW:
      self.fit()
      self.window.clear()

  def fit(self):
    self.suspend()
    self.decisions.clear()
    self.default_curve = self.default_base = None
    t, w, y = np.asarray(self.window).T
    idx = t > t[0] + .65
    delay = estimate_lag(t, w, y, self.quantum)
    if delay is not None:
      self.lags = (self.lags + [delay])[-12:]
    if not self.lags or np.std(self.lags) > 60:
      self.vote = None
      return
    x = np.interp(t - np.median(self.lags)/1000, t, w)
    if self.defaults:
      self.match_default(x[idx], y[idx])
    if not self.initialized and not self.bins:
      self.choose_prior(x[idx], y[idx])
    # Compare the frozen previous trip before consuming any new training observations.
    if self.independent:
      held_x = np.interp(t[idx] - self.validation_lag/1000, t, w)
      for v, z in zip(held_x, y[idx], strict=True):
        pred = next((f.forward(v) for f in self.frozen if f.wheel[0] <= v <= f.wheel[-1]), None)
        if pred is not None:
          band = int(v//10)*10 + 5
          self.validated_bins[band] = self.validated_bins.get(band, 0) + 1
          error = abs(math.floor(pred/self.quantum+.5) - round(z/self.quantum))
          self.count += 1
          self.total += error * self.quantum
          self.matches += int(error == 0)
          self.worst = max(error, self.worst)
          row = self.stats.setdefault(band, [0, 0, 0., 0])
          row[0] += 1
          row[1] += int(error == 0)
          row[2] += error * self.quantum
          row[3] = max(row[3], error)
          drift = max(0, self.drifts.get(band, 0) + (1 if error >= 2 else -1))
          self.drifts[band] = drift
          monitor = self.monitors.setdefault(band, deque(maxlen=100))
          monitor.append(error)
          if drift >= 15 or (len(monitor) == 100 and sum(monitor) > 40):
            self.shifted = True
            self.quarantined.add(band)
            # Keep the existing knot as an anchor until the drive ends.
            # Removing it here would split and invalidate adjacent fits.
    # Equal weight for rising and falling speeds. Each window has a per-bin cap.
    direction = np.gradient(x, t)
    changed = False
    weights = np.zeros_like(x)
    for c in CENTERS:
      if c in self.quarantined:
        continue
      mask = idx & (abs(x-c) < 5) & (abs(y-x) <= 8)
      if c == MAX_KPH and c not in self.bins and not np.any(mask & (x == MAX_KPH)):
        continue  # Never extend the endpoint beyond observed wheel speeds.
      if mask.sum() < 5 or np.ptp(x[mask]) < 1:
        continue
      initial = self.prior.forward(c) if self.prior else None
      current, weight = self.bins.get(c, [initial if initial is not None else float(c), 5. if initial is not None else 0.])
      estimates = []
      selected = []
      for sign in (-1, 1):
        m = mask & (direction*sign > .3)
        if m.sum() < 3:
          continue
        selected.append(m)
        residual = (y-x)[m]
        # A rounded integer bounds the unquantized target within half a unit.
        lo, hi = np.percentile(residual, [95, 5]) + np.array([-.5, .5])*self.quantum
        estimates.append((lo+hi)*.5)
      if not estimates:
        continue
      mass = min(30, *(int(m.sum()) for m in selected))
      for m in selected:
        weights[m] = mass / m.sum()
      target = float(c+np.mean(estimates))
      gain = min(1., 10/(10+weight))
      changed = True
      self.bins[c] = [current + gain*(target-current), min(100., weight+min(10, int(mask.sum())))]
    runs: list[list[int]] = [[]]
    for c in CENTERS:
      if c in self.bins:
        runs[-1].append(c)
      elif runs[-1]:
        runs.append([])
    old = self.fragments
    self.fragments = []
    self.delta = 0. if self.frozen else 100.
    self.reasons = dict.fromkeys(self.bins, "training domain")
    for keys in runs:
      if len(keys) < 3:
        continue
      self.candidate = next((f for f in old if f.wheel[0] <= keys[-1] and f.wheel[-1] >= keys[0]), None)
      try:
        trial = self.refine(keys, x, y, weights)
      except (ValueError, np.linalg.LinAlgError):
        continue
      self.fragments.append(trial)
    self.candidate = max(self.fragments, key=lambda f: len(f.wheel), default=None)
    if self.candidate and changed and self.drive not in self.trips:
      self.trips = (self.trips+[self.drive])[-16:]
    self.assess(old)

  def match_default(self, x, y):
    # Two non-overlapping live windows; disk state cannot substitute a vote.
    key = identify(self.defaults, x, y, self.quantum)
    self.default_curve = self.default_base = None
    if key and key == self.vote and len(self.lags) >= 2:
      curve = self.defaults[key]
      self.default_base = compose([(curve.wheel[0], curve.wheel[-1], curve)])
      self.default_curve = curve
      self.default_hint = key
    self.vote = key

  def assess(self, old: list[Curve]):
    # Sample independence and the clock apply to the entire drive. Accuracy,
    # convergence and support belong to the frozen ten-km/h band.
    common = (self.drive in self.trips and len(self.trips) >= 3 and len(self.lags) >= 4 and self.count >= 300
              and np.std(self.lags) <= 60 and abs(self.validation_lag - np.median(self.lags)) <= 60)
    spans = []
    for frozen in self.frozen:
      for c in CENTERS:
        if not frozen.wheel[0] <= c <= frozen.wheel[-1]:
          continue
        lo, hi = max(c-5, frozen.wheel[0]), min(c+5, frozen.wheel[-1])
        points = (lo, c, hi)

        def local_difference(curves, reference, left=lo, right=hi, samples=points):
          for curve in curves:
            if curve.wheel[0] <= left and curve.wheel[-1] >= right:
              return max(abs(curve.forward(v)-reference.forward(v)) for v in samples)
          return 100.

        trial = next((f for f in self.fragments if f.wheel[0] <= lo and f.wheel[-1] >= hi), None)
        delta = local_difference(old, trial) if trial else 100.
        self.delta = max(self.delta, delta)
        n, matches, total, worst = self.stats.get(c, [0, 0, 0., 0])
        if c in self.quarantined:
          reason = "drift"
        elif self.bins.get(c, [0, 0])[1] < 20:
          reason = "training weight"
        elif n < 20:
          reason = "validation samples"
        elif not common:
          reason = "drive/clock/sample gate"
        elif matches/n < .95 or total/n > .05 or worst > 1:
          reason = "accuracy"
        elif 1./(1.+delta) < .95 or local_difference(self.fragments, frozen) > .25:
          reason = "convergence"
        else:
          reason = "approved"
          self.approved.add(c)
          if spans and spans[-1][1] == lo and spans[-1][2] is frozen:
            spans[-1] = (spans[-1][0], hi, frozen)
          else:
            spans.append((lo, hi, frozen))
        self.reasons[c] = reason
    if not spans:
      return
    try:
      self.composite = compose(spans, self.default_base)
    except ValueError:
      self.suspend()
      return
    self.previous = self.independent
    self.decisions = self.approved.copy()
    self.qualified = True
    self.ready = self.approved == set(self.bins) and not self.quarantined
    self.shifted = bool(self.quarantined)

  def refine(self, keys, x, y, weights):
    # Keep the coarse curve until delay estimates are repeatable and the
    # observed offset spans a whole code. Never change eligibility bands.
    coarse = Curve(tuple(keys), tuple(self.bins[k][0] for k in keys))
    if len(self.lags) < 3 or np.ptp(np.subtract(coarse.cluster, coarse.wheel)) < self.quantum:
      return coarse
    knots = np.arange(keys[0], keys[-1]+1, 5)
    offsets = np.interp(knots, keys, [self.bins[k][0]-k for k in keys])
    if self.candidate:
      for i, k in enumerate(knots):
        old = self.candidate.forward(k)
        if old is not None:
          offsets[i] = old-k
    use = (weights > 0) & (x >= knots[0]) & (x <= knots[-1])
    if use.any():
      basis = np.maximum(0., 1.-abs(x[use, None]-knots)/5)
      residual = y[use]-x[use]
      # Limit the curvature penalty to adjacent points with local support.
      smooth = np.diff(np.eye(len(knots)), n=2, axis=0)
      smooth = smooth[np.convolve(basis.sum(axis=0) > 0, np.ones(3), 'valid') == 3]
      anchor = offsets.copy()
      ridge = np.full(len(knots), .05)
      if self.candidate:
        history = np.interp(knots, keys, [self.bins[k][1] for k in keys])
        known = (knots >= self.candidate.wheel[0]) & (knots <= self.candidate.wheel[-1])
        ridge[known] += (history[known]/10)**2*.1
      # Soft rounding interval with a 0.05-code margin. Reduce the slope
      # inside the interval, cap outlier influence and anchor older fits.
      penalty = np.diag(ridge) + .1*smooth.T@smooth
      for _ in range(8):
        e = residual-basis@offsets
        boundary = .45*self.quantum
        w = np.where(abs(e) > boundary, 1., .025)
        target = residual-np.where(abs(e) > boundary, np.sign(e)*boundary*.975, 0.)
        w *= weights[use]*np.minimum(1., self.quantum/np.maximum(.01, abs(e)))
        mat = basis.T*w
        offsets = np.linalg.solve(mat@basis + penalty, mat@target + ridge*anchor)
    return Curve(tuple(map(int, knots)), tuple(map(float, knots+offsets)))

  def display(self, wheel: float, raw: float) -> float | None:
    from openpilot.selfdrive.locationd.speed_data import supported
    if not supported(self.platform) or not 0 <= wheel <= MAX_KPH:
      return None
    if not self.qualified or not self.composite or int(wheel//10)*10+5 not in self.approved:
      if not self.default_curve or not self.default_base or not 0 <= raw <= MAX_KPH:
        return None
      target = self.default_curve.forward(wheel)
      if (target is None or (self.quantum == 1. and (raw >= 255 or target >= 254.5))
          or abs(target-raw) > 1.5*self.quantum):
        return None
      return self.default_base.forward(wheel)
    # The raw signal validates the unblended model. Checking the taper against
    # the cluster would cut the ramp short precisely at the transition.
    y = next((f.forward(wheel) for f in self.frozen if f.wheel[0] <= wheel <= f.wheel[-1]), None)
    if (y is None or not 0 <= raw <= MAX_KPH or (self.quantum == 1. and (raw >= 255 or y >= 254.5))
        or abs(y-raw) > 1.5*self.quantum):
      return None
    return self.composite.forward(wheel)

  def choose_prior(self, x, y):
    # A prior is a starting point, never a vote for display approval.
    scores = []
    for name, curve in self.models.items():
      use = (x >= curve.wheel[0]) & (x <= curve.wheel[-1])
      if use.sum() < 60 or np.ptp(x[use]) < 8:
        continue
      residual = abs(np.interp(x[use], curve.wheel, curve.cluster) - y[use])
      scores.append((float(np.mean(np.minimum(3., np.maximum(0., residual - .5*self.quantum)))), name))
    scores.sort()
    if scores and scores[0][0] < .3 and (len(scores) == 1 or scores[1][0] - scores[0][0] > .15):
      self.seed = scores[0][1]
      self.prior = self.models[self.seed]
    self.initialized = True

  def save(self, path: Path, now: float, *, closing=False):
    if (not closing and now-self.written < 300) or not (self.bins or self.shifted or self.default_hint):
      return
    path.parent.mkdir(parents=True, exist_ok=True)
    def pack(curve):
      return [curve.wheel, curve.cluster] if curve else None
    payload = json.dumps([VERSION, path.stem, self.platform, self.quantum, self.bins, self.trips, self.lags, pack(self.previous),
                          pack(self.candidate), self.shifted, [pack(f) for f in self.fragments],
                          self.stats, sorted(self.decisions), sorted(self.quarantined), self.firmware, self.default_hint], allow_nan=False)
    tmp = None
    try:
      with tempfile.NamedTemporaryFile('w', dir=path.parent, delete=False) as f:
        tmp = Path(f.name)
        json.dump([payload, hashlib.sha256(payload.encode()).hexdigest()], f)
        f.flush()
        os.fsync(f.fileno())
      if path.exists() and self._load(path) is not None:
        path.replace(path.with_suffix('.bak'))
      tmp.replace(path)
      folder = os.open(path.parent, os.O_RDONLY | os.O_DIRECTORY)
      try:
        os.fsync(folder)
      finally:
        os.close(folder)
      self.written = now
    finally:
      if tmp:
        tmp.unlink(missing_ok=True)

  def _load(self, path):
    try:
      if path.stat().st_size > 32768:
        return None
      data, digest = json.loads(path.read_text())
      if hashlib.sha256(data.encode()).hexdigest() != digest:
        return None
      version, identity, platform, quantum, bins, trips, lags, previous, candidate, shifted, *extra = json.loads(data)
      if identity != path.stem or version not in (3, 4, VERSION) or quantum != self.quantum or platform != self.platform or not isinstance(shifted, bool):
        return None
      if not isinstance(trips, list) or len(trips) > 16 or not all(isinstance(s, str) for s in trips):
        return None
      if len(set(trips)) != len(trips):
        return None
      if not isinstance(lags, list) or len(lags) > 12 or not all(type(v) is int and v in LAGS for v in lags):
        return None
      points = {int(k): [float(v), float(n)] for k, (v,n) in bins.items()}
      if not all(k in CENTERS and abs(v-k) <= 8 and 0 < n <= 100 for k,(v,n) in points.items()):
        return None
      def unpack(row):
        if row is None:
          return None
        curve = Curve(*map(tuple, row))
        lo, hi = curve.wheel[0], curve.wheel[-1]
        coarse = tuple(k for k in CENTERS if lo <= k <= hi)
        if (lo not in CENTERS or hi not in CENTERS or hi-lo < 20
            or curve.wheel not in (coarse, tuple(range(int(lo), int(hi)+1, 5)))):
          raise ValueError("invalid cached domain")
        return curve
      main = unpack(candidate)
      if version == 3:
        if extra:
          return None
        return points, trips, lags, unpack(previous), main, shifted, [main] if main else [], {}, set(), None
      hint = None
      if version == VERSION:
        *extra, firmware, hint = extra
        if firmware != self.firmware:
          return None
        if hint is not None and (not isinstance(hint, str) or hint not in self.defaults):
          hint = None
      rows, stats, approved, quarantined = extra
      fragments = [unpack(row) for row in rows]
      if any(f is None for f in fragments):
        return None
      if not fragments and main:
        fragments = [main]
      if (any(a.wheel[-1] >= b.wheel[0] for a, b in itertools.pairwise(fragments))
          or main != max(fragments, key=lambda f: len(f.wheel), default=None)):
        return None
      evidence = {int(k): list(row) for k, row in stats.items()}
      if (not set(approved) <= evidence.keys() or
          any(k not in CENTERS or not (0 <= m <= n and 0 <= err <= n*MAX_KPH and 0 <= worst <= 1024)
              for k, (n, m, err, worst) in evidence.items())):
        return None
      for k in quarantined:
        if k not in CENTERS or k in approved:
          return None
        points.pop(k, None)
      return points, trips, lags, unpack(previous), main, shifted, fragments, evidence, set(approved), hint
    except (OSError, ValueError, AttributeError, TypeError, OverflowError, RecursionError):
      return None

  def restore(self, path: Path):
    # A second restore on the same instance must not retain live evidence.
    self.interrupt()
    self.default_hint = None
    self.last_approved.clear()
    self.last_evidence.clear()
    self.delta = 100.
    self.shifted = False
    self.bins.clear()
    self.fragments.clear()
    self.lags.clear()
    self.trips.clear()
    self.previous = self.candidate = None
    self.independent = None
    self.frozen = []
    self.stats.clear()
    self.decisions.clear()
    self.validated_bins.clear()
    self.monitors.clear()
    self.drifts.clear()
    self.quarantined.clear()
    self.matches = self.count = self.total = self.worst = 0
    saved = self._load(path) or self._load(path.with_suffix('.bak'))
    if saved:
      (self.bins, self.trips, self.lags, self.previous, self.candidate, self.shifted,
       self.fragments, self.last_evidence, self.last_approved, self.default_hint) = saved
      if self.drive not in self.trips and len(set(self.trips)) >= 2 and len(self.lags) >= 3 and np.std(self.lags) <= 60:
        self.frozen = self.fragments.copy()
        self.independent = self.candidate
        self.validation_lag = float(np.median(self.lags))
      # A restart never elevates a candidate or bypasses fresh observation checks.
      self.qualified = False
