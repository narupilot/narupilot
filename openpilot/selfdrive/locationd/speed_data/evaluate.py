"""Offline, device-held-out CAN speed comparisons. Results are research only."""
import argparse
import json
from collections import defaultdict
from pathlib import Path

import numpy as np

DELAYS = np.arange(0, 601, 5)
MPH_KPH = 1.609344
K0, K1 = 0.17406039, 1.6592564
DT = 0.01


def align(data, delay_ms):
  tw, tc = data["tw"], data["tc"]
  if len(tw) < 2 or len(tc) < 2:
    empty = np.array([])
    return empty, empty, empty, empty
  t = tc - delay_ms / 1000
  i = np.clip(np.searchsorted(tw, t), 1, len(tw) - 1)
  x = np.interp(t, tw, data["wheel"])
  y = data["cluster"].astype(float)
  ok = (t > tw[0] + .3) & (t < tw[-1] - .3) & (tw[i] - tw[i-1] < .05)
  ok &= (x >= 3) & (x <= 255) & (y >= 0) & (y < 255)
  if "wheels" in data:
    ok &= np.ptp(data["wheels"][i], axis=1) < 3
  a = (np.interp(t + .25, tw, data["wheel"]) - np.interp(t - .25, tw, data["wheel"])) / 1.8
  return x[ok], y[ok], a[ok], tc[ok]


def lag(data):
  """Estimate delay from dynamic observations, removing local speed bias."""
  losses = []
  for delay in DELAYS:
    x, y, a, _ = align(data, delay)
    moving = np.abs(a) > .35
    if moving.sum() < 150 or np.ptp(x[moving]) < 10:
      return None
    residual = (y - x)[moving]
    groups = (x[moving] // 10).astype(int)
    mean = np.bincount(groups, weights=residual) / np.maximum(1, np.bincount(groups))
    losses.append(np.minimum((residual - mean[groups])**2, 1).mean())
  return int(DELAYS[np.argmin(losses)])


def quantum(data):
  """Detect Honda's converted integer mph values; otherwise use integer km/h."""
  y = data["cluster"].astype(float)
  if len(y) and np.allclose(y / MPH_KPH, np.round(y / MPH_KPH), atol=1e-5, rtol=0) and not np.allclose(y, np.round(y), atol=1e-5, rtol=0):
    return MPH_KPH
  return 1.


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


def train(rows):
  # Each device contributes one median per speed band.
  pairs = []
  for device, (x, y, *_) in enumerate(rows):
    for band in np.unique(x // 5):
      m = x // 5 == band
      if m.sum() >= 10:
        pairs.append((np.median(x[m]), np.median(y[m] - x[m]), device))
  if len(pairs) < 2:
    return None
  x, delta, device = np.asarray(pairs).T
  slope, bias = np.polyfit(x, delta, 1) if np.ptp(x) > 1 else (0., np.median(delta))
  knots, values = [], []
  for k in np.arange(0., 256., 10.):
    near = abs(x-k) <= 6
    if len(np.unique(device[near])) >= 2:
      knots.append(k)
      values.append(k + np.median(delta[near]))
  if len(knots) < 2:
    return None
  knots, values = np.array(knots), np.array(values)
  # Restrict interpolation to the longest contiguous represented interval.
  runs = np.split(np.arange(len(knots)), np.flatnonzero(np.diff(knots) > 10) + 1)
  run = max(runs, key=len)
  if len(run) < 2:
    return None
  knots, values = knots[run], values[run]
  monotone = np.maximum.accumulate(values - .1 * knots) + .1 * knots
  return float(np.median(delta)), float(np.median(delta / x)), slope, bias, knots, values, monotone


def score(y, pred, q=1.):
  error = abs(np.floor(pred / q + .5) * q - y)
  return float(np.mean(error < 1e-5)), float(error.mean()), float(error.max()), len(error)


def summarize(scores):
  if not scores:
    return None
  a = np.asarray(scores)
  return {"trials": len(scores), "samples": int(a[:, 3].sum()),
          "exact": round(float(a[:, 0].mean()), 4), "mae": round(float(a[:, 1].mean()), 4),
          "max_error": round(float(a[:, 2].max()), 4)}


def hysteresis(x, y, a):
  # Compare acceleration and deceleration at matched speed within each device.
  differences = []
  for band in np.unique(x // 5):
    up = (x // 5 == band) & (a > .35)
    down = (x // 5 == band) & (a < -.35)
    if up.sum() >= 10 and down.sum() >= 10:
      differences.append(float(np.median((y-x)[up]) - np.median((y-x)[down])))
  if not differences:
    return None
  return float(np.median(differences)), float(np.mean(np.abs(differences))), len(differences)


def compare(data, row, fit, hypothesis=False):
  x, y, a, t = row
  offset, ratio, slope, bias, knots, values, monotone = fit
  # All methods use the same held-out samples within the represented domain.
  causal = proxy(data, t)
  keep = (x >= knots[0]) & (x <= knots[-1]) & np.isfinite(causal)
  if keep.sum() < 100:
    return {}, None, None
  q = quantum(data)
  predictions = {"wheel": x, "offset": x + offset, "ratio": x * (1 + ratio),
                 "linear": x * (1 + slope) + bias, "piecewise": np.interp(x, knots, values),
                 "monotone": np.interp(x, knots, monotone), "causal_kf_ratio": causal}
  scores = {k: score(y[keep], p[keep], q) for k, p in predictions.items()}
  if hypothesis:
    # Fixed provisional Ioniq 5 hypothesis, evaluated separately at 265 ms.
    hx, hy, _, _ = align(data, 265)
    h = (hx >= 0) & (hx <= 100)
    if h.sum() >= 100:
      p = hx[h] + np.interp(hx[h], [0, 20, 40, 60, 80, 100], [0, 2.798, 2.790, 3.188, 2.966, 2.941])
      scores["provisional_ioniq5_265ms"] = score(hy[h], p, q)
  return scores, (int(keep.sum()), len(x), float(knots[0]), float(knots[-1])), hysteresis(x[keep], y[keep], a[keep])


def evaluate(devices, platform=""):
  rows = {}
  for key, trips in devices.items():
    first = trips.get("first")
    if first is not None and len(align(first, 0)[0]) >= 150:
      rows[key] = (first, lag(first))
  stats = defaultdict(list)
  coverage, hysteresis_values = [], []
  report = {"devices": len(rows), "approved": False, "lag_ms": sorted(d for _, d in rows.values() if d is not None)}
  skipped = defaultdict(int)
  for name, (first, _) in rows.items():
    others = [v for k, v in rows.items() if k != name]
    times = [t for _, t in others if t is not None]
    if not times:
      skipped["no_training_delay"] += 1
      continue
    tau = float(np.median(times))
    fit = train([align(d, tau) for d, _ in others])
    if fit is None:
      skipped["insufficient_training_support"] += 1
      continue
    row = align(first, tau)
    scores, covered, hyst = compare(first, row, fit, platform == "HYUNDAI_IONIQ_5")
    if not scores:
      skipped["insufficient_held_out_overlap"] += 1
    for key, value in scores.items():
      stats[key].append(value)
    if covered:
      coverage.append(covered)
    if hyst:
      hysteresis_values.append(hyst)
  report["scores"] = {k: summarize(v) for k, v in stats.items()}
  report["skipped_trials"] = dict(skipped)
  report["coverage"] = None
  if coverage:
    covered, total, low, high = np.array(coverage).T
    report["coverage"] = {"trials": len(coverage), "samples": int(covered.sum()), "eligible_samples": int(total.sum()),
                          "fraction": round(float(covered.sum() / total.sum()), 4),
                          "train_low_range": [float(low.min()), float(low.max())],
                          "train_high_range": [float(high.min()), float(high.max())]}
  report["matched_hysteresis"] = None
  if hysteresis_values:
    h = np.array(hysteresis_values)
    report["matched_hysteresis"] = {"trials": len(h), "bands": int(h[:, 2].sum()),
                                    "signed_median": round(float(np.median(h[:, 0])), 4),
                                    "mean_absolute": round(float(h[:, 1].mean()), 4)}
  return report


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("directory", type=Path)
  args = parser.parse_args()
  groups = defaultdict(lambda: defaultdict(dict))
  for file in sorted(args.directory.glob("*_D[0-9]*.npz")):
    device = file.stem.removesuffix("_R2")
    platform = device.rsplit("_D", 1)[0]
    with np.load(file, allow_pickle=False) as data:
      groups[platform][device]["first" if device == file.stem else "second"] = dict(data)
  print(json.dumps({k: evaluate(v, k) for k, v in groups.items()}, indent=2))


if __name__ == "__main__":
  main()
