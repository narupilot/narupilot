import math
import unittest

import numpy as np

from openpilot.selfdrive.locationd.speed_data.temporary import TripCorrection


def test_immediate_projection_and_quantum():
  for q in (1., 1.609344, .5):
    model = TripCorrection(q)
    raw = round(43./q)*q
    model.observe(0., 40., raw)
    assert model.offset == raw-40.
    assert model.display(0., 40., raw) == raw
    shown = model.display(.01, 40.2, raw)
    assert shown is not None and abs(shown-raw) <= .49*q


def test_delay_fit_and_bounded_history():
  model = TripCorrection(1.)
  for t in np.arange(0, 12, .05):
    model.observe(t, 40+6*np.sin(t), round(43+6*np.sin(t-.28)))
  assert len(model.rows) == 100
  assert model.offset is not None and abs(model.offset-3.) < .2
  assert abs(model.delay-.28) < .06
  assert model.display(12., 100., 103.) is None


def test_failed_fit_expires_to_last_five_median(monkeypatch):
  model = TripCorrection(1.)
  for t in np.arange(0, 5, .05):
    model.observe(t, 40+6*np.sin(t), round(43+6*np.sin(t-.28)))
  assert model.fitted is not None
  monkeypatch.setattr(model, 'fit', lambda t: None)
  for t in np.arange(5, 8.5, .05):
    model.observe(t, 40., 45.)
  assert model.fitted is None
  assert model.offset == 5.
  assert model.display(9., 40., 45.) is None


class TestInvalidObservation(unittest.TestCase):
  def test_invalid_observation_clears_state(self):
    for t, wheel, raw in [
      (float('nan'), 40., 43.), (1., float('inf'), 43.), (1., 40., float('nan')),
      (1., -1., 43.), (1., 256., 254.), (1., 40., 255.), (1., 40., 43.2),
      (1., 40., 60.), (-1., 40., 43.),
    ]:
      with self.subTest(t=t, wheel=wheel, raw=raw):
        model = TripCorrection(1.)
        model.observe(.9, 40., 43.)
        model.observe(t, wheel, raw)
        assert not model.rows and model.offset is None
        assert model.display(1., 40., 43.) is None


def test_gap_and_time_reversal_reset():
  model = TripCorrection(1.)
  model.observe(1., 40., 43.)
  model.observe(2., 40., 44.)
  assert len(model.rows) == 1 and model.offset == 4.
  model.observe(1.5, 40., 45.)
  assert len(model.rows) == 1 and model.offset == 5.


def test_invalid_quantum_and_display():
  for q in (0., -1., math.inf, math.nan):
    with np.testing.assert_raises(ValueError):
      TripCorrection(q)
  model = TripCorrection(1.)
  model.observe(1., 40., 43.)
  assert model.display(.99, 40., 43.) is None
  assert model.display(1.3, 40., 43.) is None
  assert model.display(1., 40., 43.2) is None
  assert model.display(1., 40., 50.) is None


def test_low_speed_stop_and_creep():
  model = TripCorrection(1.)
  model.observe(0., 0., 0.)
  assert model.display(0., 0., 0.) == 0.
  model.observe(.1, .2, 1.)
  assert model.display(.1, .2, 1.) == 0.
  model.observe(.2, 2., 0.)
  assert model.display(.2, 2., 0.) == 0.
  model.observe(.3, 1.8, 2.)
  shown = model.display(.3, 1.8, 2.)
  assert shown is not None and 1.51 <= shown <= 2.49
  model.observe(.4, .1, 0.)
  assert model.display(.4, .1, 0.) == 0.
  assert model.display(.7, .1, 0.) is None


def test_low_speed_does_not_change_moving_fit():
  model = TripCorrection(1.)
  model.observe(0., 2.9, 3.)
  model.observe(.1, 3., 4.)
  assert len(model.rows) == 1
  assert model.display(.1, 3., 4.) == 4.
  model.observe(.2, 2.9, 3.)
  assert len(model.rows) == 1
  assert model.display(.2, 2.9, 3.) == 3.
