"""Privacy-preserving summaries of existing vehicle identification results."""
import re


def vin_status(vin: str) -> str:
  if not vin:
    return "missing"
  if len(vin) == 17 and len(set(vin)) < 3:
    return "placeholder"
  if re.fullmatch(r"[A-HJ-NPR-Z0-9]{17}", vin) is None:
    return "invalid"
  return "available"


def startup_summary(cp, cached_cp) -> dict:
  # Existing fingerprinted logs contain query address, bus, cache and timing.
  # Keep this record limited to classifications, never VINs or hashes.
  return {
    "event": "narupilot_vin_startup",
    "vin_status": vin_status(cp.carVin),
    "cached_vin_status": vin_status(cached_cp.carVin) if cached_cp is not None else "no_cache",
    "cached_firmware_present": bool(cached_cp is not None and len(cached_cp.carFw)),
    "firmware_count": len(cp.carFw),
    "fingerprint_source": str(cp.fingerprintSource),
  }


class RedactVinLog:
  """Remove VIN values from the existing carlog records before either handler sees them."""
  def __init__(self):
    self.stats = {"vin_attempted": False, "vin_from_cache": False, "vin_retries": 0, "vin_response": False,
                      "vin_malformed": False, "vin_exceptions": 0}

  def filter(self, record):
    if isinstance(record.msg, str):
      if record.msg == 'Getting VIN & FW versions':
        self.stats['vin_attempted'] = True
      elif record.msg == 'Using cached CarParams':
        self.stats['vin_from_cache'] = True
      elif record.msg.startswith('vin query retry'):
        self.stats['vin_retries'] += 1
      elif record.msg.startswith('got vin with'):
        self.stats['vin_response'] = True
      elif record.msg == 'VIN query exception':
        self.stats['vin_exceptions'] += 1
        # A decode exception may contain raw response bytes.
        record.exc_info = record.exc_text = None
    if record.msg == "VIN %s" and record.args:
      record.msg = "VIN status: %s"
      record.args = (vin_status(str(record.args[0])),)
    elif isinstance(record.msg, dict) and record.msg.get("event") == "Malformed VIN":
      self.stats['vin_malformed'] = True
      record.msg = {"event": "Malformed VIN", "status": vin_status(str(record.msg.get("vin", "")))}
      record.args = ()
    return True
