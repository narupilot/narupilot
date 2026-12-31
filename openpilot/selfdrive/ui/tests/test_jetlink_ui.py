import unittest
from types import SimpleNamespace

from jetlink.openpilot.status import Status
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.jetlink_state import link_mode, onroad_icon, status_lines


ONLINE = Status(enabled=True, mode="usb", transport="USB", present=True, port="host", ready=True, reason=None, progress=None,
                model=None, default_model=None)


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

  def test_onroad_icon_requires_runtime_and_current_big_model_stream_for_active(self):
    running = ONLINE._replace(running="running", active=True)
    self.assertEqual(onroad_icon(running, model_seen=True, running_big=True), "active")
    self.assertEqual(onroad_icon(running, model_seen=True, running_big=False), "loading")
    self.assertEqual(onroad_icon(running, model_seen=False, running_big=True), "loading")
    self.assertEqual(onroad_icon(running._replace(active=False), model_seen=True, running_big=True), "loading")

  def test_onroad_icon_uses_sdk_connection_states(self):
    for status, icon in ((None, "disconnected"), (ONLINE._replace(enabled=False), "disconnected"),
                         (ONLINE._replace(present=False), "disconnected"),
                         (ONLINE._replace(running="joining"), "loading"), (ONLINE._replace(running="retrying"), "loading"),
                         (ONLINE._replace(running="ready"), "ready"), (ONLINE._replace(ready=False), "uncompiled"),
                         (ONLINE._replace(enabled=False, reason="unavailable"), "failed")):
      with self.subTest(status=status):
        self.assertEqual(onroad_icon(status, model_seen=True, running_big=False), icon)
