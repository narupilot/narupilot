"""Offline shadow model. Values are hypothetical kph targets, never commands.

The curve maps raw speed to displayed speed. Stored targets stay in raw units;
display requests and display limits are inverted only at the input boundary.
"""
import math

import unittest
from openpilot.common.parameterized import parameterized

from openpilot.selfdrive.locationd.speed_data import Curve


class CruiseShadow:
  """Small state model for checking conversions without vehicle interfaces."""

  def __init__(self, curve):
    self.curve = curve
    self.saved_raw = None
    self.active = False

  def set_display(self, display_kph):
    raw = self.curve.inverse(display_kph) if math.isfinite(display_kph) else None
    if raw is None or not math.isfinite(raw) or self.curve.forward(raw) is None:
      self.active = False
      self.saved_raw = None
      return False
    self.saved_raw = raw
    self.active = True
    return True

  def adjust_display(self, delta_kph):
    if self.saved_raw is None or not self.active:
      return False
    display = self.curve.forward(self.saved_raw)
    if display is None or not math.isfinite(delta_kph):
      self.active = False
      return False
    return self.set_display(display + delta_kph)

  def resume(self):
    self.active = self.saved_raw is not None and self.curve.forward(self.saved_raw) is not None
    return self.active

  def switch_curve(self, curve):
    self.curve = curve
    if self.saved_raw is not None and curve.forward(self.saved_raw) is None:
      self.active = False

  def standstill(self):
    # Restart requires an explicit resume in this shadow model.
    self.active = False

  def target(self, *, stock_scc=False, override=False, standstill=False,
             display_limit=None, lead_raw_ceiling=None):
    if stock_scc:
      self.active = False
      self.saved_raw = None
      return None
    if standstill:
      self.standstill()
      return None
    if override or not self.active or self.saved_raw is None:
      return None
    if self.curve.forward(self.saved_raw) is None:
      return None
    ceilings = [self.saved_raw]
    if display_limit is not None:
      if not math.isfinite(display_limit):
        return None
      raw_limit = self.curve.inverse(display_limit)
      if raw_limit is None or not math.isfinite(raw_limit):
        return None
      ceilings.append(raw_limit)
    if lead_raw_ceiling is not None:
      if not math.isfinite(lead_raw_ceiling) or lead_raw_ceiling < 0:
        return None
      ceilings.append(lead_raw_ceiling)
    return min(ceilings)


def evaluate_raw_samples(curve, samples):
  """Check numerical round trips only; samples do not establish calibration truth."""
  accepted = rejected = 0
  max_error = 0.
  for raw in samples:
    raw = float(raw)
    display = curve.forward(raw) if math.isfinite(raw) else None
    back = curve.inverse(display) if display is not None else None
    if back is None or not math.isfinite(back):
      rejected += 1
      continue
    accepted += 1
    max_error = max(max_error, abs(back - raw))
  return accepted, rejected, max_error


class TestSpeedCruise(unittest.TestCase):
  def setUp(self):
    self.curve = Curve((0., 20., 40., 80.), (0., 22., 43., 83.))

  def test_manual_set_and_adjust_convert_once(self):
    curve = self.curve
    shadow = CruiseShadow(curve)
    assert shadow.set_display(22.)
    assert shadow.target() == 20.
    assert shadow.adjust_display(21.)
    assert shadow.target() == 40.
    assert shadow.adjust_display(-21.)
    assert shadow.target() == 20.

  def test_limits_are_in_their_own_units(self):
    curve = self.curve
    shadow = CruiseShadow(curve)
    assert shadow.set_display(43.)
    assert shadow.target(display_limit=22.) == 20.
    assert shadow.target(display_limit=22., lead_raw_ceiling=15.) == 15.
    assert shadow.target(display_limit=70., lead_raw_ceiling=60.) == 40.
    assert shadow.target() == 40.  # ceilings do not overwrite the setpoint

  def test_override_standstill_restart_and_stock_scc(self):
    curve = self.curve
    shadow = CruiseShadow(curve)
    assert shadow.set_display(22.)
    assert shadow.target(override=True) is None
    assert shadow.target() == 20.
    assert shadow.target(standstill=True) is None
    assert shadow.target() is None
    assert shadow.resume()
    assert shadow.target() == 20.
    assert shadow.target(stock_scc=True) is None
    assert not shadow.resume()
    assert shadow.target() is None

  def test_switch_preserves_raw_target_without_repeated_conversion(self):
    curve = self.curve
    shadow = CruiseShadow(curve)
    assert shadow.set_display(43.)
    other = Curve((0., 20., 40., 80.), (0., 21., 42., 84.))
    for _ in range(10):
      shadow.switch_curve(other)
      assert shadow.target() == 40.
      assert shadow.curve.forward(shadow.saved_raw) == 42.
      shadow.switch_curve(curve)
      assert shadow.target() == 40.


  @parameterized.expand([-1., 84., float('nan'), float('inf')])
  def test_unknown_setpoint_blocks_output(self, value):
    curve = self.curve
    shadow = CruiseShadow(curve)
    assert shadow.set_display(22.)
    assert not shadow.set_display(value)
    assert shadow.target() is None
    assert not shadow.resume()

  def test_unknown_limits_and_switch_block_output(self):
    curve = self.curve
    shadow = CruiseShadow(curve)
    assert shadow.set_display(43.)
    assert shadow.target(display_limit=100.) is None
    assert shadow.target(lead_raw_ceiling=float('nan')) is None
    shadow.switch_curve(Curve((0., 10.), (0., 11.)))
    assert shadow.target() is None
    assert not shadow.resume()

  def test_sample_evaluation(self):
    curve = self.curve
    accepted, rejected, error = evaluate_raw_samples(curve, [0., 1., 20., 40., 80., 81., float('nan')])
    assert (accepted, rejected) == (5, 2)
    assert error < 1e-10
