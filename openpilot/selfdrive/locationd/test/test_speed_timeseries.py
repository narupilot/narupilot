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


def test_slow_digit_changes_accumulate_without_relaxing_edges():
  from openpilot.selfdrive.locationd.speed_data.learner import Band, EDGES, SIZE
  b = Band()
  b.probe = np.zeros(SIZE)
  b.probe_bounds = (31., 36.)
  x = np.zeros(SIZE)
  for i in range(350):
    b.score(x, 0, i % 32 == 0, 0, 1., .05, 0)
  assert b.active is None and b.reason == EDGES
  b.score(x, 0, True, 0, 1., .05, 0)
  assert b.active is not None and b.proof.edges == 12
  # Equal performance with identical coverage cannot churn the incumbent.
  prior = b.active
  b.probe = np.ones(SIZE)
  for i in range(256):
    b.score(x, 0, i % 10 == 0, 0, 1., .05, 0)
  assert b.active is prior and b.wins == 1


def test_live_recheck_and_same_firmware_wrong_vehicle(tmp_path):
  from openpilot.selfdrive.locationd.speed_data.session import open_session, save_session
  fw = [(100, 0, '0102'), (200, 0, '0304')]
  platform = 'HYUNDAI_IONIQ_5'
  model, path = open_session(tmp_path, platform, '', fw, 1., 1)
  stream(model, 0, 2500)
  assert model.qualified and save_session(model, path, 50., closing=True)
  resumed, _ = open_session(tmp_path, platform, '', fw[::-1], 1., 2)
  assert resumed.bands[3].saved is not None and not resumed.qualified
  stream(resumed, 0, 80)
  assert not resumed.qualified
  stream(resumed, 80, 220)
  assert resumed.qualified and resumed.bands[3].resumed == 1
  other, _ = open_session(tmp_path, platform, '', fw, 1., 3)
  for i in range(250):
    wheel = 35+3*math.sin(i*.06)
    other.observe(i*.02, wheel, round(wheel+5), wheel+5)
    assert other.output is None
  assert other.bands[3].saved is None


def test_migrate_statistics_but_reject_invalid_proof():
  from openpilot.selfdrive.locationd.speed_data.learner import Band
  model = Learner('HYUNDAI_IONIQ_5', 'one')
  stream(model, 0, 2500)
  row = model.snapshot()['bands']['3']
  legacy = Band.load(row[:5])
  assert legacy.active is None and legacy.saved is None and legacy.count == row[0]
  row[-1]['approved'][2]['edges'] = 0
  with np.testing.assert_raises(ValueError):
    Band.load(row)


def test_creep_to_stop_and_background_diagnostics():
  from types import SimpleNamespace
  learner = Learner('HYUNDAI_IONIQ_5', 'one')
  obs = Observer(learner, 1)
  state = SimpleNamespace()
  for i, (wheel, raw) in enumerate(((3.1, 4), (2.9, 3), (.4, 1), (0., 0))):
    t = i*.05
    obs.last = {160: (t, 0, wheel), 426: (t, 0, raw)}
    state.rawCode = raw
    obs.update_display(state, t, True, False, True, wheel)
    obs.diagnostics(state, True, wheel)
    assert state.displayModel == 1 and state.clusterRequested and state.temporary
    if wheel <= .5:
      assert state.displayKph == state.clusterSpeed == 0.
  obs.update_display(state, 1., False, False, True, 0.)
  obs.diagnostics(state, True, 0.)
  assert state.displayModel == 0 and state.modelChange == 3 and state.temporaryKph == -1.


def test_speed_diagnostics_wire_round_trip():
  from openpilot.cereal import custom
  learner = Learner('HYUNDAI_IONIQ_5', 'one')
  stream(learner, 0, 2500)
  obs = Observer(learner, 1)
  state = custom.SpeedStateSP.new_message()
  state.observed = True
  state.rawCode = 37
  state.validated = True
  state.active = True
  obs.last = {160: (50., 0, 35.)}
  obs.diagnostics(state, True, 35.)
  with custom.SpeedStateSP.from_bytes(state.to_bytes()) as read:
    assert read.observedKph == 37. and read.wheelKph == 35.
    assert read.displayModel == 2 and read.approvedBands == 8 and read.clusterRequested
    assert read.trainingSamples > 2000 and read.speedBand == 3


def test_display_offset_step_and_direction_through_creep_boundary():
  for wheel, expected in ((2.9, .30), (3.1, .30), (9.9, .30), (10., .10), (40., .10)):
    assert math.isclose(Observer.limit(.05, wheel, wheel+1, 0., wheel, 0.), expected)
    assert -.05 < Observer.limit(.05, wheel, wheel-1, 0., wheel-.05, 0.) <= 0
