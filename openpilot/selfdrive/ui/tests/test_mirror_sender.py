import fcntl
import ipaddress
import subprocess
import sys
import json
import stat
import tempfile
import time
import unittest
from collections import Counter
from dataclasses import replace
from datetime import UTC, datetime
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.narupilot.mirror_sender import capture, service
from openpilot.narupilot.mirror_sender.process import MirrorProcess
from openpilot.system.manager.process import PythonProcess
from openpilot.third_party.naru_mirror.zoompilot.mici_control import ControlError, _validate_response
from openpilot.third_party.naru_mirror.zoompilot import native_v4l2_backend as native
from openpilot.third_party.naru_mirror.comma.media_contract import ClockDomain, PRIMARY, SECONDARY
from openpilot.third_party.naru_mirror.comma.media_ipc_v3 import EncodedEnvelope
from openpilot.third_party.naru_mirror.zoompilot.driver_source import DriverConsent, DriverFeedSource, VisionIpcCabinReader
from openpilot.third_party.naru_mirror.zoompilot.feed_dispatcher import CabinVideoOnly, FeedDispatcher
from openpilot.third_party.naru_mirror.zoompilot.feed_coordinator import MediaInput, RawLayout, SourceFormat
from openpilot.third_party.naru_mirror.zoompilot.tls_identity import certified_ipv4_addresses


def demand_row(feed, profile):
  return {"id": feed, "profile": profile.name, "subscribers": 1}


class TestMirrorSender(unittest.TestCase):
  def test_cabin_frames_without_extra_valid_flag(self):
    size = 1081344 + 1408 * 380
    buf = SimpleNamespace(width=1344, height=760, stride=1408, uv_offset=1081344, data=bytes(size))
    client = Mock(valid=False)
    client.is_connected.return_value = True
    client.recv.return_value = buf
    factory = Mock(return_value=client)
    factory.available_streams.return_value = {1}
    reader = VisionIpcCabinReader(module_loader=lambda: (factory, SimpleNamespace(VISION_STREAM_CABIN=1)))
    now = 20_000_000_000
    source = DriverFeedSource(reader, CabinVideoOnly(), frame_clock_ns=lambda: now)
    source.grant_consent(DriverConsent("test"))
    source.acquire("driver")
    for i in range(10):
      now += 50_000_000
      client.frame_id, client.timestamp_sof = i, now - 42_000_000
      self.assertTrue(source.poll())
      sample = source.get_latest()
      assert sample is not None
      frame = sample.frame
      self.assertEqual((frame.frame_id, frame.captured_at_ns, len(frame.payload)), (i, client.timestamp_sof, size))
    now += 2_000_000_000
    self.assertFalse(source.poll())
    client.timestamp_sof = now
    client.recv.return_value = None
    self.assertFalse(source.poll())
    client.recv.return_value = buf
    buf.data = bytes(size - 1)
    with self.assertRaisesRegex(ValueError, "truncated"):
      source.poll()
    source.release("driver")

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

  def test_managed_pairing_accepts_four_feed_status_and_numeric_pin(self):
    rows = [{"feed": name, "primary_ingress_fps": None, "secondary_ingress_fps": None,
                 "primary_frame_age_ms": None, "secondary_frame_age_ms": None} for name in ("ui", "wide", "narrow", "driver")]
    state = {"schema": 2, "ok": True, "enabled": True, "driver_enabled": False, "service_ready": True,
                 "publisher_connected": True, "active_viewers": 1, "interface": "wlan0", "bind_address": "192.168.25.43:8769",
                 "last_error": None, "pairing_active": True, "devices": [], "pair_code": "0123", "pair_expires_seconds": 120, "feed_ingress": rows}
    self.assertEqual(_validate_response(state)["pair_code"], "0123")
    for invalid in ({"pair_code": "00000123"}, {"pair_expires_seconds": 121}, {"feed_ingress": rows[:3]},
                    {"feed_ingress": [dict(rows[0], primary_ingress_fps=20)] + rows[1:]}):
      with self.assertRaises(ControlError):
        _validate_response({**state, **invalid})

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
      self.assertEqual(str(second.address), "192.168.25.99")
      self.assertEqual(second.port, 8769)
      self.assertEqual(service.private_read(second.certificate), pem)
      self.assertFalse((state / "viewer-enrollment.json").exists())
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
    coordinator.acquire.side_effect = lambda feed, profile: feed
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
    # Exercise the actual dispatcher clock, profile selection and CMIP envelope.
    def sample(feed):
      ui = feed == "ui"
      layout = RawLayout(SourceFormat.RGBA, 16, 0) if ui else RawLayout(SourceFormat.NV12, 4, 8, orientation="upstream_native")
      return MediaInput(feed, tick + 1, time.monotonic_ns(), ClockDomain.MONOTONIC_NS,
                        4, 2, bytes(32 if ui else 12), layout, source_epoch=feed)

    def encoder(**kwargs):
      session = Mock(reaped=False, output_size=kwargs["output_size"] or (4, 2))
      pending = []
      session.read_latest.side_effect = lambda: pending.pop() if pending else None
      def submit(frame, *, epoch):
        pending.append(native.NativeEncodedOutput(frame.sequence, frame.captured_at_ns, epoch, "idr",
                       b"\x00\x00\x00\x01\x67\x42\xe0\x1f\x00\x00\x00\x01\x68\xce", b"\x00\x00\x00\x01\x65\x88"))
        return True
      session.submit_frame.side_effect = submit
      return session

    coordinator.read.side_effect = sample
    with patch("openpilot.third_party.naru_mirror.zoompilot.feed_dispatcher.NativeV4L2Session", side_effect=encoder) as sessions, \
         patch("time.monotonic") as clock, patch("time.monotonic_ns") as clock_ns:
      # 10 ms polling plus 0.5 ms dispatch overhead over one simulated second.
      for tick in range(96):
        clock_ns.return_value = 100_000_000_000 + tick * 10_500_000
        clock.return_value = clock_ns.return_value / 1e9
        dispatcher.dispatch_once()
      self.assertEqual(sessions.call_count, 4)
      self.assertEqual(Counter(call.args[0] for call in coordinator.read.call_args_list), {"ui": 20, "wide": 5, "narrow": 5, "driver": 5})
      frames = [EncodedEnvelope.decode(call.args[0].encode()) for call in publisher.publish.call_args_list]
      self.assertEqual(Counter((f.feed_id, f.profile, f.driver_grant_epoch) for f in frames), {
        ("ui", PRIMARY, 0): 20, ("wide", SECONDARY, 0): 5, ("narrow", SECONDARY, 0): 5, ("driver", SECONDARY, 42): 5,
      })
    cabin = dispatcher.active["driver"].encoders[SECONDARY]
    dispatcher.reconcile({"feeds": rows, "driver_grant": {"id": "current", "epoch": True}})
    cabin.close.assert_called_once()
    self.assertEqual(set(dispatcher.active), {"ui", "wide", "narrow"})
    self.assertNotIn("driver", dispatcher.active)
    coordinator.revoke_driver.assert_called_once_with(DriverConsent("current"))
    publisher.reset_stream.assert_any_call("driver", SECONDARY)


if __name__ == "__main__":
  unittest.main()
