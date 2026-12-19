"""Honda Accord 2018-22 raw CAN sample. Outputs anonymous per-device NPZ.

DBC: pinned sunnypilot/opendbc 1ed5c233, generator/honda/_honda_common.dbc.
WHEEL_SPEEDS (464) Motorola 15-bit x .01 kph; CAR_SPEED (777)
ROUGH_CAR_SPEED_2 (31|8) with IMPERIAL_UNIT (63|1). Bus 1.
Usage: python other.py --database DATABASE --schema LOG_CAPNP --imports DIR
       --imports DIR --imports DIR --output DIR [--count 5]
Requires pycapnp, numpy, zstandard, curl and public Hugging Face access.
"""
import argparse
import concurrent.futures
import json
import pathlib
import random
import subprocess
import tempfile

import capnp
import numpy as np
import zstandard


def motorola(data, start, size):
  value = 0
  bit = start
  for _ in range(size):
    value = (value << 1) | ((data[bit // 8] >> (bit % 8)) & 1)
    bit = bit + 15 if bit % 8 == 0 else bit - 1
  return value


def extract(raw, schema, bus=1):
  tw, wheel, tc, cluster = [], [], [], []
  for event in schema.read_multiple_bytes(raw):
    if event.which() != "can":
      continue
    t = int(event.logMonoTime) * 1e-9
    for frame in event.can:
      if frame.src != bus:
        continue
      data = bytes(frame.dat)
      if len(data) != 8:
        continue
      if frame.address == 464:
        speeds = [motorola(data, bit, 15) * 0.01 for bit in (7, 8, 25, 42)]
        tw.append(t)
        wheel.append(sum(speeds) / 4)
      elif frame.address == 777:
        imperial = motorola(data, 63, 1)
        speed = motorola(data, 31, 8) * (1.609344 if imperial else 1.0)
        tc.append(t)
        cluster.append(speed)
  return {k: np.asarray(v, dtype=np.float64) for k, v in
          {"tw": tw, "wheel": wheel, "tc": tc, "cluster": cluster}.items()}


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--database", required=True)
  parser.add_argument("--schema", required=True)
  parser.add_argument("--imports", action="append", default=[])
  parser.add_argument("--output", required=True)
  parser.add_argument("--count", type=int, default=5)
  args = parser.parse_args()
  schema = capnp.load(args.schema, imports=args.imports)
  routes = json.loads(pathlib.Path(args.database).read_text())["HONDA_ACCORD"]
  groups = {}
  for route in sorted(routes):
    groups.setdefault(route.split("/")[0], []).append(route)
  rng = random.Random(20261219)
  devices = sorted(groups)
  rng.shuffle(devices)
  candidates = [rng.choice(groups[d]) for d in devices[:max(args.count * 3, args.count)]]
  output = pathlib.Path(args.output)
  output.mkdir(parents=True, exist_ok=True)

  def fetch(route):
    url = ("https://huggingface.co/datasets/commaai/commaCarSegments/resolve/main/segments/"
           + route.removesuffix("/s") + "/rlog.zst")
    with tempfile.TemporaryDirectory() as tmp:
      file = pathlib.Path(tmp) / "rlog.zst"
      try:
        subprocess.run(["curl", "-LfsS", "--retry", "2", "--max-time", "90", url, "-o", str(file)],
                       check=True, capture_output=True)
        with file.open("rb") as f, zstandard.ZstdDecompressor().stream_reader(f) as reader:
          data = extract(reader.read(), schema.Event)
        if len(data["tw"]) < 100 or len(data["tc"]) < 100 or not np.any(data["cluster"] > 10):
          return None
        return data
      except (OSError, subprocess.SubprocessError, zstandard.ZstdError, capnp.KjException):
        return None

  with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
    count = 0
    for data in pool.map(fetch, candidates):
      if data is None:
        continue
      name = f"HONDA_ACCORD_D{count:03d}.npz"
      np.savez_compressed(output / name, **data)
      print(name, len(data["tw"]), len(data["tc"]), flush=True)
      count += 1
      if count == args.count:
        break
  print(f"usable independent devices: {count}/{args.count}")


if __name__ == "__main__":
  main()
