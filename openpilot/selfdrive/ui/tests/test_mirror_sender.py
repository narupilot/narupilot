import fcntl
import ipaddress
import subprocess
import sys
import json
import stat
import tempfile
import unittest
from dataclasses import replace
from datetime import UTC, datetime
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.narupilot.mirror_sender import capture, service
from openpilot.narupilot.mirror_sender.process import MirrorProcess
from openpilot.system.manager.process import PythonProcess
from openpilot.third_party.naru_mirror.zoompilot.mici_control import sender_status
from openpilot.third_party.naru_mirror.zoompilot import native_v4l2_backend as native
from openpilot.third_party.naru_mirror.comma.media_contract import PRIMARY, SECONDARY
from openpilot.third_party.naru_mirror.comma.media_ipc_v3 import EncodedEnvelope
from openpilot.third_party.naru_mirror.zoompilot.driver_source import DriverConsent
from openpilot.third_party.naru_mirror.zoompilot.feed_dispatcher import FeedDispatcher
from openpilot.third_party.naru_mirror.zoompilot.tls_identity import certified_ipv4_addresses


def demand_row(feed, profile):
  return {"id": feed, "profile": profile.name, "subscribers": 1}


class TestMirrorSender(unittest.TestCase):
  def test_manager_recovers_only_mirror_after_exit(self):
    mirror = MirrorProcess("narupilot_mirror", "unused", lambda *_: True)
    mirror.proc = Mock(exitcode=1)
    with patch("openpilot.narupilot.mirror_sender.process.time.monotonic", side_effect=[100., 104., 105., 106.]), \
         patch.object(PythonProcess, "start") as launch:
      mirror.start()
      self.assertIsNone(mirror.proc)
      mirror.start()
      launch.assert_not_called()
      mirror.start()
      launch.assert_called_once()
      mirror.proc = Mock(exitcode=None)
      mirror.start()
      launch.assert_called_once()

  def test_no_restart_under_old_lock_when_encoder_is_still_draining(self):
    with tempfile.TemporaryDirectory() as directory, patch.object(service, "STATE", Path(directory)), \
         patch.object(service, "VisionIpcRoadSource"), patch.object(service, "VisionIpcCabinReader"), \
         patch.object(service.os, "nice"), patch.object(service.signal, "signal"), \
         patch.object(service, "UI_SOCKET", Path(directory) / "ui.sock"), patch.object(service, "wifi_address", return_value=None), \
         patch.object(service, "validate_helper_runtime"), patch.object(service, "_run_generation") as run:
      def drain(args, *_args, **_kwargs):
        self.assertTrue(args.managed)
        self.assertEqual(service.os.fstat(args.owner_lock).st_ino, (Path(directory) / "sender.lock").stat().st_ino)
        raise service.EncoderShutdownPending()
      run.side_effect = drain
      service.main()
      run.assert_called_once()

  def test_helper_retains_sender_lock_until_exit(self):
    with tempfile.TemporaryDirectory() as directory:
      path = Path(directory) / "sender.lock"
      with path.open("w") as owner, path.open("r") as contender:
        fcntl.flock(owner, fcntl.LOCK_EX | fcntl.LOCK_NB)

        def launch(_command, **kwargs):
          return subprocess.Popen([sys.executable, "-c", "import sys; sys.stdin.read(1)"], **kwargs)

        session = native.NativeV4L2Session(helper="/unused", feed_id="ui", profile=PRIMARY, input_format="rgba",
                                           width=536, height=240, stride=2144, uv_offset=0, bitrate_bps=500000,
                                           popen_factory=launch, owner_lock=owner.fileno())
        with patch.object(native, "validate_helper_runtime"), patch.object(native.threading.Thread, "start"):
          session.start()
        helper = session._process
        assert helper is not None
        with helper:
          owner.close()
          with self.assertRaises(BlockingIOError):
            fcntl.flock(contender, fcntl.LOCK_EX | fcntl.LOCK_NB)
          helper.communicate(b"x", timeout=5)
          self.assertEqual(helper.returncode, 0)
        fcntl.flock(contender, fcntl.LOCK_EX | fcntl.LOCK_NB)

  def test_sender_status_requires_fresh_ingress(self):
    state = {"service_ready": True, "enabled": True, "publisher_connected": True, "active_viewers": 1}
    self.assertEqual(sender_status(state), "Wi-Fi needed")
    state.update(interface="wlan0", bind_address="192.168.25.43:8769")
    self.assertEqual(sender_status(state), "Waiting")
    state["feed_ingress"] = [{"secondary_frame_age_ms": 20}]
    self.assertEqual(sender_status(state), "Frames in")
    state["feed_ingress"] = [{"secondary_frame_age_ms": 2001}]
    self.assertEqual(sender_status(state), "Waiting")
    state.update(active_viewers=0)
    self.assertEqual(sender_status(state), "Ready")
    state.update(enabled=False)
    self.assertEqual(sender_status(state), "Sharing off")

  def test_capture_excludes_private_frames(self):
    adapter = Mock()
    screen = Mock()
    with patch.object(capture, "_adapter", adapter):
      capture.begin_frame()
      capture.protect_frame()
      capture.capture(screen)
      adapter.capture_if_active.assert_not_called()
      capture.begin_frame()
      capture.capture(screen)
      adapter.capture_if_active.assert_called_once_with(screen)

  def test_wifi_uses_single_private_address_from_enrolled_interface(self):
    interfaces = [{
      "ifname": "wlan0", "flags": ["UP"],
      "addr_info": [{"family": "inet", "local": "192.168.25.43", "prefixlen": 16}],
    }]
    def run(*_args, **_kwargs):
      return SimpleNamespace(stdout=json.dumps(interfaces).encode())

    with patch.object(service.subprocess, "run", side_effect=run) as command:
      self.assertEqual(service.wifi_address(), ipaddress.IPv4Interface("192.168.25.43/24"))
      self.assertEqual(command.call_args.args[0], ["ip", "-j", "-4", "address", "show", "dev", "wlan0"])
      interfaces[0]["addr_info"].append({"family": "inet", "local": "192.168.25.44", "prefixlen": 16})
      self.assertIsNone(service.wifi_address())
      interfaces[0]["addr_info"] = [{"family": "inet", "local": "100.64.25.43", "prefixlen": 16}]
      self.assertIsNone(service.wifi_address())

  def test_tls_identity_covers_same_subnet_dhcp_without_changing_pin(self):
    with tempfile.TemporaryDirectory() as temporary:
      state = Path(temporary)
      first = service.enrollment(ipaddress.IPv4Interface("192.168.25.43/24"), state=state)
      pem = service.private_read(first.certificate)
      key = service.private_read(state / "tls.key")
      self.assertEqual(len(certified_ipv4_addresses(first.certificate)), 254)
      second = service.enrollment(ipaddress.IPv4Interface("192.168.25.99/24"), state=state)
      self.assertEqual(second.cert_digest, first.cert_digest)
      exported = json.loads(service.private_read(state / "viewer-enrollment.json"))
      self.assertEqual(exported["host"], "192.168.25.99")
      self.assertEqual(exported["certificate_pem"].encode(), pem)
      self.assertEqual(stat.S_IMODE((state / "tls.key").stat().st_mode), 0o600)
      service.tls_identity(state, ipaddress.IPv4Network("10.0.10.0/24"), datetime.now(UTC))
      self.assertEqual(service.private_read(state / "tls.key"), key)
      self.assertNotEqual(service.private_read(second.certificate), pem)

  def test_driver_envelope_requires_exact_grant_extension(self):
    driver = EncodedEnvelope(feed_id="driver", driver_grant_epoch=4711, profile=SECONDARY, kind="idr", clock_domain="boottime_ns",
                             epoch="source", sequence=1, captured_at_ns=2, config=b"config", payload=b"frame")
    wire = driver.encode()
    self.assertEqual(wire[10:12], b"\x00\x01")
    self.assertEqual(EncodedEnvelope.decode(wire), driver)
    with self.assertRaises(ValueError):
      replace(driver, driver_grant_epoch=0).encode()
    with self.assertRaises(ValueError):
      replace(driver, feed_id="ui").encode()

  def test_dispatch_requires_current_consent_and_admits_four_distinct_feeds(self):
    coordinator = Mock()
    publisher = Mock()
    dispatcher = FeedDispatcher(coordinator, publisher, encoder="native-v4l2", encoder_binary=Path("/unused"), managed=True)
    rows = [
      demand_row("ui", PRIMARY), demand_row("ui", SECONDARY),
      demand_row("wide", SECONDARY), demand_row("narrow", SECONDARY), demand_row("driver", SECONDARY),
    ]
    dispatcher.reconcile({"feeds": rows})
    self.assertNotIn("driver", dispatcher.active)
    coordinator.grant_driver.assert_not_called()
    dispatcher.reconcile({"feeds": rows, "driver_grant": {"id": "current", "epoch": 42}})
    coordinator.grant_driver.assert_called_once_with(DriverConsent("current"))
    self.assertEqual(
      {feed: set(value.profiles) for feed, value in dispatcher.active.items()},
      {"ui": {PRIMARY}, "wide": {SECONDARY}, "narrow": {SECONDARY}, "driver": {SECONDARY}},
    )
    dispatcher.reconcile({"feeds": rows, "driver_grant": {"id": "current", "epoch": True}})
    self.assertNotIn("driver", dispatcher.active)
    coordinator.revoke_driver.assert_called_once_with(DriverConsent("current"))
    publisher.reset_stream.assert_any_call("driver", SECONDARY)


if __name__ == "__main__":
  unittest.main()
