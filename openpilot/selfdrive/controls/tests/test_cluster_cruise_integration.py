"""Integration checks for cruise requests, planner arbitration and longitudinal control."""
import importlib
import importlib.util
import math
import unittest

from opendbc.car.structs import car
from openpilot.cereal import custom, log
from openpilot.common.constants import CV
from openpilot.selfdrive.car.cruise import CRUISE_LONG_PRESS, IMPERIAL_INCREMENT, VCruiseHelper
from openpilot.selfdrive.controls.lib.cluster_cruise import QUALIFIED_PLATFORMS
from openpilot.selfdrive.controls.lib.cluster_cruise import ClusterCruise
from openpilot.selfdrive.controls.lib.longcontrol import LongControl, LongCtrlState

Button = car.CarState.ButtonEvent
ButtonType = Button.Type


class TestCruiseButtons(unittest.TestCase):
  def setUp(self):
    self.cp = car.CarParams(pcmCruise=False, openpilotLongitudinalControl=True)
    self.cp_sp = custom.CarParamsSP(pcmCruiseSpeed=False)
    self.helper = VCruiseHelper(self.cp, self.cp_sp)
    # The helper currently references a module-level timer dictionary.
    self.helper.enable_button_timers = dict.fromkeys(self.helper.enable_button_timers, 0)
    self.helper.custom_acc_enabled = False

  @staticmethod
  def state(button=None, pressed=False, standstill=False):
    cs = car.CarState(vEgo=20., cruiseState={"available": True, "standstill": standstill})
    if button is not None:
      cs.buttonEvents = [Button(type=button, pressed=pressed)]
    return cs

  def engage(self, metric):
    self.helper.initialize_v_cruise(self.state(), 70)
    self.helper.update_v_cruise(self.state(), False, metric)
    self.helper.update_v_cruise(self.state(), True, metric)
    self.helper.update_v_cruise(self.state(), True, metric)

  def test_short_press_and_standstill_resume(self):
    for metric in (True, False):
      with self.subTest(metric=metric):
        self.setUp()
        self.engage(metric)
        initial = self.helper.v_cruise_kph
        increment = 1. if metric else IMPERIAL_INCREMENT
        self.helper.update_v_cruise(self.state(ButtonType.accelCruise, True), True, metric)
        self.assertEqual(self.helper.v_cruise_kph, initial)
        self.helper.update_v_cruise(self.state(ButtonType.accelCruise), True, metric)
        self.assertAlmostEqual(self.helper.v_cruise_kph, round(initial + increment, 1))
        self.helper.update_v_cruise(self.state(ButtonType.decelCruise, True), True, metric)
        self.helper.update_v_cruise(self.state(ButtonType.decelCruise), True, metric)
        self.assertAlmostEqual(self.helper.v_cruise_kph, initial)
        self.helper.update_v_cruise(self.state(ButtonType.accelCruise, True, True), True, metric)
        self.helper.update_v_cruise(self.state(ButtonType.accelCruise, False, True), True, metric)
        self.assertAlmostEqual(self.helper.v_cruise_kph, initial)

  def test_cancel_and_resume_preserve_driver_setting(self):
    self.engage(True)
    self.helper.update_v_cruise(self.state(ButtonType.accelCruise, True), True, True)
    self.helper.update_v_cruise(self.state(ButtonType.accelCruise), True, True)
    setting = self.helper.v_cruise_kph
    self.helper.update_v_cruise(self.state(ButtonType.cancel, True), False, True)
    self.helper.update_v_cruise(self.state(ButtonType.cancel), False, True)
    self.helper.update_v_cruise(self.state(), False, True)
    self.helper.initialize_v_cruise(self.state(ButtonType.resumeCruise, True), 40)
    self.assertEqual(self.helper.v_cruise_kph, setting)
    self.helper.update_v_cruise(self.state(ButtonType.resumeCruise), True, True)
    self.helper.update_v_cruise(self.state(), True, True)
    self.assertEqual(self.helper.v_cruise_kph, setting)
    self.assertEqual(self.helper.v_cruise_cluster_kph, setting)

  def test_long_press_and_gas_set(self):
    for metric in (True, False):
      with self.subTest(metric=metric):
        self.setUp()
        self.engage(metric)
        initial = self.helper.v_cruise_kph
        increment = 5. * (1. if metric else IMPERIAL_INCREMENT)
        expected = (math.ceil(initial / increment) * increment if initial % increment else initial + increment)
        self.helper.update_v_cruise(self.state(ButtonType.accelCruise, True), True, metric)
        for _ in range(CRUISE_LONG_PRESS):
          self.helper.update_v_cruise(self.state(), True, metric)
        self.assertAlmostEqual(self.helper.v_cruise_kph, expected)
        self.helper.update_v_cruise(self.state(ButtonType.accelCruise), True, metric)
        self.assertAlmostEqual(self.helper.v_cruise_kph, expected)
        self.helper.update_v_cruise(self.state(ButtonType.decelCruise, True), True, metric)
        cs = self.state(ButtonType.decelCruise)
        cs.gasPressed = True
        cs.vEgo = 25.
        self.helper.update_v_cruise(cs, True, metric)
        self.assertEqual(self.helper.v_cruise_kph, round(25. * CV.MS_TO_KPH, 1))


class TestLongControl(unittest.TestCase):
  def test_limits_stop_resume_and_cancel(self):
    cp = car.CarParams(stopAccel=-1.)
    cp.longitudinalTuning.kiBP = [0., 30.]
    cp.longitudinalTuning.kiV = [0.1, 0.1]
    ctrl = LongControl(cp, custom.CarParamsSP())
    cs = car.CarState(vEgo=20., aEgo=0., cruiseState={"standstill": False})
    for target in (4., -5., 0.5):
      output = ctrl.update(True, cs, target, False, (-2., 1.))
      self.assertGreaterEqual(output, -2.)
      self.assertLessEqual(output, 1.)
      self.assertEqual(ctrl.long_control_state, LongCtrlState.pid)
    cs.vEgo = 0.
    output = ctrl.update(True, cs, 0., True, (-2., 1.))
    self.assertEqual(ctrl.long_control_state, LongCtrlState.stopping)
    self.assertLessEqual(output, 0.)
    ctrl.update(True, cs, 0.5, False, (-2., 1.))
    self.assertEqual(ctrl.long_control_state, LongCtrlState.pid)
    self.assertEqual(ctrl.update(False, cs, 1., False, (-2., 1.)), 0.)
    self.assertEqual(ctrl.long_control_state, LongCtrlState.off)


SOLVER_MODULE = "openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.acados_ocp_solver_pyx"


def planner_messages(speed=20., target=90., force=False, lead=False):
  model = log.ModelDataV2()
  model.position.x = [0., speed * 10.]
  model.position.t = [0., 10.]
  model.velocity.x = [speed, speed]
  model.orientationRate.z = [1e-6, 1e-6]
  model.action.desiredAcceleration = 2.
  model.init("leadsV3", 3)
  radar = log.RadarState()
  if lead:
    radar.leadOne = log.RadarState.LeadData(present=True, dRel=22., vLead=10., aLeadK=0., aLeadTau=1.5)
  return {
    "carState": car.CarState(vEgo=speed, aEgo=0., vCruise=target, vCruiseCluster=target),
    "carControl": car.CarControl(enabled=True, longActive=True),
    "controlsState": log.ControlsState(longControlState=LongCtrlState.pid, forceDecel=force),
    "selfdriveState": log.SelfdriveState(enabled=True, personality=log.LongitudinalPersonality.standard),
    "vehicleParameters": log.VehicleParameters(),
    "modelV2": model,
    "radarState": radar,
    "carStateSP": custom.CarStateSP(),
    "liveMapDataSP": custom.LiveMapDataSP(),
    "gpsLocation": log.GpsLocationData(),
    "gpsLocationExternal": log.GpsLocationData(),
  }


class TestPlannerIntegration(unittest.TestCase):
  def test_unqualified_planner_force_and_lead(self):
    if importlib.util.find_spec(SOLVER_MODULE) is None:
      self.skipTest("Native acados solver is not built")
    module = importlib.import_module("openpilot.selfdrive.controls.lib.longitudinal_planner")
    cp = car.CarParams(carFingerprint="HYUNDAI_IONIQ_5", openpilotLongitudinalControl=True,
                       pcmCruise=False, longitudinalActuatorDelay=0.2)
    self.assertNotIn(cp.carFingerprint, QUALIFIED_PLATFORMS)
    planner = module.LongitudinalPlanner(cp, custom.CarParamsSP(), init_v=20.)
    self.assertIsNone(planner.cluster_cruise)
    free = planner_messages()
    for _ in range(20):
      planner.update(free)
    free_accel = planner.output_a_target
    self.assertGreater(free_accel, 0.)
    for _ in range(20):
      planner.update(planner_messages(lead=True))
    self.assertLess(planner.output_a_target, free_accel)
    for _ in range(20):
      planner.update(planner_messages(force=True))
    self.assertLess(planner.output_a_target, 0.)
    self.assertGreaterEqual(planner.output_a_target, -3.5)
    ctrl = LongControl(cp, custom.CarParamsSP())
    ctrl.update(False, free["carState"], planner.output_a_target, planner.output_should_stop, (-2., 1.))
    self.assertEqual(ctrl.long_control_state, LongCtrlState.off)

  def test_offline_candidate_with_native_planner_and_control(self):
    if importlib.util.find_spec(SOLVER_MODULE) is None:
      self.skipTest("Native acados solver is not built")
    module = importlib.import_module("openpilot.selfdrive.controls.lib.longitudinal_planner")
    cp = car.CarParams(carFingerprint="HYUNDAI_IONIQ_5", openpilotLongitudinalControl=True,
                       pcmCruise=False, longitudinalActuatorDelay=0.2, stopAccel=-1.)
    cp.longitudinalTuning.kiBP = [0., 30.]
    cp.longitudinalTuning.kiV = [0.1, 0.1]
    self.assertNotIn(cp.carFingerprint, QUALIFIED_PLATFORMS)

    class Messages(dict):
      def __init__(self):
        super().__init__(planner_messages())
        self.alive = {"speedStateSP": True}
        self.valid = {"speedStateSP": True}
        self.logMonoTime = {"modelV2": 1, "speedStateSP": 1}
        self["speedStateSP"] = custom.SpeedStateSP(
          platform="HYUNDAI_IONIQ_5", supported=True, observed=True, active=True,
          clusterRequested=True, temporary=True)

    def simulate(use_candidate):
      planner = module.LongitudinalPlanner(cp, custom.CarParamsSP(), init_v=85. / 3.6)
      self.assertIsNone(planner.cluster_cruise)
      # Exercise the candidate as an offline input to the unmodified planner.
      candidate = ClusterCruise(cp) if use_candidate else None
      controller = LongControl(cp, custom.CarParamsSP())
      sm = Messages()
      speed, acceleration, display = 85. / 3.6, 0., 85.
      errors = []
      for i in range(1600):
        stamp = 10_000_000_000 + i * 50_000_000
        sm.logMonoTime.update(modelV2=stamp, speedStateSP=stamp)
        display += .5 * (speed * 3.6 + 3. - display)
        state = sm["speedStateSP"]
        state.wheelKph = speed * 3.6
        state.observedKph = round(display)
        state.displayKph = state.observedKph
        sm["carState"] = car.CarState(vEgo=speed, aEgo=acceleration, vCruise=85., vCruiseCluster=85., canValid=True)
        ceiling = candidate.update(sm, 85. / 3.6) if candidate is not None else 85. / 3.6
        self.assertLessEqual(ceiling, 85. / 3.6)
        sm["carState"].vCruise = ceiling * 3.6
        sm["modelV2"].position.x = [0., speed * 10.]
        sm["modelV2"].velocity.x = [speed, speed]
        planner.update(sm)
        command = controller.update(True, sm["carState"], planner.output_a_target, planner.output_should_stop, (-3.5, 2.))
        self.assertTrue(-3.5 <= command <= 2.)
        acceleration = float(acceleration + .1 * (command - acceleration))
        speed = float(max(0., speed + acceleration * .05))
        if i >= 1400:
          errors.append(abs(state.observedKph - 85.))
      return sum(errors) / len(errors)

    before, after = simulate(False), simulate(True)
    print(f"Native planner and controller display mismatch {before:.2f} -> {after:.2f} km/h")
    self.assertGreater(before, 1.5)
    self.assertLess(after, 1.1)
    self.assertLess(after, before * .5)
