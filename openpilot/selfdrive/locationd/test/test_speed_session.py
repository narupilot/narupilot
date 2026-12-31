import hashlib
import json
from pathlib import Path
import subprocess
import sys
from unittest.mock import PropertyMock, patch

import numpy as np

from openpilot.selfdrive.locationd.speed_data.learner import Band
from openpilot.selfdrive.locationd.speed_data.session import anchors, cache_path, drive_id, open_session, save_session

VIN_A = 'XBCD0123456789101'
VIN_B = 'XBCD0123456789102'
FW = [(100, 0, '0102'), (200, 0, '0304'), (300, 1, '0506')]


def seed(learner, drive='first'):
  band = Band()
  band.count, band.low, band.high = 512, 30., 35.
  band.gram = np.eye(len(band.rhs))
  learner.bands[3] = band
  learner.trips = [drive]


def test_identity_and_units(tmp_path):
  assert cache_path(tmp_path, 'A', VIN_A) == tmp_path / (hashlib.sha256(('A\0'+VIN_A).encode()).hexdigest()+'.json')
  for invalid in ('', '0'*17, 'I'*17, 'XBCD012345678910Q', 'XBCD0123456XXXXXX'):
    assert cache_path(tmp_path, 'A', invalid) is None
  _, kph = open_session(tmp_path, 'A', VIN_A, FW, 1., 1)
  _, mph = open_session(tmp_path, 'A', VIN_A, FW, 1.609344, 1)
  _, other = open_session(tmp_path, 'A', VIN_B, FW, 1., 1)
  assert kph != mph and kph != other


def test_drive_identity_survives_process_restart(monkeypatch):
  monkeypatch.setattr(Path, 'read_text', lambda self: 'boot-a\n')
  assert drive_id(123) == drive_id(123) == 'boot-a:123'
  monkeypatch.setattr(Path, 'read_text', lambda self: 'boot-b\n')
  assert drive_id(123) == 'boot-b:123'


def test_anchors_are_order_independent_and_ignore_conflicts():
  assert anchors(FW) == anchors(list(reversed(FW)))
  assert not anchors(FW + [(100, 0, 'ffff')])
  assert not anchors('not a firmware list')


def test_provisional_subset_and_no_cross_vin_promotion(tmp_path):
  learner, path = open_session(tmp_path, 'A', '', FW, 1., 1)
  assert path is not None
  seed(learner)
  assert save_session(learner, path, 0., closing=True)
  restored, same = open_session(tmp_path, 'A', '0'*17, list(reversed(FW[:2])), 1., 2)
  assert same == path and restored.trips == ['first'] and not restored.qualified
  _, conflict = open_session(tmp_path, 'A', '', [(100, 0, 'ffff'), *FW[1:]], 1., 2)
  assert conflict != path
  promoted, vin_path = open_session(tmp_path, 'A', VIN_A, FW, 1., 3)
  assert vin_path is not None
  assert promoted.trips == ['first'] and not promoted.qualified
  assert save_session(promoted, vin_path, 0., closing=True)
  assert path.exists() and vin_path.with_suffix('.pending').exists() and not vin_path.exists()
  second, _ = open_session(tmp_path, 'A', VIN_B, FW, 1., 4)
  assert not second.trips
  pending, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 5)
  assert pending.trips == ['first'] and not pending.qualified
  with patch.object(type(pending), 'qualified', new_callable=PropertyMock, return_value=True):
    assert save_session(pending, vin_path, 0., closing=True)
  assert vin_path.exists() and path.exists()
  restored_vin, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 6)
  assert restored_vin.trips == ['first'] and not restored_vin.qualified


def test_ambiguous_ecu_and_platform_quarantine(tmp_path):
  learner, path = open_session(tmp_path, 'A', '', FW[:2], 1., 1)
  assert path is not None
  seed(learner)
  assert save_session(learner, path, 0., closing=True)
  _, other_path = open_session(tmp_path, 'A', '', FW, 1., 2)
  assert other_path == path
  # A second independent record with overlapping anchors makes the match ambiguous.
  other_path = tmp_path / (path.name.replace(path.stem[-32:], 'a'*32))
  record = json.loads(path.read_text())
  record['record']['name'] = other_path.name
  from openpilot.selfdrive.locationd.speed_data.session import digest
  record['sha256'] = digest(record['record'])
  other_path.write_text(json.dumps(record))
  ambiguous, _ = open_session(tmp_path, 'A', '', FW, 1., 3)
  vin, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 3)
  assert not ambiguous.trips and not vin.trips
  weak, weak_path = open_session(tmp_path, 'B', '', [], 1., 1)
  seed(weak)
  assert save_session(weak, weak_path, 0., closing=True)
  resumed, _ = open_session(tmp_path, 'B', '', [], 1., 2)
  assert resumed.trips == ['first'] and not resumed.qualified
  strong, _ = open_session(tmp_path, 'B', VIN_A, [], 1., 3)
  assert not strong.trips


def test_backup_corruption_recovery_and_privacy(tmp_path):
  learner, path = open_session(tmp_path, 'A', VIN_A, FW, 1., 1)
  assert path is not None
  assert (learner.restore_status, learner.save_status, learner.identity_scope) == ('new', 'idle', 'vin')
  seed(learner)
  assert save_session(learner, path, 0., closing=True)
  assert learner.save_status == 'saved'
  learner.trips.append('second')
  assert not save_session(learner, path, 10.)
  assert save_session(learner, path, 301.)
  text = path.read_text()
  assert VIN_A not in text and '0102' not in text and '0304' not in text
  path.write_text('truncated')
  recovered, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 2)
  assert recovered.trips == ['first'] and not recovered.qualified and recovered.restore_status == 'backup'
  path.with_suffix('.bak').unlink()
  invalid, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 3)
  assert invalid.restore_status == 'invalid' and not invalid.trips


def test_save_failure_is_reported_without_losing_previous_record(tmp_path, monkeypatch):
  learner, path = open_session(tmp_path, 'A', VIN_A, FW, 1., 1)
  assert path is not None
  seed(learner)
  assert save_session(learner, path, 0., closing=True)
  def fail_replace(*args):
    raise OSError('storage unavailable')
  monkeypatch.setattr('openpilot.selfdrive.locationd.speed_data.session.os.replace', fail_replace)
  assert not save_session(learner, path, 1., closing=True)
  assert learner.save_status == 'failed'
  restored, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 2)
  assert restored.restore_status == 'restored' and restored.trips == ['first']


def test_invalid_model_payload_uses_valid_backup(tmp_path):
  from openpilot.selfdrive.locationd.speed_data.session import digest
  for platform, firmware in [('ecu', FW), ('platform', [])]:
    learner, path = open_session(tmp_path, platform, '', firmware, 1., 1)
    assert path is not None
    seed(learner)
    assert save_session(learner, path, 0., closing=True)
    assert save_session(learner, path, 1., closing=True)
    envelope = json.loads(path.read_text())
    envelope['record']['data']['bands'] = {'3': ['invalid']}
    envelope['sha256'] = digest(envelope['record'])
    path.write_text(json.dumps(envelope))
    restored, restored_path = open_session(tmp_path, platform, '', firmware, 1., 2)
    assert restored_path == path and restored.restore_status == 'backup' and restored.trips == ['first']


def test_interrupted_replace_recovers_ecu_and_pending(tmp_path):
  learner, path = open_session(tmp_path, 'A', '', FW, 1., 1)
  assert path is not None
  seed(learner)
  assert save_session(learner, path, 0., closing=True)
  path.replace(path.with_suffix('.bak'))
  resumed, recovered_path = open_session(tmp_path, 'A', '', FW, 1., 2)
  assert recovered_path == path and resumed.trips == ['first']
  pending, vin_path = open_session(tmp_path, 'A', VIN_A, FW, 1., 3)
  assert vin_path is not None
  assert save_session(pending, vin_path, 0., closing=True)
  assert save_session(pending, vin_path, 1., closing=True)
  vin_path.with_suffix('.pending').replace(vin_path.with_suffix('.pending-bak'))
  restored, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 4)
  assert restored.trips == ['first'] and not restored.qualified


def test_subprocess_restores_quarantined_snapshot(tmp_path):
  program = """
import sys
from pathlib import Path
from openpilot.selfdrive.locationd.speed_data.session import open_session, save_session
from openpilot.selfdrive.locationd.test.test_speed_session import seed, FW
learner, path = open_session(Path(sys.argv[1]), 'A', '', FW, 1., int(sys.argv[2]))
print(len(learner.trips), int(learner.qualified))
if sys.argv[2] == '1':
  seed(learner)
  assert save_session(learner, path, 0., closing=True)
"""
  def run(drive):
    return subprocess.check_output([sys.executable, '-c', program, str(tmp_path), str(drive)], text=True).strip()
  assert run(1) == '0 0'
  assert run(2) == '1 0'


def test_local_fit_does_not_turn_latency_or_bad_codes_into_offset():
  from openpilot.selfdrive.locationd.speed_data.temporary import TripCorrection
  model = TripCorrection(1.)
  for t in np.arange(0, 10, .05):
    model.observe(t, 40+6*np.sin(t), round(43+6*np.sin(t-.28)))
  assert model.offset is not None and abs(model.offset-3.) < .2 and abs(model.delay-.28) < .06
  assert model.display(10., 100., 103.) is None
  model.observe(10., 40., 255.)
  assert model.offset is None


def test_anonymous_trip_and_signal_loss(tmp_path):
  from types import SimpleNamespace
  from openpilot.selfdrive.locationd.speedd import Observer
  learner, cache = open_session(tmp_path, 'HYUNDAI_IONIQ_5', '0'*17, [], 1., 42)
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
  assert cache is not None and not list(tmp_path.iterdir())
  obs.update_display(state, 7., True, False, True, 40.)
  assert not state.active and not state.temporary and obs.trip.offset is None


def test_trip_transition_preserves_direction_and_rejects_conflicting_codes(tmp_path):
  from types import SimpleNamespace
  from openpilot.selfdrive.locationd.speedd import Observer
  learner, _ = open_session(tmp_path, 'HYUNDAI_IONIQ_5', '', [], 1., 42)
  obs = Observer(learner, 1)
  state = SimpleNamespace()
  shown = []
  for i in range(200):
    t = i*.05
    wheel = 40+i*.025
    obs.last = {160: (t, 0, wheel), 426: (t, 0, round(wheel+3))}
    obs.update_display(state, t, True, False, True, wheel)
    shown.append(state.clusterSpeed*3.6 if state.active else wheel+state.returnOffset*3.6)
  assert state.temporary and min(np.diff(shown)) >= 0 and max(np.diff(shown)) < .13
  obs.last = {160: (10., 0, 45.), 426: (10., 0, 255)}
  obs.update_display(state, 10., True, False, True, 45.)
  assert not state.active and not state.returnOffset


def test_unidentified_drives_resume_after_first_snapshot_claimed(tmp_path):
  first, path = open_session(tmp_path, 'A', '', FW, 1., 1)
  seed(first)
  assert save_session(first, path, 0., closing=True)
  promoted, _ = open_session(tmp_path, 'A', VIN_A, FW, 1., 2)
  assert promoted.trips == ['first']
  fresh, new_path = open_session(tmp_path, 'A', '', FW, 1., 3)
  assert path != new_path and not fresh.trips
  seed(fresh, 'later')
  assert save_session(fresh, new_path, 0., closing=True)
  restored, again = open_session(tmp_path, 'A', '', FW[::-1], 1., 4)
  assert again == new_path and restored.trips == ['later'] and not restored.qualified
