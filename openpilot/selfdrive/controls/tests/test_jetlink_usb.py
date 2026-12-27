"""Exercise the real manager boundary with temporary configfs and no physical USB."""
import fcntl
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from openpilot.jetlink_adapter import UsbLease
from openpilot.system.manager import process


class TestJetlinkUsb(unittest.TestCase):
  def setUp(self):
    root = Path(self.enterContext(tempfile.TemporaryDirectory()))
    self.adb, self.udc = root / 'g1/UDC', root / 'jetlink/UDC'
    for file in (self.adb, self.udc):
      file.parent.mkdir()
      file.write_text('')
    self.values: dict[str, int | bool] = {'AdbEnabled': True, 'JetlinkLink': 1, 'IsOffroad': True, 'SshEnabled': True}
    self.params = Mock()
    self.params.get.side_effect = self.values.get
    self.params.get_bool.side_effect = self.values.get
    self.params.put.side_effect = self.params.put_bool.side_effect = lambda k, v, block: self.values.update({k: v})
    self.params.remove.side_effect = self.values.pop
    self.gadget = Mock(GADGET_PATH=self.udc.parent, OWNER_LOCK=root / 'owner.lock')
    self.gadget.link_configured.return_value = self.gadget.owner_alive.return_value = True
    self.gadget.bound_udc.side_effect = lambda: self.udc.read_text().strip()
    self.lease = UsbLease(self.params, self.gadget)
    self.child = Mock(pid=42, exitcode=None)

  def test_handoff_waits_for_agnos_and_restores_both_preferences(self):
    for enabled in (True, False):
      self.values['AdbEnabled'] = enabled
      self.adb.write_text('controller')
      self.assertFalse(self.lease.ready(None, 1, 1, False))
      self.assertFalse(self.values['AdbEnabled'])
      self.adb.write_text('')
      self.assertTrue(self.lease.ready(None, 2, 1, False))
      self.values['AdbEnabled'] = True  # concurrent external write
      self.assertTrue(self.lease.ready(self.child, 3, 2, False))
      self.assertFalse(self.values['AdbEnabled'])
      self.udc.write_text('controller')
      self.lease.restore()
      self.lease.restore()
      self.assertFalse(self.udc.read_text().strip())
      self.assertEqual(self.values['AdbEnabled'], enabled)
      self.assertNotIn(UsbLease.KEY, self.values)
      self.assertTrue(self.values['SshEnabled'])

  def test_watcher_timeout_and_no_overwrite_on_restart(self):
    self.adb.write_text('controller')
    for now in (0, 11):
      self.assertFalse(self.lease.ready(None, now, 1, False))
    self.assertTrue(self.lease.failed)
    fresh = UsbLease(self.params, self.gadget)
    self.assertFalse(fresh.ready(None, 12, 1, False))
    self.assertTrue(self.values['AdbEnabled'])
    self.assertNotIn(UsbLease.KEY, self.values)

  def test_live_owner_blocks_cleanup_until_lock_released(self):
    self.lease.ready(None, 0, 2, False)
    self.udc.write_text('controller')
    with self.gadget.OWNER_LOCK.open('a') as owner:
      fcntl.flock(owner, fcntl.LOCK_EX)
      with self.assertRaises(BlockingIOError):
        self.lease.restore()
      self.assertFalse(self.values['AdbEnabled'])
      self.assertEqual(self.udc.read_text(), 'controller')
    self.lease.restore()
    self.assertTrue(self.values['AdbEnabled'])

  def test_ios_network_needs_no_peer_and_never_selects_inference(self):
    self.assertTrue(self.lease.ready(None, 0, 2, False))
    self.gadget.built_for_ios.return_value = True
    self.udc.write_text('controller')
    self.gadget.owner_status.return_value = {'pid': 42, 'net': 'ok 192.168.60.1 usb0', 'peer': None, 'present': False}
    self.assertTrue(self.lease.ready(self.child, 91, 2, False))
    self.assertEqual(set(self.values), {'JetlinkLink', 'AdbEnabled', 'IsOffroad', 'SshEnabled', UsbLease.KEY})
    self.assertTrue(self.values['SshEnabled'])

  def test_missing_ncm_setup_does_not_pass_as_ready_or_interrupt_onroad(self):
    self.assertTrue(self.lease.ready(None, 0, 2, False))
    self.gadget.built_for_ios.return_value = True
    self.gadget.owner_status.return_value = {'pid': 42, 'net': None}
    self.udc.write_text('controller')
    self.assertTrue(self.lease.ready(self.child, 91, 2, True))
    self.assertFalse(self.lease.ready(self.child, 92, 2, False))
    self.assertTrue(self.lease.failed)

  def test_manager_recovers_kill_and_initialization_failure(self):
    for failure in ('kill', 'init', 'net', 'stop'):
      with self.subTest(failure=failure), patch.object(process.os.path, 'isfile', return_value=True), \
           patch.object(process.PythonProcess, 'start'), patch.object(process, 'cloudlog'):
        owner = process.JetlinkProcess('jetlinkd', 'openpilot.jetlink_adapter', Mock())
        owner.lease = UsbLease(self.params, self.gadget)
        self.values['JetlinkLink'] = 2
        owner.start()
        self.assertFalse(self.values['AdbEnabled'])
        owner.proc = Mock(pid=42, exitcode=None)
        self.udc.write_text('controller')
        if failure in ('init', 'net'):
          self.gadget.built_for_ios.return_value = True
          self.gadget.owner_status.return_value = {'pid': 42, 'error': 'failed' if failure == 'init' else None, 'net': 'error: DHCP'}
          owner.lease.deadline = 1
          with patch.object(owner, 'signal') as signal:
            owner.start()
            signal.assert_called_once()
          self.assertFalse(self.values['AdbEnabled'])  # wait until the owner has actually exited
        owner.proc.exitcode = -9 if failure == 'kill' else 0
        if failure == 'kill':
          owner.start()
        else:
          owner.stop()
        if failure in ('init', 'net'):
          owner.start()
          self.values['JetlinkLink'] = 0
          owner.stop()
          self.assertIsNone(owner.failed_mode)
        self.assertTrue(self.values['AdbEnabled'])
        self.assertNotIn(UsbLease.KEY, self.values)
        self.assertFalse(self.udc.read_text().strip())
