from types import SimpleNamespace

from openpilot.cereal import messaging
from openpilot.selfdrive.locationd.speed_data import supported
from openpilot.selfdrive.locationd.speed_data.learner import Learner
from openpilot.selfdrive.locationd.speedd import Observer


def frame(src, address, data):
  return SimpleNamespace(src=src, address=address, dat=bytes.fromhex(data))


def event(t, *frames):
  return SimpleNamespace(logMonoTime=int(t*1e9), valid=True, can=frames)


def test_expanded_display_still_requires_qualified_personal_model():
  for platform in ("HONDA_CIVIC_BOSCH", "HONDA_CIVIC_2022", "HONDA_CRV_5G", "HYUNDAI_SONATA",
                   "RIVIAN_R1", "VOLKSWAGEN_GOLF_MK7"):
    assert supported(platform)
    learner = Learner(platform, 'first')
    assert not learner.qualified and learner.display(40., 41.) is None
  for platform in ("HYUNDAI_IONIQ_5", "KIA_SORENTO", "TOYOTA_RAV4_TSS2", "UNKNOWN"):
    assert not supported(platform)


def test_profiles_match_pinned_fingerprints_and_exclude_second_generation():
  from opendbc.car.rivian.values import RivianFlags
  from opendbc.car.values import PLATFORMS
  from openpilot.selfdrive.locationd.speed_data import OBSERVE, observation_platform
  assert set(OBSERVE) <= set(PLATFORMS)
  cp = SimpleNamespace(carFingerprint="RIVIAN_R1", flags=0)
  assert supported(observation_platform(cp))
  cp.flags = int(RivianFlags.GEN2)
  assert observation_platform(cp) not in OBSERVE
  assert observation_platform(SimpleNamespace(carFingerprint="RIVIAN_R1")) not in OBSERVE


def test_mqb_is_not_truncated():
  obs = Observer(Learner("VOLKSWAGEN_GOLF_MK7", "d", quantum=.32), 0)
  obs.receive(event(1., frame(0, 178, "0032"*4), frame(0, 779, "0000000000002c01")))
  assert obs.sample(1.01, True, True) == (300, None)
  assert obs.learner.window[-1][1:] == (96., 96.)
  msg = messaging.new_message('speedStateSP')
  msg.speedStateSP.rawCode = 300
  assert msg.speedStateSP.rawCode == 300 and msg.to_bytes()


def test_rivian_requires_separate_buses_and_matching_units():
  obs = Observer(Learner("RIVIAN_R1", "d", quantum=1.609344), 0)
  wheel = frame(0, 520, "000e000000001770")
  cluster = frame(1, 1265, "802700000000")
  obs.receive(event(1., wheel, frame(0, 1265, "802700000000")))
  assert obs.sample(1., True, True) == (None, None)
  obs.receive(event(1.02, frame(0, 520, "0000000000001770"), cluster))
  assert obs.sample(1.03, True, True) == (39, None)
  obs.receive(event(1.04, frame(1, 1265, "003c00000000")))
  assert not obs.last and not obs.learner.window


def test_sonata_unit_timeout_and_slow_cluster():
  obs = Observer(Learner("HYUNDAI_SONATA", "d", quantum=1.609344), 0)
  unit = frame(0, 1265, "00000200")
  obs.receive(event(1., unit, frame(0, 1322, "4100000000000000")))
  obs.receive(event(1.17, unit, frame(0, 902, "2008"*4)))
  assert obs.sample(1.18, True, True) == (41, None)
  obs.receive(event(1.23, frame(0, 902, "2048"+"2008"*3)))
  assert obs.sample(1.24, True, True) == (None, None)
  obs.receive(event(1.33, frame(0, 902, "2088"+"2008"*3), frame(0, 1322, "4100000000000000")))
  assert obs.sample(1.34, True, True) == (None, None)
  obs.receive(event(1.35, frame(0, 1265, "00000000")))
  assert not obs.last


def test_priors_are_unit_specific_and_cannot_grant_display():
  for platform in ("HONDA_CIVIC_BOSCH", "RIVIAN_R1"):
    assert not Learner(platform, "metric").models
    learner = Learner(platform, "imperial", quantum=1.609344)
    assert learner.models and learner.previous is None
    curve = next(iter(learner.models.values()))
    assert curve.forward(curve.wheel[0] - .1) is None
    assert curve.forward(curve.wheel[-1] + .1) is None
    assert learner.display(curve.wheel[0], curve.cluster[0]) is None
