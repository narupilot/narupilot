import json
import os
import socket
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from functools import partial
from pathlib import Path
from unittest.mock import patch

from openpilot.narupilot.mirror_sender import sunnylink
from openpilot.third_party.naru_mirror.zoompilot import mici_control


class TestMirrorSunnylink(unittest.TestCase):
  def test_no_local_service_or_denied_write(self):
    with patch.object(mici_control, "_exchange", side_effect=OSError):
      self.assertFalse(sunnylink.available())
      self.assertIsNone(sunnylink.read_enabled())
      self.assertFalse(sunnylink.set_enabled(True))
    with patch.object(mici_control, "_exchange", return_value={"ok": True, "enabled": False, "service_ready": False}) as rpc:
      self.assertFalse(sunnylink.set_enabled(True))
      rpc.assert_called_once_with("status")
    with patch.object(mici_control, "_exchange", return_value={"ok": True, "enabled": False, "service_ready": True}):
      self.assertFalse(sunnylink.set_enabled(True))
    with patch.object(mici_control, "_exchange", side_effect=mici_control.ControlError):
      self.assertIsNone(sunnylink.read_enabled())

  @unittest.skipUnless(hasattr(socket, "SO_PEERCRED") or hasattr(socket.socket, "getpeereid"), "requires Unix peer credentials")
  def test_sender_roundtrip(self):
    with tempfile.TemporaryDirectory() as directory, socket.socket(socket.AF_UNIX) as server:
      path = str(Path(directory) / "mici.sock")
      server.bind(path)
      os.chmod(path, 0o600)
      server.settimeout(2)
      server.listen()

      def sender():
        enabled = False
        for action in ("status", "status", "set_enabled", "status"):
          conn, _ = server.accept()
          with conn:
            conn.settimeout(2)
            with conn.makefile("rb") as stream:
              request = json.loads(stream.readline(256))
            expected = {"schema": mici_control.MICI_SCHEMA, "action": action}
            if action == "set_enabled":
              expected["enabled"] = enabled = True
            self.assertEqual(request, expected)
            feeds = [{"feed": feed, "primary_ingress_fps": None, "primary_frame_age_ms": None,
                          "secondary_ingress_fps": None, "secondary_frame_age_ms": None} for feed in ("ui", "wide", "narrow")]
            status = {"schema": mici_control.MICI_SCHEMA, "ok": True, "enabled": enabled, "service_ready": True, "publisher_connected": False,
                          "active_viewers": 0, "interface": "", "bind_address": "", "last_error": "", "feed_ingress": feeds,
                          "pairing_active": False, "devices": [], "pair_code": "", "pair_expires_seconds": 0}
            conn.sendall((json.dumps(status) + "\n").encode())

      with ThreadPoolExecutor(max_workers=1) as pool, patch.object(mici_control, "_exchange", partial(mici_control._exchange, path=path)):
        task = pool.submit(sender)
        self.assertIs(sunnylink.read_enabled(), False)
        self.assertTrue(sunnylink.set_enabled(True))
        self.assertIs(sunnylink.read_enabled(), True)
        task.result(timeout=3)
