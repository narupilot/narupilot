"""Offline causal ratio comparator only. No vehicle calibration tables."""
import numpy as np

K0, K1 = 0.17406039, 1.6592564
DT = 0.01


def kf_previous(times, measurements, query):
  """100 Hz fixed gain filter using only measurements strictly before query."""
  result = np.full(len(query), np.nan)
  if not len(times) or not len(query):
    return result
  # Relative times avoid precision loss in large monotonic timestamps.
  start = float(times[0])
  ticks = np.arange(0., max(0., float(query[-1] - start)) + DT, DT)
  indices = np.searchsorted(times - start, ticks, side="left") - 1
  filtered = np.full(len(ticks), np.nan)
  speed, accel = np.nan, 0.
  last = -1
  for j, i in enumerate(indices):
    if i < 0:
      continue
    z = float(measurements[i]) / 3.6
    if not np.isfinite(z):
      speed, accel, last = np.nan, 0., -1
      continue
    if not np.isfinite(speed) or (last >= 0 and times[i] - times[last] > .1) or abs(z - speed) > 2:
      speed, accel = z, 0.
    else:
      residual = z - speed
      speed, accel = speed + DT * accel + K0 * residual, accel + K1 * residual
    last = int(i)
    if ticks[j] - (times[i] - start) <= .1:
      filtered[j] = speed * 3.6
  j = np.searchsorted(ticks, query - start, side="left") - 1
  valid = (j >= 0) & (j < len(filtered))
  result[valid] = filtered[j[valid]]
  return result


def proxy(data, times):
  ego = kf_previous(data["tw"], data["wheel"], times)
  cluster = kf_previous(data["tc"], data["cluster"], times)
  valid = np.isfinite(ego) & np.isfinite(cluster)
  ratio = np.ones(len(times))
  moving = valid & (ego > 10.8) & (cluster > 10.8)
  ratio[moving] = ego[moving] / cluster[moving]
  prediction = ego / ratio
  prediction[~valid] = np.nan
  return prediction
