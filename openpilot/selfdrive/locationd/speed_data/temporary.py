"""Volatile, local display correction. Never contributes evidence to Learner."""
from collections import deque
import math

import numpy as np


class TripCorrection:
  def __init__(self, quantum: float):
    self.q = quantum
    self.rows: deque[tuple[float, float, float]] = deque(maxlen=100)
    self.reset()

  def reset(self):
    self.rows.clear()
    self.fit_time = -1.
    self.offset: float | None = None
    self.delay = 0.
    self.low = self.high = 0.

  def observe(self, t: float, wheel: float, raw: float):
    if not (math.isfinite(t) and 3 <= wheel <= 255 and 0 <= raw <= 255 and
            (self.q != 1. or raw < 255) and abs(wheel-raw) < 15):
      self.reset()
      return
    if self.rows:
      dt = t-self.rows[-1][0]
      if not 0 < dt <= .25:
        self.reset()
      elif dt < .045:
        return
    self.rows.append((t, wheel, raw))
    if len(self.rows) < 48 or t-self.fit_time < .4:
      return
    self.fit_time = t
    self.offset = None
    ts, x, y = np.asarray(self.rows).T
    # Estimate a local translation, not a ratio near zero. Reserve the last
    # eight samples for prospective error checks, including changes of pace.
    use = ts > ts[0] + .6
    delays = np.arange(0, .601, .02)
    aligned = np.interp(ts[use][None, :] - delays[:, None], ts, x)
    residual = y[use]-aligned
    train = residual[:, :-8]
    # Each observed code describes an interval of width q. Estimate its
    # centre robustly and penalize excursions outside that interval.
    offsets = np.median(train, axis=1)
    error = abs(train-offsets[:, None])
    loss = np.mean(np.maximum(error-.5*self.q, 0)**2 + .025*error**2, axis=1)
    best = int(loss.argmin())
    offset = float(offsets[best])
    if abs(offset) > 8 or loss[best] > .05*self.q**2:
      return
    # Under constant acceleration delay and offset are confounded.
    plausible = offsets[loss <= loss[best]+.005*self.q**2]
    if np.ptp(plausible) > .75*self.q or np.max(abs(residual[best, -8:]-offset)) > .9*self.q:
      return
    self.low, self.high = float(aligned[best].min()), float(aligned[best].max())
    self.offset, self.delay = offset, float(delays[best])

  def display(self, t: float, wheel: float, raw: float) -> float | None:
    if self.offset is None or not self.rows or not 0 <= t-self.rows[-1][0] < .25:
      return None
    target = wheel+self.offset
    if not (self.low-self.q <= wheel <= self.high+self.q and 3 <= wheel <= 255 and
            0 <= target <= 255 and 0 <= raw <= 255 and abs(target-raw) <= 1.5*self.q and
            (self.q != 1. or (raw < 255 and target < 254.5))):
      return None
    # Keep sub-code resolution while respecting the currently observed
    # rounding interval. The caller rate-limits changes to this target.
    return min(raw+.49*self.q, max(raw-.49*self.q, target))
