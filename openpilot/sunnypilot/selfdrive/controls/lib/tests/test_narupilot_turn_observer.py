import unittest

from opendbc.narupilot.turn import SignalSource, StalkPosition, StalkSample
from openpilot.sunnypilot.selfdrive.controls.lib.narupilot_turn_observer import ManeuverTurnObserver


class TestManeuverTurnObserver(unittest.TestCase):
  def setUp(self):
    self.observer = ManeuverTurnObserver(timeout=10., max_sample_age=0.5)

  def update(self, now, position=StalkPosition.NEUTRAL, source=SignalSource.PHYSICAL_STALK,
             hazards=False, timestamp=None, **overrides):
    flags = {"engaged": True, "eligible": True, "valid": True, "steering_pressed": False,
                 "maneuver_active": False, "maneuver_finished": False, "canceled": False}
    flags.update(overrides)
    sample = StalkSample(position, source, hazards, now if timestamp is None else timestamp)
    return self.observer.update(now=now, sample=sample, **flags)

  def test_physical_request_and_driver_takeover(self):
    self.assertEqual(self.update(0.), 0)
    self.assertEqual(self.update(0.1, StalkPosition.LEFT_TOUCH), -1)
    self.assertEqual(self.update(0.2, maneuver_active=True), -1)
    self.assertEqual(self.update(0.3, maneuver_active=True, steering_pressed=True), 0)
    self.assertEqual(self.update(0.4, StalkPosition.LEFT_TOUCH), 0)
    self.assertEqual(self.update(0.5), 0)
    self.assertEqual(self.update(0.6, StalkPosition.RIGHT_TOUCH), 1)
    self.assertEqual(self.update(0.7, maneuver_finished=True), 0)

  def test_lamp_feedback_never_arms_or_sustains(self):
    self.assertEqual(self.update(0., source=SignalSource.LAMP_FEEDBACK), 0)
    self.assertEqual(self.update(0.1, StalkPosition.LEFT_TOUCH), 0)
    self.assertEqual(self.update(0.2), 0)
    self.assertEqual(self.update(0.3, StalkPosition.LEFT_TOUCH), -1)
    self.assertEqual(self.update(0.4, source=SignalSource.LAMP_FEEDBACK), 0)
    self.assertEqual(self.update(0.5, StalkPosition.LEFT_TOUCH), 0)

  def test_invalid_inputs_cancel_and_require_neutral(self):
    for invalid in ({"timestamp": -1.}, {"timestamp": 3.}, {"hazards": True},
                    {"position": StalkPosition.RIGHT_FULL}, {"valid": False},
                    {"eligible": False}, {"canceled": True}, {"steering_pressed": 1}):
      with self.subTest(invalid=invalid):
        self.setUp()
        self.update(0.)
        self.assertEqual(self.update(0.1, StalkPosition.RIGHT_TOUCH), 1)
        self.assertEqual(self.update(0.2, **invalid), 0)
        self.assertEqual(self.update(0.3, StalkPosition.RIGHT_TOUCH), 0)

  def test_opposite_and_timeout(self):
    self.update(0.)
    self.assertEqual(self.update(1., StalkPosition.RIGHT_TOUCH), 1)
    self.assertEqual(self.update(2., StalkPosition.LEFT_TOUCH), 0)
    self.assertEqual(self.update(3., StalkPosition.LEFT_TOUCH), 0)
    self.update(4.)
    self.assertEqual(self.update(5., StalkPosition.LEFT_TOUCH), -1)
    self.assertEqual(self.update(15.), 0)


if __name__ == "__main__":
  unittest.main()
