"""Replay public CAN into the actual Observer and Learner; no carState available.

CAN validity is optimistic. No display approval, ECU identity, or driving-state
eligibility is inferred. No raw data or identifiers are saved.
"""
import argparse
import concurrent.futures
import json
import random
import urllib.request
from collections import Counter
from pathlib import Path

import capnp
import numpy as np
import zstandard
from opendbc.narupilot.cluster import HYUNDAI_CAN, RIVIAN, quantum
from openpilot.selfdrive.locationd.speedd import Observer, LAYOUTS as OBSERVER_LAYOUTS
from openpilot.selfdrive.locationd.speed_data import OBSERVE, supported
from openpilot.selfdrive.locationd.speed_data.learner import Learner
from openpilot.selfdrive.locationd.speed_data.validation.verify_inputs import LAYOUTS

BUSES = {"HYUNDAI_SONATA": 0, "HONDA_CIVIC_BOSCH": 1, "HONDA_CIVIC_2022": 0,
         "HONDA_CRV_5G": 1, "RIVIAN_R1_GEN1": 0, "VOLKSWAGEN_GOLF_MK7": 0}


class CountObserver(Observer):
  def __init__(self, learner, bus):
    super().__init__(learner, bus)
    self.invalidations = 0

  def invalidate(self):
    self.invalidations += 1
    super().invalidate()


def replay(raw, schema, platform):
  if platform not in BUSES:
    return {"supported": False, "reason": "layout or bus not verified"}
  vehicle = "RIVIAN_R1" if platform == "RIVIAN_R1_GEN1" else platform
  layout = OBSERVER_LAYOUTS.get(OBSERVE.get(vehicle))
  if layout is None:
    return {"supported": False, "reason": "no product profile"}
  bus = BUSES[platform]
  unit_bus = 1 if layout == RIVIAN else bus
  observer = learner = None
  counts = Counter()
  errors = []
  last_sample = -1.
  last_cluster = -1.
  for event in schema.Event.read_multiple_bytes(raw, traversal_limit_in_words=2**28):
    try:
      if event.which() != "can":
        continue
    except capnp.KjException:
      continue
    t = int(event.logMonoTime) * 1e-9
    if observer is None:
      step = quantum(layout, b"") if layout.unit is None else None
      if layout.unit is not None:
        for f in event.can:
          if f.src == unit_bus and f.address == layout.unit:
            step = quantum(layout, bytes(f.dat))
            if step is not None:
              break
      if step is None:
        continue
      learner = Learner(vehicle, "offline", quantum=step)
      observer = CountObserver(learner, bus)
    observer.receive(event)
    if t - last_sample < .05:
      continue
    last_sample = t
    counts["ticks"] += 1
    wheel, cluster = observer.last.get(layout.wheel), observer.last.get(layout.cluster)
    if not event.valid:
      counts["invalid_event"] += 1
    elif not wheel or not cluster:
      counts["missing_pair"] += 1
    elif not 0 <= t-wheel[0] < .08:
      counts["stale_wheel"] += 1
    elif not 0 <= t-cluster[0] < layout.max_age:
      counts["stale_cluster"] += 1
    elif layout == HYUNDAI_CAN and not 0 <= t-observer.unit_at < .15:
      counts["stale_unit"] += 1
    y, _ = observer.sample(t, bool(event.valid), False)
    if y is not None:
      assert wheel is not None and cluster is not None
      counts["accepted_ticks"] += 1
      errors.append((wheel[2], y*observer.learner.quantum))
      if cluster[0] != last_cluster:
        counts["distinct_cluster_samples"] += 1
        last_cluster = cluster[0]
  if observer is None:
    return {"supported": False, "reason": "unit not observed"}
  assert learner is not None
  counts["invalidations"] = observer.invalidations
  result = {"supported_profile": supported(vehicle), "quantum": learner.quantum, "bus": bus,
            "cluster_bus": observer.cluster_bus, "counts": dict(counts), "learner_samples_in_window": len(learner.window),
            "learner_validated": learner.qualified, "learner_validation_count": learner.count,
            "approved": False}
  if errors:
    x, y = np.array(errors).T
    result.update({"accepted_range_kph": [round(float(x.min()), 2), round(float(x.max()), 2)],
                   "accepted_mae_kph": round(float(np.mean(abs(x-y))), 3)})
  return result


def main():
  p = argparse.ArgumentParser()
  p.add_argument("--database", required=True)
  p.add_argument("--output", default="observer-replay.json")
  a = p.parse_args()
  root = Path(__import__("opendbc").__file__).parent / "car"
  schema = capnp.load(str(root / "rlog.capnp"), imports=[str(root)])
  db = json.loads(Path(a.database).read_text())
  jobs, rng = [], random.Random(20261219)
  for platform in LAYOUTS:
    groups = {}
    for route in sorted(db.get(platform, [])):
      groups.setdefault(route.split("/")[0], []).append(route)
    devices = sorted(groups)
    rng.shuffle(devices)
    for i, device in enumerate(devices[:4]):
      jobs.append((platform, i, rng.choice(groups[device])))
  def fetch(job):
    platform, i, route = job
    if platform not in BUSES:
      return platform, i, {"supported": False, "reason": "layout or bus not verified"}
    url = ("https://huggingface.co/datasets/commaai/commaCarSegments/resolve/main/segments/"
           + route.removesuffix("/s") + "/rlog.zst")
    try:
      with urllib.request.urlopen(url, timeout=60) as response:
        compressed = response.read()
      with zstandard.ZstdDecompressor().stream_reader(compressed) as reader:
        raw = reader.read()
      return platform, i, replay(raw, schema, platform)
    except Exception as exc:
      return platform, i, {"error": type(exc).__name__}
  results = {}
  with concurrent.futures.ThreadPoolExecutor(max_workers=6) as pool:
    for platform, i, result in pool.map(fetch, jobs):
      results.setdefault(platform, []).append(result)
      print(platform, i, result, flush=True)
  Path(a.output).write_text(json.dumps(results, indent=2) + "\n")


if __name__ == "__main__":
  main()
