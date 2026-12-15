"""Pure Jetlink settings and onroad HUD state helpers."""

from typing import TYPE_CHECKING

if TYPE_CHECKING:
  from jetlink.openpilot.status import Status

LINK_MODES = ("off", "USB", "iOS")


def link_mode(value: int | None) -> str:
  """Return a panel mode, treating malformed or unsupported values as off."""
  return LINK_MODES[value] if type(value) is int and 0 <= value < len(LINK_MODES) else LINK_MODES[0]


def status_lines(status) -> tuple[str, str]:
  """Build readable connection and progress lines from a hooks snapshot."""
  if status is None:
    return "unavailable", "status unavailable"

  phase = getattr(status, "phase", "unavailable")
  phases = ("off", "active", "waiting", "reconnecting", "failed", "preparing", "connecting", "prepared", "unavailable")
  phase = phase if phase in phases else "unavailable"
  port_state = getattr(status, "port_state", None)
  progress = getattr(status, "progress", None)
  detail = (progress or {}).get("msg") if isinstance(progress, dict) else None
  if not detail:
    detail = port_state if port_state in ("connected", "empty", "device") else "waiting for USB host"
  return phase, str(detail)


def onroad_icon(status: "Status | None", model_seen: bool, running_big: bool) -> str:
  """Use the SDK's icon state and confirm active inference with modelV2."""
  if status is None:
    return "disconnected"
  if status.reason:
    return "failed"
  if not status.enabled:
    return "disconnected"

  # The SDK sets active from its freshness-checked modeld runtime record.
  active = status.active and model_seen and running_big
  icon = status.icon(started=True, model_seen=model_seen, running_big=active, state=status.running or "none")
  if icon == "active" and not active:
    return "loading"
  if icon == "waiting":
    return "ready"
  return icon if icon in ("active", "loading", "ready", "uncompiled", "failed") else "disconnected"
