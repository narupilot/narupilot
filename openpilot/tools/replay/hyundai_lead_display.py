"""Local rlog analysis only. Never write frames or log identifiers."""
import argparse
import binascii
import json
import math
import statistics
from bisect import bisect_right
from collections import Counter, defaultdict, deque
from itertools import pairwise
from pathlib import Path

import capnp
import zstandard

from opendbc.car.hyundai.hyundaicanfd import hkg_can_fd_checksum
from openpilot.cereal import log
from openpilot.selfdrive.car.hyundai_lead_display import MAX_AGE_NS, NO_TARGET_BITS, POSITION_MASK, Display, Lead, LeadDisplayProcessor, inspect_scc


# The alternative 12-bit speed overlaps legacy validity and constants. Preserve it verbatim.
DISTANCE_MASK = 2047 << 24
LATERAL_MASK = 511 << 47
COORDS = DISTANCE_MASK | LATERAL_MASK


def check_frame(original: bytes, candidate: bytes, display: Display) -> int:
  """Fail on any unrelated bit change, including unknown bits and the counter."""
  if len(original) != 32 or len(candidate) != 32:
    raise ValueError("wrong SCC length")
  for frame in (original, candidate):
    crc = binascii.crc_hqx(frame[2:] + b"\xa0\x01", 0) ^ 0x9F5B
    if crc != int.from_bytes(frame[:2], "little"):
      raise ValueError("SCC checksum mismatch")
  diff = int.from_bytes(original, "little") ^ int.from_bytes(candidate, "little")
  if diff & ~(COORDS | 0xffff):
    raise ValueError("non-coordinate bit changed")
  d, _, y, _ = inspect_scc(candidate)
  if (d, y) != (display.distance_dm, display.right_dm):
    raise ValueError("coordinate mismatch")
  return diff


def audit_candidate(data: bytes, display: Display) -> int:
  """Activate the position processor in memory. Return the XOR only, never a packet."""
  if len(data) != 32:
    raise ValueError("wrong SCC length")
  original = int.from_bytes(data, "little")
  shadow = bytearray(((original & ~COORDS) | (display.position_bits & COORDS)).to_bytes(32, "little"))
  shadow[:2] = hkg_can_fd_checksum(0x1A0, None, shadow).to_bytes(2, "little")
  return check_frame(data, bytes(shadow), display)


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
  path_stamp = offset = None
  for ev in events:
    t, kind = ev.logMonoTime, ev.which()
    if kind == "modelV2":
      position = (t, ev.modelV2.position) if ev.valid and (position is None or t > position[0]) else None
      if position is None:
        path_stamp = None
        for variant in processors.values():
          variant.clear()
    elif kind == "longitudinalPlan":
      plan = (t, str(ev.longitudinalPlan.longitudinalPlanSource)) if ev.valid else None
    elif kind == "radarState":
      first, second = ev.radarState.leadOne, ev.radarState.leadTwo
      offset = path_y(position[1], first.dRel) if position and 0 <= t - position[0] <= MAX_AGE_NS else None
      path_stamp = position[0] if position and offset is not None else None
      if first.present and ev.valid and offset is None:
        counts["missing_path"] += 1
      # Convert before filtering. Never blend path-relative and vehicle-relative observations.
      lead = Lead(first.present, first.dRel, first.yRel + (offset or 0.0), first.vRel, first.radarTrackId, first.radar)
      for variant in processors.values():
        variant.observe(t, lead, valid=ev.valid and offset is not None)
      estimates = {mode: variant.sample(t) for mode, variant in processors.items()}
      if processor.reset or None in estimates.values():
        window.clear()
      if None not in estimates.values():
        window.append((t, lead, estimates))
        compare_filters(window, metrics)
      good = processor.sample(t) is not None
      pending_switch = None
      if good and previous is not None:
        stamp, old, _ = previous
        if processor.reset:
          # Anonymous tracks provide a discontinuity proxy, not ground-truth identity.
          last_display = None
          pending_switch = t if old.track != lead.track else None
          counts["track_changes" if old.track != lead.track else "filter_resets"] += 1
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
      same = (second.present and lead.radar and second.radar and lead.track >= 0 and lead.track == second.radarTrackId
              and all(map(math.isfinite, (second.dRel, second.yRel, second.vRel))) and second.dRel > 0)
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
        if conflict:
          counts["unconfirmed_lead1"] += 1
          for variant in processors.values():
            variant.clear()
          window.clear()
        display = processor.sample(t) if path_stamp is not None and 0 <= t - path_stamp <= MAX_AGE_NS else None
        if display is not None:
          # Diagnostic only: count conflicts caused by the old broad overlay.
          counts["broad_alias_change"] += int(bool((display.position_bits ^ raw) & (7 << 44)))
          if state not in (1, 2) or raw & (1 << 46) or source != "lead0":
            counts["context_excluded"] += 1
            display = None
        if display is not None:
          if abs(display.distance_dm - dist) >= 20 or not -164 <= display.speed_dms <= 347:
            counts["range_or_speed_conflict"] += 1
            display = None
        if display is not None:
          diff = audit_candidate(data, display)
          counts["mask_checks"] += 1
          counts["changed"] += int(bool(diff & COORDS))
          counts["distance_changed"] += int(bool(diff & DISTANCE_MASK))
          counts["lateral_changed"] += int(bool(diff & LATERAL_MASK))
          counts["crc_changed"] += int(bool(diff & 0xffff))
          counts["bit47_changed"] += int(bool(diff & (1 << 47)))
        if display is None:
          if state in (1, 2):
            counts["tx_state_without_preview"] += 1
          pending_switch = last_display = None
          continue
        if previous is None or conflict:
          raise ValueError("preview without matching input")
        stamp, lead, _ = previous
        counts["preview"] += 1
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
  if not total["changed"] or not samples["preview_abs_m"]:
    parser.error("no comparable SCC_CONTROL and radar samples")
  report = {k: {"n": len(v), "mean": round(statistics.mean(v), 4), "p95": round(sorted(v)[math.ceil(len(v) * 0.95) - 1], 4)}
            for k, v in samples.items()}
  print(json.dumps({"counts": total, "metrics": report}, indent=2))


if __name__ == "__main__":
  main()
