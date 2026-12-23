"""One latched seat per VIN. Manual writes replace, detection only creates."""
import fcntl
import json
import re
from dataclasses import dataclass
import os
from pathlib import Path
import stat
import tempfile
import time

import capnp
from opendbc.car.structs import car
from opendbc.car.vin import VIN_UNKNOWN
from openpilot.common.narupilot_identity import anchors, compatible, digest, matching_config, vin_key


SESSION_PARAM = "NarupilotDriverSideSession"
_ROUTE = re.compile(r"[0-9a-f]{8}--[0-9a-f]{10}")


@dataclass(frozen=True)
class Identity:
  key: str
  persistent: bool
  platform: str
  vin: str
  firmware: dict[str, str]


def _identity(params) -> Identity | None:
  if params.get_bool("IsOffroad") or not params.get_bool("ControlsReady"):
    return None
  raw = params.get("CarParams")
  # Persistent/cache values alone never establish a live vehicle.
  if not raw or raw != params.get("CarParamsCache") or raw != params.get("CarParamsPersistent"):
    return None
  try:
    with car.CarParams.from_bytes(raw) as cp:
      if not cp.carFingerprint or cp.brand in ("", "mock"):
        return None
      vin = cp.carVin
      firmware = anchors([(int(f.address), int(f.subAddress), bytes(f.fwVersion).hex()) for f in cp.carFw])
      key = vin_key(vin)
      if key is not None:
        return Identity(key, True, cp.carFingerprint, vin, firmware)
      # Only the upstream unknown sentinel and an empty VIN permit a session choice.
      if vin not in ("", VIN_UNKNOWN):
        return None
      route = params.get("CurrentRoute")
      if route is None:
        # loggerd may be disabled. ControlsReady is removed on both transitions
        # and manager start. Its creation identity distinguishes its next life.
        ready = _stamp(os.path.join(params.get_param_path(), "ControlsReady"))
        if ready is None:
          return None
        session = ["controls-ready", *ready]
      elif _ROUTE.fullmatch(route):
        session = ["route", route]
      else:
        return None
      key = digest(["driver-side-session-v1", session, cp.brand, cp.carFingerprint, firmware])
      return Identity(key, False, cp.carFingerprint, vin, firmware)
  except (capnp.KjException, OSError, ValueError, UnicodeError, OverflowError):
    return None


def _directory(params):
  root = Path(params.get_param_path())
  return root.parent / (root.name + "_driver_side")


def _stamp(path):
  try:
    info = os.lstat(path)
  except FileNotFoundError:
    return None
  if not stat.S_ISREG(info.st_mode):
    raise OSError("invalid driver-side input")
  return info.st_dev, info.st_ino, info.st_size, info.st_mtime_ns, info.st_ctime_ns


class SideReader:
  """Process-local memoization. Check every input for replacement on every poll."""
  def __init__(self):
    self.paths = ()
    self.identity_stamp = None
    self.key: str | None = None
    self.record_stamp = None
    self.right: bool | None = None
    self.damaged = False

  def read(self, params, *, repair=False) -> tuple[str | None, bool | None]:
    try:
      root = params.get_param_path()
      if not self.paths or self.root != root:
        self.root = root
        self.paths = tuple(os.path.join(root, k) for k in
                           ("IsOffroad", "ControlsReady", "CarParams", "CarParamsCache", "CarParamsPersistent", "CurrentRoute", SESSION_PARAM))
        self.identity_stamp = None
      stamp = tuple(_stamp(p) for p in self.paths)
      if self.identity_stamp != stamp:
        key = _identity(params)
        if key is None or stamp != tuple(_stamp(p) for p in self.paths):
          self.identity_stamp = None
          return None, None
        self.identity = key
        self.key = key.key
        self.path = _directory(params) / key.key
        self.identity_stamp = stamp
        self.record_stamp = None
        self.right, self.damaged = None, False
      key = self.key
      if key is None:
        return None, None
      if not self.identity.persistent:
        data = params.get(SESSION_PARAM)
        if data not in (f"{key}:L", f"{key}:R"):
          return key, None
        return key, data.endswith(":R")
      record = _stamp(self.path)
      if record is None:
        self.record_stamp, self.right, self.damaged = None, None, False
      elif record != self.record_stamp:
        with self.path.open("rb") as f:
          data = f.read(67)  # two-byte suffix, plus one byte to detect trailing data
        if record != _stamp(self.path):
          return None, None
        self.damaged = data not in (f"{key}:L".encode(), f"{key}:R".encode())
        self.right = None if self.damaged else data.endswith(b":R")
        self.record_stamp = record
      if self.damaged and not repair:
        return None, None
      return key, self.right
    except OSError:
      self.identity_stamp = None
      return None, None


def read_side(params) -> tuple[str | None, bool | None]:
  return SideReader().read(params)


def _sync_directory(directory):
  fd = os.open(directory, os.O_RDONLY | os.O_DIRECTORY)
  try:
    os.fsync(fd)
  finally:
    os.close(fd)


def _write_hint(params, identity, right):
  # Hints are never vehicle identity. A later drive must independently observe
  # the same side before a hint can be used.
  directory = _directory(params) / "hints"
  if directory.is_symlink() or directory.parent.is_symlink():
    return False
  directory.mkdir(mode=0o700, parents=True, exist_ok=True)
  _sync_directory(directory.parent)
  _sync_directory(directory.parent.parent)
  name = digest(["driver-side-hint-v1", identity.platform, identity.firmware]) + ".json"
  record = {"version": 1, "platform": identity.platform, "firmware": identity.firmware, "right": right}
  envelope = {"record": record, "sha256": digest(record)}
  with tempfile.NamedTemporaryFile(mode="w", dir=directory, delete=False) as tmp:
    try:
      json.dump(envelope, tmp, sort_keys=True, separators=(",", ":"))
      tmp.flush()
      os.fsync(tmp.fileno())
      if _identity(params) != identity:
        return False
      os.replace(tmp.name, directory / name)
    finally:
      Path(tmp.name).unlink(missing_ok=True)
  _sync_directory(directory)
  return True


def _matching_hint(params, identity, observed):
  directory = _directory(params) / "hints"
  matches = set()
  try:
    if not directory.is_dir() or directory.is_symlink() or directory.parent.is_symlink():
      return False
    paths = list(directory.glob("*.json"))
    if len(paths) > 256:
      return False
    for path in paths:
      try:
        if path.is_symlink() or not path.is_file() or path.stat().st_size > 128 * 1024:
          continue
        envelope = json.loads(path.read_text())
        record = envelope.get("record")
        if (not isinstance(record, dict) or set(record) != {"version", "platform", "firmware", "right"}
            or envelope.get("sha256") != digest(record) or record["version"] != 1
            or record["platform"] != identity.platform or type(record["right"]) is not bool):
          continue
        fw = record["firmware"]
        if (not isinstance(fw, dict) or not all(isinstance(k, str) and re.fullmatch(r"[0-9a-f]{64}", k)
            and isinstance(v, str) and re.fullmatch(r"[0-9a-f]{64}", v) for k, v in fw.items())):
          continue
        expected = digest(["driver-side-hint-v1", identity.platform, fw]) + ".json"
        if path.name != expected or not compatible(fw, identity.firmware):
          continue
        # Weak evidence is only a candidate. Current DM observations are still
        # required, including when there is no firmware evidence.
        weak_match = ((not fw and not identity.firmware) or
                      (min(len(fw), len(identity.firmware)) == 1 and bool(fw.keys() & identity.firmware.keys())))
        if not matching_config(fw, identity.firmware) and not weak_match:
          continue
        matches.add(record["right"])
      except (OSError, ValueError, TypeError, AttributeError, RecursionError):
        continue
    # A stale hint from a different firmware subset cannot veto a fresh,
    # independently confirmed observation. Opposite hints never select a side.
    return observed in matches
  except (OSError, ValueError, TypeError, AttributeError, RecursionError):
    return False


def _session_write(params, identity, right, *, automatic=False):
  # Serialize automatic restoration with manual changes. Manual choices always
  # win, including when they arrive while an automatic restoration is pending.
  directory = _directory(params)
  try:
    if directory.is_symlink():
      return False
    directory.mkdir(mode=0o700, exist_ok=True)
    lock = os.open(directory / ".session.lock", os.O_CREAT | os.O_RDWR | os.O_NOFOLLOW, 0o600)
    try:
      fcntl.flock(lock, fcntl.LOCK_EX | (fcntl.LOCK_NB if automatic else 0))
      if _identity(params) != identity:
        return False
      current = params.get(SESSION_PARAM)
      if automatic:
        if current is not None and current.startswith(identity.key + ":"):
          return False
      elif not _write_hint(params, identity, right):
        return False
      if _identity(params) != identity:
        return False
      value = f"{identity.key}:{'R' if right else 'L'}"
      params.put(SESSION_PARAM, value, block=True)
      return params.get(SESSION_PARAM) == value and _identity(params) == identity
    finally:
      os.close(lock)
  except (OSError, RuntimeError, ValueError):
    return False


def set_side(params, key: str, right: bool, *, initial=False) -> bool:
  identity = _identity(params)
  if not key or type(right) is not bool or identity is None or identity.key != key:
    return False
  if not identity.persistent:
    return False if initial else _session_write(params, identity, right)
  if SideReader().read(params, repair=not initial)[0] != key:
    return False
  directory = _directory(params)
  try:
    directory.mkdir(mode=0o700, exist_ok=True)
    _sync_directory(directory.parent)
    with tempfile.NamedTemporaryFile(dir=directory, delete=False) as tmp:
      try:
        tmp.write(f"{key}:{'R' if right else 'L'}".encode())
        tmp.flush()
        os.fsync(tmp.fileno())
        if _identity(params) != identity:
          return False
        # No check-then-replace race: a concurrent manual choice always wins.
        if initial:
          os.link(tmp.name, directory / key)
        else:
          os.replace(tmp.name, directory / key)
      finally:
        Path(tmp.name).unlink(missing_ok=True)
    _sync_directory(directory)
    return True
  except OSError:
    return False


class DriverSide:
  def __init__(self, params):
    self.params = params
    self.reader = SideReader()
    self.key: str | None = None
    self.hint_check = None
    self.hint_checked_at = 0.
    self.params.remove("IsRhdDetected")

  def refresh(self, dm):
    key, right = self.reader.read(self.params)
    if key is not None and self.reader.identity.persistent and self.params.get(SESSION_PARAM) is not None:
      # Never revive a VIN-less choice after a VIN has been observed.
      self.params.remove(SESSION_PARAM)
    if key != self.key:
      self.params.remove("IsRhdDetected")
      dm.reset_wheel_position()
      self.key = key
    dm.fixed_side = right

  def applied(self, dm):
    # The legacy key is an output only. A pending control disengagement may
    # keep the old seat active even after a manual selection was persisted.
    self.confirm(dm)
    cached = self.params.get("IsRhdDetected")
    if self.key is None or dm.fixed_side is None:
      if cached is not None:
        self.params.remove("IsRhdDetected")
      return
    actual = bool(dm.wheel_on_right)
    if cached != actual:
      identity = _identity(self.params)
      if identity is not None and identity.key == self.key:
        self.params.put_bool("IsRhdDetected", actual, block=True)
      else:
        self.params.remove("IsRhdDetected")

  def confirm(self, dm):
    if not self.key or dm.fixed_side is not None:
      return
    stats = dm.wheelpos_offsetter
    if stats.filtered_stat.n < dm.settings._WHEELPOS_FILTER_MIN_COUNT:
      return
    # Only latch a decisive result shared by raw and filtered observations.
    # Ambiguous observations still use upstream's live seat selection.
    right = bool(dm.wheel_on_right)
    if all((v >= .8 if right else v <= .2) for v in (stats.raw_stat.M, stats.filtered_stat.M)):
      identity = self.reader.identity
      if identity.persistent:
        set_side(self.params, self.key, right, initial=True)
      elif self._check_hint(identity, right):
        _session_write(self.params, identity, right, automatic=True)
      self.refresh(dm)

  def _check_hint(self, identity, right):
    directory = _directory(self.params) / "hints"
    try:
      info = directory.stat()
      stamp = (info.st_dev, info.st_ino, info.st_mtime_ns, info.st_ctime_ns)
    except OSError:
      stamp = None
    check = (identity, right, stamp)
    now = time.monotonic()
    if self.hint_check == check and now - self.hint_checked_at < 5.:
      return False
    self.hint_check, self.hint_checked_at = check, now
    return _matching_hint(self.params, identity, right)
