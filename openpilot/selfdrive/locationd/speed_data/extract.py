"""Extract anonymized Hyundai CAN FD observations from local comma rlog.zst files.

Usage: python extract.py --schema PATH/log.capnp --imports PATH [--imports PATH ...] INPUT OUTPUT
INPUT is a local rlog.zst; OUTPUT is an .npz. Only bus 1 is retained by default.
WHEEL_SPEEDS (0xA0) has four little-endian 14-bit values at bytes 8,10,12,14,
scaled by 0.03125 km/h. CRUISE_BUTTONS_ALT (0x1AA) BYTE8 is an
uninterpreted byte. DISTANCE_UNIT is bit 30 and is not a speed-unit flag.
"""
import argparse

import capnp
import numpy as np
import zstandard


def extract(raw, event_schema, bus=1):
  tw, wheels, tc, cluster, tf, flags = [], [], [], [], [], []
  for event in event_schema.read_multiple_bytes(raw):
    if event.which() != "can":
      continue
    t = int(event.logMonoTime) * 1e-9
    for frame in event.can:
      if frame.src != bus:
        continue
      address, data = frame.address, bytes(frame.dat)
      if address == 0xA0 and len(data) == 24:
        values = [(int.from_bytes(data[i:i + 2], "little") & 0x3FFF) / 32 for i in (8, 10, 12, 14)]
        tw.append(t)
        wheels.append(values)
      elif address == 0x1AA and len(data) == 16:
        tc.append(t)
        cluster.append(data[8])
        tf.append(t)
        flags.append((data[3] >> 6) & 1)
  tw = np.asarray(tw, dtype=np.float64)
  wheels = np.asarray(wheels, dtype=np.float64).reshape(-1, 4)
  tc = np.asarray(tc, dtype=np.float64)
  return {"tw": tw, "wheel": wheels.mean(axis=1), "wheels": wheels, "tc": tc,
          "cluster": np.asarray(cluster, dtype=np.uint8), "tf": np.asarray(tf, dtype=np.float64),
          "distance_unit": np.asarray(flags, dtype=np.uint8)}


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--schema", required=True)
  parser.add_argument("--imports", action="append", default=[])
  parser.add_argument("--bus", type=int, default=1)
  parser.add_argument("input")
  parser.add_argument("output")
  args = parser.parse_args()
  schema = capnp.load(args.schema, imports=args.imports)
  with open(args.input, "rb") as f, zstandard.ZstdDecompressor().stream_reader(f) as reader:
    result = extract(reader.read(), schema.Event, args.bus)
  np.savez_compressed(args.output, **result)


if __name__ == "__main__":
  main()
