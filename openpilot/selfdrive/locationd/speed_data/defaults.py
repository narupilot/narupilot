"""Display-only public models. Training seeds never authorize a display."""
import hashlib
import json
from pathlib import Path

import numpy as np

from openpilot.selfdrive.locationd.speed_data import Curve, supported
from openpilot.selfdrive.locationd.speed_data.dataset import INDEX_SHA256, REVISION


def digest(value):
  return hashlib.sha256(json.dumps(value, sort_keys=True, allow_nan=False).encode()).hexdigest()


def passes(row, quantum):
  """Initial hypotheses must be within half a display step on average.

  The personal-model exact-code gate in Learner.assess remains independent.
  """
  if not isinstance(row, list) or len(row) != 4:
    return False
  n, hits, total, worst = row
  return (all(type(i) is int for i in row) and n >= 20 and n >= hits > .5*n
          and 0 <= worst <= 1 and total == n-hits and total*quantum < .5*quantum*n and worst == int(total > 0))


def comparable(result, wheel):
  if not all(isinstance(row, list) and len(row) == 4 and all(type(z) is int for z in row) for row in (result, wheel)):
    return False
  n, hits, total, worst = result
  count, correct, baseline, maximum = wheel
  return (n == count and n >= 20 and n >= hits >= 0 and n >= correct >= 0
          and n-hits <= total <= (n-hits)*worst and n-correct <= baseline <= (n-correct)*maximum
          and 0 <= worst <= maximum and worst <= total <= baseline and maximum <= baseline)


def evidence_ok(model, *, tuning_only=False):
  # Separate acquisition, tuning and final device groups. Each evaluation
  # device must identify on a different route before scoring the frozen table.
  q = model['quantum']
  curve = Curve(tuple(model['wheel']), tuple(model['cluster']))
  lo, hi = curve.wheel[0], curve.wheel[-1]
  if (curve.wheel != tuple(range(int(lo), int(hi)+1, 5)) or q not in (.32, 1., 1.609344) or lo % 10 or hi % 10 or hi-lo < 20 or
      model['training_devices'] < 3 or model['tuning_devices'] < 2 or (not tuning_only and model['held_devices'] < 2)):
    return False
  for cohort in (('tuning',) if tuning_only else ('tuning', 'held')):
    bands = model[cohort]
    if set(bands) != {str(c) for c in range(int(lo)+5, int(hi), 10)}:
      return False
    if not all(band_ok(rows, q, model[cohort+'_devices']) for rows in bands.values()):
      return False
  return True


def band_ok(rows, q, devices):
  if not 2 <= len(rows) <= devices:
    return False
  # Every contributing device must independently beat or tie the wheel.
  for entry in rows:
    if len(entry) != 3 or not passes(entry[0], q) or not comparable(entry[1], entry[2]):
      return False
  return True


DEFAULTS = Path(__file__).with_name('defaults.json')


def load_defaults(platform, quantum, path=DEFAULTS):
  if not supported(platform):
    return {}
  try:
    data = json.loads(path.read_text())
    if (data['schema'] != 1 or data['revision'] != REVISION or data['index'] != INDEX_SHA256
        or digest(data['models']) != data['sha256']):
      return {}
    result = {}
    for row in data['models']:
      if row['platform'] != platform or row['quantum'] != quantum:
        continue
      if not evidence_ok(row):
        return {}
      result[digest(row)] = Curve(tuple(row['wheel']), tuple(row['cluster']))
    return result
  except (OSError, TypeError, ValueError, KeyError, AttributeError, IndexError, OverflowError, RecursionError):
    return {}


def identify(models, x, y, quantum):
  # Compare hypotheses on common support. Never let a narrow table win
  # by hiding the samples where two variants are distinguishable.
  if not models:
    return None
  scores = []
  for key, curve in models.items():
    use = (x >= curve.wheel[0]) & (x < curve.wheel[-1])
    if use.sum() < 60 or np.ptp(x[use]) < 8:
      continue
    pred = np.interp(x[use], curve.wheel, curve.cluster)
    if np.mean(abs(pred-y[use])) >= .5*quantum:
      continue
    errors = abs(np.floor(pred/quantum+.5)-np.rint(y[use]/quantum))
    if passes([len(errors), int((errors == 0).sum()), int(errors.sum()), int(errors.max())], quantum):
      scores.append(key)
  if len(scores) != 1:
    return None
  winner = models[scores[0]]
  for key, other in models.items():
    if key == scores[0]:
      continue
    a, b = max(winner.wheel[0], other.wheel[0]), min(winner.wheel[-1], other.wheel[-1])
    if a >= b:
      continue
    use = (x >= a) & (x < b)
    if use.sum() < 60:
      return None
    def loss(curve, mask=use):
      return abs(np.interp(x[mask], curve.wheel, curve.cluster)-y[mask]).mean()
    if loss(other)-loss(winner) <= .15:
      return None
  return scores[0]
