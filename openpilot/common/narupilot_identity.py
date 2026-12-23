"""Local vehicle evidence. A firmware match is not a unique vehicle identifier."""
import hashlib
import json
import re

MIN_ANCHORS = 2


def vin_key(vin: str, platform: str | None = None) -> str | None:
  """Preserve both legacy key namespaces without exposing a VIN in filenames."""
  if (not isinstance(vin, str) or not re.fullmatch(r"[A-HJ-NPR-Z0-9]{17}", vin)
      or len(set(vin)) < 3 or vin.endswith("XXXXXX")):
    return None
  value = vin if platform is None else platform + "\0" + vin
  return hashlib.sha256(value.encode()).hexdigest()


def digest(value) -> str:
  return hashlib.sha256(json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode()).hexdigest()


def anchors(firmware) -> dict[str, str]:
  # Hash addresses and versions separately. Duplicate addresses with different
  # versions are ambiguous and cannot be used as identity evidence.
  found, ambiguous = {}, set()
  if not isinstance(firmware, (list, tuple)):
    return {}
  for row in firmware:
    try:
      address, sub, version = row
      if type(address) is not int or type(sub) is not int or not 0 <= address <= 0xFFFFFFFF or not 0 <= sub <= 255:
        continue
      if not isinstance(version, str) or not version or len(version) > 4096 or len(version) % 2:
        continue
      if not re.fullmatch(r'[0-9a-fA-F]+', version):
        continue
      key = digest(['ecu', address, sub])
      value = digest(['version', address, sub, version.lower()])
      if key in found and found[key] != value:
        ambiguous.add(key)
      found[key] = value
    except (TypeError, ValueError):
      continue
  # Conflicting versions are evidence of ambiguity, not missing data.
  return {} if ambiguous else dict(sorted(found.items()))


def compatible(a: dict, b: dict) -> bool:
  return all(a[k] == b[k] for k in a.keys() & b.keys())


def matching_config(a: dict, b: dict) -> bool:
  """Evidence for a provisional match only. Consumers must revalidate locally."""
  return len(a.keys() & b.keys()) >= MIN_ANCHORS and compatible(a, b)
