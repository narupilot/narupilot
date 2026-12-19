import json
from types import SimpleNamespace

import numpy as np
import unittest
import tempfile
from pathlib import Path
from openpilot.common.parameterized import parameterized

from openpilot.cereal import messaging
from openpilot.selfdrive.locationd.speed_data import Curve, supported
from openpilot.selfdrive.locationd.speed_data.learner import Learner
from openpilot.selfdrive.locationd.speedd import Observer, cache_path, decode, eligible


def segment(learner, offset=1., lag=.21, dt=.1, duration=240., noise=0., hysteresis=0.):
  t = np.arange(0., duration, dt)
  w = 40+17*np.sin(t*.38)
  rng = np.random.default_rng(92)
  y = np.round(offset+40+17*np.sin((t-lag)*.38)+rng.normal(0., noise, len(t))+hysteresis*np.sign(np.gradient(w)))
  for tt, xx, yy in zip(t, w, y, strict=True):
    learner.observe(tt, xx, yy)


class TestSpeedLearning(unittest.TestCase):
  def setUp(self):
    directory = tempfile.TemporaryDirectory()
    self.addCleanup(directory.cleanup)
    self.root = Path(directory.name)

  def test_curve_and_no_extrapolation(self):
    curve = Curve((0., 20., 50.), (0., 22., 53.))
    for x in np.arange(0, 50.01, .05):
      mapped = curve.forward(x)
      assert mapped is not None
      inverse = curve.inverse(mapped)
      assert inverse is not None and abs(inverse - x) < 1e-8
    for x in (-1, 100, np.nan, np.inf):
      assert curve.forward(x) is None
      assert curve.inverse(x) is None
    for axis in [(0., 0.), (0., np.nan), (55., 22.), (0., 80.)]:
      with self.assertRaises(ValueError):
        Curve((0., 20.), axis)

  def test_multiple_priors_and_local_fallback(self):
    x = np.linspace(25, 55, 300)
    choices = []
    for offset in (0., 3., 6.):
      learner = Learner("HYUNDAI_IONIQ_5", "trip")
      learner.choose_prior(x, np.round(x+offset))
      choices.append(learner.seed)
      assert learner.display(40., 40.+offset) is None
    assert len(set(choices)) == 3 and choices[2] == "local"
    assert not supported("unrecognized")


  @parameterized.expand([("HONDA_ACCORD", .21, .1), ("HONDA_ACCORD", .34, .05), ("HONDA_ACCORD", .12, .11),
                         ("HYUNDAI_IONIQ_5", .21, .1), ("KIA_EV6", .21, .1), ("GENESIS_GV60_EV_1ST_GEN", .21, .1)])
  def test_three_trip_validation_and_drift(self, platform, lag, dt):
    tmp_path = self.root
    path = tmp_path / 'model'
    for trip in range(3):
      learner = Learner(platform, str(trip))
      learner.restore(path)
      assert learner.display(40, 41) is None
      segment(learner, lag=lag, dt=dt, noise=.005)
      assert abs(np.median(learner.lags)/1000-lag) < .045
      assert learner.coverage < 1
      learner.save(path, 250)
      if trip < 2:
        assert not learner.qualified and learner.previous is None
    assert learner.qualified and learner.count >= 300
    shown = learner.display(40, 41)
    assert shown is not None and abs(shown-41.) <= .1
    assert learner.display(75, 76) is None and learner.display(40, 37) is None
    restored = Learner(platform, "2")
    restored.restore(path)
    assert restored.previous == learner.previous and restored.independent is None and not restored.qualified
    segment(learner, offset=5, lag=lag, dt=dt, duration=80)
    assert learner.shifted and not learner.qualified and learner.display(40, 45) is None

  def test_no_approval_for_insufficient_or_inconsistent_data(self):
    tmp_path = self.root
    for trip in range(4):
      learner = Learner("HONDA_ACCORD", str(trip))
      learner.restore(tmp_path/'model')
      segment(learner, noise=.1, hysteresis=.7)
      learner.save(tmp_path/'model', 360)
      assert not learner.qualified
    for invalid in (0., 2., 151., np.nan, np.inf):
      learner.observe(0., 30., 30)
      learner.observe(.1, invalid, 30)
      assert not learner.window

  def test_atomic_cache_and_fallback(self):
    tmp_path = self.root
    assert not cache_path(tmp_path, "A", "0"*17)
    path = cache_path(tmp_path, "A", "XBCD0123456789101")
    assert path != cache_path(tmp_path, "A", "XBCD0123456789102")
    assert path != cache_path(tmp_path, "B", "XBCD0123456789101")
    assert path
    learner = Learner("A", "first")
    segment(learner)
    learner.save(path, 0)
    before = path.read_bytes()
    learner.trips.append("next")
    learner.save(path, 10)
    assert path.read_bytes() == before
    learner.save(path, 305)
    path.write_text("corrupt")
    for platform, quantum in [("A", 1.609344), ("B", 1.)]:
      other = Learner(platform, "third", quantum=quantum)
      other.restore(path)
      assert not other.bins
    restored = Learner("A", "third")
    restored.restore(path)
    assert restored.trips == ["first"]
    assert json.loads(before)[0]
    assert restored.candidate == learner.candidate

  def test_input_guards(self):
    cs = SimpleNamespace(canValid=True, gearShifter="drive", standstill=False, espActive=False, brakePressed=False, aEgo=.5)
    assert eligible(cs)
    for field, val in {"canValid": False, "gearShifter": "reverse", "standstill": True, "espActive": True, "brakePressed": True, "aEgo": 4.}.items():
      assert not eligible(SimpleNamespace(**(vars(cs) | {field: val})))
    assert decode(160, bytes(24)) is None and decode(426, bytes(16)) is None
    obs = Observer(Learner('HYUNDAI_IONIQ_5', 'drive'), 1)
    obs.last = {160: (1., 10, 30.), 426: (1., 10, 32.)}
    assert obs.sample(1.01, True, True) == (32, None)
    assert obs.sample(1.21, True, True) == (None, None)
    obs.receive(SimpleNamespace(valid=False))
    assert not obs.last

  def test_status_serialization(self):
    event = messaging.new_message("speedStateSP", valid=True)
    event.speedStateSP.platform = "HONDA_ACCORD"
    assert event.which() == "speedStateSP" and not event.speedStateSP.active
    assert event.to_bytes()

  def test_restart_does_not_extend_partial_evidence(self):
    tmp_path = self.root
    path = tmp_path/'car.json'
    for trip in range(3):
      learner = Learner('HONDA_ACCORD', str(trip))
      learner.restore(path)
      segment(learner)
      learner.save(path, 1)
    assert learner.qualified
    copied = tmp_path/'other.json'
    copied.write_bytes(path.read_bytes())
    other = Learner('HONDA_ACCORD', '4')
    other.restore(copied)
    assert not other.bins and not other.previous
    other.restore(path)
    for i in range(900):
      other.observe(i*.1, 40., 41.)
    assert other.previous and not other.qualified
    assert other.display(40., 41.) is None
    segment(other)
    assert other.qualified
    other.interrupt()
    assert other.display(40., 41.) is None

  def test_honda_cadence_and_counter(self):
    from opendbc.car.honda.hondacan import honda_checksum
    def frame(addr, packed):
      payload = bytearray(packed.to_bytes(8, 'big'))
      payload[-1] |= honda_checksum(addr, None, payload)
      return SimpleNamespace(src=1, address=addr, dat=bytes(payload))

    learner = Learner('HONDA_ACCORD', 'drive')
    obs = Observer(learner, 1)
    wheel = frame(464, sum(4000 << shift for shift in (49, 34, 19, 4)))
    for i in range(100):
      frames = [wheel]
      if not i % 5:
        frames.append(frame(777, (41 << 32) | ((i//5)%4 << 4)))
      obs.receive(SimpleNamespace(valid=True, logMonoTime=i*20000000, can=frames))
      assert obs.sample(i*.02+.001, True, True) == (41, None)
    assert len(learner.window) == 20 and learner.window[-1][1:] == (40., 41.)
    obs.receive(SimpleNamespace(valid=True, logMonoTime=2000000000, can=[frame(777, (41 << 32) | (3 << 4))]))
    assert not obs.last and not learner.window


def test_quantized_curve_keeps_the_validation_grid_and_cache(tmp_path):
  learner = Learner("test", "first")
  keys = [5, 15, 25, 35, 45]
  learner.bins = {k: [k+min(k*.12, 2.4), 20.] for k in keys}
  wheel = np.linspace(5, 45, 300)
  raw = np.floor(wheel+np.minimum(.12*wheel, 2.4)+.5)
  coarse = learner.refine(keys, wheel, raw, np.ones_like(wheel))
  assert coarse.wheel == tuple(keys)
  learner.lags = [150, 160, 150]
  refined = learner.refine(keys, wheel, raw, np.ones_like(wheel))
  assert refined.wheel[::2] == tuple(keys)
  # Test at new speeds between the original samples.
  held = np.linspace(5.02, 44.98, 400)
  target = np.floor(held+np.minimum(.12*held, 2.4)+.5)

  def misses(model):
    return np.sum(np.floor(np.interp(held, model.wheel, model.cluster)+.5) != target)

  assert misses(refined) < misses(coarse)
  learner.candidate = refined
  learner.trips = ["first", "second"]
  path = tmp_path/"curve"
  learner.save(path, 0)
  restored = Learner("test", "third")
  restored.restore(path)
  assert restored.independent == refined and not restored.qualified
  assert restored.validated_bins == {} and restored.display(20., 22.) is None
  assert refined.forward(4.99) is None and refined.forward(45.01) is None
  learner.bins = {k: [k+1., 20.] for k in keys}
  assert learner.refine(keys, wheel, raw, np.ones_like(wheel)).wheel == tuple(keys)


def test_unsigned_speed_domain_and_invalid_cluster_code(tmp_path):
  path = tmp_path/"upper"
  t = np.arange(0., 240., .1)
  for trip in range(3):
    learner = Learner("HYUNDAI_IONIQ_5", str(trip))
    learner.restore(path)
    assert not learner.qualified
    for tt, w in zip(t, np.minimum(255., 230+26*np.sin(t*.21)), strict=True):
      learner.observe(tt, w, round(w-1))
    learner.save(path, 250.)
  assert learner.qualified and learner.validated_bins[255] >= 20
  shown = learner.display(255., 254.)
  assert shown is not None and round(shown) == 254
  assert learner.display(255., 255.) is None and learner.display(255.01, 254.) is None
  learner.observe(240., 254., 255.)
  assert not learner.window and not learner.qualified
  learner.observe(241., 255.01, 254.)
  assert not learner.window
  learner.observe(242., 255., 254.)
  assert len(learner.window) == 1
  other = Learner("VOLKSWAGEN_GOLF_MK7", "first", quantum=.32)
  other.observe(1., 254., 796*.32)
  assert len(other.window) == 1


def test_learning_is_independent_of_selection_and_auto_applies(tmp_path):
  cache = tmp_path/"profile.json"
  for trip in range(3):
    learner = Learner("HYUNDAI_IONIQ_5", str(trip))
    learner.restore(cache)
    observer = Observer(learner, 1)
    state = SimpleNamespace()
    first = None
    for t in np.arange(0., 240., .1):
      wheel = 40+17*np.sin(t*.38)
      raw = round(41+17*np.sin((t-.21)*.38))
      observer.last = {160: (t, 0, wheel), 426: (t, 0, raw)}
      observer.wheels.append((t, wheel))
      observer.update_display(state, t, True, True, trip == 2)
      if state.active and first is None:
        first = t
      if not state.active:
        assert state.clusterSpeed == 0.
    assert learner.candidate is not None
    if trip < 2:
      assert first is None
    else:
      assert first is not None and first >= 30.
      observer.last = {160: (240., 0, 40.), 426: (240., 0, 41)}
      observer.update_display(state, 240., True, True, False)
      assert state.validated and not state.active
      observer.update_display(state, 240., True, True, True)
      assert state.active and abs(state.clusterSpeed*3.6-41.) < .1
      observer.update_display(state, 240., True, False, True)
      assert not state.active and not state.validated
      observer.update_display(state, 241., True, True, True)
      assert not state.observed and not state.active
    learner.save(cache, 250.)
