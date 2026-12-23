from pathlib import Path
from unittest.mock import patch

import tempfile
import unittest

from openpilot.common.parameterized import parameterized
from opendbc.car.structs import car

from openpilot.common.params import Params
from openpilot.selfdrive.monitoring.driver_side import DriverSide, read_side, set_side
from openpilot.selfdrive.monitoring.policy import DriverMonitoring
from openpilot.selfdrive.monitoring.test_monitoring import make_msg

VIN_A = "ABCDEFGH123456789"
VIN_B = "ABCDEFGH123456780"


def connect(params, vin=VIN_A):
  cp = car.CarParams.new_message(carVin=vin, carFingerprint="test", brand="hyundai")
  raw = cp.to_bytes()
  for key in ("CarParams", "CarParamsCache", "CarParamsPersistent"):
    params.put(key, raw, block=True)
  params.put_bool("ControlsReady", True, block=True)
  return read_side(params)[0]


def observe(dm, probability, *, engaged=False, demo=False, speed=20., face=True):
  msg = make_msg(face)
  msg.rightDriverData = msg.leftDriverData
  msg.wheelOnRightProb = probability
  dm._update_states(msg, [0., 0., 0.], speed, engaged, False, demo)


class TestDriverSide(unittest.TestCase):
  def setUp(self):
    directory = tempfile.TemporaryDirectory()
    self.addCleanup(directory.cleanup)
    self.root = Path(directory.name)

  @parameterized.expand([False, True])
  def test_first_detection_and_restart(self, right):
    params = Params(str(self.root))
    params.put_bool("IsRhdDetected", not right, block=True)
    key = connect(params)
    assert key and read_side(params) == (key, None)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    for _ in range(dm.settings._WHEELPOS_FILTER_MIN_COUNT-1):
      observe(dm, float(right))
    seat.applied(dm)
    assert read_side(params) == (key, None)
    assert params.get("IsRhdDetected") is None
    for _ in range(10):
      observe(dm, float(right))
      seat.applied(dm)
    assert read_side(params) == (key, right)
    reboot = DriverMonitoring()
    restored = DriverSide(Params(str(self.root)))
    restored.refresh(reboot)
    for _ in range(400):
      observe(reboot, float(not right))
      restored.applied(reboot)
    assert reboot.wheel_on_right == right and reboot.wheelpos_offsetter.filtered_stat.n == 0
    assert params.get("IsRhdDetected") is right
    assert read_side(params) == (key, right)

  def test_manual_wins_between_detection_and_install(self):
    params = Params(str(self.root))
    key = connect(params)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    for _ in range(350):
      observe(dm, 1.)
    import os
    link = os.link

    def race(src, dst):
      assert set_side(params, key, False)
      link(src, dst)

    with patch('openpilot.selfdrive.monitoring.driver_side.os.link', side_effect=race):
      seat.applied(dm)
    assert dm.fixed_side is False and read_side(params) == (key, False)

  def test_car_change_and_reconnect(self):
    params = Params(str(self.root))
    a = connect(params)
    assert set_side(params, a, True)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    observe(dm, 0.)
    assert dm.wheel_on_right
    b = connect(params, VIN_B)
    assert a != b and not set_side(params, a, True)
    seat.refresh(dm)
    assert dm.fixed_side is None and read_side(params) == (b, None)
    observe(dm, 0.)
    assert not dm.wheel_on_right
    assert set_side(params, b, False)
    assert connect(params) == a and read_side(params) == (a, True)
    assert connect(params, VIN_B) == b and read_side(params) == (b, False)
    assert not any(VIN_A in p.name or VIN_B in p.name for p in self.root.rglob('*'))

  @parameterized.expand(["X"*17, "I"*17, "TEST", "abcdefghi12345678"])
  def test_bad_identity(self, invalid):
    params = Params(str(self.root))
    a = connect(params)
    assert set_side(params, a, True)
    assert connect(params, invalid) is None and not set_side(params, a, False)
    assert read_side(params) == (None, None)

  def test_stale_identity_and_damaged_record(self):
    params = Params(str(self.root))
    key = connect(params)
    assert set_side(params, key, False)
    for name in ("CarParams", "CarParamsCache", "CarParamsPersistent"):
      params.put(name, b"bad", block=True)
      assert read_side(params) == (None, None) and not set_side(params, key, True)
      connect(params)
    params.put_bool("IsOffroad", True, block=True)
    assert read_side(params) == (None, None)
    params.put_bool("IsOffroad", False, block=True)
    params.put_bool("ControlsReady", False, block=True)
    assert read_side(params) == (None, None)
    connect(params)
    next(self.root.rglob(key)).write_bytes(b"other:R")
    assert read_side(params) == (None, None) and not set_side(params, key, True, initial=True)

  def test_ineligible_and_ambiguous_evidence(self):
    params = Params(str(self.root))
    key = connect(params)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    for _ in range(350):
      observe(dm, 1., face=False)
      observe(dm, 1., speed=0.)
      observe(dm, 1., demo=True)
    assert dm.wheelpos_offsetter.filtered_stat.n == 0
    for _ in range(350):
      observe(dm, .52)
    seat.applied(dm)
    assert read_side(params) == (key, None)
    assert connect(params, VIN_B) != key
    seat.refresh(dm)
    assert dm.wheelpos_offsetter.filtered_stat.n == 0

  def test_upstream_engagement_guard(self):
    dm = DriverMonitoring()
    observe(dm, 0.)
    dm.fixed_side = True
    observe(dm, 1., engaged=True)
    assert not dm.wheel_on_right
    observe(dm, 1.)
    assert dm.wheel_on_right

  def test_cache_mirrors_applied_side_and_never_restores_it(self):
    params = Params(str(self.root))
    key = connect(params)
    params.put_bool("IsRhdDetected", True, block=True)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    assert dm.fixed_side is None and params.get("IsRhdDetected") is None
    assert set_side(params, key, False)
    seat.refresh(dm)
    observe(dm, 1.)
    seat.applied(dm)
    assert params.get("IsRhdDetected") is False
    assert set_side(params, key, True)
    seat.refresh(dm)
    observe(dm, 1., engaged=True)
    seat.applied(dm)
    assert params.get("IsRhdDetected") is False and read_side(params) == (key, True)
    observe(dm, 1.)
    seat.applied(dm)
    assert params.get("IsRhdDetected") is True
    params.put_bool("IsRhdDetected", False, block=True)
    seat.refresh(dm)
    observe(dm, 0.)
    seat.applied(dm)
    assert dm.fixed_side is True and params.get("IsRhdDetected") is True
    params.remove("CarParamsCache")
    seat.refresh(dm)
    assert dm.fixed_side is None and params.get("IsRhdDetected") is None
    connect(params, VIN_B)
    seat.refresh(dm)
    assert dm.fixed_side is None and params.get("IsRhdDetected") is None

  def test_corruption_preserves_manual_repair_only(self):
    from openpilot.selfdrive.monitoring.driver_side import SideReader
    params = Params(str(self.root))
    key = connect(params)
    assert set_side(params, key, True)
    reader = SideReader()
    path = next(self.root.rglob(key))
    for bad in (b"", b"R", b"other:R", f"{key}:L\n".encode(), b"\xff"*1000):
      path.write_bytes(bad)
      assert reader.read(params) == (None, None)
      assert reader.read(params, repair=True) == (key, None) and reader.damaged
      assert not set_side(params, key, True, initial=True)
      assert path.read_bytes() == bad
      assert set_side(params, key, False)
      assert reader.read(params) == (key, False) and not reader.damaged

  def test_live_change_detection_and_cache_misses(self):
    from openpilot.selfdrive.monitoring import driver_side
    params = Params(str(self.root))
    key = connect(params)
    reader = driver_side.SideReader()
    with patch.object(driver_side, "_identity", wraps=driver_side._identity) as parse:
      for _ in range(20):
        assert reader.read(params) == (key, None)
      assert parse.call_count == 1
    assert set_side(params, key, True)
    assert reader.read(params) == (key, True)
    assert set_side(params, key, False)
    assert reader.read(params) == (key, False)
    path = next(self.root.rglob(key))
    path.write_bytes(f"{key}:?".encode())
    assert reader.read(params) == (None, None)
    path.unlink()
    assert reader.read(params) == (key, None)
    assert set_side(params, key, True)
    assert reader.read(params) == (key, True)
    other = connect(params, VIN_B)
    assert reader.read(params) == (other, None)
    assert not set_side(params, key, False)

  def test_manager_and_card_transitions(self):
    from openpilot.common.params import ParamKeyFlag
    from openpilot.selfdrive.monitoring.driver_side import SideReader
    params = Params(str(self.root))
    reader = SideReader()
    key = connect(params)
    assert set_side(params, key, True)
    assert reader.read(params) == (key, True)
    params.clear_all(ParamKeyFlag.CLEAR_ON_OFFROAD_TRANSITION)
    assert reader.read(params) == (None, None)
    params.clear_all(ParamKeyFlag.CLEAR_ON_ONROAD_TRANSITION)
    assert params.get("CarParams") is None
    cached = params.get("CarParamsPersistent")
    assert cached and cached == params.get("CarParamsCache")
    params.put("CarParams", cached, block=True)
    assert reader.read(params) == (None, None)
    params.put_bool("ControlsReady", True, block=True)
    assert reader.read(params) == (key, True)
    params.clear_all(ParamKeyFlag.CLEAR_ON_MANAGER_START)
    assert params.get("CarParamsPersistent") == cached
    assert params.get("CarParamsCache") is None
    assert reader.read(params) == (None, None)
    connect(params, VIN_B)
    for name in ("CarParamsCache", "CarParamsPersistent", "CarParams"):
      params.put(name, cached, block=True)
      assert reader.read(params) == (None, None)
      assert not set_side(params, key, False)
      connect(params, VIN_B)
    connect(params)
    assert reader.read(params) == (key, True)

  def test_failed_publish_and_directory_sync(self):
    import os
    import stat
    params = Params(str(self.root))
    key = connect(params)
    sync = os.fsync
    operations = []

    def record(fd):
      operations.append("dir" if stat.S_ISDIR(os.fstat(fd).st_mode) else "file")
      sync(fd)

    with patch("os.fsync", side_effect=record):
      assert set_side(params, key, False, initial=True)
      assert set_side(params, key, True)
    assert operations == ["dir", "file", "dir"]*2
    for step in ("os.replace", "os.link"):
      with patch(step, side_effect=OSError("interrupted")):
        if step == "os.link":
          next(self.root.rglob(key)).unlink()
          assert not set_side(params, key, True, initial=True)
          assert read_side(params) == (key, None)
        else:
          assert not set_side(params, key, False)
          assert read_side(params) == (key, True)
    assert set_side(params, key, True)
    for index in range(3):
      effects = [None]*index + [OSError("sync failed")]
      with patch("os.fsync", side_effect=effects):
        assert not set_side(params, key, False)
      # After rename the new record is visible, but persistence was not acknowledged.
      assert read_side(params) == (key, index != 2)
    assert set_side(params, key, False)

  def test_vinless_choice_is_scoped_to_current_route_and_platform(self):
    from openpilot.common.params import ParamKeyFlag
    from openpilot.selfdrive.monitoring.driver_side import SESSION_PARAM
    from opendbc.car.vin import VIN_UNKNOWN
    params = Params(str(self.root))
    fallback = connect(params, VIN_UNKNOWN)
    assert fallback and read_side(params) == (fallback, None)
    assert set_side(params, fallback, False)
    params.clear_all(ParamKeyFlag.CLEAR_ON_OFFROAD_TRANSITION)
    assert connect(params, VIN_UNKNOWN) != fallback
    assert read_side(params)[1] is None
    params.put("CurrentRoute", "00000001--123456789a", block=True)
    key = read_side(params)[0]
    assert key and read_side(params) == (key, None)
    assert not set_side(params, key, True, initial=True)
    assert set_side(params, key, True)
    assert not (self.root.parent / (self.root.name + "_driver_side")).exists()
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    observe(dm, 0.)
    seat.applied(dm)
    assert dm.fixed_side is True and dm.wheel_on_right
    assert params.get("IsRhdDetected") is True
    restarted = DriverSide(Params(str(self.root)))
    restarted.refresh(DriverMonitoring())
    assert read_side(params) == (key, True)
    params.put("CurrentRoute", "00000002--123456789a", block=True)
    other = read_side(params)[0]
    assert other and other != key and read_side(params) == (other, None)
    assert not set_side(params, key, False)
    assert set_side(params, other, False)
    params.clear_all(ParamKeyFlag.CLEAR_ON_OFFROAD_TRANSITION)
    assert params.get(SESSION_PARAM) is None
    params.clear_all(ParamKeyFlag.CLEAR_ON_ONROAD_TRANSITION)
    assert params.get("CurrentRoute") is None
    params.put("CurrentRoute", "00000003--123456789a", block=True)
    assert connect(params, VIN_UNKNOWN) != other
    assert read_side(params)[1] is None

  def test_late_vin_never_promotes_or_reuses_weak_choice(self):
    from openpilot.selfdrive.monitoring.driver_side import SESSION_PARAM
    from opendbc.car.vin import VIN_UNKNOWN
    params = Params(str(self.root))
    params.put("CurrentRoute", "00000001--123456789a", block=True)
    weak = connect(params, VIN_UNKNOWN)
    assert weak and set_side(params, weak, True)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    assert dm.fixed_side is True
    strong = connect(params, VIN_A)
    assert strong != weak
    seat.refresh(dm)
    assert dm.fixed_side is None and params.get(SESSION_PARAM) is None
    assert read_side(params) == (strong, None)
    assert not set_side(params, weak, False)
    connect(params, VIN_UNKNOWN)
    seat.refresh(dm)
    assert dm.fixed_side is None and read_side(params) == (weak, None)

  def test_late_vin_preserves_engaged_monitoring_until_disengaged(self):
    from opendbc.car.vin import VIN_UNKNOWN
    params = Params(str(self.root))
    params.put("CurrentRoute", "00000001--123456789a", block=True)
    weak = connect(params, VIN_UNKNOWN)
    assert weak is not None and set_side(params, weak, True)
    strong = connect(params, VIN_A)
    assert strong is not None and set_side(params, strong, False)
    connect(params, VIN_UNKNOWN)
    seat, dm = DriverSide(params), DriverMonitoring()
    seat.refresh(dm)
    observe(dm, 1.)
    assert dm.wheel_on_right
    connect(params, VIN_A)
    seat.refresh(dm)
    observe(dm, 0., engaged=True)
    seat.applied(dm)
    assert dm.fixed_side is False and dm.wheel_on_right
    assert params.get("IsRhdDetected") is True
    observe(dm, 0., engaged=False)
    seat.applied(dm)
    assert not dm.wheel_on_right and params.get("IsRhdDetected") is False

  def test_invalid_route_and_malformed_vin_fail_closed(self):
    from opendbc.car.vin import VIN_UNKNOWN
    params = Params(str(self.root))
    for route in ("old", "00000001--123456789A", "../123456789a"):
      params.put("CurrentRoute", route, block=True)
      assert connect(params, VIN_UNKNOWN) is None
    params.put("CurrentRoute", "00000001--123456789a", block=True)
    assert connect(params, "BADVIN") is None
    assert connect(params, "X"*17) is None
    assert connect(params, "") is not None
    key = read_side(params)[0]
    assert key is not None
    assert set_side(params, key, False)
    params.put_bool("ControlsReady", False, block=True)
    assert read_side(params) == (None, None)
