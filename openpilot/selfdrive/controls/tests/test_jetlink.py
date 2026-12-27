"""Narupilot's Jetlink seam. No USB, vehicle, host or writes to live parameters."""
import os
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace as NS
from unittest.mock import Mock, patch

from jetlink.openpilot import joining, testing
from jetlink.openpilot.events import SwapEvents
from openpilot import jetlink_adapter as port


def control_bus():
  sm = testing.FakeSubMaster(carState=NS(), carControl=NS(enabled=False, latActive=False, longActive=False),
                             selfdriveState=NS(enabled=False, active=False), selfdriveStateSP=NS(mads=NS(enabled=False, active=False)))
  op = port.adapter()
  op._sm = sm
  return op, sm


class TestJetlink(unittest.TestCase):
  def test_port(self):
    self.assertEqual(testing.check_adapter(port, heavy=('openpilot.common.params', 'openpilot.common.swaglog', 'openpilot.cereal')), [])
    root = Path(port.__file__).parent
    for path in ('selfdrive/modeld/modeld.py', 'sunnypilot/modeld_v2/modeld.py'):
      self.assertEqual(testing.check_seam(root / path), [])
    self.assertEqual(testing.check_fallback(port._NoJetlink('missing'), link_on=port.link_on), [])

  def test_disabled_and_invalid_never_bind(self):
    with tempfile.TemporaryDirectory() as root, patch.dict(os.environ, PARAMS_ROOT=root, OPENPILOT_PREFIX='test'):
      setting = Path(root) / 'test' / 'JetlinkLink'
      setting.parent.mkdir()
      with patch.object(port, 'adapter', side_effect=AssertionError) as factory:
        port.hooks.cache_clear()
        self.addCleanup(port.hooks.cache_clear)
        for value in (b'0', b'3', b'-1', b'', b'\xff'):
          setting.write_bytes(value)
          self.assertFalse(port.should_run(True, None, None))
          self.assertFalse(port.hooks().prepare(False))
        factory.assert_not_called()
        for value in ('1', '2'):
          setting.write_text(value)
          self.assertTrue(port.link_on())
          self.assertFalse(port.hooks().prepare(True))  # native hardware owns the port

  def test_control_unknown_or_paused_blocks_join(self):
    op, sm = control_bus()
    self.assertFalse(op.in_control())
    for state in (sm.alive, sm.valid):
      for service in op.IN_CONTROL_SERVICES:
        state[service] = False
        self.assertTrue(op.in_control())
        state[service] = True
    for obj, field in ((sm['carControl'], 'latActive'), (sm['carControl'], 'longActive'),
                       (sm['selfdriveState'], 'enabled'), (sm['selfdriveStateSP'].mads, 'enabled'), (sm['selfdriveStateSP'].mads, 'active')):
      setattr(obj, field, True)
      self.assertTrue(op.in_control())
      setattr(obj, field, False)
    self.assertEqual(set(sm.timeouts), {0})

  def test_replay_join_and_handback(self):
    # Deterministic SIL. Only the I/O threads and the inference endpoints are doubles.
    for failure in ('disconnect', 'timeout', 'lag', 'drops'):
      op, sm = control_bus()
      local = Mock(chestnut=False, lat_delay=0.)
      local.run.return_value = 'local'
      host = Mock(chestnut=True, lat_delay=0., behind=None, held=False)
      host.run.return_value = 'host'
      reset = Mock()
      with patch.object(joining.threading.Thread, 'start'):
        model = joining.JoiningModelState(local, Mock(), Mock(return_value=host), reset_small=reset,
                                           progress=Mock(), log=testing.RecordingLog(), in_control=op.in_control)
      model._joined = (Mock(), Mock())
      sm['selfdriveStateSP'].mads.enabled = True
      for _ in range(joining.SMALL_WARMUP_FRAMES + 1):
        self.assertEqual(model.run({}, {}, {}), 'local')
      sm['selfdriveStateSP'].mads.enabled = False
      self.assertEqual(model.run({}, {}, {}), 'host')
      sm['carControl'].latActive = True
      if failure == 'lag':
        host.behind = 'slow'
        self.assertEqual(model.run({}, {}, {}), 'host')
      elif failure == 'drops':
        model.frame_drop_ratio = 1.
      else:
        host.run.side_effect = TimeoutError if failure == 'timeout' else ConnectionError
      self.assertEqual(model.run({}, {}, {}), 'local')
      reset.assert_called_once()
      self.assertFalse(model.chestnut)

  def test_switch_and_warning(self):
    events = SwapEvents(.01)
    self.assertTrue(events.update(True, False, True, 'ready').offer)
    self.assertTrue(events.update(True, True, False, 'running').no_entry)
    self.assertTrue(events.update(True, False, True, 'joining').link_lost)

  def test_v2_requires_matching_frame_contract(self):
    model = NS(vision_input_names=['img', 'big_img'], constants=NS(DESIRE_LEN=8, MODEL_FREQ=20), desire_key='desire_pulse')
    self.assertTrue(port.compatible_bundle(model))
    model.vision_input_names = ['img']
    self.assertFalse(port.compatible_bundle(model))
