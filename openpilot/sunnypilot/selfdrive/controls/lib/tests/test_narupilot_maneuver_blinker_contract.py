"""Offline contract tests for a maneuver-linked turn-signal request.

This is a reference model, not a vehicle controller. It has no CAN output,
diagnostic-session handling, or connection to the production desire helper.
"""
from dataclasses import dataclass
import math
import unittest


@dataclass
class ManeuverBlinkerReference:
  direction: int = 0
  deadline: float = 0.0
  previous_touch: int = 0
  previous_time: float = 0.0
  seen_maneuver: bool = False

  def update(self, *, now: float, touch: int = 0, engaged: bool = True,
             eligible: bool = True, valid: bool = True, steering_pressed: bool = False,
             full_stalk: bool = False, hazards: bool = False,
             maneuver_active: bool = False, maneuver_finished: bool = False,
             canceled: bool = False) -> int:
    """Return a simulated direction request; touch is a validated physical input.

    No lamp-derived input is accepted. An eligibility check in a future adapter
    must retain the existing maneuver, driver-monitoring, and safety conditions.
    The timeout is an unvalidated reference-model value, not a vehicle calibration.
    """
    rising = touch in (-1, 1) and self.previous_touch == 0
    self.previous_touch = touch
    invalid_time = not math.isfinite(now) or now < self.previous_time
    if not invalid_time:
      self.previous_time = now

    stop = (invalid_time or not engaged or not eligible or not valid or steering_pressed
            or full_stalk or hazards or canceled or maneuver_finished
            or touch not in (-1, 0, 1))
    if self.direction:
      stop = (stop or now >= self.deadline or touch == -self.direction
              or (self.seen_maneuver and not maneuver_active))
    if stop:
      self.direction = 0
      self.seen_maneuver = False
      return 0

    if not self.direction and rising and not maneuver_active:
      self.direction = touch
      self.deadline = now + 10.0
      self.seen_maneuver = False
    if self.direction and maneuver_active:
      self.seen_maneuver = True
    return self.direction


class TestManeuverBlinkerReference(unittest.TestCase):
  def test_one_touch_persists_after_release_until_finished(self):
    for direction in (-1, 1):
      with self.subTest(direction=direction):
        model = ManeuverBlinkerReference()
        self.assertEqual(model.update(now=1, touch=direction), direction)
        self.assertEqual(model.update(now=2), direction)
        self.assertEqual(model.update(now=4, maneuver_active=True), direction)
        self.assertEqual(model.update(now=5, maneuver_finished=True), 0)
        self.assertEqual(model.update(now=6), 0)

  def test_driver_steering_cancels_immediately(self):
    for active in (False, True):
      with self.subTest(active=active):
        model = ManeuverBlinkerReference()
        self.assertEqual(model.update(now=1, touch=1), 1)
        self.assertEqual(model.update(now=2, maneuver_active=active,
                                      steering_pressed=True), 0)
        self.assertEqual(model.update(now=3), 0)

  def test_termination_conditions(self):
    for condition in ("engaged", "eligible", "valid", "full_stalk", "hazards", "canceled"):
      with self.subTest(condition=condition):
        model = ManeuverBlinkerReference()
        model.update(now=1, touch=1)
        value = condition not in ("engaged", "eligible", "valid")
        self.assertEqual(model.update(now=2, **{condition: value}), 0)

  def test_no_retrigger_from_held_input_after_cancellation(self):
    model = ManeuverBlinkerReference()
    self.assertEqual(model.update(now=1, touch=1), 1)
    self.assertEqual(model.update(now=2, touch=1, steering_pressed=True), 0)
    self.assertEqual(model.update(now=3, touch=1), 0)
    self.assertEqual(model.update(now=4), 0)
    self.assertEqual(model.update(now=5, touch=1), 1)

  def test_opposite_input_cancels_without_starting_another_request(self):
    model = ManeuverBlinkerReference()
    model.update(now=1, touch=1)
    self.assertEqual(model.update(now=2, touch=-1), 0)
    self.assertEqual(model.update(now=3, touch=-1), 0)

  def test_timeout_and_maneuver_loss(self):
    model = ManeuverBlinkerReference()
    model.update(now=1, touch=1)
    self.assertEqual(model.update(now=11), 0)
    model.update(now=12, touch=-1)
    model.update(now=13, maneuver_active=True)
    self.assertEqual(model.update(now=14, maneuver_active=False), 0)

  def test_disengaged_input_not_replayed_on_engagement(self):
    model = ManeuverBlinkerReference()
    self.assertEqual(model.update(now=1, touch=1, engaged=False), 0)
    self.assertEqual(model.update(now=2, touch=1), 0)

  def test_invalid_clock_cancels(self):
    model = ManeuverBlinkerReference()
    model.update(now=2, touch=1)
    self.assertEqual(model.update(now=1), 0)


if __name__ == "__main__":
  unittest.main()
