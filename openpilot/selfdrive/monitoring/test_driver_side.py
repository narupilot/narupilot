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

  @parameterized.expand(["", "0"*17, "X"*17, "I"*17, "TEST", "abcdefghi12345678"])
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
