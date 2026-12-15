import ipaddress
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
from openpilot.third_party.naru_mirror.comma.media_contract import PRIMARY, SECONDARY
from openpilot.third_party.naru_mirror.comma.media_ipc_v3 import EncodedEnvelope
from openpilot.third_party.naru_mirror.zoompilot.driver_source import DriverConsent
from openpilot.third_party.naru_mirror.zoompilot.feed_dispatcher import FeedDispatcher
from openpilot.third_party.naru_mirror.zoompilot.tls_identity import certified_ipv4_addresses


def demand_row(feed, profile):
  return {"id": feed, "profile": profile.name, "subscribers": 1}


class TestMirrorSender(unittest.TestCase):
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
