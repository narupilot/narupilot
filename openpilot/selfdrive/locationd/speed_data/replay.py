"""Replay independent trips through the bounded learner, never writing vehicle parameters."""
import argparse
import json
import resource
import sys
import tempfile
import time
from collections import Counter
from pathlib import Path

import numpy as np

from openpilot.selfdrive.locationd.speed_data.evaluate import quantum, align
from openpilot.selfdrive.locationd.speed_data.learner import Learner


def replay(directory: Path, extra: Path):
  metrics = Counter()
  seeds = Counter()
  errors = []
  cpu = 0.
  elapsed = 0.
  for first in sorted(directory.glob("*_D[0-9][0-9][0-9].npz")):
    platform = first.stem.rsplit('_D', 1)[0]
    paths = [first, *sorted(directory.glob(first.stem+"_R*.npz")), *sorted(extra.glob(first.stem+"_R*.npz"))]
    with tempfile.TemporaryDirectory() as cache:
      path = Path(cache)/"speedd"
      metrics['devices'] += 1
      metrics['devices_three_or_more'] += int(len(paths) >= 3)
      for index, route in enumerate(paths):
        with np.load(route, allow_pickle=False) as arrays:
          data = dict(arrays)
        metrics['routes'] += 1
        metrics['raw_wheels'] += len(data['tw'])
        metrics['raw_cluster'] += len(data['tc'])
        learner = Learner(platform, str(index), quantum=quantum(data))
        learner.restore(path)
        if learner.independent:
          metrics['independent_trials'] += 1
        if learner.candidate and learner.lags:
          # Compare only within existing knots, before updating on the next route.
          x, y, *_ = align(data, np.median(learner.lags))
          use = (x >= learner.candidate.wheel[0]) & (x <= learner.candidate.wheel[-1])
          if use.sum() >= 100:
            q = learner.quantum
            pred = np.interp(x[use], learner.candidate.wheel, learner.candidate.cluster)
            diff = np.abs(np.floor(pred/q + .5) * q-y[use])
            errors.append((float((diff < 1e-6).mean()), float(diff.mean()), float(diff.max()), int(use.sum())))
        elapsed += float(data["tc"][-1]-data["tc"][0])
        x = np.interp(data["tc"], data["tw"], data["wheel"])
        t0 = time.process_time()
        for t, v, z in zip(data['tc'], x, data['cluster'], strict=True):
          learner.observe(float(t), float(v), float(z))
        cpu += time.process_time() - t0
        learner.save(path, 1000)
        if learner.initialized:
          seeds[platform + "/" + learner.seed] += 1
        metrics['candidate_trips'] += int(learner.candidate is not None)
        metrics['qualified_trips'] += int(learner.qualified)
        if learner.qualified:
          metrics['qualified_'+platform] += 1
        metrics['shift_trips'] += int(learner.shifted)
  rss = resource.getrusage(resource.RUSAGE_SELF).ru_maxrss
  return {"metrics": metrics, "initializations": seeds, "elapsed_s": elapsed, "learner_cpu_s": cpu, "rss_bytes": rss if sys.platform=="darwin" else rss*1024,
              "held_out_trips": len(errors), "held_out_samples": sum(row[3] for row in errors),
              "held_out_exact": float(np.mean([row[0] for row in errors])) if errors else None,
              "held_out_mae": float(np.mean([row[1] for row in errors])) if errors else None,
              "held_out_max": max((row[2] for row in errors), default=None)}


if __name__ == "__main__":
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('directory', type=Path)
  parser.add_argument('extra', type=Path)
  args = parser.parse_args()
  print(json.dumps(replay(args.directory, args.extra), indent=2, sort_keys=True))
