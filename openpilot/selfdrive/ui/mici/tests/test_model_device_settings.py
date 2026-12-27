import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.sunnypilot.mici.layouts import models


class TestMiciModelSettings(unittest.TestCase):
  def test_lane_turn_picker_stores_mph_in_both_unit_modes(self):
    for metric in (False, True):
      params = Mock()
      state = SimpleNamespace(is_metric=metric, params=params)
      control = Mock(_allowed=lambda: True, _number=lambda: 1900, _key="LaneTurnValue", _refresh=Mock())
      with (patch.object(models, "ui_state", state), patch.object(models, "InitialCruiseSpeedPicker") as picker,
            patch.object(models.gui_app, "push_widget")):
        models.LaneTurnSpeedRange._open(control)
        kwargs = picker.call_args.kwargs
        values, index = kwargs["options"]()
        self.assertEqual(values[index], 1900 if not metric else min(values, key=lambda v: abs(v - 1900)))
        self.assertTrue(all(500 <= v <= 2000 for v in values))
        kwargs["save"](values[index])
        params.put.assert_called_once_with("LaneTurnValue", values[index] / 100, block=True)
        state.is_metric = not metric
        self.assertFalse(kwargs["allowed"]())
        kwargs["save"](values[index])
        self.assertEqual(params.put.call_count, 1)
