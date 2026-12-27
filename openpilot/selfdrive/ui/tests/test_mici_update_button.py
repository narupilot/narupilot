import unittest
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.mici.layouts.settings import software as sw


class TestMiciUpdateButton(unittest.TestCase):
  def setUp(self):
    self.params: dict[str, str | bool | int] = {"UpdaterState": "idle"}
    self.ui = self.enterContext(patch.object(sw, "ui_state"))
    self.ui.started = self.ui.ignition = self.ui.engaged = False
    self.ui.is_offroad.side_effect = lambda: not self.ui.started
    self.ui.params.get.side_effect = self.params.get
    self.ui.params.get_bool.side_effect = lambda k: bool(self.params.get(k))
    self.clock = self.enterContext(patch.object(sw.rl, "get_time", return_value=10.0))
    self.thread = self.enterContext(patch.object(sw.threading, "Thread"))
    self.enterContext(patch.object(sw, "_download_icon", return_value="download"))
    self.enterContext(patch.object(sw.gui_app, "texture", side_effect=lambda path, *_: path.split("/")[-1]))
    self.enterContext(patch.object(sw.BigButton, "__init__", return_value=None))
    self.button = self.new_button()

  @staticmethod
  def new_button():
    # Keep BigButton's real value, icon, rotation and enabled setters without a graphics context.
    button = sw.CheckUpdateButton()
    button._label, button._sub_label = Mock(), Mock()
    button.value, button.text = "", "check for update"
    button._rotate_icon_t = None
    button._update_state()
    return button

  def expect(self, value, icon, enabled, spinning=False):
    button = self.button
    self.assertEqual((button.text, button.get_value()), ("" if value else "check for update", value))
    self.assertEqual((button._txt_icon, button.enabled, button._rotate_icon_t is not None), (icon, enabled, spinning))

  def tick(self, state="idle", **flags):
    self.params.update(UpdaterState=state, **flags)
    self.button._update_state()

  def test_check_success_and_expiry(self):
    self.expect("", "update.png", True)
    self.button.check_for_update()
    self.expect("checking...", "update.png", False, True)
    self.tick()
    self.clock.return_value += 1
    self.tick("checking...")
    self.assertEqual(self.button._rotate_icon_t, 10.0)
    self.tick()
    self.expect("up to date", "up_to_date.png", True)
    self.clock.return_value += 3.1
    self.tick()
    self.expect("", "update.png", True)

  def test_download_install_and_reboot_timeout(self):
    self.button.check_for_update()
    self.tick("checking...")
    self.tick(UpdaterFetchAvailable=True)
    self.expect("download update", "download", True)
    self.button._signal_updater(self.button.DOWNLOAD_UPDATE)
    self.tick()
    self.expect("downloading...", "download", False)
    self.tick("checking...")
    self.expect("checking...", "update.png", False, True)
    for state in ("downloading...", "finalizing update..."):
      self.tick(state)
      self.expect(state, "download", False)
    self.tick(UpdateAvailable=True)
    self.expect("install now", "reboot.png", True)
    self.button._install()
    self.expect("installing...", "reboot.png", False)
    self.thread.call_args.kwargs["target"]()
    self.ui.params.put_bool.assert_called_once_with("DoReboot", True, block=True)
    self.clock.return_value += 30
    self.tick()
    self.expect("installing...", "reboot.png", False)
    self.clock.return_value += 0.1
    self.tick()
    self.expect("install now", "reboot.png", True)

  def test_failure_retry_and_no_response(self):
    self.button.check_for_update()
    self.tick("checking...")
    self.tick(UpdateFailedCount=1, UpdaterFetchAvailable=True)
    self.expect("failed to update", "red_warning.png", True)
    self.button.check_for_update()
    self.tick(UpdateFailedCount=0, UpdaterFetchAvailable=False)
    self.clock.return_value += sw.UPDATER_TIMEOUT
    self.tick()
    self.expect("checking...", "update.png", False, True)
    self.clock.return_value += 0.1
    self.tick()
    self.expect("updater failed\nto respond", "red_warning.png", False)
    self.tick()
    self.expect("updater failed\nto respond", "red_warning.png", True)
    self.clock.return_value += 3.1
    self.tick()
    self.expect("", "update.png", True)

  def test_all_presentation_pairs_clear_previous_icon_and_rotation(self):
    states = [("", "update.png", True), ("checking...", "update.png", False),
              ("download update", "download", True), ("downloading...", "download", False),
              ("finalizing update...", "download", False), ("install now", "reboot.png", True),
              ("installing...", "reboot.png", False), ("up to date", "up_to_date.png", True),
              ("failed to update", "red_warning.png", True), ("updater failed\nto respond", "red_warning.png", True)]
    for previous, _, was_enabled in states:
      for value, icon, enabled in states:
        with self.subTest(previous=previous, value=value):
          self.button._present(previous, enabled=was_enabled)
          self.button._present(value, enabled=enabled)
          self.expect(value, icon, enabled, value == "checking...")

  def test_reentry_and_install_guards(self):
    for state in ("checking...", "downloading...", "finalizing update..."):
      self.params["UpdaterState"] = state
      self.button = self.new_button()
      checking = state == "checking..."
      self.expect(state, "update.png" if checking else "download", False, checking)
    self.tick("checking...")
    self.ui.started = True
    self.button.offroad_transition()
    self.assertFalse(self.button.enabled)
    self.assertIsNone(self.button._rotate_icon_t)
    self.params.update(UpdaterState="idle", UpdateAvailable=True, UpdateFailedCount=1, UpdaterFetchAvailable=True)
    self.button._install()
    self.ui.started = False
    for attr in ("ignition", "engaged"):
      setattr(self.ui, attr, True)
      self.button.offroad_transition()
      self.expect("install now", "reboot.png", False)
      self.button._install()
      setattr(self.ui, attr, False)
    self.thread.assert_not_called()
    self.tick()
    self.expect("install now", "reboot.png", True)
    self.tick(UpdateAvailable=False, UpdateFailedCount=0, UpdaterFetchAvailable=False)
    self.expect("", "update.png", True)
