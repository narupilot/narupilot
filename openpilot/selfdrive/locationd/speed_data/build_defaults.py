"""Offline census -> device-separated speed models. Never changes the installed file."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import sqlite3

import numpy as np

from openpilot.selfdrive.locationd.speed_data import Curve, priors, supported
from openpilot.selfdrive.locationd.speed_data.dataset import INDEX_SHA256, REVISION
from openpilot.selfdrive.locationd.speed_data.defaults import band_ok, digest, evidence_ok, identify
from openpilot.selfdrive.locationd.speed_data.learner import WINDOW, compose, estimate_lag
import itertools


def runtime_name(platform):
  # The installation separately excludes RivianFlags.GEN2.
  return 'RIVIAN_R1' if platform == 'RIVIAN_R1_GEN1' else platform


def seeds(report):
  # Training and tuning only. No selection on held scores, no automatic
  # display authority. Keep previous seeds only where retraining lacks data.
  result = {}
  for platform, summary in sorted(report.items()):
    target = runtime_name(platform)
    if not supported(target):
      continue
    for unit, analysis in sorted(summary['units'].items()):
      for row in analysis['candidates']:
        if not row.get('selected') or row.get('duplicate'):
          continue
        entry = {k:row[k] for k in ('wheel','cluster','family','training_devices','tuning_mae','scored_devices')}
        entry.update(quantum=float(unit), name='seed-'+digest(entry)[:16])
        result.setdefault(target, []).append(entry)
  previous = json.loads(Path(__file__).with_name('priors.json').read_text())['platforms']
  for target, rows in previous.items():
    if target not in result and supported(target):
      result[target] = [dict(r, retained=True) for r in rows]
  return {'schema':1, 'revision':REVISION, 'index':INDEX_SHA256, 'platforms':result}


def cohort(device):
  bucket = int(hashlib.sha256(device.encode()).hexdigest(), 16) % 10
  return "train" if bucket < 6 else "tuning" if bucket < 8 else "held"


def extract(path):
  with np.load(path, allow_pickle=False) as f:
    data = dict(f)
  q = float(data['quantum'])
  if q not in (1., .32, 1.609344) or any(np.any(np.diff(data[k]) < 0) for k in ('tw', 'tc')):
    raise ValueError("time or unit")
  tw, tc = data['tw'], data['tc']
  if len(tw) < 2 or not len(tc):
    raise ValueError('no paired samples')
  i = np.clip(np.searchsorted(tw, tc), 1, len(tw)-1)
  j = np.where(abs(tc-tw[i-1]) <= abs(tw[i]-tc), i-1, i)
  ok = abs(tc-tw[j]) <= .03
  x, y = data['wheel'][j], data['cluster'].astype(float)
  if not np.allclose(y/q, np.rint(y/q), atol=1e-5, rtol=0):
    raise ValueError('quantization')
  if "wheels" in data:
    ok &= np.ptp(data['wheels'][j], axis=1) < 3
  if not ok.any():
    raise ValueError('no paired samples')
  # Preserve invalid frames as discontinuities, never stitch over a gap.
  return q, np.column_stack((tc, np.where(ok, x, np.nan), y))


def windows(chunks, q):
  # Fold only the original stream. Same sampling cadence as Learner.observe.
  pending = []
  for block in sorted(chunks, key=lambda r:r[0, 0]):
    for t, x, y in block:
      if not (3 <= x <= 255 and 0 <= y <= 255 and (q != 1. or y < 255) and abs(x-y) < 15):
        pending.clear()
        continue
      if pending:
        dt = t-pending[-1][0]
        if dt < 0 or dt > .25:
          pending.clear()
        elif dt < .085:
          continue
      pending.append((t, x, y))
      if len(pending) == WINDOW:
        yield np.array(pending).T
        pending.clear()


def aligned(chunks, q, history, *, freeze):
  rows, delays = [], []
  for t, w, y in windows(chunks, q):
    if not freeze:
      delay = estimate_lag(t, w, y, q)
      if delay is not None:
        history.append(delay)
        del history[:-12]
        delays.append(delay)
    if not history or np.std(history) > 60:
      continue
    idx = t > t[0]+.65
    x = np.interp(t-np.median(history)/1000, t, w)
    # Each row stores the cohort-independent projection and the original
    # unshifted axis for end-to-end error comparisons.
    rows.append(np.column_stack((x[idx], y[idx], np.gradient(w, t)[idx]/3.6, w[idx])))
  return rows, delays


def summarize(a):
  result = {}
  x, y = a.T[:2]
  for k in range(5, 255, 5):
    use = abs(x-k) <= 2.5
    if use.sum() >= 20 and np.min(x[use]) <= k <= np.max(x[use]):
      result[k] = float(np.median((y-x)[use]))
  return result


def clusters(devices, q):
  # Complete linkage with common observed knots. No match on disjoint ranges.
  signatures = {}
  for device, routes in devices.items():
    rows = [summarize(row) for row in routes.values()]
    signatures[device] = {k: float(np.median([r[k] for r in rows if k in r])) for k in set().union(*rows)}
  groups = []
  for device in sorted(signatures, key=lambda d: (-len(signatures[d]), d)):
    row = signatures[device]
    options = []
    for i, group in enumerate(groups):
      gaps = []
      for peer in group:
        both = row.keys() & signatures[peer].keys()
        if len(both) < 3:
          break
        gaps.append(np.percentile([abs(row[k]-signatures[peer][k]) for k in both], 90))
      if len(gaps) == len(group) and max(gaps) <= .5*q:
        options.append((max(gaps), i))
    if options:
      groups[min(options)[1]].append(device)
    else:
      groups.append([device])
  for group in groups:
    yield [signatures[d] for d in group]


def families(group):
  # Only interpolate adjacent supported knots. Don't bridge gaps.
  knots = sorted(k for k, n in Counter(k for row in group for k in row).items() if n >= 3)
  for run in np.split(knots, np.flatnonzero(np.diff(knots) > 5)+1):
    if not len(run):
      continue
    x = run[(run >= np.ceil(run[0]/10)*10) & (run <= np.floor(run[-1]/10)*10)].astype(float)
    if len(x) < 5:
      continue
    y = x + np.array([np.median([d[k] for d in group if k in d]) for k in x])
    for name, values in (("offset", x+np.median(y-x)), ("ratio", x*np.median(y/x)),
                         ("linear", np.polyval(np.polyfit(x, y, 1), x)),
                         ("piecewise", np.interp(x, x[::2], y[::2])), ("monotone", np.maximum.accumulate(y))):
      try:
        yield name, Curve(tuple(x), tuple(np.round(values, 5)))
      except ValueError:
        continue


def score(curve, samples, q, guard=None):
  x, y = samples.T[:2]
  use = (x >= curve.wheel[0]) & (x < curve.wheel[-1])
  pred = np.interp(x[use], curve.wheel, curve.cluster)
  if guard is not None:
    raw_prediction = np.interp(x[use], guard.wheel, guard.cluster)
    invalid = abs(raw_prediction-y[use]) > 1.5*q
    pred[invalid] = x[use][invalid]
  errors = abs(np.floor(pred/q+.5)-np.rint(y[use]/q))
  if len(errors) == 0:
    return None
  return [len(errors), int((errors == 0).sum()), int(errors.sum()), int(errors.max())]


class Acquisition(np.ndarray):
  """Keep actual window boundaries for model identification."""
  windows: list


def evaluate(models, devices, q):
  evidence = defaultdict(lambda: defaultdict(list))
  identified = Counter()
  for routes in devices.values():
    if len(routes) < 2:
      continue
    # Deterministic route split. Never use the scoring route to choose a mode.
    first, *rest = sorted(routes)
    x, y = routes[first].T[:2]
    # The identification route and all later evaluation routes are disjoint.
    votes = [identify(models, a, b, q) for a, b in routes[first].windows] if hasattr(routes[first], "windows") else []
    if not votes:
      votes = [identify(models, x[i:i+300], y[i:i+300], q) for i in range(0, len(x)-299, 300)]
    key = next((a for a, b in itertools.pairwise(votes) if a and a == b), None)
    if key is None:
      continue
    identified[key] += 1
    curve = models[key]
    deployed = compose([(curve.wheel[0], curve.wheel[-1], curve)])
    samples = np.concatenate([routes[r] for r in rest])
    # Measure the current (unshifted) output separately. The delayed axis is
    # for calibration only. Never grant eligibility on the shifted fit alone.
    actual = samples.copy()
    if samples.shape[1] > 3:
      actual[:, 0] = samples[:, 3]
    for c in range(int(curve.wheel[0])+5, int(curve.wheel[-1]), 10):
      use = (samples[:, 0] >= c-5) & (samples[:, 0] < c+5)
      now = (actual[:, 0] >= c-5) & (actual[:, 0] < c+5)
      if use.any() or now.any():
        aligned_row = score(curve, samples[use], q)
        current_row = score(deployed, actual[now], q, guard=curve)
        wheel = score(Curve((0., 255.), (0., 255.)), actual[now], q)
        evidence[key][str(c)].append([aligned_row, current_row, wheel])
  return evidence, identified


def build(platform, q, split, *, final=True, trials=None):
  alternatives: list[dict] = []
  for group in clusters(split['train'], q):
    candidates = {}
    for name, curve in families(group):
      bounds = (curve.wheel[0], curve.wheel[-1])
      # Assign on first-route offset relative to the training group's robust
      # center, not on the later observations used to rank the five families.
      stats = []
      center = np.array([np.median([d[k] for d in group if k in d]) for k in curve.wheel])
      for routes in split['tuning'].values():
        if len(routes) < 2:
          continue
        first, *later = sorted(routes)
        x, y = routes[first].T[:2]
        mask = (x >= bounds[0]) & (x < bounds[1])
        if mask.sum() < 60 or np.ptp(x[mask]) < 8:
          continue
        residual = y[mask]-x[mask]-np.interp(x[mask], curve.wheel, center)
        if abs(np.median(residual)) > q*.5:
          continue
        row = score(curve, np.concatenate([routes[r] for r in later]), q)
        if row and row[0] >= 20:
          stats.append(row[2]*q/row[0])
      result: dict = {"family": name, "wheel": curve.wheel, "cluster": curve.cluster, "training_devices": len(group),
                    "tuning_mae": float(np.mean(stats)) if stats else None, "scored_devices": len(stats)}
      alternatives.append(result)
      if len(stats) >= 2:
        entry = candidates.get(bounds)
        if entry is None or result['tuning_mae'] < entry['tuning_mae']:
          candidates[bounds] = result
    for row in candidates.values():
      row['selected'] = True
  # Discard indistinguishable subranges; don't let redundant hypotheses
  # prevent identification. Never average two distinct modes.
  chosen = {}
  curves = {}
  for row in sorted(alternatives, key=lambda r: r['training_devices'], reverse=True):
    if not row.get("selected"):
      continue
    curve = Curve(row['wheel'], row['cluster'])
    if any(all((z := old.forward(x)) is not None and abs(z-y) <= .15
               for x, y in zip(curve.wheel, curve.cluster, strict=True)) for old in curves.values()):
      row['duplicate'] = True
      continue
    key = digest(row)
    chosen[key], curves[key] = row, curve
  # Freeze membership before touching held devices. The held set is used
  # once as a group gate. Never drop a competitor and rescore on held data.
  evidence, counts = evaluate(curves, split['tuning'], q)
  for key, row in chosen.items():
    row.update(platform=runtime_name(platform), quantum=q, tuning=dict(evidence[key]), tuning_devices=counts[key])
  # Determine connected ranges solely from the tuning fold. Clipping
  # moves taper boundaries, so repeat identification and recompute output
  # errors for the final support before opening the independent fold.
  qualified, restricted = {}, {}
  for key, row in chosen.items():
    centers = sorted(int(c) for c, rows in row['tuning'].items() if band_ok(rows, q, counts[key]))
    for region in np.split(centers, np.flatnonzero(np.diff(centers) > 10)+1):
      if len(region) < 2:
        continue
      lo, hi = int(region[0])-5, int(region[-1])+5
      a, b = row['wheel'].index(lo), row['wheel'].index(hi)+1
      sub = dict(row, wheel=row['wheel'][a:b], cluster=row['cluster'][a:b])
      part = digest([key, lo, hi])
      qualified[part] = sub
      restricted[part] = Curve(sub['wheel'], sub['cluster'])
  for stage in ('tuning', 'held'):
    if stage == "held" and trials is not None:
      trials.extend(qualified.values())
    if stage == "held" and not final:
      return alternatives, []
    if not qualified:
      break
    evidence, counts = evaluate(restricted, split[stage], q)
    for key, row in qualified.items():
      row[stage] = dict(evidence[key])
      row[stage+'_devices'] = counts[key]
    if stage == "tuning":
      qualified = {key:r for key,r in qualified.items() if evidence_ok(r, tuning_only=True)}
      if len(qualified) != len(restricted):
        # Re-identification can change after a candidate is removed.
        restricted = {k:restricted[k] for k in qualified}
        evidence, counts = evaluate(restricted, split[stage], q)
        for key, row in qualified.items():
          row.update(tuning=dict(evidence[key]), tuning_devices=counts[key])
        if not all(evidence_ok(row, tuning_only=True) for row in qualified.values()):
          qualified.clear()
    elif not supported(runtime_name(platform)) or not all(evidence_ok(row) for row in qualified.values()):
      qualified.clear()
  return alternatives, list(qualified.values())


def compare_legacy(platform, q, candidates, devices):
  """Fixed common support. Device assignment uses only the acquisition route."""
  legacy = priors(runtime_name(platform), q)
  results = []
  for row in candidates:
    if not row.get("selected") or row.get("duplicate"):
      continue
    curve = Curve(row["wheel"], row["cluster"])
    overlaps = []
    for name, old in legacy.items():
      lo, hi = max(curve.wheel[0], old.wheel[0]), min(curve.wheel[-1], old.wheel[-1])
      if hi-lo >= 10:
        x = np.arange(lo, hi, .5)
        gap = np.mean(abs(np.interp(x, curve.wheel, curve.cluster)-np.interp(x, old.wheel, old.cluster)))
        overlaps.append((float(gap), name, lo, hi))
    if not overlaps:
      continue
    _, name, lo, hi = min(overlaps)
    rows = []
    for routes in devices.values():
      if len(routes) < 2:
        continue
      first, *later = sorted(routes)
      x, y = routes[first].T[:2]
      valid = (x >= lo) & (x < hi)
      if valid.sum() < 60 or np.ptp(x[valid]) < 8:
        continue
      dist = abs(y[valid] - np.interp(x[valid], curve.wheel, curve.cluster))
      if np.median(dist) > q*.5:
        continue
      raw = np.concatenate([routes[r] for r in later])
      common = raw[(raw[:, 0] >= lo) & (raw[:, 0] < hi)]
      if len(common):
        rows.append([score(legacy[name], common, q), score(curve, common, q)])
    results.append({"previous":name, "bounds":[lo, hi], "device_scores":rows})
  return results


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('cache', type=Path, nargs='+')
  parser.add_argument('--output', type=Path, required=True)
  parser.add_argument('--database', type=Path, required=True)
  parser.add_argument('--previous', type=Path, default=Path(__file__).with_name('defaults.json'))
  parser.add_argument('--research', action='store_true', help='원본이 미완료인 동안 후보 통계만 생성')
  args = parser.parse_args()
  args.output.mkdir(parents=True, exist_ok=True)
  raw = args.database.read_bytes()
  if hashlib.sha256(raw).hexdigest() != INDEX_SHA256:
    parser.error('unexpected database')
  index = {k:set(v) for k,v in json.loads(raw).items()}
  coverage = {k:Counter(pending=len(v)) for k,v in index.items()}
  files = defaultdict(dict)
  processed = set()
  for directory in args.cache:
    with sqlite3.connect(f'file:{directory}/checkpoint.sqlite3?mode=ro', uri=True) as db:
      for platform, route, state, detail in db.execute("SELECT platform, route, status, detail FROM segments ORDER BY platform, route"):
        if route not in index[platform]:
          raise ValueError("unknown record in cache")
        if (platform, route) in processed:
          continue
        if state not in ('ok', 'no_pair', 'inventory', 'failed', 'empty_blob'):
          raise ValueError("unknown extraction status")
        processed.add((platform, route))
        coverage[platform]['pending'] -= 1
        coverage[platform][state] += 1
        if state != 'ok':
          continue
        info = json.loads(detail)
        path = directory / info['file']
        if path.resolve().parent != directory.resolve():
          raise ValueError("unsafe cache path")
        files[platform].setdefault(route, (path, info.get('sha256') if info.get('extractor') == 3 else None))
  report, models = {}, []
  complete = not args.research and not any(row["pending"] or row["failed"] for row in coverage.values())
  complete &= all(checksum is not None for rows in files.values() for _, checksum in rows.values())
  for platform, entries in sorted(files.items()):
    # Content-address each platform run. Changes to decoder, scoring code or
    # source content invalidate the affected computation. No identifiers in output.
    code = [hashlib.sha256(Path(__file__).with_name(f).read_bytes()).hexdigest()
            for f in ('__init__.py', 'profiles.json', 'learner.py', 'defaults.py', 'census.py', 'dataset.py', 'build_defaults.py')]
    cache_key = digest([code, platform, [(k, value[1]) for k, value in sorted(entries.items())]])
    memo = args.output / '.cache' / (cache_key+'.json')
    if all(checksum for _,checksum in entries.values()) and memo.is_file() and args.research:
      record = json.loads(memo.read_text())
      if digest(record['value']) == record['sha256']:
        report[platform] = record['value']
        continue
    data = defaultdict(lambda: defaultdict(lambda: defaultdict(lambda: defaultdict(list))))
    reasons, delay_hist = Counter(), Counter()
    seen = set()
    trusted = True
    for route, (path, checksum) in sorted(entries.items()):
      if not checksum:
        trusted = False
      elif hashlib.sha256(path.read_bytes()).hexdigest() != checksum:
        raise ValueError("corrupt extract")
      device, drive, *_ = route.split('/')
      try:
        q, row = extract(path)
      except (ValueError, KeyError, OSError) as exc:
        reasons[str(exc) if isinstance(exc, ValueError) and len(str(exc)) < 32 else 'bad extract'] += 1
        continue
      fingerprint = hashlib.sha256(row.tobytes()).digest()
      if fingerprint in seen:
        reasons['duplicate observations'] += 1
        continue
      seen.add(fingerprint)
      data[q][cohort(device)][device][drive].append(row)
    summary: dict = {"segments": len(entries), "usable": len(seen), "exclusions": dict(reasons), "lag_ms": dict(delay_hist), "units": {}}
    for q, split in data.items():
      population = {k:len(v) for k,v in split.items()}
      route_counts = {k:sum(len(r) for r in v.values()) for k,v in split.items()}
      exclusions = Counter()
      for phase, devices in split.items():
        for device, routes in list(devices.items()):
          history: list[int] = []
          # Use complete distinct drives in deterministic order. Accumulate
          # identification routes until two lags exist, leaving all later
          # drives untouched for scoring. No candidate-dependent split.
          acquiring = phase != "train"
          acquisition = []
          for drive in sorted(routes):
            chunks = routes.pop(drive)
            freeze = phase != "train" and not acquiring
            rows, estimates = aligned(chunks, q, history, freeze=freeze)
            delay_hist.update(estimates)
            if not rows:
              exclusions["no usable clock/window"] += 1
              continue
            if acquiring:
              acquisition.extend(rows)
              if len(history) < 2:
                continue
              samples = np.concatenate(acquisition).view(Acquisition)
              samples.windows = [(r[:,0], r[:,1]) for r in acquisition]
              acquiring = False
            else:
              samples = np.concatenate(rows)
            routes[drive] = samples
          if not routes:
            del devices[device]
      summary['lag_ms'] = dict(delay_hist)
      hist = Counter()
      for group in split.values():
        for drives in group.values():
          for arr in drives.values():
            hist.update({int(k)*10:int(n) for k,n in zip(*np.unique(arr[:,0]//10, return_counts=True), strict=True)})
      summary.setdefault('samples_by_unit', {})[str(q)] = dict(sorted(hist.items()))
      trials: list[dict] = []
      alternatives, eligible = build(platform, q, split, final=complete, trials=trials)
      summary['units'][str(q)] = {"devices": {key:len(value) for key,value in split.items()},
                                     "population":population, "routes":route_counts, "excluded_routes":dict(exclusions),
                                     "multi_route": {k:sum(len(r)>1 for r in v.values()) for k,v in split.items()},
                                     "candidates": alternatives, "frozen": trials, "qualified": len(eligible)}
      if complete:
        summary["units"][str(q)]["comparison"] = compare_legacy(platform, q, alternatives, split['held'])
      if trusted:
        models.extend(eligible)
    summary["hashes_verified"] = trusted
    report[platform] = summary
    memo.parent.mkdir(parents=True, exist_ok=True)
    normalized = json.loads(json.dumps(summary, allow_nan=False))
    memo.with_suffix('.tmp').write_text(json.dumps({'sha256':digest(normalized), 'value':normalized}))
    memo.with_suffix('.tmp').replace(memo)
    print(platform, len(entries), len(seen), len(models), flush=True)

  changes = []
  if args.previous.is_file():
    previous = json.loads(args.previous.read_text())
    if digest(previous["models"]) != previous["sha256"]:
      raise ValueError("previous model integrity")
    for row in previous["models"]:
      peers = [m for m in models if m["platform"] == row["platform"] and m["quantum"] == row["quantum"]
               and m["wheel"][0] <= row["wheel"][0] and m["wheel"][-1] >= row["wheel"][-1]
               and max(abs(np.interp(x, m["wheel"], m["cluster"])-y) for x,y in zip(row["wheel"], row["cluster"], strict=True)) <= .5*row["quantum"]]
      if not peers or min(m['tuning_mae'] for m in peers) > row['tuning_mae']:
        changes.append(row["platform"])
  outputs = {"analysis":report, "coverage":coverage, "decision":{"complete":complete, "regression":changes}}
  selection = {"schema": 1, "revision": REVISION, "index": INDEX_SHA256, "models": models, "sha256":digest(models)}
  if complete and not changes:
    outputs['priors'] = seeds(report)
  if not args.research:
    outputs['defaults' if complete and not changes else 'preview'] = selection
  if (args.output/'defaults.json').exists() and 'defaults' not in outputs:
    raise FileExistsError("choose a fresh output directory, do not mix releases with previews")
  for name, value in outputs.items():
    dest = args.output / f'{name}.json'
    tmp = dest.with_suffix('.tmp')
    tmp.write_text(json.dumps(value, indent=2, allow_nan=False)+'\n')
    tmp.replace(dest)


if __name__ == '__main__':
  main()
