"""Offline bridge between physical stalk samples and the request lifecycle.

The result is an intent for inspection only. This module does not publish
messages, request a diagnostic session, or control a vehicle.
"""
from __future__ import annotations

from opendbc.narupilot.turn import StalkSample, normalize_stalk
from openpilot.sunnypilot.selfdrive.controls.lib.narupilot_maneuver_blinker import ManeuverBlinkerRequest


class ManeuverTurnObserver:
  def __init__(self, *, timeout: float, max_sample_age: float):
    self.request = ManeuverBlinkerRequest(timeout=timeout)
    self.max_sample_age = max_sample_age

  def update(self, *, now: float, sample: StalkSample | None, engaged: bool,
             eligible: bool, valid: bool, steering_pressed: bool, maneuver_active: bool,
             maneuver_finished: bool, canceled: bool) -> int:
    """Return an offline intent from one coherent sample.

    The caller must supply independently validated maneuver eligibility and
    driver state. Unknown or malformed boolean inputs invalidate the sample.
    """
    stalk = normalize_stalk(sample, now=now, max_age=self.max_sample_age)
    flags = (engaged, eligible, valid, steering_pressed, maneuver_active, maneuver_finished, canceled)
    flags_valid = all(type(flag) is bool for flag in flags)
    if type(now) not in (int, float):
      now = float("nan")
    return self.request.update(
      now=now, touch=stalk.touch, full_stalk=stalk.full_stalk,
      engaged=engaged is True, eligible=eligible is True,
      valid=valid is True and stalk.valid and flags_valid,
      steering_pressed=steering_pressed is True, hazards=stalk.hazards,
      maneuver_active=maneuver_active is True, maneuver_finished=maneuver_finished is True,
      canceled=canceled is True,
    )
