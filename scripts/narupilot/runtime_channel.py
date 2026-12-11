"""Validation for the channel marker embedded in Narupilot build archives."""

from __future__ import annotations

import json
import tarfile
from pathlib import Path

CHANNEL_MARKER = "narupilot-channel.json"
CHANNELS = {"dev", "stable"}


def parse_channel_marker(raw: bytes) -> str:
  try:
    value = json.loads(raw)
  except (UnicodeDecodeError, json.JSONDecodeError) as exc:
    raise ValueError("runtime channel marker is not valid JSON") from exc
  if (not isinstance(value, dict) or value.get("schema_version") != 1
      or value.get("channel") not in CHANNELS):
    raise ValueError("runtime channel marker must declare schema_version 1 and channel dev or stable")
  return value["channel"]


def channel_from_archive(archive: Path) -> str:
  """Return the single validated runtime marker in a prebuilt archive."""
  try:
    with tarfile.open(archive, "r:gz") as tf:
      matches = []
      for member in tf.getmembers():
        name = member.name
        while name.startswith("./"):
          name = name[2:]
        if name == CHANNEL_MARKER:
          if not member.isfile() or member.size > 4096:
            raise ValueError("runtime channel marker must be a regular file no larger than 4096 bytes")
          matches.append(member)
      if len(matches) != 1:
        raise ValueError(f"expected one runtime channel marker in prebuilt archive; found {len(matches)}")
      stream = tf.extractfile(matches[0])
      if stream is None:
        raise ValueError("runtime channel marker could not be read from prebuilt archive")
      return parse_channel_marker(stream.read(4097))
  except (OSError, tarfile.TarError) as exc:
    raise ValueError(f"could not inspect prebuilt runtime channel marker: {exc}") from exc
