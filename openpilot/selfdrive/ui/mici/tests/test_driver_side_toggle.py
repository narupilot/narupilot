import time
import hashlib
import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.mici.layouts.settings import vehicle


class TestDriverSide(unittest.TestCase):
  def setUp(self):
    messages = {
      "carState": SimpleNamespace(standstill=True, vEgo=0.),
      "carControl": SimpleNamespace(latActive=False, longActive=False),
      "selfdriveState": SimpleNamespace(enabled=False),
      "selfdriveStateSP": SimpleNamespace(mads=SimpleNamespace(enabled=False)),
    }
    self.sm = Messages(messages)
    self.key = hashlib.sha256(b"TESTVIN").hexdigest()
    self.state = SimpleNamespace(CP=SimpleNamespace(carVin="TESTVIN"), sm=self.sm, params=Mock(), is_onroad=lambda: True,
                                 received_since_started=lambda _: True)
    self.patches = [
      patch.object(vehicle, "ui_state", self.state),
      patch.object(vehicle, "tr", side_effect=lambda s: s),
      patch.object(vehicle.gui_app, "texture", return_value=Mock(width=84, height=66)),
      patch.object(vehicle.gui_app, "font", return_value=Mock()),
    ]
    for p in self.patches:
      p.start()
      self.addCleanup(p.stop)

  def test_requires_fresh_stopped_and_disengaged_session(self):
    self.assertTrue(vehicle.driver_side_change_allowed(self.key))
    for service in self.sm:
      with self.subTest(service=service):
        self.sm.logMonoTime[service] = time.monotonic_ns() - 1_000_000_000
        self.assertFalse(vehicle.driver_side_change_allowed(self.key))
        self.sm.logMonoTime[service] = time.monotonic_ns()
        self.state.received_since_started = lambda s, target=service: s != target
        self.assertFalse(vehicle.driver_side_change_allowed(self.key))
        self.state.received_since_started = lambda _: True
    for obj, attr, value in ((self.sm["carState"], "standstill", False),
                             (self.sm["carState"], "vEgo", .2),
                             (self.sm["carControl"], "latActive", True),
                             (self.sm["carControl"], "longActive", True),
                             (self.sm["selfdriveState"], "enabled", True),
                             (self.sm["selfdriveStateSP"].mads, "enabled", True)):
      with self.subTest(attr=attr):
        old = getattr(obj, attr)
        setattr(obj, attr, value)
        self.assertFalse(vehicle.driver_side_change_allowed(self.key))
        setattr(obj, attr, old)
    self.state.is_onroad = lambda: False
    self.assertFalse(vehicle.driver_side_change_allowed(self.key))
    self.state.is_onroad = lambda: True
    self.sm.checks = False
    self.assertFalse(vehicle.driver_side_change_allowed(self.key))

  def test_unknown_cycles_and_rechecks_identity(self):
    with (patch.object(vehicle.DriverSideToggle, "_read", return_value=(self.key, None)) as read,
          patch("openpilot.selfdrive.monitoring.driver_side.set_side", return_value=True) as save):
      widget = vehicle.DriverSideToggle()
      self.assertEqual(widget.get_value(), "Not selected")
      self.assertEqual(widget._options, ["Left", "Right"])
      widget._handle_mouse_release(None)
      save.assert_called_once_with(self.state.params, self.key, False)
      read.return_value = (self.key, False)
      widget._refresh()
      self.assertEqual(widget.get_value(), "Left")
      widget._handle_mouse_release(None)
      self.assertEqual(save.call_args.args, (self.state.params, self.key, True))
      save.reset_mock()
      read.return_value = ("other", None)
      widget._select_side("Right")
      save.assert_not_called()

  def test_missing_identity_disables_and_known_side_rechecks(self):
    with (patch.object(vehicle.DriverSideToggle, "_read", return_value=(None, None)) as read,
          patch("openpilot.selfdrive.monitoring.driver_side.set_side", return_value=True) as save):
      widget = vehicle.DriverSideToggle()
      self.assertFalse(widget.enabled)
      self.assertEqual(widget.get_value(), "VIN unavailable")
      read.return_value = (self.key, False)
      widget._refresh()
      self.assertTrue(widget.enabled)
      self.assertEqual(widget.get_value(), "Left")
      self.sm["selfdriveStateSP"].mads.enabled = True
      widget._select_side("Right")
      save.assert_not_called()
      self.assertEqual(widget.get_value(), "Left")

  def test_repair_and_sync_failure_retry(self):
    from pathlib import Path
    import tempfile
    from openpilot.common.params import Params
    from openpilot.selfdrive.monitoring.test_driver_side import connect, VIN_A
    from openpilot.selfdrive.monitoring.driver_side import read_side, set_side
    with tempfile.TemporaryDirectory() as directory:
      params = Params(directory)
      self.state.CP.carVin = VIN_A
      self.state.params = params
      key = connect(params)
      assert set_side(params, key, True)
      record = next(Path(directory).rglob(key))
      record.write_bytes(b"")
      widget = vehicle.DriverSideToggle()
      assert widget.enabled and widget.get_value() == "Error"
      widget._handle_mouse_release(None)
      assert read_side(params) == (key, False) and widget.get_value() == "Left"
      with patch("os.fsync", side_effect=[None, None, OSError("sync failed")]):
        widget._handle_mouse_release(None)
      assert widget.get_value() == "Error"
      self.sm['carState'].standstill = False
      assert not widget.enabled
      self.sm['carState'].standstill = True
      widget._handle_mouse_release(None)
      assert read_side(params) == (key, True) and widget.get_value() == "Right"
      params.remove("CarParamsCache")
      widget._refresh()
      assert not widget.enabled and widget.get_value() == "VIN unavailable"


class Messages(dict):
  def __init__(self, values):
    super().__init__(values)
    self.logMonoTime = {k: time.monotonic_ns() for k in values}
    self.checks = True

  def all_checks(self, services):
    return self.checks
