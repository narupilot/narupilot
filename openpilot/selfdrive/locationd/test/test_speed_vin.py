import logging
from types import SimpleNamespace

from openpilot.selfdrive.car.narupilot_vin_diag import RedactVinLog, startup_summary, vin_status


def test_vin_status():
  assert vin_status("") == "missing"
  assert vin_status("0" * 17) == "placeholder"
  assert vin_status("IAB" + "1" * 14) == "invalid"
  assert vin_status("AB" * 8 + "1") == "available"


def test_startup_summary_has_no_identifiers():
  cp = SimpleNamespace(carVin="AB" * 8 + "1", carFw=[object()], fingerprintSource="fw")
  summary = startup_summary(cp, None)
  assert summary == {
    "event": "narupilot_vin_startup", "vin_status": "available", "cached_vin_status": "no_cache",
    "cached_firmware_present": False, "firmware_count": 1, "fingerprint_source": "fw",
  }
  cached = SimpleNamespace(carVin="0" * 17, carFw=[object()])
  summary = startup_summary(cp, cached)
  assert summary["cached_vin_status"] == "placeholder"
  assert summary["cached_firmware_present"]
  assert cp.carVin not in str(summary)
  assert cached.carVin not in str(summary)


def test_existing_vin_logs_are_redacted():
  vin = "AB" * 8 + "1"
  redact = RedactVinLog()
  record = logging.LogRecord("carlog", logging.WARNING, "", 0, "VIN %s", (vin,), None)
  assert redact.filter(record)
  assert record.getMessage() == "VIN status: available"
  record = logging.LogRecord("carlog", logging.ERROR, "", 0, {"event": "Malformed VIN", "vin": vin}, (), None)
  assert redact.filter(record)
  assert vin not in str(record.msg)


def test_query_stages_do_not_include_identifiers():
  redact = RedactVinLog()
  for msg in ('Getting VIN & FW versions', 'vin query retry (1) ...', 'got vin with request=...', 'VIN query exception'):
    record = logging.LogRecord('carlog', logging.ERROR, '', 0, msg, (), None)
    assert redact.filter(record)
  assert redact.stats == {"vin_attempted": True, "vin_from_cache": False, "vin_retries": 1,
                              "vin_response": True, "vin_malformed": False, "vin_exceptions": 1}
