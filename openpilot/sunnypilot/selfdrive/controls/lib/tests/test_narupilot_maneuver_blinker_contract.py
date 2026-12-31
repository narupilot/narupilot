"""Unit tests for the isolated request module; no vehicle output."""
import unittest

from openpilot.sunnypilot.selfdrive.controls.lib.narupilot_maneuver_blinker import ManeuverBlinkerRequest


def update(request, now, **overrides):
  inputs = {"touch": 0, "full_stalk": False, "engaged": True, "eligible": True, "valid": True,
            "steering_pressed": False, "hazards": False, "maneuver_active": False,
            "maneuver_finished": False, "canceled": False}
  inputs.update(overrides)
  return request.update(now=now, **inputs)


def start(direction=1):
  request = ManeuverBlinkerRequest(timeout=10.)
  assert update(request, 0.) == 0
  assert update(request, 1., touch=direction) == direction
  return request


class TestManeuverBlinkerRequest(unittest.TestCase):
  def test_one_touch_persists_until_maneuver_finishes(self):
    for direction in (-1, 1):
      with self.subTest(direction=direction):
        request = start(direction)
        self.assertEqual(update(request, 2.), direction)
        self.assertEqual(update(request, 4., maneuver_active=True), direction)
        self.assertEqual(update(request, 5., maneuver_finished=True), 0)
        self.assertEqual(update(request, 6.), 0)

  def test_steering_cancels_waiting_and_active(self):
    for active in (False, True):
      with self.subTest(active=active):
        request = start()
        self.assertEqual(update(request, 2., maneuver_active=active), 1)
        self.assertEqual(update(request, 3., maneuver_active=active, steering_pressed=True), 0)
        self.assertEqual(update(request, 4.), 0)

  def test_driver_priority_and_faults(self):
    for condition in ("engaged", "eligible", "valid", "full_stalk", "hazards", "canceled"):
      with self.subTest(condition=condition):
        request = start()
        value = condition not in ("engaged", "eligible", "valid")
        self.assertEqual(update(request, 2., **{condition: value}), 0)

  def test_no_retrigger_from_held_stalk(self):
    request = start()
    self.assertEqual(update(request, 2., touch=1, steering_pressed=True), 0)
    self.assertEqual(update(request, 3., touch=1), 0)
    self.assertEqual(update(request, 4.), 0)
    self.assertEqual(update(request, 5., touch=1), 1)

  def test_opposite_stalk_cancels(self):
    request = start()
    self.assertEqual(update(request, 2., touch=-1), 0)
    self.assertEqual(update(request, 3., touch=-1), 0)

  def test_timeout(self):
    request = start()
    self.assertEqual(update(request, 10.99), 1)
    self.assertEqual(update(request, 11.), 0)

  def test_maneuver_loss(self):
    request = start()
    self.assertEqual(update(request, 2., maneuver_active=True), 1)
    self.assertEqual(update(request, 3.), 0)

  def test_disengaged_or_initial_held_stalk_is_not_replayed(self):
    request = ManeuverBlinkerRequest(timeout=10.)
    self.assertEqual(update(request, 0., touch=1), 0)
    self.assertEqual(update(request, 1., touch=1, engaged=False), 0)
    self.assertEqual(update(request, 2., touch=1), 0)
    self.assertEqual(update(request, 3.), 0)
    self.assertEqual(update(request, 4., touch=1), 1)

  def test_invalid_clock_and_input(self):
    request = start()
    self.assertEqual(update(request, 0.5), 0)
    self.assertEqual(update(request, 2.), 0)
    self.assertEqual(update(request, 3., touch=1), 1)
    self.assertEqual(update(request, float("nan")), 0)
    self.assertEqual(update(request, 4., touch=2), 0)

  def test_already_active_maneuver_cannot_arm_new_request(self):
    request = ManeuverBlinkerRequest(timeout=10.)
    self.assertEqual(update(request, 0.), 0)
    self.assertEqual(update(request, 1., touch=1, maneuver_active=True), 0)
    self.assertEqual(update(request, 2., touch=1), 0)

  def test_non_integer_direction_cancels_and_requires_rearming(self):
    for touch in (True, False, 1.0, -1.0, None, "1"):
      with self.subTest(touch=touch):
        request = start()
        self.assertEqual(update(request, 2., touch=touch), 0)
        self.assertEqual(update(request, 3., touch=1), 0)
        self.assertEqual(update(request, 4., touch=0), 0)
        self.assertEqual(update(request, 5., touch=1), 1)

  def test_invalid_timeout(self):
    for value in (0., -1., float("nan"), float("inf")):
      with self.subTest(value=value), self.assertRaises(ValueError):
        ManeuverBlinkerRequest(timeout=value)


if __name__ == "__main__":
  unittest.main()
