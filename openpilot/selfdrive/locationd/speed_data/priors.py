"""Generate training-only speed hypotheses from anonymized CAN extracts.

Usage: python -m openpilot.selfdrive.locationd.speed_data.priors DATA_DIRECTORY OUTPUT_JSON
First routes determine groups and curves. Distinct R2 routes measure generalization.
Delay is estimated per first route. Routes with insufficient dynamic evidence
use only near-steady observations, with no inferred delay. Unit flags are descriptive.
"""
import argparse
import json
from pathlib import Path

import numpy as np

from openpilot.selfdrive.locationd.speed_data.evaluate import lag

PLATFORMS = ("HYUNDAI_IONIQ_5", "KIA_EV6", "HYUNDAI_IONIQ_6", "GENESIS_GV60_EV_1ST_GEN")
MIN_GROUP = 3
MIN_GAP = 1.25


def align(data, delay):
  tw, tc = data["tw"], data["tc"]
  if len(tw) < 2 or len(tc) < 2:
    return np.array([]), np.array([]), np.array([])
  t = tc - (delay or 0) / 1000
  i = np.clip(np.searchsorted(tw, t), 1, len(tw) - 1)
  x = np.interp(t, tw, data["wheel"])
  y = data["cluster"].astype(float)
  acceleration = (np.interp(t + .25, tw, data["wheel"]) - np.interp(t - .25, tw, data["wheel"])) / 1.8
  valid = (t > tw[0] + .3) & (t < tw[-1] - .3) & (tw[i] - tw[i-1] < .05)
  valid &= (x >= 5) & (x <= 255) & (y < 255)
  if delay is None:
    valid &= abs(acceleration) <= .35
  if "wheels" in data:
    valid &= np.ptp(data["wheels"][i], axis=1) < 3
  return x[valid], y[valid], acceleration[valid]


def signature(row):
  x, y, acceleration = row
  # Equal weight per speed band, using near-steady motion to reduce lag effects.
  offsets = []
  for speed in range(20, 256, 10):
    mask = (abs(x - speed) < 5) & (abs(acceleration) < 1.5)
    if mask.sum() >= 20:
      offsets.append(float(np.median(y[mask] - x[mask])))
  return float(np.median(offsets)) if offsets else None


def partition(signatures):
  ordered = sorted(signatures, key=lambda device: (signatures[device], device))
  if len(ordered) < 2 * MIN_GROUP:
    return [ordered] if ordered else []
  candidates = [(signatures[ordered[i]] - signatures[ordered[i-1]], i)
                for i in range(MIN_GROUP, len(ordered) - MIN_GROUP + 1)]
  gap, i = max(candidates)
  if gap < MIN_GAP:
    return [ordered]
  groups = [ordered[:i], ordered[i:]]
  # Reject a split if either side has a broad central distribution.
  if any(np.ptp(np.percentile([signatures[d] for d in group], [10, 90])) > 1.25 for group in groups):
    return [ordered]
  return groups


def curve(group, rows):
  points = []
  for speed in range(10, 256, 10):
    offsets = []
    for device in group:
      x, y, _ = rows[device]
      mask = abs(x - speed) < 4.5
      if mask.sum() >= 30:
        offsets.append(float(np.median(y[mask] - x[mask])))
    if len(offsets) >= 2:
      points.append((speed, speed + float(np.median(offsets)), len(offsets)))
    else:
      points.append(None)
  runs = []
  for point in points:
    if point is None:
      if runs and runs[-1]:
        runs.append([])
    else:
      if not runs:
        runs.append([])
      runs[-1].append(point)
  run = max(runs, key=len, default=[])
  if len(run) < 3:
    return None
  wheel = [p[0] for p in run]
  cluster = np.maximum.accumulate(np.array([p[1] for p in run]) - .1 * np.array(wheel)) + .1 * np.array(wheel)
  return {"wheel": wheel, "cluster": np.round(cluster, 3).tolist(), "support": [p[2] for p in run]}


def score(row, model, bounds=None):
  x, y, _ = row
  wheel, cluster = model["wheel"], model["cluster"]
  low, high = (wheel[0], wheel[-1]) if bounds is None else bounds
  mask = (x >= low) & (x <= high)
  if mask.sum() < 100:
    return None
  predicted = np.floor(np.interp(x[mask], wheel, cluster) + .5)
  error = abs(predicted - y[mask])
  return float(np.mean(error == 0)), float(np.mean(error)), int(len(error))


def summarize(scores):
  if not scores:
    return None
  return {"devices": len(scores), "samples": sum(s[2] for s in scores),
          "exact": round(float(np.mean([s[0] for s in scores])), 4),
          "mae": round(float(np.mean([s[1] for s in scores])), 4)}


def generate(directory):
  platforms = {}
  for platform in PLATFORMS:
    raw_first, raw_second, flags = {}, {}, {}
    for path in sorted(directory.glob(platform + "_D*.npz")):
      device = path.stem.removesuffix("_R2")
      with np.load(path, allow_pickle=False) as data:
        if path.stem.endswith("_R2"):
          raw_second[device] = dict(data)
        else:
          raw_first[device] = dict(data)
          values = np.unique(data["distance_unit"])
          flags[device] = str(int(values[0])) if len(values) == 1 else "mixed"
    delays = {d: lag(data) for d, data in raw_first.items()}
    first = {d: align(data, delays[d]) for d, data in raw_first.items()}
    second = {d: align(data, delays[d]) for d, data in raw_second.items() if d in delays}
    signatures = {d: signature(row) for d, row in first.items()}
    signatures = {d: v for d, v in signatures.items() if v is not None}
    groups = partition(signatures)
    models = []
    for i, group in enumerate(groups):
      model = curve(group, first)
      if model is None:
        continue
      model["name"] = f"hypothesis_{i+1}"
      model["devices"] = len(group)
      model["distance_unit_devices"] = {flag: sum(flags[d] == flag for d in group) for flag in sorted({flags[d] for d in group})}
      model["median_offset"] = round(float(np.median([signatures[d] for d in group])), 3)
      model["delay_ms_devices"] = {str(delay): sum(delays[d] == delay for d in group)
                                  for delay in sorted({delays[d] for d in group if delays[d] is not None})}
      model["steady_only_devices"] = sum(delays[d] is None for d in group)
      models.append((group, model))
    output = []
    for group, model in models:
      own = [s for d in group if d in second and (s := score(second[d], model)) is not None]
      alternatives = {}
      for other_group, other in models:
        if other_group == group:
          continue
        scores = [s for d in group if d in second and (s := score(second[d], other)) is not None]
        alternatives[other["name"]] = summarize(scores)
      model["held_out_same_device"] = summarize(own)
      model["held_out_alternatives"] = alternatives
      bands = {}
      for label, low, high in (("5_40", 5, 40), ("40_80", 40, 80), ("80_150", 80, 150), ("150_255", 150, 256)):
        bounds = (max(low, model["wheel"][0]), min(high, model["wheel"][-1]))
        if bounds[0] <= bounds[1]:
          scores = [s for d in group if d in second and (s := score(second[d], model, bounds)) is not None]
          bands[label] = summarize(scores)
      model["held_out_by_speed"] = bands
      comparisons = {}
      for other_group, other in models:
        if other_group == group:
          continue
        bounds = (max(model["wheel"][0], other["wheel"][0]), min(model["wheel"][-1], other["wheel"][-1]))
        if bounds[0] > bounds[1]:
          continue
        own_scores, other_scores = [], []
        for device in group:
          if device not in second:
            continue
          own_score = score(second[device], model, bounds)
          other_score = score(second[device], other, bounds)
          if own_score is not None and other_score is not None:
            own_scores.append(own_score)
            other_scores.append(other_score)
        comparisons[other["name"]] = {"bounds": bounds, "own": summarize(own_scores), "alternative": summarize(other_scores)}
      model["held_out_common_domain"] = comparisons
      output.append(model)
    platforms[platform] = output
  return {"schema": 1, "purpose": "training_only", "alignment": "per_device_first_route", "platforms": platforms}


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("directory", type=Path)
  parser.add_argument("output", type=Path)
  args = parser.parse_args()
  args.output.write_text(json.dumps(generate(args.directory), indent=2, sort_keys=True) + "\n")


if __name__ == "__main__":
  main()
