"""Reproduce the anonymous Hyundai/Kia/Genesis sample from commaCarSegments.

Download database.json from https://huggingface.co/datasets/commaai/commaCarSegments/resolve/main/database.json
and pass --database. Its SHA-256 is checked so an updated index cannot silently change the sample.
Requires curl, numpy, pycapnp, zstandard and the matching openpilot/opendbc schemas.
Example: python fetch.py --database database.json --schema cereal/log.capnp \
  --imports cereal --imports opendbc/car --imports <pycapnp-import-root> --output samples
Only derived arrays and anonymous sampling results are retained. The raw files are temporary.
"""
import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import random
import subprocess
import sys
import tempfile

import capnp
import numpy as np
import zstandard

if __package__ is None or __package__ == "":
  sys.path.insert(0, str(Path(__file__).resolve().parents[4]))

from openpilot.selfdrive.locationd.speed_data.extract import extract

INDEX_SHA256 = "aa7b9a1691223074cc98da41b4f3b49c3730bfff7477cbd218c511e90f9252e2"
BASE = "https://huggingface.co/datasets/commaai/commaCarSegments/resolve/main/segments/"
PLATFORMS = (
  ("HYUNDAI_IONIQ_5", 24),
  ("KIA_EV6", 12),
  ("HYUNDAI_IONIQ_6", 8),
  ("GENESIS_GV60_EV_1ST_GEN", 4),
)


def select_routes(index):
  rng = random.Random(20261219)
  jobs = []
  for platform_index, (platform, count) in enumerate(PLATFORMS):
    groups = {}
    for path in sorted(index[platform]):
      groups.setdefault(path.split("/")[0], []).append(path)
    devices = sorted(groups)
    rng.shuffle(devices)
    first = [(dev, rng.choice(groups[dev])) for dev in devices[:count]]
    for i, (dev, path) in enumerate(first):
      name = f"{platform}_D{i:03d}"
      jobs.append((name, path))
      # Choose a different route, not another segment of the same route.
      candidates = [p for p in groups[dev] if p.split("/")[1] != path.split("/")[1]]
      if candidates:
        route_rng = random.Random(20261220 + 100 * platform_index + i)
        jobs.append((name + "_R2", route_rng.choice(candidates)))
  return jobs


def select_extra_routes(index, jobs):
  # The first two routes retain their original selection. Each extra route
  # comes from a different drive, even when the index contains many segments.
  groups = {}
  for path in sorted(index["HYUNDAI_IONIQ_5"]):
    device, route, *_ = path.split("/")
    groups.setdefault(device, {}).setdefault(route, []).append(path)
  selected = dict(jobs)
  extra = []
  for name, path in jobs:
    if not name.startswith("HYUNDAI_IONIQ_5_") or name.endswith("_R2"):
      continue
    device = path.split("/")[0]
    used = {path.split("/")[1]}
    if name + "_R2" in selected:
      used.add(selected[name + "_R2"].split("/")[1])
    routes = sorted(set(groups[device]) - used)
    rng = random.Random(20261221 + int(name.rsplit("_D", 1)[1]))
    for number, route in enumerate(rng.sample(routes, min(4, len(routes))), start=3):
      extra.append((f"{name}_R{number}", rng.choice(groups[device][route])))
  return extra


def choose_bus(raw, event_schema):
  counts = Counter()
  for event in event_schema.read_multiple_bytes(raw):
    if event.which() == "can":
      for frame in event.can:
        if (frame.address == 0xA0 and len(frame.dat) == 24) or (frame.address == 0x1AA and len(frame.dat) == 16):
          counts[frame.src, frame.address] += 1
  buses = {bus for bus, addr in counts}
  if not buses:
    return None
  best = max(buses, key=lambda bus: (min(counts[bus, 0xA0], counts[bus, 0x1AA]), -bus))
  return best if counts[best, 0xA0] and counts[best, 0x1AA] else None


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--database", type=Path, required=True)
  parser.add_argument("--schema", required=True)
  parser.add_argument("--imports", action="append", default=[])
  parser.add_argument("--output", type=Path, required=True)
  parser.add_argument("--extra-output", type=Path, help="Also extract Ioniq 5 routes 3–6 to this separate directory")
  args = parser.parse_args()
  index_bytes = args.database.read_bytes()
  if hashlib.sha256(index_bytes).hexdigest() != INDEX_SHA256:
    parser.error("database.json differs from the sampled index")
  index = json.loads(index_bytes)
  jobs = select_routes(index)
  schema = capnp.load(args.schema, imports=args.imports)
  collect(jobs, args.output, schema)
  if args.extra_output:
    if args.extra_output.resolve() == args.output.resolve():
      parser.error("--extra-output must differ from --output")
    collect(select_extra_routes(index, jobs), args.extra_output, schema)


def collect(jobs, output, schema):
  output.mkdir(parents=True, exist_ok=True)
  report_path = output / "sampling-report.json"
  report = json.loads(report_path.read_text()) if report_path.exists() else {}
  with tempfile.TemporaryDirectory() as temporary:
    def download(job):
      name, path = job
      target = Path(temporary) / (name + ".zst")
      url = BASE + path.removesuffix("/s") + "/rlog.zst"
      subprocess.run(["curl", "-LfsS", "--retry", "2", "--max-time", "90", url, "-o", str(target)], check=True)
      return name, target

    with ThreadPoolExecutor(max_workers=8) as pool:
      futures = [(name, pool.submit(download, (name, path))) for name, path in jobs
                 if not (output / (name + ".npz")).exists()]
      for name, future in futures:
        try:
          _, path = future.result()
          with path.open("rb") as f, zstandard.ZstdDecompressor().stream_reader(f) as reader:
            raw = reader.read()
          path.unlink()
          bus = choose_bus(raw, schema.Event)
          if bus is None:
            report[name] = "missing paired signals"
            continue
          data = extract(raw, schema.Event, bus)
          np.savez_compressed(output / (name + ".npz"), **data)
          report[name] = {"bus": bus, "wheel_frames": len(data["tw"]), "candidate_frames": len(data["tc"])}
        except (OSError, subprocess.SubprocessError, ValueError) as error:
          report[name] = type(error).__name__
  report_path.write_text(json.dumps(report, indent=2, sort_keys=True))


if __name__ == "__main__":
  main()
