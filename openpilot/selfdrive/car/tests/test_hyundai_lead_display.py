import binascii
from dataclasses import replace
from math import inf, nan
from unittest import TestCase

from openpilot.selfdrive.car.hyundai_lead_display import MAX_AGE_NS, NO_TARGET_BITS, POSITION_MASK, Display, Lead, LeadDisplayProcessor, inspect_scc

BASE = Lead(True, 12.37, 0.2, -2.0, 10)


class TestLeadDisplay(TestCase):
  def setUp(self):
    self.proc = LeadDisplayProcessor()
    self.proc.observe(0, BASE)

  def test_prediction_and_resolution(self):
    self.assertEqual(self.proc.sample(0), Display(124, -20, -2))
    self.assertEqual(self.proc.sample(100_000_000), Display(122, -20, -2))
    self.assertIsNone(self.proc.sample(MAX_AGE_NS + 1))
    self.assertIsNone(self.proc.sample(-1))
    self.assertIsNone(self.proc.sample(0, conflicting_target=True))

  def test_loss_invalid_and_reacquisition(self):
    for invalid in (replace(BASE, present=False), replace(BASE, speed=inf), replace(BASE, distance=nan),
                    replace(BASE, lateral_left=-inf), replace(BASE, distance=0), replace(BASE, distance=204.6),
                    replace(BASE, speed=239.4), replace(BASE, speed=-171), replace(BASE, lateral_left=-5.6)):
      proc = LeadDisplayProcessor()
      proc.observe(0, BASE)
      proc.observe(1, invalid)
      self.assertIsNone(proc.sample(1))
      proc.observe(2, replace(BASE, lateral_left=0.5))
      self.assertEqual(proc.sample(2), Display(124, -20, -5))
      proc.observe(3, BASE, valid=False)
      self.assertIsNone(proc.sample(3))

  def test_out_of_order_and_prediction_overflow(self):
    self.proc.observe(5, BASE)
    self.proc.observe(4, BASE)
    self.assertIsNone(self.proc.sample(5))
    for d, v in [(204.5, 1), (0.1, -1)]:
      proc = LeadDisplayProcessor()
      proc.observe(0, replace(BASE, distance=d, speed=v))
      self.assertIsNone(proc.sample(100_000_000))

  def test_smoothing_and_switch(self):
    self.proc.observe(50_000_000, replace(BASE, distance=12.27, lateral_left=0.26))
    self.assertEqual(self.proc.sample(50_000_000), Display(123, -20, -2))
    self.proc.observe(100_000_000, replace(BASE, lateral_left=0.5, track=11))
    self.assertEqual(self.proc.sample(100_000_000), Display(124, -20, -5))
    self.proc.observe(150_000_000, replace(BASE, lateral_left=-1.2, track=11, distance=7.31))
    self.assertEqual(self.proc.sample(150_000_000), Display(73, -20, 12))

  def test_rx_vectors_and_legacy_aliases(self):
    # Original bytes 3..6, no checksum or vehicle identifiers.
    for raw, expected in [('fef77f64', (2046, 2394, 0, 0)), ('1d203564', (29, 0, 0, 0))]:
      data = bytes(3) + bytes.fromhex(raw) + bytes(25)
      self.assertEqual(inspect_scc(data), expected)
      self.assertEqual(data[6], 0x64)
      self.assertEqual((data[5] >> 4) & 3, 3)
    self.assertEqual(NO_TARGET_BITS, int.from_bytes(bytes.fromhex('fef77f64'), 'little') << 24)
    with self.assertRaises(ValueError):
      inspect_scc(bytes(8))

  def test_field_boundaries_and_control_bits(self):
    for d in (1, 2045):
      for v in (-1700, -1, 0, 2393):
        for y in (-456, -201, -200, -1, 0, 55):
          bits = Display(d, v, y).position_bits
          for raw in (bytes(range(32)), bytes([255]) * 32, bytes(32)):
            data = bytearray(raw)
            data[3:7] = (bits >> 24).to_bytes(4, "little")
            self.assertEqual(inspect_scc(bytes(data)), (d, v, y, raw[13] >> 4 & 7))
            self.assertEqual((int.from_bytes(raw, "little") ^ int.from_bytes(data, "little")) & ~POSITION_MASK, 0)
    for bad in (Display(2046, 0, 0), Display(1, 2394, 0), Display(1, 0, 56), Display(0, 0, 0)):
      with self.assertRaises(ValueError):
        _ = bad.position_bits

  def test_synthetic_replay_bus_isolation(self):
    from types import SimpleNamespace as NS

    from openpilot.tools.replay.hyundai_lead_display import replay

    def event(t, kind, value):
      return NS(logMonoTime=t, valid=True, which=lambda: kind, **{kind: value})

    lead = NS(present=True, dRel=3.71, yRel=0.18, vRel=0.0, radarTrackId=5, radar=True)
    radar = NS(leadOne=lead, leadTwo=NS(**(vars(lead) | {"radarTrackId": 6, "dRel": 2.0})))
    for bus in (0, 1, 2):
      for state in range(8):
        payload = bytearray(range(32))
        payload[3:7] = bytes.fromhex("1e203564")
        payload[13] = state << 4
        payload[:2] = (binascii.crc_hqx(payload[2:] + b"\xa0\x01", 0) ^ 0x9F5B).to_bytes(2, "little")
        frame = NS(address=416, dat=bytes(payload), src=bus)
        events = [event(0, "modelV2", NS(position=NS(x=[0, 8], y=[0, 0.4]))),
                  event(0, "longitudinalPlan", NS(longitudinalPlanSource="lead0")),
                  event(0, "radarState", radar),
                  event(1, "can", [frame, NS(address=416, dat=frame.dat, src=bus + 128)]),
                  event(2, "sendcan", [frame]),
                  event(3, "longitudinalPlan", NS(longitudinalPlanSource="lead1")),
                  event(4, "sendcan", [frame]),
                  event(5, "radarState", NS(leadOne=NS(**(vars(lead) | {"present": False})), leadTwo=lead)),
                  event(6, "sendcan", [frame])]
        counts, _ = replay(events, bus)
        active = int(state in (1, 2))
        self.assertEqual((counts["rx"], counts["tx"], counts["mask_checks"], counts["preview"]), (1, 3, active, active))
        self.assertEqual(counts["changed"], active)
        if active:
          # -0.18 - 0.1855 m maps to -4 dm, unlike the vehicle-relative -2 dm.
          self.assertEqual(counts["lateral_changed"], 1)
          self.assertAlmostEqual(replay(events, bus)[1]["preview_lat_abs_m"][0], 0.0345)
          self.assertEqual(counts["crc_changed"], 1)
          for drop in (0, 1, 2):
            self.assertEqual(replay(events[:drop] + events[drop+1:], bus)[0]["changed"], 0)
          for stale in (event(1, "modelV2", NS(position=NS(x=[0, 0], y=[0, 0]))),
                        event(1, "modelV2", NS(position=NS(x=[0, 8], y=[0, nan])))):
            stale.valid = False
            self.assertEqual(replay(events[:3] + [stale] + events[3:], bus)[0]["changed"], 0)
        self.assertEqual(frame.dat, bytes(payload))

  def test_frame_comparison(self):
    from types import SimpleNamespace as NS

    from openpilot.tools.replay.hyundai_lead_display import path_y

    self.assertEqual(path_y(NS(x=[0, 10, 20], y=[0, 1, 3]), 15), 2)
    for xs in ([0, 0], [0, nan], [0, 1]):
      self.assertIsNone(path_y(NS(x=xs, y=[0, 1]), 2))

  def test_camera_cancel_and_ccnc_are_unchanged(self):
    from types import SimpleNamespace as NS
    from unittest.mock import Mock

    from opendbc.car.hyundai.hyundaicanfd import create_acc_cancel
    from opendbc.car.hyundai.values import HyundaiFlags
    from opendbc.sunnypilot.car.hyundai.ccnc import create_ccnc_0x162
    from opendbc.sunnypilot.car.hyundai.lead_data_ext import CanFdLeadData

    packer = Mock()
    bus = NS(ECAN=1)
    fields = dict.fromkeys(("COUNTER", "CHECKSUM", "NEW_SIGNAL_1", "MainMode_ACC", "ACCMode", "ZEROS_9",
                            "CRUISE_STANDSTILL", "ZEROS_5", "DISTANCE_SETTING", "VSetDis"), 1)
    for camera in (False, True):
      flags = HyundaiFlags.CANFD_CAMERA_SCC.value if camera else HyundaiFlags.CANFD_LKA_STEER_MSG.value
      create_acc_cancel(packer, NS(flags=flags), bus, fields)
      name, _, values = packer.make_can_msg.call_args.args
      self.assertEqual(name, "SCC_CONTROL")
      self.assertEqual("NEW_SIGNAL_1" in values, camera)
      self.assertEqual((values["ACCMode"], values["aReqRaw"], values["aReqValue"]), (4, 0, 0))
      self.assertNotIn("ACC_ObjDist", values)
    # Non-interceptor ccNC must ignore interceptor-only lead and side-slot data.
    lead = CanFdLeadData(2, 28.4, -0.5, True, lead_following=True, lead_lateral=-1.2)
    received = {"LEAD_LEFT": 1, "LEAD_LEFT_DISTANCE": 28.4, "LEAD_LEFT_LATERAL": 1.2}
    create_ccnc_0x162(packer, bus, received, True, True, True, False, True, 12.3,
                      adas_drv_interceptor=False, lead_data=lead, hidden_slot=None)
    name, _, values = packer.make_can_msg.call_args.args
    self.assertEqual(name, "CCNC_0x162")
    self.assertEqual((values["LEAD"], values["LEAD_DISTANCE"], values["LEAD_LATERAL"]), (2, 12.3, 0))
    self.assertEqual({k: values[k] for k in received}, received)

    create_ccnc_0x162(packer, bus, received, True, True, True, False, True, 12.3,
                      adas_drv_interceptor=True, lead_data=lead, hidden_slot="LEAD_LEFT")
    name, src, values = packer.make_can_msg.call_args.args
    self.assertEqual((name, src), ("CCNC_0x162", bus.ECAN))
    self.assertEqual((values["LEAD"], values["LEAD_DISTANCE"], values["LEAD_LATERAL"]), (2, 28.4, -1.2))
    self.assertEqual(tuple(values[k] for k in received), (0, 0, 0))
    self.assertEqual(received, {"LEAD_LEFT": 1, "LEAD_LEFT_DISTANCE": 28.4, "LEAD_LEFT_LATERAL": 1.2})

  def test_prediction_compensates_constant_motion_in_all_modes(self):
    for mode in ("raw", "fixed", "adaptive"):
      proc = LeadDisplayProcessor(mode)
      for i in range(20):
        proc.observe(i * 50_000_000, replace(BASE, distance=20 - i / 10))
        self.assertEqual(proc.sample(i * 50_000_000 + 50_000_000), Display(199 - i, -20, -2))

  def test_adaptive_response_and_loss(self):
    positions = {}
    for mode in ("raw", "fixed", "adaptive"):
      proc = LeadDisplayProcessor(mode)
      proc.observe(0, Lead(True, 10, 0, 0, -1))
      proc.observe(50_000_000, Lead(True, 11, 0.6, 0, -1))
      positions[mode] = proc.sample(50_000_000)
      proc.observe(100_000_000, Lead(False, 204.6, 0, 239.4, -1))
      self.assertIsNone(proc.sample(100_000_000))
      proc.observe(150_000_000, Lead(True, 10.5, 0.1, 0, -1))
      self.assertEqual(proc.sample(150_000_000), Display(105, 0, -1))
    fixed, adaptive, raw = positions["fixed"], positions["adaptive"], positions["raw"]
    assert fixed and adaptive and raw
    self.assertTrue(fixed.distance_dm < adaptive.distance_dm <= raw.distance_dm)
    self.assertTrue(fixed.right_dm > adaptive.right_dm >= raw.right_dm)

  def test_display_rejects_quiet_jitter_but_follows_motion(self):
    proc = LeadDisplayProcessor()
    proc.observe(0, Lead(True, 15, 0, 0, 4))
    for i in range(1, 11):
      sign = (-1) ** i
      proc.observe(i * 50_000_000, Lead(True, 15 + sign * 0.06, sign * 0.06, 0, 4))
      self.assertEqual(proc.sample(i * 50_000_000), Display(150, 0, 0))
    proc.observe(550_000_000, Lead(True, 16, 0.5, 0, 4))
    moved = proc.sample(550_000_000)
    assert moved is not None
    self.assertGreaterEqual(moved.distance_dm, 156)
    self.assertLessEqual(moved.right_dm, -4)

  def test_activated_frame_crc_and_every_protected_bit(self):
    from openpilot.tools.replay.hyundai_lead_display import COORDS, audit_candidate, check_frame

    def seal(raw):
      return (binascii.crc_hqx(raw[2:] + b"\xa0\x01", 0) ^ 0x9F5B).to_bytes(2, "little") + raw[2:]

    original = seal(bytes(range(32)))
    display = Display(127, 0, -3)
    delta = audit_candidate(original, display)
    self.assertNotEqual(delta & COORDS, 0)
    self.assertNotEqual(delta & 0xffff, 0)
    shadow = (int.from_bytes(original, "little") ^ delta).to_bytes(32, "little")
    self.assertEqual(inspect_scc(shadow), (127, inspect_scc(original)[1], -3, inspect_scc(original)[3]))
    for bit in range(256):
      changed = (int.from_bytes(shadow, "little") ^ (1 << bit)).to_bytes(32, "little")
      with self.assertRaises(ValueError, msg=f"bit {bit}"):
        check_frame(original, seal(changed) if bit >= 16 else changed, display)

  def test_source_reset_and_packer_rounding(self):
    self.proc.observe(50_000_000, replace(BASE, radar=True, lateral_left=0.25, distance=12.25))
    self.assertTrue(self.proc.reset)
    self.assertEqual(self.proc.sample(50_000_000), Display(123, -20, -2))
    self.proc.clear()
    self.assertIsNone(self.proc.sample(50_000_000))

  def test_packed_hda2_dynamic_positions_only(self):
    from types import SimpleNamespace as NS

    from opendbc.can.packer import CANPacker
    from opendbc.car.hyundai.hyundaicanfd import create_acc_control
    from opendbc.sunnypilot.car.hyundai.lead_data_ext import CanFdLeadData
    from openpilot.tools.replay.hyundai_lead_display import COORDS, audit_candidate

    packer = CANPacker("hyundai_canfd_generated")
    proc = LeadDisplayProcessor()
    for index, speed in enumerate(range(-164, 348)):
      t = index * 50_000_000
      proc.observe(t, Lead(True, 15.36, 0.30, speed / 10, index))
      display = proc.sample(t)
      assert display is not None
      _, frame, _ = create_acc_control(packer, NS(ECAN=1), True, 0, 0, False, bool(index % 2), 80, NS(leadDistanceBars=2),
                                       CanFdLeadData(1, 15.36, speed / 10, True), True,
                                       NS(actual_accel=-0.2, stopping=False, jerk_lower=2, jerk_upper=1))
      self.assertEqual(inspect_scc(frame), (150, speed, 0, 1 if index % 2 else 2))
      delta = audit_candidate(frame, display)
      self.assertNotEqual(delta & COORDS, 0)
      self.assertEqual(delta & ~(COORDS | 0xffff), 0)
      candidate = (int.from_bytes(frame, "little") ^ delta).to_bytes(32, "little")
      self.assertEqual(inspect_scc(candidate), (154, speed, -3, 1 if index % 2 else 2))
