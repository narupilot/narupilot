"""Deterministic software-in-loop checks; this is not vehicle safety validation."""
import ast
from pathlib import Path
from types import SimpleNamespace

import numpy as np
import unittest

from openpilot.selfdrive.controls.lib.cluster_cruise import ClusterCruise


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
    self.selector = ClusterCruise(cp)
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
    state.clusterRequested = fault != "wheel"
    state.temporary = not personal and fault != "noModel"
    state.validated = personal or fault == "twoModels"
    state.platform = "OTHER" if fault == "platform" else "HYUNDAI_IONIQ_5"
    state.wheelKph = self.v * 3.6
    # Raw cluster speed has a repeatable positive bias and an independent lag.
    self.cluster_v += min(1., DT / self.cluster_lag) * (self.v * 3.6 + self.bias - self.cluster_v)
    unit = 1.609344 if self.mph else 1.
    state.observedKph = round(self.cluster_v / unit) * unit
    state.displayKph = state.observedKph

    state.clusterSpeed = state.displayKph / 3.6
    cruise = min(target, limit if limit is not None else target) / 3.6
    if force_decel:
      cruise = 0.
    selected = self.selector.select(self.sm, car, now)
    self.sm["carStateSP"] = SimpleNamespace(cruiseClusterSpeed=selected if selected is not None else -1.)
    self.sm.valid["carStateSP"] = self.sm.alive["carStateSP"] = fault != "relay"
    self.sm.logMonoTime["carStateSP"] = now
    current = self.cluster.update(self.sm, cruise)
    if not enabled or gas:
      # Same reset as the planner when longitudinal control is off.
      self.filtered_v = self.v
      self.output_a = self.cruise_a = self.a
      command = 0. if not enabled else 0.8
    else:
      self.filtered_v = max(0., self.filtered_v + DT / (2. + DT) * (self.v - self.filtered_v))
      previous_a, previous_output = self.cruise_a, self.output_a
      self.cruise_a = CRUISE_LAW(cruise, self.filtered_v, previous_a, previous_output, DT,
                                 -1.2 if force_decel else -0.5, current, target / 3.6)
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
    return current, self.v * 3.6, state.observedKph, command


def run_steady(loop, target, seconds=80):
  rows = [loop.step(target) for _ in range(round(seconds / DT))]
  return np.mean([r[1:] for r in rows[-round(10 / DT):]], axis=0)


def check_steady_cluster_speed(target, vehicle_lag, cluster_lag, mph):
  # In mph mode the driver selects a whole mph; the planner still uses SI.
  if mph:
    target = round(target / 1.609344) * 1.609344
  baseline = run_steady(Loop(target, vehicle_lag, cluster_lag, mph, stock=True), target)
  corrected = run_steady(Loop(target, vehicle_lag, cluster_lag, mph), target)
  before, after = abs(baseline[1] - target), abs(corrected[1] - target)
  print(f"target={target:.2f} km/h mph={mph} lag={vehicle_lag}/{cluster_lag} cluster mismatch {before:.2f} -> {after:.2f} km/h")
  assert before > 1.5
  assert after < 1.1
  assert after < before * 0.5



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


def check_loss(fault):
  loop = Loop(85, .4, .3)
  run_steady(loop, 85)
  delta = loop.cluster.last_delta
  assert delta is not None and delta > 0
  for _ in range(400):
    physical = loop.v
    current = loop.step(95, fault=fault)[0]
    assert current == physical + delta
  assert loop.v * 3.6 > 90.
  for _ in range(200):
    current = loop.step(95)[0]
  assert current == loop.sm["speedStateSP"].clusterSpeed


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
    for fault in ("relay", "alive", "invalid", "stale", "observed", "unsupported", "inactive", "can",
                  "longInactive", "override", "noModel", "twoModels"):
      with self.subTest(fault=fault):
        check_loss(fault)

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

  def test_switch_loss_recovery_and_disengage(self):
    loop = Loop(85, .4, .3)
    sm = loop.sm
    for personal in (True, False):
      current = loop.step(85, personal=personal)[0]
      self.assertEqual(current, sm["speedStateSP"].clusterSpeed)
    delta = loop.cluster.last_delta
    for fault in ("stale", "invalid", "alive"):
      loop.step(85, fault=fault)
      self.assertEqual(loop.cluster.last_delta, delta)
    sm["selfdriveState"].enabled = sm["carControl"].longActive = False
    sm.valid["selfdriveState"] = False
    self.assertIsNotNone(loop.cluster.update(sm, 85 / 3.6))
    sm.valid["selfdriveState"] = True
    self.assertIsNone(loop.cluster.update(sm, 85 / 3.6))
    for fault in ("wheel", "platform"):
      loop.step(85)
      self.assertIsNone(loop.step(85, fault=fault)[0])
      self.assertIsNone(loop.cluster.last_delta)

  def test_speed_and_authority(self):
    for speed in (0., 10., 25., 140.):
      self.assertIsNone(Loop(speed, .3, .1).step(speed)[0])
    self.assertIsNone(Loop(85, .5, .5, stock=True).step(85)[0])
    cp = SimpleNamespace(carFingerprint="OTHER", openpilotLongitudinalControl=True, pcmCruise=False)
    self.assertIsNone(ClusterCruise(cp).update({}, 25.))

  def test_duplicate_and_invalid_samples(self):
    loop = Loop(85, .4, .1)
    loop.step(85)
    sm = loop.sm
    old = loop.selector.last_delta
    sm["carState"].vEgo += .05
    self.assertEqual(loop.selector.select(sm, sm["carState"], sm.logMonoTime["modelV2"]), sm["speedStateSP"].clusterSpeed)
    self.assertEqual(loop.selector.last_delta, old)
    for advance, display in ((-1, 88.), (2, float("nan")), (3, 130.), (4, 84.)):
      sm.logMonoTime["speedStateSP"] += advance
      state = sm["speedStateSP"]
      state.displayKph = state.observedKph = display
      state.clusterSpeed = display / 3.6
      self.assertEqual(loop.selector.select(sm, sm["carState"], sm.logMonoTime["modelV2"]), sm["carState"].vEgo + old)

  def test_limit_and_physical_jerk(self):
    self.assertEqual(CRUISE_LAW(25., 24., 0., 0., DT, current_speed=25.1, driver_setting=25.1), 0.)
    self.assertLess(CRUISE_LAW(23., 24., 0., 0., DT, current_speed=24., driver_setting=25.), 0.)
    self.assertAlmostEqual(CRUISE_LAW(20., 10., 0., 0., DT, current_speed=11.), 1.2 * DT)
