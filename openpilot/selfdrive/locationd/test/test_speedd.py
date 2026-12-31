from types import SimpleNamespace
import unittest

import numpy as np

from openpilot.cereal import messaging
from openpilot.selfdrive.locationd.speed_data import Curve
from openpilot.selfdrive.locationd.speed_data.learner import Learner
from openpilot.selfdrive.locationd.speedd import Observer, decode, eligible


class TestSpeedLearning(unittest.TestCase):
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
