"""Verify actual product observation and quantum functions against public CAN logs.

No raw logs or identifiers are persisted. Run with the product repository on PYTHONPATH.
"""
import argparse
import concurrent.futures
import json
import random
import urllib.request
from pathlib import Path

import capnp
import numpy as np
import zstandard
from opendbc.narupilot.cluster import HONDA, HYUNDAI_CAN, MQB, RIVIAN, observation, quantum

LAYOUTS = {
  "HYUNDAI_SONATA": HYUNDAI_CAN, "KIA_SORENTO": HYUNDAI_CAN,
  "HONDA_CIVIC_BOSCH": HONDA, "HONDA_CIVIC_2022": HONDA, "HONDA_CRV_5G": HONDA,
  "RIVIAN_R1_GEN1": RIVIAN, "VOLKSWAGEN_GOLF_MK7": MQB, "TOYOTA_RAV4_TSS2": None,
}


def verify(raw, event, platform):
  layout = LAYOUTS[platform]
  if layout is None:
    return {"eligible": False, "reason": "no independent cluster layout"}
  frames = []
  for e in event.read_multiple_bytes(raw, traversal_limit_in_words=2**28):
    try:
      kind = e.which()
    except capnp.KjException:
      continue
    if kind != "can":
      continue
    t = int(e.logMonoTime) * 1e-9
    for f in e.can:
      addr, bus = int(f.address), int(f.src)
      if bus >= 8 or addr not in (layout.wheel, layout.cluster, layout.unit):
        continue
      frames.append((t, addr, bus, bytes(f.dat)))
  units, wheels, clusters = {}, {}, {}
  rejected = 0
  for t, addr, bus, data in frames:
    if addr == layout.unit:
      q = quantum(layout, data)
      if q is not None:
        units[bus] = q
      elif addr != layout.wheel:
        rejected += 1
      if addr != layout.cluster:
        continue
    if addr == layout.wheel:
      q = units.get(bus, .32 if layout == MQB else 1.)
      row = observation(layout, addr, data, q, sorento=platform == "KIA_SORENTO")
      if row is not None:
        wheels.setdefault(bus, []).append((t, *row))
      else:
        rejected += 1
    elif addr == layout.cluster:
      q = units.get(bus, .32 if layout == MQB else 1.)
      if layout == RIVIAN and bus not in units and units:
        q = next(iter(units.values()))
      row = observation(layout, addr, data, q, sorento=platform == "KIA_SORENTO")
      if row is not None:
        clusters.setdefault(bus, []).append((t, row[0] * q, row[1], row[2]))
      else:
        rejected += 1
  if not wheels or not clusters:
    return {"eligible": False, "reason": "no accepted pair", "rejected": rejected}
  if layout == MQB:
    if 0 not in wheels or 0 not in clusters:
      return {"eligible": False, "reason": "missing required bus 0", "rejected": rejected}
    wb = cb = 0
  else:
    wb = max(wheels, key=lambda b: len(wheels[b]))
    cb = max(clusters, key=lambda b: len(clusters[b]))
  w, c = np.array(wheels[wb]), np.array(clusters[cb])
  if len(w) < 100 or len(c) < 100:
    return {"eligible": False, "reason": "insufficient frames", "rejected": rejected}
  mask = (c[:, 0] > w[0, 0] + 1) & (c[:, 0] < w[-1, 0] - 1)
  t = c[mask, 0]
  x = np.interp(t, w[:, 0], w[:, 1])
  y = c[mask, 1]
  active = (x >= 10) & (x <= 150)
  x, y = x[active], y[active]
  if len(x) < 50:
    return {"eligible": False, "reason": "insufficient active samples", "rejected": rejected}
  def counter_stats(a):
    a = a[a[:, 3] > 0]
    if len(a) < 2:
      return None
    return round(float(np.mean((np.diff(a[:, 2]) % a[1:, 3]) == 1)), 4)
  return {"eligible": False, "reason": "offline observation only; no ECU identity or independent display validation",
          "wheel_bus": wb, "cluster_bus": cb, "unit_bus_values": sorted(set(units.values())),
          "unit_observed_on_cluster_bus": cb in units,
          "wheel_frames": len(w), "cluster_frames": len(c), "rejected": rejected,
          "wheel_counter_step_fraction": counter_stats(w), "cluster_counter_step_fraction": counter_stats(c),
          "cluster_interval_ms_p50_p95": np.round(np.percentile(np.diff(c[:, 0])*1000, [50, 95]), 2).tolist(),
          "wheel_interval_ms_p50_p95": np.round(np.percentile(np.diff(w[:, 0])*1000, [50, 95]), 2).tolist(),
          "active": len(x), "cluster_to_wheel_ratio_median": round(float(np.median(y/x)), 4),
          "zero_wheel_samples": int(np.sum(w[:, 1] == 0)),
          "zero_cluster_samples": int(np.sum(c[:, 1] == 0)),
          "median_offset_kph": round(float(np.median(y-x)), 3),
          "baseline_mae_kph": round(float(np.mean(abs(y-x))), 3), "_xy": np.column_stack((x, y))}


def main():
  p = argparse.ArgumentParser()
  p.add_argument("--database", required=True)
  p.add_argument("--output", default="product-verification.json")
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
    url = ("https://huggingface.co/datasets/commaai/commaCarSegments/resolve/main/segments/"
           + route.removesuffix("/s") + "/rlog.zst")
    try:
      with urllib.request.urlopen(url, timeout=60) as r:
        compressed = r.read()
      with zstandard.ZstdDecompressor().stream_reader(compressed) as r:
        raw = r.read()
      return platform, i, verify(raw, schema.Event, platform)
    except Exception as e:
      return platform, i, {"eligible": False, "error": type(e).__name__}
  results = {}
  with concurrent.futures.ThreadPoolExecutor(max_workers=6) as pool:
    for platform, _i, result in pool.map(fetch, jobs):
      results.setdefault(platform, []).append(result)
  priors = {}
  for platform, rows in results.items():
    data = [row.pop("_xy", None) for row in rows]
    usable = [x for x in data if x is not None]
    if len(usable) < 3:
      continue
    train, heldout = usable[:-1], usable[-1]
    offset = float(np.median([np.median(x[:, 1]-x[:, 0]) for x in train]))
    x, y = heldout.T
    priors[platform] = {"train_devices": len(train), "heldout_samples": len(x),
                        "train_range_kph": [round(float(min(x[:, 0].min() for x in train)), 2),
                                            round(float(max(x[:, 0].max() for x in train)), 2)],
                        "heldout_range_kph": [round(float(x.min()), 2), round(float(x.max()), 2)],
                        "offset_kph": round(offset, 3), "baseline_mae": round(float(np.mean(abs(x-y))), 3),
                        "prior_mae": round(float(np.mean(abs(x+offset-y))), 3), "approved": False}
  Path(a.output).write_text(json.dumps({"devices": results, "priors": priors}, indent=2) + "\n")
  print(json.dumps(priors, indent=2))


if __name__ == "__main__":
  main()
