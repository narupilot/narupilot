import hashlib
import json
from pathlib import Path

import numpy as np

from openpilot.selfdrive.locationd.speed_data.session import cache_path, drive_id, open_session


def train(learner):
  t = np.arange(0., 65., .1)
  wheel = 40 + 17*np.sin(t*.38)
  cluster = np.round(41 + 17*np.sin((t-.21)*.38))
  for timestamp, speed, raw in zip(t, wheel, cluster, strict=True):
    learner.observe(timestamp, speed, raw)


def test_identity_and_units(tmp_path):
  vin = 'XBCD0123456789101'
  assert cache_path(tmp_path, 'A', vin) == tmp_path / (hashlib.sha256(('A\0'+vin).encode()).hexdigest()+'.json')
  for invalid in ('', '0'*17, 'I'*17, 'XBCD012345678910Q', 'x'*17, 'XBCD0123456XXXXXX'):
    learner, path = open_session(tmp_path, 'A', invalid, 'fw', 1., 1)
    assert path is None and not learner.bins
  _, kph = open_session(tmp_path, 'A', vin, 'fw', 1., 1)
  _, mph = open_session(tmp_path, 'A', vin, 'fw', 1.609344, 1)
  _, other = open_session(tmp_path, 'A', 'XBCD0123456789102', 'fw', 1., 1)
  assert kph != mph and kph != other


def test_drive_identity_survives_process_restart(monkeypatch):
  monkeypatch.setattr(Path, 'read_text', lambda self: 'boot-a\n')
  assert drive_id(123) == drive_id(123) == 'boot-a:123'
  monkeypatch.setattr(Path, 'read_text', lambda self: 'boot-b\n')
  assert drive_id(123) == 'boot-b:123'

  def missing(self):
    raise OSError('unavailable')
  monkeypatch.setattr(Path, 'read_text', missing)
  assert drive_id(123) == '123'


def test_real_learning_round_trip_and_firmware_isolation(tmp_path, monkeypatch):
  monkeypatch.setattr('openpilot.selfdrive.locationd.speed_data.session.drive_id', lambda drive: f'boot:{drive}')
  vin = 'XBCD0123456789101'
  for drive in (1, 2):
    learner, path = open_session(tmp_path, 'HONDA_ACCORD', vin, 'fw-a', 1., drive)
    train(learner)
    assert learner.bins and learner.lags and learner.trips
    assert path is not None
    learner.save(path, 0, closing=True)
  restored, path = open_session(tmp_path, 'HONDA_ACCORD', vin, 'fw-a', 1., 3)
  assert restored.bins == learner.bins and restored.trips == ['boot:1', 'boot:2']
  assert restored.independent == learner.candidate and not restored.qualified
  same_drive, _ = open_session(tmp_path, 'HONDA_ACCORD', vin, 'fw-a', 1., 2)
  assert same_drive.independent is None
  changed_fw, _ = open_session(tmp_path, 'HONDA_ACCORD', vin, 'fw-b', 1., 3)
  assert not changed_fw.bins and not changed_fw.trips
  assert path is not None
  assert json.loads(path.read_text())


def test_anonymous_trip_and_signal_loss(tmp_path):
  from types import SimpleNamespace
  from openpilot.selfdrive.locationd.speedd import Observer
  learner, cache = open_session(tmp_path, 'HYUNDAI_IONIQ_5', '0'*17, 'fw', 1., 42)
  obs = Observer(learner, 1)
  state = SimpleNamespace()
  for i in range(120):
    t = i*.05
    obs.last = {160: (t, 0, 40.), 426: (t, 0, 43)}
    obs.update_display(state, t, True, False, i >= 60, 40.)
    assert not state.validated and not state.ready and not state.partial
    if i < 60:
      assert not state.active
  assert state.active and state.temporary and abs(state.clusterSpeed*3.6-43.) < .01
  assert cache is None and not list(tmp_path.iterdir())
  obs.update_display(state, 7., True, False, True, 40.)
  assert not state.active and not state.temporary and obs.trip.offset is None


def test_local_fit_does_not_turn_latency_or_bad_codes_into_offset():
  from openpilot.selfdrive.locationd.speed_data.temporary import TripCorrection
  model = TripCorrection(1.)
  for t in np.arange(0, 10, .05):
    model.observe(t, 40+6*np.sin(t), round(43+6*np.sin(t-.28)))
  assert model.offset is not None and abs(model.offset-3.) < .2 and abs(model.delay-.28) < .06
  assert model.display(10., 100., 103.) is None
  model.observe(10., 40., 255.)
  assert model.offset is None
