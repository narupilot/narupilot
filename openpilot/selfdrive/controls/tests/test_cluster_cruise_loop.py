"""Deterministic software-in-loop checks; this is not vehicle safety validation."""
import ast
from pathlib import Path
from types import SimpleNamespace

import numpy as np
import unittest

from openpilot.selfdrive.controls.lib.cluster_cruise import ClusterCruise
from openpilot.selfdrive.locationd.speed_data.static import StaticMap
from openpilot.selfdrive.locationd.speed_data.temporary import TripCorrection


def load_cruise_law():
  # Load the actual planner function without importing MPC/cereal build artifacts.
  path = Path(__file__).parents[1] / "lib" / "longitudinal_planner.py"
  tree = ast.parse(path.read_text())
  names = {"J_CRUISE_VALS", "J_CRUISE_BP", "A_CRUISE_MIN"}
  nodes: list[ast.stmt] = [node for node in tree.body if
           (isinstance(node, ast.Assign) and isinstance(node.targets[0], ast.Name) and node.targets[0].id in names)
           or (isinstance(node, ast.FunctionDef) and node.name == "get_cruise_accel")]
  assert len(nodes) == 4
  # ACCEL_MAX in opendbc.car.interfaces is 2.0 m/s².
  scope = {"np": np, "ACCEL_MAX": 2.0}
  exec(compile(ast.Module(body=nodes, type_ignores=[]), str(path), "exec"), scope)
  return scope["get_cruise_accel"]


CRUISE_LAW = load_cruise_law()
DT = 0.05


class Message(dict):
  def __init__(self, **items):
    super().__init__(**items)
    self.alive = {"speedStateSP": True, "carControl": True, "selfdriveState": True}
    self.valid = {"speedStateSP": True, "carControl": True, "selfdriveState": True}
    self.logMonoTime = {"modelV2": 1, "speedStateSP": 1}


class Loop:
  def __init__(self, speed, vehicle_lag, cluster_lag, mph=False, stock=False):
    cp = SimpleNamespace(carFingerprint="HYUNDAI_IONIQ_5", openpilotLongitudinalControl=not stock, pcmCruise=stock)
    self.cluster = ClusterCruise(cp)
    self.mapping = StaticMap()
    self.trip = TripCorrection(1.609344 if mph else 1.)
    self.learner = SimpleNamespace(bands={}, quantum=self.trip.q)
    self.bias = 3.
    self.v = speed / 3.6
    self.filtered_v = self.v
    self.a = self.cruise_a = self.output_a = 0.0
    self.vehicle_lag = vehicle_lag
    self.cluster_lag = cluster_lag
    self.cluster_v = speed
    self.mph = mph
    self.tick = 0
    self.sm = Message(
      carState=SimpleNamespace(vCruise=0., vCruiseCluster=0., vEgo=0., aEgo=0., canValid=True,
                               standstill=False, gasPressed=False, brakePressed=False),
      selfdriveState=SimpleNamespace(enabled=True),
      controlsState=SimpleNamespace(forceDecel=False),
      carControl=SimpleNamespace(longActive=True, cruiseControl=SimpleNamespace(override=False)),
      speedStateSP=SimpleNamespace(platform="HYUNDAI_IONIQ_5", observed=True, supported=True,
                                  active=True, clusterRequested=True, temporary=True, validated=False, wheelKph=speed,
                                  observedKph=speed, displayKph=speed),
    )

  def step(self, target, limit=None, gas=False, enabled=True, fault=None, force_decel=False, lead_accel=None, personal=False):
    self.tick += 1
    now = 10_000_000_000 + round(self.tick * DT * 1e9)
    self.sm.logMonoTime.update(modelV2=now, speedStateSP=now)
    car = self.sm["carState"]
    state = self.sm["speedStateSP"]
    car.vCruise = car.vCruiseCluster = target
    car.vEgo, car.aEgo = self.v, self.a
    car.standstill = self.v < 0.01
    car.gasPressed = gas
    car.brakePressed = not enabled
    car.canValid = fault != "can"
    self.sm["selfdriveState"].enabled = enabled
    self.sm["controlsState"].forceDecel = force_decel
    self.sm["carControl"].longActive = enabled and fault != "longInactive"
    self.sm["carControl"].cruiseControl.override = gas or fault == "override"
    self.sm.alive["speedStateSP"] = fault != "alive"
    self.sm.valid["speedStateSP"] = fault != "invalid"
    if fault == "stale":
      self.sm.logMonoTime["speedStateSP"] -= 2_000_000_000
    state.observed = fault != "observed"
    state.supported = fault != "unsupported"
    state.active = fault != "inactive"
    state.clusterRequested = fault != "inactive"
    state.temporary = not personal and fault != "noModel"
    state.validated = personal or fault == "twoModels"
    state.platform = "OTHER" if fault == "platform" else "HYUNDAI_IONIQ_5"
    state.wheelKph = self.v * 3.6
    # Raw cluster speed has a repeatable positive bias and an independent lag.
    self.cluster_v += min(1., DT / self.cluster_lag) * (self.v * 3.6 + self.bias - self.cluster_v)
    unit = 1.609344 if self.mph else 1.
    state.observedKph = round(self.cluster_v / unit) * unit
    state.displayKph = state.observedKph

    self.trip.observe(now*1e-9, state.wheelKph, state.observedKph)
    self.mapping.publish(state, car, now*1e-9, now*1e-9, self.learner, self.trip)
    corrected_ms = self.cluster.update(self.sm, target / 3.6)
    assert np.isfinite(corrected_ms) and 0 <= corrected_ms <= target / 3.6 + 1e-6
    corrected = corrected_ms * 3.6
    # Limits and force deceleration remain downstream of the cluster correction.
    cruise = min(corrected, limit if limit is not None else target) / 3.6
    if force_decel:
      cruise = 0.
    if not enabled or gas:
      # Same reset as the planner when longitudinal control is off.
      self.filtered_v = self.v
      self.output_a = self.cruise_a = self.a
      command = 0. if not enabled else 0.8
    else:
      self.filtered_v = max(0., self.filtered_v + DT / (2. + DT) * (self.v - self.filtered_v))
      previous_a, previous_output = self.cruise_a, self.output_a
      self.cruise_a = CRUISE_LAW(cruise, self.filtered_v, previous_a, previous_output, DT,
                                 -1.2 if force_decel else -0.5)
      jerk = np.interp(self.filtered_v, [0., 10., 25., 40.], [1.6, 1.2, 0.8, 0.6])
      assert min(previous_a, previous_output) - jerk * DT - 1e-8 <= self.cruise_a
      assert self.cruise_a <= previous_a + jerk * DT + 1e-8
      assert -3.5 <= self.cruise_a <= 2.0
      # The planner selects the minimum of cruise and the MPC candidate.
      command = self.cruise_a if lead_accel is None else min(self.cruise_a, lead_accel)
      self.output_a = command
      self.filtered_v += DT * (command + previous_output) / 2.
    # First-order actuator lag; constrain physical speed at zero.
    self.a += min(1., DT / self.vehicle_lag) * (command - self.a)
    self.v = max(0., self.v + self.a * DT)
    return corrected, self.v * 3.6, state.observedKph, command


def run_steady(loop, target, seconds=80):
  rows = [loop.step(target) for _ in range(round(seconds / DT))]
  return np.mean(rows[-round(10 / DT):], axis=0)


def check_steady_cluster_speed(target, vehicle_lag, cluster_lag, mph):
  # In mph mode the driver selects a whole mph; the planner still uses SI.
  if mph:
    target = round(target / 1.609344) * 1.609344
  baseline = run_steady(Loop(target, vehicle_lag, cluster_lag, mph, stock=True), target)
  corrected = run_steady(Loop(target, vehicle_lag, cluster_lag, mph), target)
  before, after = abs(baseline[2] - target), abs(corrected[2] - target)
  print(f"target={target:.2f} km/h mph={mph} lag={vehicle_lag}/{cluster_lag} cluster mismatch {before:.2f} -> {after:.2f} km/h")
  assert before > 1.5
  assert after < 1.1
  assert after < before * 0.5
  assert corrected[0] <= target


def check_steps_limits_stops_and_overrides(mph):
  loop = Loop(65, 0.7, 0.8, mph)
  for _ in range(round(40 / DT)):
    loop.step(65)
  for _ in range(round(20 / DT)):
    loop.step(95)
  # A downstream limit is applied after correction.
  for _ in range(round(25 / DT)):
    _, speed, _, _ = loop.step(95, limit=55)
  assert speed < 57
  for _ in range(round(25 / DT)):
    _, speed, _, _ = loop.step(95, limit=0, force_decel=True)
  assert speed < 0.1
  for _ in range(round(2 / DT)):
    loop.step(95, gas=True)
  for _ in range(round(2 / DT)):
    loop.step(95, enabled=False)
  for _ in range(round(30 / DT)):
    _, speed, _, _ = loop.step(70)
  assert speed < 72


def check_loss_never_raises_target(fault):
  loop = Loop(85, 0.4, 0.3)
  for _ in range(round(45 / DT)):
    last, _, _, _ = loop.step(85)
  assert last < 84, "test must first establish a nonzero correction"
  for _ in range(round(5 / DT)):
    target, _, _, _ = loop.step(85, fault=fault)
    assert target <= last + 1e-6
    last = target
  # A healthy stream may relearn only under the normal validation rules.
  for _ in range(round(30 / DT)):
    target, _, _, _ = loop.step(85)
    assert target <= 85 + 1e-6


class TestClusterCruise(unittest.TestCase):
  def test_steady(self):
    for target in (50., 85., 115.):
      for lag, delay in ((.25, .1), (1.2, 1.5)):
        for mph in (False, True):
          with self.subTest(target=target, lag=lag, delay=delay, mph=mph):
            check_steady_cluster_speed(target, lag, delay, mph)

  def test_steps(self):
    for mph in (False, True):
      with self.subTest(mph=mph):
        check_steps_limits_stops_and_overrides(mph)

  def test_loss(self):
    for fault in ("alive", "invalid", "stale", "observed", "unsupported", "inactive", "platform", "can",
                  "longInactive", "override", "noModel", "twoModels"):
      with self.subTest(fault=fault):
        check_loss_never_raises_target(fault)

  def test_no_plateau_and_stock_bypass(self):
    loop = Loop(45, 0.5, 0.5)
    for i in range(500):
      target = 45 + (i % 100) * 0.5
      corrected, _, _, _ = loop.step(target)
      assert abs(corrected - target) < 1e-6
    stock = Loop(85, 0.5, 0.5, stock=True)
    for _ in range(1000):
      corrected, _, _, _ = stock.step(85)
      assert abs(corrected - 85) < 1e-6


  def test_acceleration_and_braking_do_not_release_latched_ceiling(self):
    loop = Loop(65, 0.5, 0.7)
    for _ in range(round(45 / DT)):
      corrected, _, _, _ = loop.step(65)
    reduction = 65 - corrected
    assert reduction > 1.5
    high_acceleration_samples = 0
    for target, limit in [(105, None), (105, 55), (75, None)]:
      for _ in range(round(15 / DT)):
        accelerating = abs(loop.a) > .15
        corrected, _, _, _ = loop.step(target, limit=limit)
        if accelerating:
          high_acceleration_samples += 1
          assert target - corrected >= reduction - 1e-6
    assert high_acceleration_samples > 20


  def test_lead_candidate_remains_authoritative(self):
    loop = Loop(85, 0.4, 0.6)
    for _ in range(round(45 / DT)):
      loop.step(85)
    lead_v, gap = 85 / 3.6, 45.
    minimum_gap = gap
    for i in range(round(18 / DT)):
      # A synthetic slowing lead supplies an independent MPC-like candidate.
      # This exercises candidate arbitration, not the production MPC solver.
      lead_a = -1. if 2 <= i * DT < 7 else 0.
      lead_v = max(0., lead_v + lead_a * DT)
      candidate = float(np.clip(0.3 * (gap - 3. - 1.6 * loop.v) + 0.8 * (lead_v - loop.v), -3.5, 2.))
      _, _, _, command = loop.step(85, lead_accel=candidate)
      assert command <= candidate + 1e-8
      gap += (lead_v - loop.v) * DT
      minimum_gap = min(minimum_gap, gap)
    assert minimum_gap > 0.

  def test_display_switch_restart_and_invalid_calibration(self):
    loop = Loop(85, .4, .3)
    sm = loop.sm
    state = sm['speedStateSP']
    for _ in range(450):
      last = loop.step(85)[0]
    assert last < 84.
    for valid, display in ((False, 88.), (True, 88.), (False, float("nan")), (True, 130.)):
      state.validated = valid
      state.temporary = not valid
      state.displayKph = display
      sm.logMonoTime["modelV2"] += 50_000_000
      sm.logMonoTime["speedStateSP"] = sm.logMonoTime["modelV2"]
      current = loop.cluster.update(sm, 85 / 3.6) * 3.6
      assert current <= last + 1e-6
      last = current
    sm["selfdriveState"].enabled = False
    assert loop.cluster.update(sm, 85 / 3.6) * 3.6 <= last + 1e-6
    sm["carControl"].longActive = False
    sm.valid["selfdriveState"] = False
    assert loop.cluster.update(sm, 85 / 3.6) * 3.6 <= last + 1e-6
    sm.valid["selfdriveState"] = True
    assert loop.cluster.update(sm, 85 / 3.6) == 85 / 3.6
    sm["selfdriveState"].enabled = True
    state.clusterRequested = False
    assert loop.cluster.update(sm, 85 / 3.6) == 85 / 3.6

  def test_only_speedd_supplies_the_correction(self):
    for personal in (False, True):
      for display in (87.65, 88.25):
        loop = Loop(85, .4, .1)
        loop.step(85, personal=personal)
        sm = loop.sm
        state = sm["speedStateSP"]
        state.observedKph = 88.
        state.staticValid, state.staticVersion, state.staticRevision = True, 1, 1
        state.staticKind, state.staticSamples = (2, 256) if personal else (1, 80)
        state.staticMinKph, state.staticMaxKph, state.staticSetKph = 80., 90., 85.
        state.staticBiasKph = display - 85.
        # Vary display independently: the certified static inverse is the only input.
        state.displayKph = 88.
        for _ in range(300):
          sm.logMonoTime["modelV2"] += 50_000_000
          sm.logMonoTime["speedStateSP"] = sm.logMonoTime["modelV2"]
          state.staticTime = sm.logMonoTime["speedStateSP"]
          ceiling = loop.cluster.update(sm, 85 / 3.6) * 3.6
        self.assertAlmostEqual(ceiling, 85. - (display - 85.))

  def test_model_transition_requires_full_window(self):
    loop = Loop(85, .4, .1)
    for _ in range(79):
      self.assertAlmostEqual(loop.step(85)[0], 85.)
    # Model withdrawal must invalidate its evidence, not stop a separately
    # qualified trip model. A restarted producer has to prove its own fit.
    loop.mapping.reset()
    loop.trip.reset()
    for _ in range(79):
      self.assertAlmostEqual(loop.step(85, personal=True)[0], 85.)
    self.assertLess(loop.step(85, personal=True)[0], 85.)

  def test_duplicate_and_reversed_timestamps_cannot_certify(self):
    loop = Loop(85, .4, .1)
    for _ in range(79):
      self.assertAlmostEqual(loop.step(85)[0], 85.)
    sm = loop.sm
    for _ in range(100):
      self.assertAlmostEqual(loop.cluster.update(sm, 85 / 3.6) * 3.6, 85.)
    sm.logMonoTime["speedStateSP"] -= 50_000_000
    stamp = sm.logMonoTime["speedStateSP"] * 1e-9
    loop.mapping.publish(sm['speedStateSP'], sm['carState'], stamp, stamp, loop.learner, loop.trip)
    loop.trip.reset()
    loop.mapping.reset()
    self.assertAlmostEqual(loop.cluster.update(sm, 85 / 3.6) * 3.6, 85.)
    for _ in range(79):
      self.assertAlmostEqual(loop.step(85)[0], 85.)
    self.assertLess(loop.step(85)[0], 85.)

  def test_unqualified_vehicle_and_unobserved_speeds(self):
    for speed in (0., 10., 25., 140.):
      loop = Loop(speed, .3, .1)
      for _ in range(180):
        assert abs(loop.step(speed)[0] - speed) < 1e-6
    cp = SimpleNamespace(carFingerprint="OTHER", openpilotLongitudinalControl=True, pcmCruise=False)
    assert ClusterCruise(cp).update({}, 25.) == 25.
