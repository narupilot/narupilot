"""Pure request lifecycle for a future, independently validated vehicle adapter.

This module deliberately has no CAN transmission, diagnostic session, or
vehicle controller integration. A nonzero direction is an intent, not permission
to actuate a vehicle. The caller must supply validated physical inputs and
preserve all existing maneuver approval and safety conditions.
"""
import math


class ManeuverBlinkerRequest:
  def __init__(self, timeout: float):
    if not math.isfinite(timeout) or timeout <= 0:
      raise ValueError("timeout must be positive and finite")
    self.timeout = timeout
    self.direction = 0
    self.deadline = 0.0
    self.last_time: float | None = None
    self.armed = False
    self.seen_maneuver = False

  def _stop(self) -> int:
    self.direction = 0
    self.deadline = 0.0
    self.armed = False
    self.seen_maneuver = False
    return 0

  def update(self, *, now: float, touch: int, full_stalk: bool,
             engaged: bool, eligible: bool, valid: bool, steering_pressed: bool,
             hazards: bool, maneuver_active: bool, maneuver_finished: bool,
             canceled: bool) -> int:
    """Update a single request from one coherent, fresh input sample.

    Directions are -1 (left), 0 (neutral), and +1 (right). The caller must
    distinguish an actual one-touch input from full stalk and lamp feedback.
    Driver steering cancels in this update, including before maneuver start.
    A neutral eligible sample is required before another physical request.
    """
    if not math.isfinite(now) or (self.last_time is not None and now < self.last_time):
      return self._stop()
    self.last_time = now

    if (not engaged or not eligible or not valid or steering_pressed or hazards
        or full_stalk or canceled or maneuver_finished or type(touch) is not int or touch not in (-1, 0, 1)):
      return self._stop()

    if self.direction:
      if (now >= self.deadline or touch == -self.direction
          or (self.seen_maneuver and not maneuver_active)):
        return self._stop()
      self.seen_maneuver |= maneuver_active
      return self.direction

    if maneuver_active:
      self.armed = False
    elif touch == 0:
      self.armed = True
    elif self.armed:
      deadline = now + self.timeout
      if not math.isfinite(deadline):
        return self._stop()
      self.direction = touch
      self.deadline = deadline
      self.armed = False
    return self.direction
