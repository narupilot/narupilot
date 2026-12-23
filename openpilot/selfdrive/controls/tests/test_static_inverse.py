"""The consumer accepts only a bounded, fresh inverse for its exact request."""
import math

import numpy as np

from openpilot.selfdrive.controls.tests.test_cluster_cruise_loop import Loop
from openpilot.selfdrive.locationd.speed_data.learner import Band, Evidence, Learner, SIZE
from openpilot.selfdrive.locationd.speed_data.static import PERSONAL, TRIP, project


def approved(key, bias, slope, prior):
  band = Band()
  band.active = np.zeros(SIZE)
  band.active[0] = bias*(1-prior)
  band.active[1] = slope*5*(1-prior)
  band.active[-1] = prior
  band.proof = Evidence(n=256, edges=14)
  band.bounds = key*10+.1, key*10+9.9
  return band


def test_equilibrium_inverse_and_scope():
  band = approved(8, 3., .03, .2)
  for wheel in np.arange(81., 89., .1):
    display = wheel + 3 + .03*(wheel-85)
    correction, lo, hi = project(8, band, display, 1.)
    assert lo <= display <= hi
    assert abs(display-correction-wheel) < 1e-8
    # All 41 delayed deviations vanish at equilibrium.
    band.active[2:-1] = np.linspace(-1., 1., 41)
    assert project(8, band, display, 1.)[0] == correction
  assert project(8, band, 97., 1.) is None
  for index, value in ((0, math.nan), (1, -5.), (-1, 1.), (-1, -.4)):
    bad = approved(8, 3., .03, .2)
    bad.active[index] = value
    assert project(8, bad, 86., 1.) is None
  band.proof.edges = 0
  assert project(8, band, 86., 1.) is None


def test_target_band_not_current_speed_and_revocation():
  loop = Loop(84, .4, .3)
  loop.learner.bands = {8: approved(8, 3., 0., .1), 9: approved(9, 2., 0., .1)}
  loop.step(85)
  state = loop.sm['speedStateSP']
  assert state.staticKind == PERSONAL and abs(state.staticBiasKph-3) < .001
  loop.step(96)
  assert state.staticKind == PERSONAL and abs(state.staticBiasKph-2) < .001
  assert state.staticChanged and state.staticMinKph <= 96 <= state.staticMaxKph
  loop.learner.bands[9].active = None
  loop.step(96)
  assert not state.staticValid


def test_real_training_and_saved_fit_must_requalify():
  def feed(model, n):
    for i in range(n):
      wheel = 35+3*math.sin(i*.06)
      model.observe(i*.02, wheel, round(wheel+2), wheel)

  learner = Learner("HYUNDAI_IONIQ_5", "train")
  feed(learner, 2500)
  assert abs(project(3, learner.bands[3], 37., 1.)[0]-2.) < .2
  restored = Learner("HYUNDAI_IONIQ_5", "restart")
  restored.restore_data(learner.snapshot())
  assert project(3, restored.bands[3], 37., 1.) is None
  feed(restored, 220)
  assert restored.bands[3].resumed == 1
  assert abs(project(3, restored.bands[3], 37., 1.)[0]-2.) < .2


def test_preengagement_and_signal_loss():
  loop = Loop(85, .4, .2)
  for _ in range(130):
    loop.step(85)
  state = loop.sm['speedStateSP']
  assert state.staticValid and state.staticKind == TRIP
  # Cruise is disabled, but speedd keeps its paired observations.
  sm = loop.sm
  sm['selfdriveState'].enabled = False
  sm['carControl'].longActive = False
  assert loop.cluster.update(sm, 85./3.6)*3.6 == 85.
  assert loop.step(85)[0] < 85.
  last = loop.cluster.offset
  for field, bad in (("staticTime", 0), ("staticBiasKph", math.nan), ("staticBiasKph", 6.), ("staticVersion", 0),
                     ("staticSetKph", 90.), ("staticSamples", 79), ("staticRevision", 0), ("staticMinKph", 96.),
                     ("staticValid", False), ("staticKind", 9)):
    sm.logMonoTime["modelV2"] += 50_000_000
    sm.logMonoTime["speedStateSP"] = sm.logMonoTime["modelV2"]
    state.staticTime = sm.logMonoTime["modelV2"]
    original = getattr(state, field)
    setattr(state, field, bad)
    loop.cluster.update(sm, 85./3.6)
    assert loop.cluster.offset == last
    setattr(state, field, original)


def test_reduction_needs_live_confirmation():
  loop = Loop(85, .4, .3)
  loop.bias = 4.
  for _ in range(900):
    loop.step(85)
  start = loop.cluster.offset
  assert start > 3.5
  loop.bias = 2.
  for _ in range(150):
    loop.step(85, fault="alive")
    assert loop.cluster.offset == start
  for _ in range(900):
    previous = loop.cluster.offset
    target = loop.step(85)[0]
    assert target <= 85.
    assert -.09*.05-1e-8 <= loop.cluster.offset-previous <= .36*.05+1e-8
    if loop.cluster.offset < previous:
      assert loop.sm['speedStateSP'].staticConfirmed
  assert loop.cluster.offset < 2.5
  assert loop.sm['speedStateSP'].observedKph == 85.


def test_no_acceleration_fit():
  loop = Loop(80., .4, .3)
  cs, state = loop.sm['carState'], loop.sm['speedStateSP']
  cs.vCruise = cs.vCruiseCluster = 85.
  cs.aEgo = .28
  for i in range(200):
    t = 1+i*.05
    wheel = 80.+.05*i
    cs.vEgo = wheel/3.6
    state.wheelKph, state.observedKph = wheel, round(wheel+2.5)
    loop.trip.observe(t, wheel, state.observedKph)
    loop.mapping.publish(state, cs, t, t, loop.learner, loop.trip)
    assert not state.staticValid and not state.staticConfirmed


def test_recent_nearby_point_cannot_reduce_against_live_signal():
  loop = Loop(84, .4, .2)
  loop.bias = 5.
  loop.cluster_v = 89.
  for _ in range(100):
    loop.step(89, enabled=False)
  assert loop.trip.fitted == 5.
  loop.cluster_v = 84.
  loop.bias = 0.
  ceiling = loop.step(90)[0]
  assert not loop.sm['speedStateSP'].staticValid
  assert ceiling == 90.


def test_reuse_fit_on_set_and_across_band_without_display_leakage():
  loop = Loop(80., .4, .2)
  loop.cluster_v = 83.
  loop.learner.bands = {8: approved(8, 3., 0., .1)}
  for _ in range(110):
    loop.step(255., enabled=False)
  # A target of 80 needs a wheel solution below the approved 80-90 band.
  # Use the fitted trip translation, not an extrapolated personal estimate.
  assert loop.step(80., personal=True)[0] < 80.
  state = loop.sm['speedStateSP']
  assert state.staticKind == TRIP and state.staticBiasKph == loop.trip.fitted
  assert state.staticBiasKph == 3.
  loop.step(85., personal=True)
  assert state.staticKind == PERSONAL and state.staticChanged
  loop.step(110.)
  assert not state.staticValid


def test_no_short_fallback_or_expired_fit():
  loop = Loop(80., .4, .2)
  loop.cluster_v = 83.
  for _ in range(100):
    loop.step(255., enabled=False)
  state = loop.sm['speedStateSP']
  assert loop.trip.fitted == 3.
  loop.trip.fit_time -= 2.
  loop.trip.attempt_time = loop.trip.rows[-1][0]
  assert loop.step(80.)[0] == 80.
  assert not state.staticValid
  loop.trip.fitted = None
  assert loop.step(80.)[0] == 80.
  assert loop.trip.offset is not None and not state.staticValid


def test_personal_domain_intersects_supported_settings():
  for key, setting, outside in ((2, 30., 29.), (12, 130., 131.)):
    loop = Loop(setting-3, .4, .3)
    loop.cluster_v = setting
    loop.learner.bands = {key: approved(key, 3., 0., .1)}
    loop.step(setting)
    state = loop.sm['speedStateSP']
    assert state.staticValid and state.staticKind == PERSONAL
    assert 30 <= state.staticMinKph <= setting <= state.staticMaxKph <= 130
    assert loop.cluster.offset > 0
    loop.step(outside)
    assert not state.staticValid


def test_fit_reuse_cannot_release_ceiling_after_gas_or_gap():
  loop = Loop(82., .4, .2)
  cs, state = loop.sm['carState'], loop.sm['speedStateSP']
  cs.vCruise = cs.vCruiseCluster = state.observedKph = 85.
  cs.vEgo = 82./3.6
  for i in range(270):
    t = 1+i*.05 + (.2 if i >= 185 else 0.)
    loop.trip.observe(t, 82., 85.)
    cs.gasPressed = i < 100
    loop.mapping.publish(state, cs, t, t, loop.learner, loop.trip)
    if i >= 100:
      assert state.staticValid
      assert state.staticConfirmed == (179 <= i < 185 or i >= 264)
    else:
      assert not state.staticConfirmed
