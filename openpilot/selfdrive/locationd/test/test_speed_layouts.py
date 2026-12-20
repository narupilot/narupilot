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
  for platform in ("HONDA_ACCORD", "HONDA_CIVIC_BOSCH", "HONDA_CIVIC_2022", "HONDA_CRV_5G", "HYUNDAI_SONATA",
                   "RIVIAN_R1", "VOLKSWAGEN_GOLF_MK7", "HYUNDAI_IONIQ_5", "HYUNDAI_IONIQ_6", "KIA_EV6", "GENESIS_GV60_EV_1ST_GEN"):
    assert supported(platform)
    learner = Learner(platform, 'first')
    assert not learner.qualified and learner.display(40., 41.) is None
  for platform in ("KIA_SORENTO", "TOYOTA_RAV4_TSS2", "UNKNOWN"):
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


def test_canfd_profile_and_actual_bus_must_both_match():
  from opendbc.car.hyundai.values import HyundaiFlags
  from opendbc.narupilot.cluster import HYUNDAI_FD_PLATFORMS, hyundai_fd_bus
  from openpilot.selfdrive.locationd.speed_data import OBSERVE, observation_platform
  expected = {p for p, name in OBSERVE.items() if name == 'hyundai-canfd-byte8'}
  assert len(expected) == 17 and expected <= HYUNDAI_FD_PLATFORMS
  for car in HYUNDAI_FD_PLATFORMS:
    cp = SimpleNamespace(carFingerprint=car, flags=int(HyundaiFlags.CANFD), safetyConfigs=[1])
    assert hyundai_fd_bus(cp) == 0
    assert supported(observation_platform(cp)) == (car in expected)
    cp.flags = 0
    assert not supported(observation_platform(cp))


def test_canfd_missing_wrong_bus_bad_crc_and_discontinuous_counter():
  from opendbc.can import CANPacker
  packer = CANPacker("hyundai_canfd_generated")
  observer = Observer(Learner("HYUNDAI_IONIQ_5", "drive"), 1)

  def send(t, counter, raw, bus=1, damage=False):
    frames = []
    for name, values in (("WHEEL_SPEEDS", {"WHL_Spd"+side+"Val": 60 for side in ("FL", "FR", "RL", "RR")}),
                         ("CRUISE_BUTTONS_ALT", {"BYTE8": raw, "DISTANCE_UNIT": counter % 2})):
      address, data, _ = packer.make_can_msg(name, bus, dict(values, COUNTER=counter))
      if damage and address == 426:
        data = bytes([data[0] ^ 1]) + data[1:]
      frames.append(frame(bus, address, data.hex()))
    observer.receive(event(t, *frames))
    return observer.sample(t+.01, True, True)

  assert send(1., 254, 63, bus=0) == (None, None)
  assert send(1.02, 255, 63) == (63, None)
  assert send(1.04, 0, 63) == (63, None)
  assert send(1.06, 1, 255) == (None, None)
  assert send(1.08, 2, 63, damage=True) == (None, None)
  assert send(1.10, 3, 63) == (63, None)
  assert send(1.12, 5, 63) == (None, None)
  assert observer.sample(1.3, True, True) == (None, None)


def test_public_extensions_match_existing_pt_layout():
  from opendbc.can.dbc import DBC
  from opendbc.car import Bus
  from opendbc.car.values import PLATFORMS
  from openpilot.selfdrive.locationd.speed_data import OBSERVE
  from openpilot.selfdrive.locationd.speedd import LAYOUTS

  def shape(platform, addresses):
    db = DBC(PLATFORMS[platform].config.dbc_dict[Bus.pt])
    return [{k:(s.start_bit, s.size, s.factor, s.offset, s.is_signed, s.is_little_endian)
             for k,s in db.msgs[a].sigs.items()} for a in addresses]
  for reference, peers in [
    ('HONDA_ACCORD', ['ACURA_RDX_3G','HONDA_CIVIC','HONDA_ODYSSEY','HONDA_PILOT','HONDA_RIDGELINE']),
    ('HYUNDAI_SONATA', ['KIA_STINGER']),
    ('VOLKSWAGEN_GOLF_MK7', ['VOLKSWAGEN_ATLAS_MK1','VOLKSWAGEN_TIGUAN_MK2']),
  ]:
    layout = LAYOUTS[OBSERVE[reference]]
    addresses = {layout.wheel, layout.cluster, layout.unit} - {None}
    for peer in peers:
      assert supported(peer) and LAYOUTS[OBSERVE[peer]] == layout
      assert shape(reference, addresses) == shape(peer, addresses), peer
