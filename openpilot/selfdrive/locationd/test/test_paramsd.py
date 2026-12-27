import random
import time
from unittest.mock import MagicMock
import numpy as np

from openpilot.common.test import OpenpilotTestCase
from openpilot.cereal import messaging
from openpilot.selfdrive.locationd.paramsd import retrieve_initial_vehicle_params
from openpilot.selfdrive.locationd.models.car_kf import CarKalman
from openpilot.common.params import Params
from opendbc.car.structs import car


def get_random_vehicle_parameters(CP):
  msg = messaging.new_message("vehicleParameters")
  msg.vehicleParameters.steerRatio = (random.random() + 0.5) * CP.steerRatio
  msg.vehicleParameters.stiffnessFactor = random.random()
  msg.vehicleParameters.angleOffsetAverageDeg = random.random()
  msg.vehicleParameters.debugFilterState.std = [random.random() for _ in range(CarKalman.P_initial.shape[0])]
  return msg


class TestParamsd(OpenpilotTestCase):
  def test_read_saved_params(self):
    params = Params()

    CP = car.CarParams(carFingerprint="HONDA_CIVIC", steerRatio=15.38)

    msg = get_random_vehicle_parameters(CP)
    params.put("LiveParametersV2", msg.to_bytes(), block=True)
    params.put("CarParamsPrevRoute", CP.to_bytes(), block=True)

    sr, sf, offset, p_init = retrieve_initial_vehicle_params(params, CP, replay=True, debug=True)
    np.testing.assert_allclose(sr, msg.vehicleParameters.steerRatio)
    np.testing.assert_allclose(sf, msg.vehicleParameters.stiffnessFactor)
    np.testing.assert_allclose(offset, msg.vehicleParameters.angleOffsetAverageDeg)
    np.testing.assert_equal(p_init.shape, CarKalman.P_initial.shape)
    np.testing.assert_allclose(np.diagonal(p_init), msg.vehicleParameters.debugFilterState.std)


class TestSourceLearning(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    from openpilot.selfdrive.locationd.paramsd import MDPS_CACHE, SAS_CACHE
    self.cp = car.CarParams(carFingerprint="HYUNDAI_IONIQ_5", steerRatio=14.26)
    self.params = Params()
    self.params.put("CarParamsPrevRoute", self.cp.to_bytes(), block=True)
    self.sas = SAS_CACHE
    self.mdps = MDPS_CACHE
    self.params.remove(self.mdps)
    self.legacy = self.event("unknown", 14.56, -1.07).to_bytes()
    self.params.put(self.sas, self.legacy, block=True)

  @staticmethod
  def event(source, ratio, offset):
    msg = messaging.new_message("vehicleParameters")
    msg.narupilotSteeringSource = source
    msg.valid = True
    lp = msg.vehicleParameters
    lp.valid = lp.sensorValid = True
    lp.steerRatio, lp.angleOffsetAverageDeg, lp.stiffnessFactor = ratio, offset, 0.88
    return msg

  def learning(self, replay=False):
    from openpilot.selfdrive.locationd.paramsd import SourceLearners
    return SourceLearners(self.params, self.cp, replay, False)

  def test_switch_and_fallback_do_not_reuse_other_source(self):
    sources = self.learning()
    sources.select("sas")
    self.assertAlmostEqual(sources.learner.avg_angle_offset, -1.07, places=5)
    sources.select("mdps")
    self.assertAlmostEqual(sources.learner.avg_angle_offset, 0)
    self.assertAlmostEqual(sources.learner.x_initial[1], self.cp.steerRatio)
    sources.learner.active = True
    msg = self.event("mdps", 15.2, 0.63)
    sources.record(msg, msg.to_bytes(), False)
    sources.select("sas")
    self.assertAlmostEqual(sources.learner.avg_angle_offset, -1.07, places=5)
    self.assertFalse(sources.learner.active)
    sources.select("mdps")
    self.assertAlmostEqual(sources.learner.avg_angle_offset, 0.63, places=5)
    self.assertEqual(self.params.get(self.sas), self.legacy)
    self.assertIsNone(self.params.get(self.mdps))

  def test_restart_and_vehicle_identity(self):
    sources = self.learning()
    sources.select("mdps")
    sources.learner.active = True
    msg = self.event("mdps", 15.2, 0.63)
    sources.record(msg, msg.to_bytes(), True)
    deadline = time.monotonic() + 2
    while self.params.get(self.mdps) is None and time.monotonic() < deadline:
      time.sleep(0.01)
    self.assertIsNotNone(self.params.get(self.mdps))
    sr, stiffness, offset, _ = retrieve_initial_vehicle_params(self.params, self.cp, False, False, mdps=True)
    np.testing.assert_allclose([sr, stiffness, offset], [15.2, 1, 0.63])
    self.assertEqual(self.params.get(self.sas), self.legacy)
    self.cp.carFingerprint = "OTHER"
    sr, _, offset, _ = retrieve_initial_vehicle_params(self.params, self.cp, False, False, mdps=True)
    self.assertEqual((sr, offset), (self.cp.steerRatio, 0))

  def test_reject_bad_source_and_invalid_or_untrained_samples(self):
    for replay in (False, True):
      sources = self.learning(replay)
      for source, marker, valid, active in (("unknown", "unknown", True, True), ("mdps", "sas", True, True),
                                            ("mdps", "mdps", False, True), ("mdps", "mdps", True, False),
                                            ("sas", "mdps", True, True), ("sas", "sas", False, True)):
        sources.select(source)
        sources.learner.active = active
        msg = self.event(marker, 14.8, 0.27)
        msg.valid = valid
        sources.record(msg, msg.to_bytes(), True)
      if replay:
        sources.select("mdps")
        sources.learner.active = True
        msg = self.event("mdps", 15.0, 0.4)
        sources.record(msg, msg.to_bytes(), True)
    self.assertIsNone(self.params.get(self.mdps))
    self.assertEqual(self.params.get(self.sas), self.legacy)

  def test_corrupt_and_mislabelled_mdps_cache(self):
    prefix = self.cp.carFingerprint.encode() + b"\0"
    negative = self.event("mdps", 14., 0.)
    negative.vehicleParameters.stiffnessFactor = -1.
    for data in (b"broken", self.legacy, self.event("mdps", 80., 1.).to_bytes(), self.event("mdps", 14., float("nan")).to_bytes(),
                 self.event("mdps", 14., 1000.).to_bytes(), negative.to_bytes()):
      self.params.put(self.mdps, prefix + data, block=True)
      sr, stiffness, offset, _ = retrieve_initial_vehicle_params(self.params, self.cp, False, False, mdps=True)
      self.assertEqual((sr, stiffness, offset), (self.cp.steerRatio, 1., 0.))
      self.assertEqual(self.params.get(self.sas), self.legacy)

  def test_source_is_part_of_the_received_car_state(self):
    from openpilot.selfdrive.locationd.paramsd import ParamsSubMaster
    sm = ParamsSubMaster(["carState"], poll="carState")
    for source in ("sas", "mdps", "sas"):
      state = messaging.new_message("carState")
      state.narupilotSteeringSource = source
      sm.update_msgs(time.monotonic(), [state.as_reader()])
      self.assertEqual(sm.steering_source, source)

  def test_missed_transition_waits_for_a_checked_car_state(self):
    sources = self.learning()
    sources.select("mdps")
    sm = MagicMock(steering_source="sas", updated={"carState": True}, logMonoTime={"carState": 100})
    sm.all_checks.return_value = False
    self.assertFalse(sources.process(sm))
    sm.all_checks.return_value = True
    sm.updated["carState"] = False
    self.assertFalse(sources.process(sm))
    sm.updated["carState"] = True
    sm.__getitem__.return_value = car.CarState.new_message(vEgo=0.)
    self.assertTrue(sources.process(sm))
    self.assertEqual(sources.source, "sas")
