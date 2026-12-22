"""Volatile display-only correction. Never contributes evidence to Learner."""
from collections import deque
import math

import numpy as np


class TripCorrection:
  def __init__(self, quantum: float):
    if not math.isfinite(quantum) or quantum <= 0:
      raise ValueError("invalid speed quantum")
    self.q = quantum
    self.rows: deque[tuple[float, float, float]] = deque(maxlen=100)
    self.reset()

  def reset(self):
    self.rows.clear()
    self.fit_time = self.attempt_time = -1.
    self.fitted: float | None = None
    self.offset: float | None = None
    self.delay = 0.

  def valid(self, t, wheel, raw):
    return (all(math.isfinite(v) for v in (t, wheel, raw)) and t >= 0 and
            0 <= wheel <= 255 and 0 <= raw <= 255 and
            not (self.q == 1. and raw >= 255) and abs(wheel-raw) < 15 and
            abs(raw/self.q - round(raw/self.q)) < 1e-5)

  def observe(self, t: float, wheel: float, raw: float):
    if not self.valid(t, wheel, raw):
      self.reset()
      return
    if self.rows:
      dt = t-self.rows[-1][0]
      # Keep low-speed samples out of the established moving-speed fit.
      if not 0 < dt <= .25 or (wheel < 3) != (self.rows[-1][1] < 3):
        self.reset()
      elif dt < .045:
        return
    self.rows.append((t, wheel, raw))
    if wheel >= 3 and len(self.rows) >= 10 and (self.attempt_time < 0 or t-self.attempt_time >= .4):
      self.attempt_time = t
      self.fit(t)
    # Retain the last successful fit briefly while fresh observations continue.
    # Until a fit exists, the last five observed code differences work immediately.
    if self.fitted is not None and 0 <= t-self.fit_time <= 3:
      self.offset = self.fitted
    else:
      self.fitted = None
      self.offset = float(np.median([y-x for _, x, y in list(self.rows)[-5:]]))
      self.delay = 0.

  def fit(self, t):
    ts, x, y = np.asarray(self.rows).T
    use = ts >= ts[0] + .6
    if np.count_nonzero(use) < 8:
      return
    delays = np.arange(0, .601, .02)
    aligned = np.interp(ts[use][None, :] - delays[:, None], ts, x)
    residual = y[use] - aligned
    train = residual[:, :-3]
    offsets = np.median(train, axis=1)
    error = abs(train-offsets[:, None])
    loss = np.mean(np.maximum(error-.5*self.q, 0)**2 + .025*error**2, axis=1)
    best = int(loss.argmin())
    offset = float(offsets[best])
    if abs(offset) > 8 or loss[best] > .05*self.q**2:
      return
    # A constant acceleration can make delay and translation indistinguishable.
    plausible = offsets[loss <= loss[best]+.005*self.q**2]
    if np.ptp(plausible) > .75*self.q or np.max(abs(residual[best, -3:]-offset)) > .9*self.q:
      return
    if self.fitted is not None and abs(offset-self.fitted) < .08*self.q:
      offset = self.fitted
    self.fitted, self.delay, self.fit_time = offset, float(delays[best]), t

  def display(self, t: float, wheel: float, raw: float) -> float | None:
    if (not self.valid(t, wheel, raw) or self.offset is None or not self.rows or
        not 0 <= t-self.rows[-1][0] < .25):
      return None
    speeds = [x for _, x, _ in self.rows]
    if not min(speeds)-self.q <= wheel <= max(speeds)+self.q:
      return None
    if wheel < 3:
      # The cluster commonly holds zero during creep and near a stop. A
      # sub-0.5 km/h wheel reading alone is insufficient evidence of motion.
      if raw == 0 or wheel <= .5:
        return 0.
      if abs(raw-wheel) > 1.5*self.q:
        return None
      target = wheel+self.offset
      return min(255., raw+.49*self.q, max(0., raw-.49*self.q, target))
    target = wheel+self.offset
    if not (0 <= target <= 255 and abs(target-raw) <= 1.5*self.q and
            (self.q != 1. or target < 254.5)):
      return None
    # Project into the observed code interval. The caller limits transitions.
    return min(raw+.49*self.q, max(raw-.49*self.q, target))
