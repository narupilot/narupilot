"""공개 commaCarSegments의 지원 CAN 신호를 스트리밍 추출한다.

출력 디렉터리는 비공개로 유지한다. 원시 로그는 디스크에 기록하지 않는다.
NPZ는 기존 extract/other 형식이며 SQLite에 원본 경로와 처리 상태를 보관한다.
"""
import argparse
from functools import cache
import hashlib
import json
import os
from pathlib import Path
import shutil
import sqlite3
import struct
import subprocess
import tempfile
import time
import re
from concurrent.futures import ProcessPoolExecutor, wait, FIRST_COMPLETED
from itertools import zip_longest
from collections import Counter

from openpilot.selfdrive.locationd.speed_data.dataset import INDEX_SHA256, REVISION

BASE = f"https://huggingface.co/datasets/commaai/commaCarSegments/resolve/{REVISION}/segments/"
MAX_MESSAGE = 32 * 1024 * 1024
RESERVE = 4 * 1024**3


def read_exact(stream, n):
  chunks = bytearray()
  while len(chunks) < n:
    part = stream.read(n - len(chunks))
    if not part:
      raise EOFError("truncated message")
    chunks.extend(part)
  return bytes(chunks)


def messages(stream):
  """표준 unpacked Cap'n Proto 프레이밍을 제한된 메모리로 읽는다."""
  while True:
    first = stream.read(4)
    if not first:
      return
    if len(first) != 4:
      raise EOFError("truncated segment count")
    count = struct.unpack("<I", first)[0] + 1
    if count > 512:
      raise ValueError("excessive segment count")
    table = read_exact(stream, 4 * (count + (count % 2 == 0)))
    sizes = struct.unpack_from("<" + "I" * count, table)
    size = sum(sizes) * 8
    if size > MAX_MESSAGE:
      raise ValueError("excessive message size")
    yield first + table + read_exact(stream, size)


def inventory():
  from opendbc.narupilot.cluster import (HONDA, HYUNDAI_CAN, HYUNDAI_FD, HYUNDAI_FD_PLATFORMS, MQB, RIVIAN)
  result = dict.fromkeys(HYUNDAI_FD_PLATFORMS, HYUNDAI_FD)
  result.update({"HONDA_ACCORD": HONDA, "HONDA_CIVIC_BOSCH": HONDA, "HONDA_CIVIC_2022": HONDA,
                 "HONDA_CRV_5G": HONDA, "HYUNDAI_SONATA": HYUNDAI_CAN, "KIA_SORENTO": HYUNDAI_CAN,
                 "VOLKSWAGEN_GOLF_MK7": MQB, "RIVIAN_R1": RIVIAN, "RIVIAN_R1_GEN1": RIVIAN})
  # Offline probes only. An enum lookup is not a product eligibility grant.
  from opendbc.car.honda.values import CAR as Honda
  from opendbc.car.hyundai.values import CAR as Hyundai, CANFD_CAR
  from opendbc.car.volkswagen.values import CAR as Volkswagen
  for car in Honda:
    result.setdefault(str(car), HONDA)
  for car in Hyundai:
    result.setdefault(str(car), HYUNDAI_FD if car in CANFD_CAR else HYUNDAI_CAN)
  for car in Volkswagen:
    result.setdefault(str(car), MQB)
  return result


def spread_routes(routes):
  """장치와 주행을 순환하며 각 주행의 세그먼트를 분산한다."""
  groups = {}
  for path in sorted(set(routes)):
    device, route, *_ = path.split("/")
    groups.setdefault(device, {}).setdefault(route, []).append(path)
  devices = []
  for device in sorted(groups):
    routes = list(groups[device].values())
    devices.append(path for row in zip_longest(*routes) for path in row if path is not None)
  for row in zip_longest(*devices):
    yield from (path for path in row if path is not None)


def jobs(index, layouts):
  # Interleave platforms, then devices, then distinct drives. Give identified
  # signal layouts priority without waiting for any single platform to finish.
  from openpilot.selfdrive.locationd.speed_data import OBSERVE
  def phase(p):
    if p in OBSERVE or p == "RIVIAN_R1_GEN1":
      return 0
    return 1 if p in layouts else 2
  for known in range(3):
    platforms = sorted(p for p in index if phase(p) == known)
    queues = [spread_routes(index[p]) for p in platforms]
    for row in zip_longest(*queues):
      for platform, route in zip(platforms, row, strict=True):
        if route is not None:
          yield platform, route


@cache
def fixed_multiplier_platforms():
  from opendbc.car.toyota.values import CAR
  return set(CAR)


def probe_bytes(by_address):
  """Exploratory only. Never import a correlation into a signal profile.

  Compare all single-byte km/h or mph candidates with the pinned Toyota
  _toyota_2017 wheel reference. Don't retain payloads, locations or time.
  """
  import numpy as np
  matches = []
  for (bus, addr, size), (times, payload) in by_address.items():
    if addr == 170 or not size or (bus, 170, 8) not in by_address:
      continue
    times_w, raw = by_address[(bus, 170, 8)]
    words = np.frombuffer(raw, dtype=">u2").reshape(-1, 4)
    tw = np.asarray(times_w)
    t = np.asarray(times)
    i = np.searchsorted(tw, t, side="right")-1
    wheel = words[i]*.01-67.67
    x = wheel.mean(axis=1)
    ok = (i >= 0) & (t-tw[i] < .1) & (x >= 5) & (x < 250) & (np.ptp(wheel,axis=1) < 3)
    if ok.sum() < 20 or np.ptp(x[ok]) < 10:
      continue
    codes = np.frombuffer(payload, dtype=np.uint8).reshape(-1, size)[ok].astype(float)
    ref = x[ok, None]
    for unit in (1., 1.609344):
      error = codes*unit - ref
      good = (abs(error) < 8).mean(axis=0) >= .95
      for byte in np.flatnonzero(good):
        values = error[:, byte]
        if np.std(values) < 2:
          matches.append([bus, addr, int(byte), unit, len(values), round(float(values.mean()), 3), round(float(np.std(values)), 3)])
  return matches


def extract_stream(stream, event_schema, layout, platform):
  import capnp
  import numpy as np
  from opendbc.narupilot.cluster import HYUNDAI_FD, MQB, RIVIAN, observation, quantum
  wheels, clusters, units = {}, {}, {}
  counts = Counter()
  explore = layout is None and platform in fixed_multiplier_platforms()
  by_address: dict = {}
  for msg in messages(stream):
    with event_schema.from_bytes(msg, traversal_limit_in_words=MAX_MESSAGE // 8) as event:
      try:
        kind = event.which()
      except capnp.KjException:
        continue
      if kind != "can":
        continue
      t = int(event.logMonoTime) * 1e-9
      counts["can_events"] += 1
      counts["can_frames"] += len(event.can)
      if layout is None:
        if explore:
          for frame in event.can:
            if frame.src >= 8:
              continue
            dat = bytes(frame.dat)
            key = (frame.src, frame.address, len(dat))
            if key not in by_address:
              by_address[key] = ([], bytearray())
            times, payload = by_address[key]
            times.append(t)
            payload.extend(dat)
        continue
      for frame in event.can:
        bus, addr = int(frame.src), int(frame.address)
        if bus >= 8 or addr not in (layout.wheel, layout.cluster, layout.unit):
          continue
        data = bytes(frame.dat)
        if addr == layout.unit:
          q = quantum(layout, data)
          if q is not None:
            units.setdefault(bus, set()).add(q)
          if addr != layout.cluster:
            continue
        q = ((.32 if layout == MQB else 1.) if layout.unit is None else
             next(iter(units[bus])) if len(units.get(bus, ())) == 1 else None)
        if q is None and layout == RIVIAN:
          all_units = set().union(*units.values()) if units else set()
          if len(all_units) == 1:
            q = next(iter(all_units))
        if q is None and layout == MQB:
          q = .32
        if layout == HYUNDAI_FD:
          if observation(layout, addr, data, 1.) is None:
            counts["invalid_frame"] += 1
            continue
          # 기존 extract.py의 원값 해석을 유지한다. 0x1AA 단위는 별도 검증 대상이다.
          if addr == 0xA0 and len(data) == 24:
            values = [(int.from_bytes(data[i:i+2], "little") & 0x3fff) / 32 for i in (8, 10, 12, 14)]
            wheels.setdefault(bus, []).append((t, sum(values)/4, *values))
          elif addr == 0x1AA and len(data) == 16 and data[8] < 255:
            clusters.setdefault(bus, []).append((t, data[8], (data[3] >> 6) & 1))
          continue
        # 휠은 단위와 무관하다. 단위가 없는 구간의 클러스터는 기록하지 않는다.
        if addr == layout.cluster and q is None:
          continue
        row = observation(layout, addr, data, q or 1., sorento=platform == "KIA_SORENTO")
        if row is None:
          continue
        if addr == layout.wheel:
          wheels.setdefault(bus, []).append((t, row[0]))
        elif addr == layout.cluster:
          clusters.setdefault(bus, []).append((t, row[0], q))
  if layout is None:
    details: dict = dict(counts)
    if explore:
      details['byte_candidates'] = probe_bytes(by_address)
    return None, details
  common = set(wheels) & set(clusters)
  if layout == MQB:
    common &= {0}
  if common:
    wb = cb = max(common, key=lambda b: (min(len(wheels[b]), len(clusters[b])), -b))
  elif layout == RIVIAN and wheels and clusters:
    wb = max(wheels, key=lambda b: (len(wheels[b]), -b))
    cb = max(clusters, key=lambda b: (len(clusters[b]), -b))
  else:
    return None, dict(counts)
  w, c = np.asarray(wheels[wb]), np.asarray(clusters[cb])
  if layout == HYUNDAI_FD:
    q = 1.
  else:
    qs = set(c[:, 2])
    if len(qs) != 1 or (layout.unit is not None and len(units.get(cb, ())) > 1):
      return None, dict(counts, invalid_unit=1)
    q = float(next(iter(qs)))
    relevant = set().union(*units.values()) if units else set()
    if layout == RIVIAN and len(relevant) != 1:
      return None, dict(counts, invalid_unit=1)
  result = {"tw": w[:, 0], "wheel": w[:, 1], "tc": c[:, 0],
            "cluster": c[:, 1] if layout == HYUNDAI_FD else c[:, 1] * q,
            "quantum": np.asarray(q)}
  if layout == HYUNDAI_FD:
    result.update(wheels=w[:, 2:], tf=c[:, 0], distance_unit=c[:, 2].astype(np.uint8),
                  cluster=c[:, 1].astype(np.uint8))
  return (result, wb, cb), dict(counts)


def fetch_extract(route, schema, layout, platform):
  import zstandard
  proc = subprocess.Popen(["curl", "-LfsS", "--retry", "0", "--max-time", "90", "--limit-rate", "8M",
                           BASE + route.removesuffix("/s") + "/rlog.zst"],
                          stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
  try:
    assert proc.stdout is not None
    with proc.stdout, zstandard.ZstdDecompressor().stream_reader(proc.stdout, read_across_frames=True) as stream:
      result = extract_stream(stream, schema.Event, layout, platform)
    if proc.wait() != 0:
      raise OSError("download failed")
    if not result[1].get("can_frames"):
      # A successful empty HTTP body may be a proxy or transport failure.
      # Only classify a source exclusion with the pinned Git empty-blob ETag.
      url = BASE + route.removesuffix("/s") + "/rlog.zst"
      headers = subprocess.check_output(["curl", "-fsSLI", "--max-time", "30", url], stderr=subprocess.DEVNULL)
      lines = {line.strip().lower() for line in headers.splitlines()}
      if b'etag: "e69de29bb2d1d6434b8b29ae775ad8c2e48c5391"' in lines and b'x-linked-size: 0' in lines:
        return None, {"empty_blob": 1}
      raise OSError("no CAN frames")
    return result
  finally:
    if proc.poll() is None:
      proc.kill()
    proc.wait()


def retry(route, layout, platform):
  import zstandard
  schema = load_schema()
  for attempt in range(3):
    try:
      return fetch_extract(route, schema, layout, platform)
    except (OSError, EOFError, subprocess.SubprocessError, zstandard.ZstdError):
      if attempt == 2:
        raise
      time.sleep(2**attempt)


@cache
def load_schema():
  import capnp
  root = Path(__file__).resolve().parents[4]
  schema = capnp.load(str(root / "openpilot/cereal/log.capnp"),
                      imports=[str(root / "openpilot/cereal"), str(root / "opendbc_repo/opendbc/car")])
  return schema


def main():
  import numpy as np
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--database", type=Path, required=True)
  parser.add_argument("--output", type=Path, required=True)
  parser.add_argument("--retry-failed", action="store_true")
  parser.add_argument("--failed-only", action="store_true")
  parser.add_argument("--workers", type=int, choices=range(1, 9), default=2)
  args = parser.parse_args()
  raw = args.database.read_bytes()
  if hashlib.sha256(raw).hexdigest() != INDEX_SHA256:
    parser.error("database hash mismatch")
  index = json.loads(raw)
  if any(not re.fullmatch(r"[a-zA-Z0-9_-]+/[a-zA-Z0-9_-]+/[0-9]+/s", r) for paths in index.values() for r in paths):
    parser.error("unexpected route path")
  layouts = inventory()
  args.output.mkdir(parents=True, exist_ok=True, mode=0o700)
  os.chmod(args.output, 0o700)
  db = sqlite3.connect(args.output / "checkpoint.sqlite3", timeout=120)
  os.chmod(args.output / "checkpoint.sqlite3", 0o600)
  db.execute("CREATE TABLE IF NOT EXISTS segments (platform TEXT, route TEXT, status TEXT, detail TEXT, PRIMARY KEY(platform, route))")
  failures = 0
  totals = Counter()
  def pending_jobs():
    if args.failed_only:
      for platform, route in db.execute("SELECT platform, route FROM segments WHERE status='failed'").fetchall():
        if route not in index[platform]:
          raise ValueError("unknown checkpoint route")
        yield platform, route
      return
    for platform, route in jobs(index, layouts):
      prior = db.execute("SELECT status, detail FROM segments WHERE platform=? AND route=?", (platform, route)).fetchone()
      if prior and prior[0] == "ok":
        info = json.loads(prior[1])
        file = args.output / (hashlib.sha256((platform + "/" + route).encode()).hexdigest()+".npz")
        if info.get("extractor") != 3 or not file.is_file() or info["file"] != file.name or (
            "sha256" in info and info["sha256"] != hashlib.sha256(file.read_bytes()).hexdigest()):
          prior = None
      if not prior or (prior[0] == "failed" and args.retry_failed):
        yield platform, route

  def record(platform, route, status, detail):
    db.execute("INSERT OR REPLACE INTO segments VALUES (?,?,?,?)", (platform, route, status, detail))
    db.commit()
    totals[status] += 1

  iterator = iter(pending_jobs())
  active = {}
  last_start = 0.
  exhausted = False
  with ProcessPoolExecutor(max_workers=args.workers) as pool:
    while active or not exhausted:
      while not exhausted and len(active) < args.workers and failures < 5:
        if (args.output / "STOP").exists():
          exhausted = True
          break
        if shutil.disk_usage(args.output).free < RESERVE + (args.workers + 1) * 32 * 1024**2:
          print("디스크 예비 공간 보호로 중지", flush=True)
          exhausted = True
          break
        try:
          platform, route = next(iterator)
        except StopIteration:
          exhausted = True
          break
        time.sleep(max(0., .15 - (time.monotonic() - last_start)))
        last_start = time.monotonic()
        future = pool.submit(retry, route, layouts.get(platform), platform)
        active[future] = (platform, route)
      if failures >= 5:
        exhausted = True
      if not active:
        break
      done, _ = wait(active, return_when=FIRST_COMPLETED)
      for future in done:
        platform, route = active.pop(future)
        try:
          result, counts = future.result()
          if counts.get("empty_blob"):
            status, detail = "empty_blob", json.dumps(counts)
          elif platform not in layouts:
            status, detail = "inventory", json.dumps(counts)
          elif result is None:
            status, detail = "no_pair", json.dumps(counts)
          else:
            data, wb, cb = result
            key = hashlib.sha256((platform + "/" + route).encode()).hexdigest()
            target = args.output / (key + ".npz")
            with tempfile.NamedTemporaryFile(dir=args.output, suffix=".tmp", delete=False) as f:
              temp = Path(f.name)
              try:
                np.savez_compressed(f, **data)
                f.flush()
                os.fsync(f.fileno())
              except BaseException:
                temp.unlink(missing_ok=True)
                raise
            os.replace(temp, target)
            status, detail = "ok", json.dumps({"file": target.name, "wheel_bus": wb, "cluster_bus": cb,
                                              "extractor": 3, "sha256": hashlib.sha256(target.read_bytes()).hexdigest(),
                                              "wheel_frames": len(data["tw"]), "cluster_frames": len(data["tc"]),
                                              "quantum": float(data["quantum"]), **counts})
          failures = 0
        except Exception as exc:
          status, detail = "failed", type(exc).__name__
          failures += 1
        record(platform, route, status, detail)
        if sum(totals.values()) % 25 == 0:
          print(dict(totals), flush=True)
  if failures >= 5:
    print("연속 오류로 중지. --retry-failed로 재개 가능", flush=True)
  print(dict(totals), flush=True)
  db.close()


if __name__ == "__main__":
  main()
