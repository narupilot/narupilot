"""Synthetic display-only evidence. No synthesized record enters product data."""
from collections import defaultdict
import hashlib
import json

import numpy as np

from openpilot.selfdrive.locationd.speed_data import Curve
from openpilot.selfdrive.locationd.speed_data.build_defaults import build, clusters
from openpilot.selfdrive.locationd.speed_data.dataset import INDEX_SHA256, REVISION
from openpilot.selfdrive.locationd.speed_data.defaults import digest, identify, load_defaults
from openpilot.selfdrive.locationd.speed_data.learner import Learner, compose

CAR = 'HYUNDAI_IONIQ_5'


def fixture():
  evidence = {str(c): [[[100, 95, 5, 1], [100, 100, 0, 0], [100, 96, 4, 1]] for _ in range(2)] for c in (15, 25, 35, 45)}
  return {'platform': CAR, 'quantum': 1., 'wheel': list(range(10, 51, 5)), 'cluster': list(range(12, 53, 5)),
          'training_devices': 3, 'tuning_devices': 2, 'held_devices': 2, 'tuning': evidence, 'held': evidence}


def test_evidence(tmp_path):
  path = tmp_path/'model'
  def write(model, corrupt=False):
    path.write_text(json.dumps({'schema': 1, 'revision': REVISION, 'index': INDEX_SHA256, 'models': [model], 'sha256': 'bad' if corrupt else digest([model])}))
  write(fixture())
  assert len(load_defaults(CAR, 1., path)) == 1
  assert not load_defaults(CAR, 1.609344, path)
  assert not load_defaults('unknown', 1., path)
  write(fixture(), True)
  assert not load_defaults(CAR, 1., path)
  for row in ([100, 94, 6, 1], [100, 98, 2, 2], [19, 19, 0, 0], [100, 95, 0, 0]):
    item = fixture()
    item['held']['15'][1][1] = row
    write(item)
    assert not load_defaults(CAR, 1., path)
  item = fixture()
  del item['held']['35']
  write(item)
  assert not load_defaults(CAR, 1., path)


def test_reidentification_and_firmware(tmp_path):
  a = Learner(CAR, "first", firmware="A")
  a.defaults = {str(i): Curve((10., 50.), (10.+i, 50.+i)) for i in (1, 3)}
  a.lags = [210, 220]
  x = np.linspace(15, 45, 300)
  for offset in (1, 3):
    y = np.floor(x+offset+.5)
    a.match_default(x, y)
    assert a.display(30, 30+offset) is None
    a.match_default(x, y)
    assert a.display(30, 30+offset) == 30+offset
    assert a.display(30, 255) is None
    assert a.display(51, 51+offset) is None
    assert a.display(30, 40) is None
  assert identify({'a': a.defaults['1'], 'b': a.defaults['1']}, x, y-2, 1.) is None
  a.bins = {25: [27., 40.]}
  path = tmp_path/'vin.json'
  a.save(path, 1., closing=True)
  restored = Learner(CAR, "next", firmware="A")
  restored.defaults = a.defaults
  restored.restore(path)
  assert restored.default_hint == "3" and restored.display(30, 33) is None
  restored.match_default(x, y)
  assert not restored.default_curve
  restored.match_default(x, y)
  assert restored.default_curve
  restored.interrupt()
  assert restored.display(30, 33) is None
  changed = Learner(CAR, "next", firmware="B")
  changed.restore(path)
  assert not changed.bins
  replaced = Learner(CAR, "next", firmware="A")
  replaced.defaults = {}
  replaced.restore(path)
  assert replaced.bins == a.bins and not replaced.default_hint
  data = json.loads(json.loads(path.read_text())[0])[:-2]
  data[0] = 4
  encoded = json.dumps(data)
  path.write_text(json.dumps([encoded, hashlib.sha256(encoded.encode()).hexdigest()]))
  changed.restore(path)
  assert changed.bins == a.bins and not changed.qualified and not changed.default_curve


def test_composition_and_fallback():
  base = Curve((10., 50.), (12., 52.))
  personal = Curve((15., 45.), (18., 48.))
  learner = Learner(CAR, 'test')
  learner.default_curve = base
  learner.default_base = compose([(10., 50., base)])
  learner.frozen = [personal]
  learner.approved = {25}
  learner.qualified = True
  learner.composite = compose([(20., 30., personal)], learner.default_base)
  assert learner.display(25., 28.) == 28.
  assert learner.display(35., 37.) == 37.
  axis = np.arange(0., 65., .01)
  output = [learner.display(x, round(x+2.5)) or x for x in axis]
  assert np.min(np.diff(output)) > 0 and np.max(np.diff(output)) < .04
  learner.suspend()
  assert learner.display(25., 27.) == 27.
  learner.interrupt()
  assert learner.display(25., 27.) is None


def test_device_split_and_no_route_leakage():
  x = np.tile(np.linspace(5., 65., 1500), 2)
  def samples(offset):
    return np.column_stack((x, np.floor(x+offset+.5), np.zeros_like(x)))
  data = {str(k): {'first': samples(k//3*2)} for k in range(9)}
  assert len(list(clusters(data, 1.))) == 3
  split = defaultdict(dict)
  split['train'] = {str(k): {'first': samples(0.)} for k in range(3)}
  for group in ('tuning', 'held'):
    split[group] = {str(k): {'first': samples(0.), 'other': samples(0.)} for k in range(2)}
  _, eligible = build(CAR, 1., split)
  assert len(eligible) == 1
  del split['held']['1']['other']
  assert not build(CAR, 1., split)[1]


def test_packaged_default_contract():
  from openpilot.selfdrive.locationd.speed_data.defaults import DEFAULTS
  from openpilot.selfdrive.locationd.speed_data import supported
  data = json.loads(DEFAULTS.read_text())
  assert data['schema'] == 1 and data['index'] == INDEX_SHA256 and data['revision'] == REVISION
  assert data['sha256'] == digest(data['models'])
  assert len({digest(row) for row in data['models']}) == len(data['models'])
  for row in data['models']:
    assert supported(row['platform'])
    assert digest(row) in load_defaults(row['platform'], row['quantum'])


def test_scoring_clock_unchanged():
  from openpilot.selfdrive.locationd.speed_data.build_defaults import aligned
  t = np.arange(0., 90., .02)
  wheel = 45+15*np.sin(t/3)
  other = np.round(45+15*np.sin((t-.42)/3))
  lags = [110, 100]
  output, updates = aligned([np.column_stack((t, wheel, other))], 1., lags, freeze=True)
  assert output and not updates and lags == [110, 100]
  assert sum(map(len, output)) < len(t)/4
