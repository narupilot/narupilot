"""Expose only the running Mici sender's global switch, never pairing or viewer grants."""

from openpilot.third_party.naru_mirror.zoompilot import mici_control


def _enabled(status: dict) -> bool | None:
  value = status.get("enabled")
  if status.get("ok") is True and status.get("service_ready") is True and type(value) is bool:
    return value
  return None


def read_enabled() -> bool | None:
  try:
    return _enabled(mici_control._exchange("status"))
  except (OSError, mici_control.ControlError):
    return None


def available() -> bool:
  return read_enabled() is not None


def set_enabled(enabled: bool) -> bool:
  if type(enabled) is not bool or not available():
    return False
  try:
    return _enabled(mici_control._exchange("set_enabled", enabled=enabled)) is enabled
  except (OSError, mici_control.ControlError):
    return False
