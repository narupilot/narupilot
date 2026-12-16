"""Local rlog analysis only. Never write frames or log identifiers."""
import argparse
import json
import math
import statistics
from bisect import bisect_right
from collections import Counter, defaultdict, deque
from itertools import pairwise
from pathlib import Path

import capnp
import zstandard

from openpilot.cereal import log
from openpilot.selfdrive.car.hyundai_lead_display import MAX_AGE_NS, NO_TARGET_BITS, POSITION_MASK, Lead, LeadDisplayProcessor, inspect_scc


def path_y(position, distance):
  xs, ys = list(position.x), list(position.y)
  if len(xs) != len(ys) or len(xs) < 2 or not all(map(math.isfinite, (*xs, *ys))):
    return None
  if any(a >= b for a, b in pairwise(xs)) or not xs[0] <= distance <= xs[-1]:
    return None
  i = min(bisect_right(xs, distance), len(xs) - 1)
  return ys[i-1] + (ys[i] - ys[i-1]) * (distance - xs[i-1]) / (xs[i] - xs[i-1])


def compare_filters(window, metrics):
  """Centered offline reference only. Never feed future observations to the processors."""
  if len(window) != 9:
    return
  stamps, leads, samples = zip(*window, strict=True)
  for axis, attr, threshold in (("long", "distance_dm", 0.4), ("lat", "right_dm", 0.12)):
    raw = [lead.distance if axis == "long" else -lead.lateral_left for lead in leads]
    center = statistics.mean(raw[2:7])
    start, end = statistics.mean(raw[:3]), statistics.mean(raw[-3:])
    delta = end - start
    for mode in samples[4]:
      name = f"{axis}_{mode}"
      values = [getattr(sample[mode], attr) / 10 for sample in samples]
      metrics[name + "_mae_m"].append(abs(values[4] - center))
      if abs(delta) < threshold / 4:
        metrics[name + "_jitter_m"].append(abs(values[5] - 2 * values[4] + values[3]))
      if abs(delta) >= threshold and abs(center - (start + end) / 2) < abs(delta) / 4:
        # Signed along-motion error converted to equivalent time using local speed.
        metrics[name + "_lag_ms"].append((center - values[4]) * (stamps[7] - stamps[1]) / (1e6 * delta))


def replay(events, bus: int):
  counts = Counter()
  metrics = defaultdict(list)
  processors = {mode: LeadDisplayProcessor(mode) for mode in ("raw", "fixed", "adaptive")}
  processor = processors["adaptive"]
  window = deque(maxlen=9)
  previous = pending_switch = last_display = position = plan = None
  pending = []
  for ev in events:
    t, kind = ev.logMonoTime, ev.which()
    if kind == "modelV2":
      position = (t, ev.modelV2.position) if ev.valid else None
    elif kind == "longitudinalPlan":
      plan = (t, str(ev.longitudinalPlan.longitudinalPlanSource)) if ev.valid else None
    elif kind == "radarState":
      first, second = ev.radarState.leadOne, ev.radarState.leadTwo
      lead = Lead(first.present, first.dRel, first.yRel, first.vRel, first.radarTrackId)
      for variant in processors.values():
        variant.observe(t, lead, valid=ev.valid)
      estimates = {mode: variant.sample(t) for mode, variant in processors.items()}
      if processor.reset or None in estimates.values():
        window.clear()
      if None not in estimates.values():
        window.append((t, lead, estimates))
        compare_filters(window, metrics)
      good = processor.sample(t) is not None
      if good and previous is not None:
        stamp, old, _ = previous
        if old.track != lead.track or abs(lead.distance - old.distance - old.speed * (t - stamp) / 1e9) >= 2:
          # Anonymous tracks provide a discontinuity proxy, not ground-truth identity.
          pending_switch = t
          counts["track_changes" if old.track != lead.track else "range_jumps"] += 1
          last_display = None
        elif 0 < t - stamp <= MAX_AGE_NS and abs(lead.distance - old.distance) < 2:
          # Future data is used only as an interpolation reference after sampling.
          for when, before, after in pending:
            if stamp <= when <= t:
              ref = old.distance + (lead.distance - old.distance) * (when - stamp) / (t - stamp)
              metrics["tx_abs_m"].append(abs(before - ref))
              metrics["preview_abs_m"].append(abs(after - ref))
      if not good:
        pending_switch = last_display = None
      pending.clear()
      same = second.present and lead.track >= 0 and lead.track == second.radarTrackId
      previous = (t, lead, same) if good else None
    elif ev.valid and kind in ("can", "sendcan"):
      for frame in getattr(ev, kind):
        if frame.address != 0x1A0 or frame.src != bus or len(frame.dat) != 32:
          continue
        data = frame.dat
        dist, _, lat, state = inspect_scc(data)
        raw = int.from_bytes(data, "little")
        if kind == "can":
          counts["rx"] += 1
          counts["rx_no_target" if raw & POSITION_MASK == NO_TARGET_BITS else "rx_other"] += 1
          counts[f"rx_state_{state}"] += 1
          if lat:
            counts["rx_nonzero_lat"] += 1
          continue
        counts["tx"] += 1
        if dist % 10 == 0:
          counts["tx_integer"] += 1
        source = plan[1] if plan and 0 <= t - plan[0] <= MAX_AGE_NS else "unknown"
        conflict = source == "lead1" and not (previous and previous[2])
        display = processor.sample(t, conflicting_target=conflict)
        bits = NO_TARGET_BITS if display is None else display.position_bits
        # Inspect only a local byte slice. Never produce a valid CAN checksum.
        shadow = bytearray(data)
        shadow[3:7] = (bits >> 24).to_bytes(4, "little")
        decoded = inspect_scc(bytes(shadow))
        expected = (2046, 2394, 0) if display is None else (display.distance_dm, display.speed_dms, display.right_dm)
        if decoded != (*expected, state):
          raise ValueError("display did not round trip")
        if bits & ~POSITION_MASK or (int.from_bytes(shadow, "little") ^ raw) & ~POSITION_MASK:
          raise ValueError("non-display bit changed")
        counts["mask_checks"] += 1
        if conflict:
          counts["unconfirmed_lead1"] += 1
        if display is None:
          if state in (1, 2):
            counts["tx_state_without_preview"] += 1
          last_display = None
          continue
        if previous is None or conflict:
          raise ValueError("preview without matching input")
        stamp, lead, _ = previous
        counts["preview"] += 1
        if state == 0:
          counts["preview_with_state_zero"] += 1
        counts[f"preview_source_{source}"] += 1
        metrics["input_age_ms"].append((t - stamp) / 1e6)
        if pending_switch is not None and t >= pending_switch:
          metrics["switch_ms"].append((t - pending_switch) / 1e6)
          pending_switch = None
        if last_display is not None and 0 < t - last_display[0] <= MAX_AGE_NS:
          metrics["tx_step_m"].append(abs(dist - last_display[1]) / 10)
          metrics["preview_step_m"].append(abs(display.distance_dm - last_display[2]) / 10)
          metrics["right_step_m"].append(abs(display.right_dm - last_display[3]) / 10)
        last_display = t, dist, display.distance_dm, display.right_dm
        pending.append((t, dist / 10, display.distance_dm / 10))
        metrics["tx_lat_abs_m"].append(abs(lat / 10 + lead.lateral_left))
        metrics["preview_lat_abs_m"].append(abs(display.right_dm / 10 + lead.lateral_left))
        if position and 0 <= t - position[0] <= MAX_AGE_NS:
          offset = path_y(position[1], lead.distance)
          if offset is not None:
            metrics["path_vs_vehicle_m"].append(abs(offset))
  return counts, metrics


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--bus", type=int, required=True, choices=range(8))
  parser.add_argument("segments", type=Path, nargs="+")
  args = parser.parse_args()
  total = Counter()
  samples = defaultdict(list)
  for path in args.segments:
    try:
      with path.open("rb") as stream, zstandard.ZstdDecompressor().stream_reader(stream) as reader:
        counts, metrics = replay(log.Event.read_multiple_bytes(reader.read()), args.bus)
    except (capnp.KjException, zstandard.ZstdError):
      total["excluded_segments"] += 1
      continue
    total["segments"] += 1
    total.update(counts)
    for name, values in metrics.items():
      samples[name].extend(values)
  if not total["tx"] or not samples["preview_abs_m"]:
    parser.error("no comparable SCC_CONTROL and radar samples")
  report = {k: {"n": len(v), "mean": round(statistics.mean(v), 4), "p95": round(sorted(v)[math.ceil(len(v) * 0.95) - 1], 4)}
            for k, v in samples.items()}
  print(json.dumps({"counts": total, "metrics": report}, indent=2))


if __name__ == "__main__":
  main()
