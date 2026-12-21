"""Identity and drive scope for the local speed observation cache."""
import hashlib
import re
from pathlib import Path

from openpilot.selfdrive.locationd.speed_data.learner import Learner


def cache_path(root: Path, platform: str, vin: str) -> Path | None:
  # Keep the existing filename scheme for valid VINs. The all-zero value
  # is returned by opendbc when the VIN query fails.
  if (not isinstance(vin, str) or not re.fullmatch(r"[A-HJ-NPR-Z0-9]{17}", vin)
      or len(set(vin)) < 3 or vin.endswith('XXXXXX')):
    return None
  return root / (hashlib.sha256((platform + "\0" + vin).encode()).hexdigest() + ".json")


def drive_id(started_mono_time: int) -> str:
  # The monotonic timestamp survives observer restarts but resets on boot.
  # If the kernel boot ID is unavailable, keep the old timestamp scheme.
  try:
    boot = Path('/proc/sys/kernel/random/boot_id').read_text().strip()
  except OSError:
    boot = ''
  return f"{boot}:{started_mono_time}" if boot else str(started_mono_time)


def open_session(root: Path, platform: str, vin: str, firmware: str, step: float, drive: int) -> tuple[Learner, Path | None]:
  """Restore only a vehicle specific cache. Unknown VINs remain in memory."""
  learner = Learner(platform, drive_id(drive), quantum=step, firmware=firmware)
  path = cache_path(root, platform, vin)
  if path is not None:
    path = path.with_name(f"{path.stem}-{'mph' if step > 1 else 'kph'}.json")
    learner.restore(path)
  return learner, path
