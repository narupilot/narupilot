from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.sunnypilot.livedelay.helpers import get_lat_delay
from openpilot.sunnypilot.livedelay.lagd_toggle import LagdToggle


def test_selected_delay_and_cache_follow_toggle():
  params = Mock()
  params.get_bool.return_value = True
  params.get.return_value = 0.25
  cp = SimpleNamespace(steerActuatorDelay=0.15)
  msg = SimpleNamespace(valid=True, lateralDelay=SimpleNamespace(lateralDelay=0.33))

  with patch('openpilot.sunnypilot.livedelay.lagd_toggle.Params', return_value=params):
    toggle = LagdToggle(cp)
    assert toggle.selected_delay(msg) == 0.33
    toggle.update(msg)
    params.put.assert_called_with('LagdValueCache', 0.33)

    params.get_bool.return_value = False
    toggle.update(msg)
    assert abs(toggle.selected_delay(msg) - 0.40) < 1e-9
    params.put.assert_called_with('LagdValueCache', toggle.selected_delay(msg))
    assert msg.lateralDelay.lateralDelay == 0.33

    params.get.return_value = 0.30
    toggle.update(msg)
    assert abs(toggle.selected_delay(msg) - 0.45) < 1e-9

    params.get_bool.return_value = True
    toggle.update(msg)
    assert toggle.selected_delay(msg) == 0.33


def test_consumer_uses_published_delay_without_reading_cache():
  params = Mock()
  assert get_lat_delay(params, 0.31) == 0.31
  params.assert_not_called()
  params.get.assert_not_called()
  params.get_bool.assert_not_called()


def test_manual_initialization_ignores_stale_learned_cache():
  params = Mock()
  params.get_bool.return_value = False
  params.get.return_value = 0.2
  cp = SimpleNamespace(steerActuatorDelay=0.12)
  msg = SimpleNamespace(valid=True, lateralDelay=SimpleNamespace(lateralDelay=0.55))

  with patch('openpilot.sunnypilot.livedelay.lagd_toggle.Params', return_value=params):
    toggle = LagdToggle(cp)
    assert abs(toggle.selected_delay(msg) - 0.32) < 1e-9
    params.get.assert_called_once_with('LagdToggleDelay', return_default=True)
    params.get_bool.return_value = True
    toggle.update(msg)
    assert toggle.selected_delay(msg) == 0.55


def test_invalid_manual_setting_uses_existing_software_default():
  params = Mock()
  params.get_bool.return_value = False
  msg = SimpleNamespace(valid=True, lateralDelay=SimpleNamespace(lateralDelay=0.55))
  with patch('openpilot.sunnypilot.livedelay.lagd_toggle.Params', return_value=params):
    for delay in (None, float("nan"), float("inf"), -1.0):
      params.get.return_value = delay
      toggle = LagdToggle(SimpleNamespace(steerActuatorDelay=0.12))
      assert toggle.selected_delay(msg) == 0.32


def test_invalid_event_keeps_its_validity_and_uses_the_estimator_default():
  params = Mock()
  params.get_bool.return_value = True
  with patch('openpilot.sunnypilot.livedelay.lagd_toggle.Params', return_value=params):
    toggle = LagdToggle(SimpleNamespace(steerActuatorDelay=0.12))
    for valid, lag in ((False, 0.4), (True, float("nan"))):
      msg = SimpleNamespace(valid=valid, lateralDelay=SimpleNamespace(lateralDelay=lag))
      assert toggle.selected_delay(msg) == 0.32
      assert msg.valid == valid
