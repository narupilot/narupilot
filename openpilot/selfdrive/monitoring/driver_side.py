"""One latched seat per VIN. Manual writes replace, detection only creates."""
import re
from dataclasses import dataclass
import os
from pathlib import Path
import stat
import tempfile

import capnp
from opendbc.car.structs import car
from opendbc.car.vin import VIN_UNKNOWN
from openpilot.common.narupilot_identity import anchors, digest, vin_key


SESSION_PARAM = "NarupilotDriverSideSession"
_ROUTE = re.compile(r"[0-9a-f]{8}--[0-9a-f]{10}")


@dataclass(frozen=True)
class Identity:
  key: str
  persistent: bool
  platform: str
  vin: str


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
      key = vin_key(vin)
      if key is not None:
        return Identity(key, True, cp.carFingerprint, vin)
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
      firmware = anchors([(int(f.address), int(f.subAddress), bytes(f.fwVersion).hex()) for f in cp.carFw])
      key = digest(["driver-side-session-v1", session, cp.brand, cp.carFingerprint, firmware, digest(raw.hex())])
      return Identity(key, False, cp.carFingerprint, vin)
  except (capnp.KjException, ValueError, UnicodeError, OverflowError):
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


def set_side(params, key: str, right: bool, *, initial=False) -> bool:
  identity = _identity(params)
  if not key or type(right) is not bool or identity is None or identity.key != key:
    return False
  if not identity.persistent:
    if initial:
      return False
    try:
      params.put(SESSION_PARAM, f"{key}:{'R' if right else 'L'}", block=True)
      return _identity(params) == identity
    except (OSError, RuntimeError):
      return False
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
    if not self.key or not self.reader.identity.persistent or dm.fixed_side is not None:
      return
    stats = dm.wheelpos_offsetter
    if stats.filtered_stat.n < dm.settings._WHEELPOS_FILTER_MIN_COUNT:
      return
    # Only latch a decisive result shared by raw and filtered observations.
    # Ambiguous observations still use upstream's live seat selection.
    right = bool(dm.wheel_on_right)
    if all((v >= .8 if right else v <= .2) for v in (stats.raw_stat.M, stats.filtered_stat.M)):
      set_side(self.params, self.key, right, initial=True)
      self.refresh(dm)
