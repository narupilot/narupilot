from copy import deepcopy
import math

import numpy as np

from openpilot.selfdrive.locationd.speed_data.learner import Learner, TIMES
from openpilot.selfdrive.locationd.speedd import Observer


def stream(model, start, end):
  for i in range(start, end):
    speed = 35+3*math.sin(i*.06)
    model.observe(i*.02, speed, round(speed+2), speed)


def test_forward_validation_restart_and_drift():
  learner = Learner('HYUNDAI_IONIQ_5', 'one')
  stream(learner, 0, 310)
  assert not learner.qualified
  assert len(TIMES) == 41 and TIMES[-1] == .8
  a, b = deepcopy(learner), deepcopy(learner)
  a.observe(6.2, 35., 37., 35.)
  b.observe(6.2, 35., 38., 35.)
  assert a.prediction is not None and a.prediction == b.prediction
  stream(learner, 310, 2500)
  assert learner.qualified
  restored = Learner(learner.platform, 'two')
  restored.restore_data(learner.snapshot())
  assert not restored.qualified and restored.trips == ['one']
  stream(restored, 2500, 4000)
  assert restored.qualified and restored.trips == ['one', 'two']
  restored.observe(80., 35., 40., 40.)
  assert restored.shifted and restored.output is None and not restored.qualified


def test_no_stationary_approval_or_cross_band_taper():
  model = Learner('HYUNDAI_IONIQ_5', 'one')
  for i in range(1200):
    model.observe(i*.02, 39., 42., 42.)
  assert not model.qualified
  obs = Observer(model, 1)
  outputs = [obs.transition(i*.05, x, x+3 if x < 40 else x+2) for i, x in enumerate(np.arange(39., 41., .05))]
  assert min(np.diff(outputs)) > 0 and max(np.diff(outputs)) < .16
  assert min(outputs) >= 42.
