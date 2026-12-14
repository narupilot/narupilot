"""Pure Jetlink panel state formatting helpers."""

LINK_MODES = ("off", "USB", "iOS")
ONROAD_PHASES = ("active", "waiting", "reconnecting", "failed", "preparing", "connecting", "prepared", "unavailable")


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


def onroad_phase(status) -> str | None:
  """Only expose a known phase onroad while the SDK says Jetlink is enabled."""
  phase = getattr(status, "phase", None) if getattr(status, "enabled", False) else None
  return phase if phase in ONROAD_PHASES else None
