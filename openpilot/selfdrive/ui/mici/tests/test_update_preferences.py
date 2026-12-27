import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.mici.layouts.settings import software


class TestMiciUpdatePreferences(unittest.TestCase):
  def test_disable_updates_requires_offroad_confirmation(self):
    params = Mock()
    params.get_bool.return_value = False
    state = SimpleNamespace(params=params, is_offroad=lambda: True, engaged=False)
    control = Mock(set_checked=Mock())
    with (patch.object(software, "ui_state", state), patch.object(software, "BigConfirmationDialog") as dialog,
          patch.object(software.gui_app, "texture", return_value=Mock()), patch.object(software.gui_app, "push_widget")):
      software.DisableUpdatesToggle._toggle(control, True)
      params.put_bool.assert_not_called()
      confirm = dialog.call_args.args[2]
      state.engaged = True
      confirm()
      params.put_bool.assert_not_called()
      state.engaged = False
      confirm()
      self.assertEqual(params.put_bool.call_args_list[0].args, ("DisableUpdates", True))
      self.assertEqual(params.put_bool.call_args_list[1].args, ("DoReboot", True))
