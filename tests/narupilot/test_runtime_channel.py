from __future__ import annotations

import io
import json
import tarfile
import tempfile
import unittest
from pathlib import Path

from scripts.narupilot.runtime_channel import channel_from_archive, parse_channel_marker


class RuntimeChannelArchiveTests(unittest.TestCase):
  def test_marker_parser_accepts_only_supported_channels(self) -> None:
    self.assertEqual(parse_channel_marker(b'{"schema_version":1,"channel":"dev"}'), "dev")
    self.assertEqual(parse_channel_marker(b'{"schema_version":1,"channel":"stable"}'), "stable")
    for raw in (b"not json", b'{"schema_version":2,"channel":"dev"}',
                b'{"schema_version":1,"channel":"main-source"}', b"[]"):
      with self.subTest(raw=raw), self.assertRaises(ValueError):
        parse_channel_marker(raw)

  def test_archive_requires_exactly_one_valid_marker(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-runtime-channel-") as tmp:
      archive = Path(tmp) / "prebuilt.tar.gz"
      def write(*channels: str) -> None:
        with tarfile.open(archive, "w:gz") as tf:
          for channel in channels:
            raw = json.dumps({"schema_version": 1, "channel": channel}).encode()
            member = tarfile.TarInfo("./narupilot-channel.json")
            member.size = len(raw)
            tf.addfile(member, io.BytesIO(raw))
      write("stable")
      self.assertEqual(channel_from_archive(archive), "stable")
      write("dev", "stable")
      with self.assertRaisesRegex(ValueError, "expected one runtime channel marker"):
        channel_from_archive(archive)


if __name__ == "__main__":
  unittest.main()
