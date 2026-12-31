"""Integration checks for cruise requests, planner arbitration and longitudinal control."""
import importlib
import importlib.util
import math
import unittest
from types import SimpleNamespace
from unittest.mock import patch

from opendbc.car.structs import car
from openpilot.cereal import custom, log
from openpilot.common.constants import CV
from openpilot.selfdrive.car.cruise import CRUISE_LONG_PRESS, IMPERIAL_INCREMENT, VCruiseHelper
from openpilot.selfdrive.controls.lib.cluster_cruise import ClusterCruise
from openpilot.selfdrive.controls.lib.longcontrol import LongControl, LongCtrlState

Button = car.CarState.ButtonEvent
ButtonType = Button.Type


def relay(sm, selector):
  stamp = sm.logMonoTime["modelV2"]
  selected = selector.select(sm, sm["carState"], stamp)
  sm["carStateSP"].cruiseClusterSpeed = selected if selected is not None else -1.
  sm.alive["carStateSP"] = sm.valid["carStateSP"] = True
  sm.logMonoTime["carStateSP"] = stamp
  return selected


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

  def test_set_gas_floor_loss_and_resume(self):
    for requested in (False, True):
      for metric in (False, True):
        self.setUp()
        self.cp.carFingerprint = "HYUNDAI_IONIQ_5"
        selector = ClusterCruise(self.cp)
        cs = self.state()
        cs.canValid, cs.vEgo = True, 80 / 3.6
        class Inputs(dict):
          valid = {"speedStateSP": True}
          alive = {"speedStateSP": True}
          logMonoTime = {"modelV2": 10**9, "speedStateSP": 10**9}

        sm = Inputs(carState=cs, carStateSP=custom.CarStateSP(),
                    speedStateSP=custom.SpeedStateSP(platform=self.cp.carFingerprint, observed=True, supported=True,
                                                      temporary=True, clusterRequested=requested, active=requested,
                                                      wheelKph=80., observedKph=83., displayKph=83., clusterSpeed=83/3.6))
        self.helper.cluster_speed = relay(sm, selector)
        self.helper.initialize_v_cruise(cs, 40)
        expected = 83 if requested else 80
        self.assertEqual(self.helper.v_cruise_kph, expected)
        for enabled in (False, True, True):
          self.helper.update_v_cruise(cs, enabled, metric)
        cs.gasPressed = True
        cs.vEgo = 85 / 3.6
        sm.alive["speedStateSP"] = False
        for pressed in (True, False):
          cs.buttonEvents = [Button(type=ButtonType.decelCruise, pressed=pressed)]
          self.helper.cluster_speed = relay(sm, selector)
          self.helper.update_v_cruise(cs, True, metric)
        self.assertAlmostEqual(self.helper.v_cruise_kph, expected + 5)
        self.helper.update_v_cruise(self.state(), False, metric)
        self.helper.initialize_v_cruise(self.state(ButtonType.resumeCruise, True), 40)
        self.assertAlmostEqual(self.helper.v_cruise_kph, expected + 5)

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
    with patch.object(module, "get_build_metadata", return_value=SimpleNamespace(narupilot_channel="stable")):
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

  def test_channel_and_authority(self):
    if importlib.util.find_spec(SOLVER_MODULE) is None:
      self.skipTest("Native acados solver is not built")
    module = importlib.import_module("openpilot.selfdrive.controls.lib.longitudinal_planner")
    for channel, platform, software, pcm in ((None, "HYUNDAI_IONIQ_5", True, False),
                                             ("dev", "HYUNDAI_IONIQ_5", False, True),
                                             ("dev", "HYUNDAI_IONIQ_5", True, True),
                                             ("dev", "OTHER", True, False)):
      cp = car.CarParams(carFingerprint=platform, openpilotLongitudinalControl=software, pcmCruise=pcm)
      with patch.object(module, "get_build_metadata", return_value=SimpleNamespace(narupilot_channel=channel)):
        planner = module.LongitudinalPlanner(cp, custom.CarParamsSP())
        self.assertIsNone(planner.cluster_cruise)

  def test_dev_speedd_with_native_planner_and_control(self):
    if importlib.util.find_spec(SOLVER_MODULE) is None:
      self.skipTest("Native acados solver is not built")
    module = importlib.import_module("openpilot.selfdrive.controls.lib.longitudinal_planner")
    cp = car.CarParams(carFingerprint="HYUNDAI_IONIQ_5", openpilotLongitudinalControl=True,
                       pcmCruise=False, longitudinalActuatorDelay=0.2, stopAccel=-1.)
    cp.longitudinalTuning.kiBP = [0., 30.]
    cp.longitudinalTuning.kiV = [0.1, 0.1]

    class Messages(dict):
      def __init__(self):
        super().__init__(planner_messages())
        self.alive = {"speedStateSP": True, "carControl": True, "selfdriveState": True}
        self.valid = {"speedStateSP": True, "carControl": True, "selfdriveState": True}
        self.logMonoTime = {"modelV2": 1, "speedStateSP": 1}
        self["speedStateSP"] = custom.SpeedStateSP(
          platform="HYUNDAI_IONIQ_5", supported=True, observed=True, active=True,
          clusterRequested=True, temporary=True)

    def simulate(requested):
      from opendbc.car.hyundai.hyundaicanfd import hkg_can_fd_checksum
      from openpilot.selfdrive.locationd.speedd import Observer
      from openpilot.selfdrive.locationd.speed_data.learner import Learner
      observer = Observer(Learner("HYUNDAI_IONIQ_5", "offline"), 1)
      with patch.object(module, "get_build_metadata", return_value=SimpleNamespace(narupilot_channel="dev")):
        planner = module.LongitudinalPlanner(cp, custom.CarParamsSP(), init_v=85. / 3.6)
      self.assertIsNotNone(planner.cluster_cruise)
      controller = LongControl(cp, custom.CarParamsSP())
      selector = ClusterCruise(cp)
      sm = Messages()
      speed, acceleration, display = 85. / 3.6, 0., 85.
      errors = []
      for i in range(1600):
        stamp = 10_000_000_000 + i * 50_000_000
        sm.logMonoTime.update(modelV2=stamp, speedStateSP=stamp)
        display += .5 * (speed * 3.6 + 3. - display)
        state = sm["speedStateSP"]
        frames = []
        for address, size in ((160, 24), (426, 16)):
          data = bytearray(size)
          data[2] = i % 256
          if address == 160:
            data[8:16] = round(speed * 3.6 * 32).to_bytes(2, "little") * 4
          else:
            data[8] = round(display)
          data[:2] = hkg_can_fd_checksum(address, None, data).to_bytes(2, "little")
          frames.append(SimpleNamespace(address=address, src=1, dat=bytes(data)))
        observer.receive(SimpleNamespace(logMonoTime=stamp, valid=True, can=frames))
        code = observer.update_display(state, stamp * 1e-9 + .001, True, False, requested, speed * 3.6)
        state.rawCode = code or 0
        observer.diagnostics(state, requested, speed * 3.6)
        self.assertEqual(state.active, requested)
        self.assertEqual(code, round(display))
        sm["carState"] = car.CarState(vEgo=speed, aEgo=acceleration, vCruise=85., vCruiseCluster=85., canValid=True)
        sm["modelV2"].position.x = [0., speed * 10.]
        sm["modelV2"].velocity.x = [speed, speed]
        relay(sm, selector)
        planner.update(sm)
        self.assertEqual(sm["carState"].vCruise, 85.)
        self.assertAlmostEqual(planner.output_v_target, 85. / 3.6)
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

  def test_dev_wheel_equivalence_and_personal_withdrawal(self):
    if importlib.util.find_spec(SOLVER_MODULE) is None:
      self.skipTest("Native acados solver is not built")
    module = importlib.import_module("openpilot.selfdrive.controls.lib.longitudinal_planner")
    cp = car.CarParams(carFingerprint="HYUNDAI_IONIQ_5", openpilotLongitudinalControl=True,
                       pcmCruise=False, longitudinalActuatorDelay=.2)

    def build(channel):
      with patch.object(module, "get_build_metadata", return_value=SimpleNamespace(narupilot_channel=channel)):
        return module.LongitudinalPlanner(cp, custom.CarParamsSP(), init_v=20.)

    class Stream(dict):
      alive = {"speedStateSP": True, "carControl": True, "selfdriveState": True}
      valid = {"speedStateSP": True, "carControl": True, "selfdriveState": True}
      logMonoTime = {"modelV2": 1, "speedStateSP": 1}

      def tick(self):
        self.logMonoTime["modelV2"] += 50_000_000
        self.logMonoTime["speedStateSP"] = self.logMonoTime["modelV2"]

    selector = ClusterCruise(cp)
    dev, reference = build("dev"), build(None)
    sm = Stream(planner_messages(target=72.))
    sm["carState"].canValid = True
    state = sm["speedStateSP"] = custom.SpeedStateSP(platform=cp.carFingerprint, supported=True, observed=True,
                                                     validated=True, wheelKph=72., observedKph=74., displayKph=74.)
    for i in range(180):
      sm.tick()
      sm["controlsState"].forceDecel = i < 10
      relay(sm, selector)
      dev.update(sm)
      reference.update(sm)
      self.assertEqual(dev.output_v_target, reference.output_v_target)
      self.assertEqual(dev.output_a_target, reference.output_a_target)
    state.clusterRequested = state.active = True
    for i in range(120):
      sm.tick()
      state.validated, state.temporary = i < 50, i >= 50
      sm.alive["speedStateSP"] = not 45 <= i < 80
      sm["carControl"].cruiseControl.override = 60 <= i < 70
      state.displayKph = state.observedKph = 74. if i < 45 else 72.
      state.clusterSpeed = state.displayKph / 3.6
      relay(sm, selector)
      dev.update(sm)
      self.assertAlmostEqual(dev.output_v_target, 20.)
      if 20 <= i < 80:
        self.assertLess(dev.a_cruise, -.4)
    self.assertAlmostEqual(dev.a_cruise, 0., places=4)
    sm["selfdriveState"].enabled = sm["carControl"].longActive = False
    dev.update(sm)
    self.assertIsNone(dev.cluster_cruise.last_delta)
