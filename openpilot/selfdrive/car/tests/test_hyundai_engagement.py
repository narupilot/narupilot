"""Hyundai software cruise engagement, through the real falling edge and event gates."""
import unittest
from unittest.mock import Mock

from opendbc.car.interfaces import CarStateBase
from opendbc.car.structs import car
from openpilot.cereal import custom, log
from openpilot.selfdrive.car.car_events import CarEvents
from openpilot.selfdrive.car.cruise import VCruiseHelper, V_CRUISE_UNSET
from openpilot.selfdrive.car.hyundai_engagement import Button, HyundaiEngagement, mapped_cruise, resume_requested
from openpilot.selfdrive.selfdrived.state import StateMachine

PLUS, MINUS, CANCEL = Button.accelCruise, Button.decelCruise, Button.cancel
Event = log.OnroadEvent.EventName


class Stream(dict):
  frame = 0
  healthy = True
  valid = {"onroadEvents": True}
  alive = {"onroadEvents": True}

  def all_checks(self, topics):
    return self.healthy and topics == ["carControl"]


class TestEngagement(unittest.TestCase):
  def setUp(self):
    self.cp = car.CarParams(brand="hyundai", carFingerprint="HYUNDAI_IONIQ_5", openpilotLongitudinalControl=True, pcmCruise=False)
    self.sm = Stream(carControl=car.CarControl(), onroadEvents=[])
    self.gate = HyundaiEngagement()
    self.cs = car.CarState(vEgo=65/3.6, canValid=True, gearShifter="drive", cruiseState={"available": True})
    self.helper = VCruiseHelper(self.cp, custom.CarParamsSP(pcmCruiseSpeed=False))
    self.helper.enable_button_timers = dict.fromkeys(self.helper.enable_button_timers, 0)
    self.helper.get_minimum_set_speed(True)

  def tick(self, *edges):
    self.sm.frame += 1
    self.cs.buttonEvents = [car.CarState.ButtonEvent(type=b, pressed=p) for b, p in edges]
    self.cs.buttonEnable = CarStateBase.update_button_enable(Mock(spec=CarStateBase, CP=self.cp), self.cs.buttonEvents)
    return self.gate.update(self.cs, self.sm)

  def events(self):
    events = CarEvents(self.cp).update(self.cs, self.cs, self.sm["carControl"])
    if self.cs.vCruise > 250 and resume_requested(self.cs.buttonEvents, True):
      events.add(Event.resumeBlocked)
    return events

  def test_mapping(self):
    for previous in (100, V_CRUISE_UNSET):
      for speed, plus, minus in ((65, 90, 65), (110, 110, 110), (90, 90, 90), (0, 90, 40), (147, 145, 145)):
        for button, expected in ((PLUS, plus), (MINUS, minus)):
          with self.subTest(previous=previous, speed=speed, button=button):
            self.setUp()
            self.cs.vCruise = self.helper.v_cruise_kph = self.helper.v_cruise_kph_last = previous
            self.cs.vEgo = speed / 3.6
            self.tick((button, True))
            self.assertFalse(self.cs.buttonEnable)
            self.assertFalse(resume_requested(self.cs.buttonEvents, True))
            for _ in range(120):
              self.tick()
            self.tick((button, False))
            self.assertTrue(self.cs.buttonEnable)
            self.tick()
            self.sm["carControl"].enabled = True
            intent = self.tick()
            self.assertEqual(intent, button)
            self.helper.initialize_v_cruise(self.cs, 90, intent)
            self.assertEqual(self.helper.v_cruise_kph, expected)
            self.assertEqual(self.helper.v_cruise_cluster_kph, expected)
            self.assertIsNone(self.tick())

  def test_events_and_cancel(self):
    for lateral in (False, True):
      for button in (PLUS, MINUS):
        self.setUp()
        sm = StateMachine()
        self.sm["carControl"].latActive = lateral
        self.cs.vCruise = V_CRUISE_UNSET
        self.tick((button, True))
        self.assertFalse(sm.update(self.events())[0])
        self.tick((button, False))
        self.assertTrue(sm.update(self.events())[0])
        self.sm["carControl"].enabled = True
        self.tick((CANCEL, True))
        self.assertTrue(self.events().has(Event.buttonCancel))
        self.assertFalse(sm.update(self.events())[0])
        self.sm["carControl"].enabled = False
        self.tick((CANCEL, False))
        self.assertFalse(sm.update(self.events())[0])
        self.assertFalse(self.cs.buttonEnable)

  def test_interrupted_press(self):
    for fault in ("main", "brake", "cancel", "other", "invalid", "fault", "comm", "transition"):
      self.setUp()
      self.tick((PLUS, True))
      self.cs.cruiseState.available = fault != "main"
      self.cs.brakePressed = fault == "brake"
      self.cs.canValid = fault != "invalid"
      self.sm.healthy = fault != "comm"
      self.sm["carControl"].enabled = fault == "transition"
      self.sm["onroadEvents"] = [log.OnroadEvent(noEntry=True)] if fault == "fault" else []
      edges = {"cancel": [(CANCEL, True)], "other": [(MINUS, True)]}
      self.tick(*edges.get(fault, []))
      self.sm.healthy = self.cs.cruiseState.available = self.cs.canValid = True
      self.cs.brakePressed = self.sm["carControl"].enabled = False
      self.sm["onroadEvents"] = []
      self.tick((PLUS, False))
      self.assertFalse(self.cs.buttonEnable, fault)
      self.assertIsNone(self.gate.released)

  def test_no_duplicate_or_mixed_edges(self):
    self.tick((PLUS, False))
    self.assertFalse(self.cs.buttonEnable)
    self.tick((PLUS, True))
    self.tick((PLUS, False), (MINUS, True))
    self.assertFalse(self.cs.buttonEnable)
    self.tick((MINUS, False))
    self.assertFalse(self.cs.buttonEnable)
    for _ in range(2):
      self.tick((MINUS, True))
    self.tick((MINUS, False))
    self.assertTrue(self.cs.buttonEnable)
    for edge in ((MINUS, False), (MINUS, True), (MINUS, False)):
      self.tick(edge)
      self.assertFalse(self.cs.buttonEnable)
    for _ in range(55):
      self.tick()
    self.assertIsNone(self.gate.released)

  def test_software_scope_and_pedal(self):
    self.assertTrue(mapped_cruise(self.cp, "dev"))
    self.assertFalse(mapped_cruise(self.cp, "stable"))
    for attr, value in (("brand", "toyota"), ("pcmCruise", True), ("openpilotLongitudinalControl", False)):
      cp = self.cp.as_reader().as_builder()
      setattr(cp, attr, value)
      self.assertFalse(mapped_cruise(cp, "dev"))
    self.sm["carControl"].enabled = True
    self.sm["carControl"].longActive = False
    self.cs.gasPressed = True
    self.tick((PLUS, True))
    self.assertTrue(resume_requested(self.cs.buttonEvents, False))
    self.tick((PLUS, False))
    self.assertTrue(self.cs.buttonEnable)
    self.assertIsNone(self.gate.released)
    self.tick((Button.resumeCruise, True))
    self.assertTrue(resume_requested(self.cs.buttonEvents, True))

  def test_existing_selected_speed(self):
    for speed, expected in ((None, 65), (68, 68), (68.6, 69)):
      self.helper.cluster_speed = speed / 3.6 if speed else None
      self.helper.initialize_v_cruise(self.cs, 90, MINUS)
      self.assertEqual(self.helper.v_cruise_kph, expected)
      self.helper.initialize_v_cruise(self.cs, 90, PLUS)
      self.assertEqual(self.helper.v_cruise_kph, 90)

  def test_release_bounce_then_new_adjustment(self):
    for button, speed, step in ((PLUS, 90, 1), (MINUS, 65, -1)):
      self.setUp()
      self.helper.custom_acc_enabled = False
      for pressed in (True, False):
        self.tick((button, pressed))
        self.helper.update_v_cruise(self.cs, False, True)
      self.sm["carControl"].enabled = True
      intent = self.tick()
      self.helper.update_v_cruise(self.cs, True, True)
      self.helper.initialize_v_cruise(self.cs, 90, intent)
      for pressed in (False, False, True, False):
        self.tick((button, pressed))
        self.helper.update_v_cruise(self.cs, True, True)
        self.assertEqual(self.helper.v_cruise_kph, speed)
      for _ in range(15):
        self.tick()
        self.helper.update_v_cruise(self.cs, True, True)
      for pressed in (True, False):
        self.tick((button, pressed))
        self.helper.update_v_cruise(self.cs, True, True)
      self.assertEqual(self.helper.v_cruise_kph, speed + step)
