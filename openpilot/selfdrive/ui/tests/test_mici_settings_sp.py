import unittest
from unittest.mock import Mock, call, patch

from openpilot.selfdrive.ui.sunnypilot.mici.layouts import settings as settings_sp


class TestMiciSettingsSP(unittest.TestCase):
  def test_settings_buttons_keep_device_and_network_callbacks_after_vehicle_insertion(self):
    buttons = [Mock(name=name) for name in ("driving", "vehicle", "network", "device", "software", "firehose", "developer")]
    device_panel = Mock(name="device_panel")
    network_panel = Mock(name="network_panel")

    def init_base(layout):
      layout._scroller = Mock()
      layout._scroller._items = buttons.copy()
      layout._device_button = buttons[3]
      layout._device_panel = device_panel
      for button, panel in ((buttons[2], network_panel), (buttons[3], device_panel)):
        button.set_click_callback.side_effect = lambda callback, b=button: setattr(b, "click_callback", callback)
        button.set_click_callback(lambda p=panel: settings_sp.gui_app.push_widget(p))

    with (patch.object(settings_sp.OP.SettingsLayout, "__init__", init_base),
          patch.object(settings_sp.gui_app, "texture", return_value=Mock()),
          patch.object(settings_sp.gui_app, "push_widget") as push_widget,
          patch.object(settings_sp.SettingsBigButton, "__new__", side_effect=lambda cls, *args, **kwargs: Mock()),
          patch.object(settings_sp.SunnylinkBigButton, "__new__", side_effect=lambda cls, *args, **kwargs: Mock()),
          patch.object(settings_sp.BigCircleButton, "__new__", side_effect=lambda cls, *args, **kwargs: Mock()),
          patch.object(settings_sp, "SunnylinkLayoutMici"),
          patch.object(settings_sp, "ModelsLayoutMici")):
      settings_sp.SettingsLayoutSP()
      for button in (buttons[2], buttons[3]):
        button.set_click_callback.assert_called_once()
        button.click_callback()
      push_widget.assert_has_calls([call(network_panel), call(device_panel)])
