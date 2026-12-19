"""Bounded, observation-only calibration. A learned curve cannot grant display eligibility."""
import hashlib
import json
import math
import os
import tempfile
from collections import deque
from pathlib import Path

import numpy as np

from openpilot.selfdrive.locationd.speed_data import Curve, MAX_KPH, priors

VERSION = 3
CENTERS = tuple(range(5, MAX_KPH+1, 10))
LAGS = np.arange(0, 601, 10)
WINDOW = 300  # about 30 seconds at 10 Hz


class Learner:
  def __init__(self, platform: str, drive: str, prior: Curve | None = None, quantum: float = 1.):
    self.platform = platform
    self.drive = drive
    self.prior = prior
    self.models = priors(platform, quantum)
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
    self.matches = self.count = self.worst = self.total = self.drift = 0
    self.validation_lag = 0.
    self.qualified = False
    self.monitor: deque[int] = deque(maxlen=100)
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
    self.qualified = False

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
    self.qualified = False
    t, w, y = np.asarray(self.window).T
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
      if best < 600 and min(errors) < .22*self.quantum**2:
        self.lags = (self.lags + [best])[-12:]
    if not self.lags or np.std(self.lags) > 60:
      return
    x = np.interp(t - np.median(self.lags)/1000, t, w)
    if not self.initialized and not self.bins:
      self.choose_prior(x[idx], y[idx])
    # Compare the frozen previous trip before consuming any new training observations.
    if self.independent:
      held_x = np.interp(t[idx] - self.validation_lag/1000, t, w)
      for v, z in zip(held_x, y[idx], strict=True):
        pred = self.independent.forward(v)
        if pred is not None:
          band = int(v//10)*10 + 5
          self.validated_bins[band] = self.validated_bins.get(band, 0) + 1
          error = abs(math.floor(pred/self.quantum+.5) - round(z/self.quantum))
          self.count += 1
          self.total += error * self.quantum
          self.matches += int(error == 0)
          self.worst = max(error, self.worst)
          self.drift = max(0, self.drift + (1 if error >= 2 else -1))
          self.monitor.append(error)
          if self.drift >= 15 or (len(self.monitor) == 100 and sum(self.monitor) > 40):
            self.qualified = False
            self.shifted = True
            self.bins.clear()
            self.candidate = self.independent = None
            self.lags.clear()
            self.prior = None
            self.initialized = False
            self.trips.clear()
            return
    # Equal weight for rising and falling speeds. Each window has a per-bin cap.
    direction = np.gradient(x, t)
    changed = False
    weights = np.zeros_like(x)
    for c in CENTERS:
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
    keys = max(runs, key=len)
    if len(keys) < 3:
      return
    try:
      trial = self.refine(keys, x, y, weights)
    except (ValueError, np.linalg.LinAlgError):
      return
    prev = self.candidate
    self.delta = max(abs(a-b) for a,b in zip(prev.cluster, trial.cluster, strict=True)) if prev and prev.wheel == trial.wheel else 100.
    self.candidate = trial
    if changed and self.drive not in self.trips:
      self.trips = (self.trips+[self.drive])[-16:]
    if (self.independent and self.drive in self.trips and self.independent.wheel == trial.wheel and self.progress >= .95 and self.count >= 300
        and self.matches/self.count >= .95 and self.total/self.count <= .05 and self.worst <= 1
        and abs(self.validation_lag - np.median(self.lags)) <= 60
        and max(abs(a-b) for a, b in zip(self.independent.cluster, trial.cluster, strict=True)) <= .25
        and all(self.bins.get(int(k), [0, 0])[1] >= 20 and self.validated_bins.get(int(k), 0) >= 20
                for k in keys)):
      self.shifted = False
      self.previous = self.independent
      self.qualified = True
    else:
      self.qualified = False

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
    if not supported(self.platform) or not self.previous or self.shifted or not self.qualified:
      return None
    y = self.previous.forward(wheel)
    if (y is None or not 0 <= raw <= MAX_KPH or (self.quantum == 1. and (raw >= 255 or y >= 254.5))
        or abs(y-raw) > 1.5*self.quantum):
      return None
    return y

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
    if (not closing and now-self.written < 300) or not (self.bins or self.shifted):
      return
    path.parent.mkdir(parents=True, exist_ok=True)
    def pack(curve):
      return [curve.wheel, curve.cluster] if curve else None
    payload = json.dumps([VERSION, path.stem, self.platform, self.quantum, self.bins, self.trips, self.lags, pack(self.previous),
                          pack(self.candidate), self.shifted], allow_nan=False)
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
      self.written = now
    finally:
      if tmp:
        tmp.unlink(missing_ok=True)

  def _load(self, path):
    try:
      if path.stat().st_size > 16384:
        return None
      data, digest = json.loads(path.read_text())
      if hashlib.sha256(data.encode()).hexdigest() != digest:
        return None
      version, identity, platform, quantum, bins, trips, lags, previous, candidate, shifted = json.loads(data)
      if identity != path.stem or version != VERSION or quantum != self.quantum or platform != self.platform or not isinstance(shifted, bool):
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
      return points, trips, lags, unpack(previous), unpack(candidate), shifted
    except (OSError, ValueError, AttributeError, TypeError, OverflowError, RecursionError):
      return None

  def restore(self, path: Path):
    saved = self._load(path) or self._load(path.with_suffix('.bak'))
    if saved:
      self.bins, self.trips, self.lags, self.previous, self.candidate, self.shifted = saved
      if self.drive not in self.trips and len(set(self.trips)) >= 2 and len(self.lags) >= 3 and np.std(self.lags) <= 60:
        self.independent = self.candidate or (None if self.shifted else self.previous)
        self.validation_lag = float(np.median(self.lags))
      # A restart never elevates a candidate or bypasses fresh observation checks.
      self.qualified = False
