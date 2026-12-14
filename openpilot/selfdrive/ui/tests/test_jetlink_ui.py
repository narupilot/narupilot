import unittest
from types import SimpleNamespace

from openpilot.selfdrive.ui.sunnypilot.mici.layouts.jetlink_state import link_mode, onroad_phase, status_lines


class TestJetlinkPanelState(unittest.TestCase):
  def test_link_mode_fails_closed_for_unknown_values(self):
    self.assertEqual([link_mode(value) for value in (0, 1, 2)], ["off", "USB", "iOS"])
    self.assertEqual(link_mode(None), "off")
    self.assertEqual(link_mode(True), "off")
    self.assertEqual(link_mode(-1), "off")
    self.assertEqual(link_mode(3), "off")

  def test_status_lines_show_phase_progress_and_port_state(self):
    status = SimpleNamespace(phase="preparing", progress={"msg": "building model"}, port_state="connected")
    self.assertEqual(status_lines(status), ("preparing", "building model"))

    status = SimpleNamespace(phase="future-phase", progress=None, port_state="empty")
    self.assertEqual(status_lines(status), ("unavailable", "empty"))

  def test_onroad_phase_is_hidden_unless_sdk_reports_enabled(self):
    self.assertIsNone(onroad_phase(SimpleNamespace(enabled=False, phase="active")))
    self.assertEqual(onroad_phase(SimpleNamespace(enabled=True, phase="active")), "active")
    self.assertIsNone(onroad_phase(SimpleNamespace(enabled=True, phase="future-phase")))
    self.assertIsNone(onroad_phase(None))
