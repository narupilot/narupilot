import subprocess
import threading
from collections.abc import Callable
from enum import IntEnum
from functools import cache

import numpy as np
import raylib_nb as rl

from openpilot.common.time_helpers import system_time_valid
from openpilot.selfdrive.ui.mici.layouts.settings.device.device_layout import EngagedConfirmationButton
from openpilot.selfdrive.ui.mici.widgets.info import InfoLayoutMici
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigToggle
from openpilot.selfdrive.ui.mici.widgets.dialog import BigDialog, BigConfirmationDialog
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import ASSETS_DIR, gui_app, MousePos
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets.scroller import NavScroller

UPDATER_TIMEOUT = 10.0  # seconds to wait for updater to respond


def _split_description(desc: str) -> tuple[str, str, str, str] | None:
  # UpdaterCurrentDescription/UpdaterNewDescription format: "version / branch / commit / date"
  parts = [p.strip() for p in desc.split(" / ")]
  if len(parts) != 4:
    return None
  version, branch, commit, date = parts
  return version, branch, commit, date


class UpdaterState(IntEnum):
  IDLE = 0
  WAITING_FOR_UPDATER = 1
  UPDATER_RESPONDING = 2
  INSTALLING = 3


class SoftwareInfoLayoutMici(InfoLayoutMici):
  def __init__(self):
    super().__init__("version", "", "branch", "")

  def _update_state(self):
    super()._update_state()

    desc = _split_description(ui_state.params.get("UpdaterCurrentDescription") or "")
    if desc is not None:
      version, branch, commit, date = desc
      self.subtext1.set_text(f"{version} ({date})")
      self.subtext2.set_text(f"{branch} ({commit})")
    else:
      self.subtext1.set_text(ui_state.params.get("Version") or "N/A")
      self.subtext2.set_text(ui_state.params.get("GitBranch") or "N/A")


@cache
def _download_icon() -> rl.Texture:
  # Turn Mici's left-facing slider arrow down once, without animating the button.
  image = gui_app._load_image_from_path(str(ASSETS_DIR / "icons_mici/setup/small_slider/slider_arrow.png"), 64, 56)
  w, h = image.width, image.height
  try:
    pixels = np.frombuffer(image.to_bytes(w * h * 4), dtype=np.uint8).reshape(h, w, 4)
    arrow = np.ascontiguousarray(np.rot90(pixels))
  finally:
    rl.unload_image(image)
  texture = rl.load_texture_from_image(rl.Image(None, h, w, 1, rl.PixelFormat.PIXELFORMAT_UNCOMPRESSED_R8G8B8A8))
  rl.update_texture(texture, arrow)
  rl.set_texture_filter(texture, rl.TextureFilter.TEXTURE_FILTER_BILINEAR)
  rl.set_texture_wrap(texture, rl.TextureWrap.TEXTURE_WRAP_CLAMP)
  texture.width, texture.height = 56, 64
  return texture


class CheckUpdateButton(BigButton):
  UPDATER_PROC = "openpilot.system.updated.updated"
  CHECK_FOR_UPDATE = "SIGUSR1"
  DOWNLOAD_UPDATE = "SIGHUP"

  def __init__(self):
    self._txt_update_icon = gui_app.texture("icons_mici/settings/device/update.png", 64, 75)
    self._txt_up_to_date_icon = gui_app.texture("icons_mici/settings/device/up_to_date.png", 64, 64)
    self._txt_download_icon = _download_icon()
    self._txt_reboot_icon = gui_app.texture("icons_mici/settings/device/reboot.png", 64, 70)
    self._txt_warning_icon = gui_app.texture("icons_mici/offroad_alerts/red_warning.png", 64, 64)
    super().__init__("check for update", "", self._txt_update_icon)

    self._waiting_for_updater_t: float | None = None
    self._hide_value_t: float | None = None
    self._state: UpdaterState = UpdaterState.IDLE

    ui_state.add_offroad_transition_callback(self.offroad_transition)

  def offroad_transition(self):
    self._update_state()

  def _handle_mouse_release(self, mouse_pos: MousePos):
    super()._handle_mouse_release(mouse_pos)

    if not system_time_valid():
      dlg = BigDialog("", tr("Please connect to Wi-Fi to update."))
      gui_app.push_widget(dlg)
      return

    if ui_state.params.get_bool("UpdateAvailable"):
      self._install()
    else:
      self._signal_updater(self.DOWNLOAD_UPDATE if ui_state.params.get_bool("UpdaterFetchAvailable") else self.CHECK_FOR_UPDATE)

  def _install(self):
    if not ui_state.is_offroad() or ui_state.ignition or ui_state.engaged or not ui_state.params.get_bool("UpdateAvailable"):
      return
    self._present("installing...", enabled=False)
    self._state = UpdaterState.INSTALLING
    self._waiting_for_updater_t = rl.get_time()

    def run():
      ui_state.params.put_bool("DoReboot", True, block=True)

    threading.Thread(target=run, daemon=True).start()

  def check_for_update(self):
    self._signal_updater(self.CHECK_FOR_UPDATE)

  def _signal_updater(self, sig: str):
    self._state = UpdaterState.WAITING_FOR_UPDATER
    self._hide_value_t = None
    self._present("downloading..." if sig == self.DOWNLOAD_UPDATE else "checking...", enabled=False)

    def run():
      subprocess.run(f"pkill -{sig} -f {self.UPDATER_PROC}", shell=True)

    threading.Thread(target=run, daemon=True).start()

  def _present(self, value: str, *, enabled: bool):
    if value in ("download update", "downloading...", "finalizing update..."):
      icon = self._txt_download_icon
    elif value in ("install now", "installing..."):
      icon = self._txt_reboot_icon
    elif value == "up to date":
      icon = self._txt_up_to_date_icon
    elif value in ("failed to update", "updater failed\nto respond"):
      icon = self._txt_warning_icon
    else:
      icon = self._txt_update_icon

    if self.get_value() != value:
      self.set_value(value)
      self.set_text("" if value else "check for update")
    self.set_icon(icon)
    self.set_rotate_icon(value == "checking...")
    self.set_enabled(enabled)

  def _update_state(self):
    super()._update_state()

    if ui_state.started:
      self.set_rotate_icon(False)
      self.set_enabled(False)
      return

    updater_state = ui_state.params.get("UpdaterState") or ""
    failed_count = ui_state.params.get("UpdateFailedCount") or 0
    failed = int(failed_count) > 0
    now = rl.get_time()

    if self._state == UpdaterState.INSTALLING:
      if self._waiting_for_updater_t is not None and now - self._waiting_for_updater_t > 30:
        self._state = UpdaterState.IDLE
      else:
        self._present("installing...", enabled=False)
        return

    if self._state == UpdaterState.WAITING_FOR_UPDATER:
      if self._waiting_for_updater_t is None:
        self._waiting_for_updater_t = now
      if updater_state != "idle":
        self._state = UpdaterState.UPDATER_RESPONDING
      if now - self._waiting_for_updater_t > UPDATER_TIMEOUT:
        self._state = UpdaterState.IDLE
        self._hide_value_t = now
        self._waiting_for_updater_t = None
        self._present("updater failed\nto respond", enabled=False)
        return
      else:
        self._present(updater_state if updater_state != "idle" else self.get_value(), enabled=False)

    elif self._state == UpdaterState.UPDATER_RESPONDING:
      if updater_state == "idle":
        self._state = UpdaterState.IDLE
        self._hide_value_t = now
      else:
        self._present(updater_state, enabled=False)

    if self._state == UpdaterState.IDLE:
      if ui_state.params.get_bool("UpdateAvailable"):
        self._present("install now", enabled=not ui_state.ignition and not ui_state.engaged)
      elif failed:
        self._present("failed to update", enabled=True)
      elif updater_state in ("checking...", "downloading...", "finalizing update..."):
        # A newly opened panel may not have sent the updater signal itself.
        self._present(updater_state, enabled=False)
      elif ui_state.params.get_bool("UpdaterFetchAvailable"):
        self._present("download update", enabled=True)
      elif self._hide_value_t is not None and now - self._hide_value_t <= 3.0:
        value = self.get_value()
        if value == "checking...":
          value = "up to date"
        self._present(value if value in ("up to date", "updater failed\nto respond") else "", enabled=True)
      else:
        self._hide_value_t = None
        self._present("", enabled=True)

    if self._state != UpdaterState.WAITING_FOR_UPDATER:
      self._waiting_for_updater_t = None


class BranchSelectPage(NavScroller):
  def __init__(self, on_select: Callable[[str], None]):
    super().__init__()

    params = ui_state.params
    current_git_branch = params.get("GitBranch") or ""
    branches_str = params.get("UpdaterAvailableBranches") or ""
    branches = [b for b in branches_str.split(",") if b]

    for b in [current_git_branch, "devel-staging", "devel", "nightly", "nightly-dev", "master"]:
      if b in branches:
        branches.remove(b)
        branches.insert(0, b)

    current_target = params.get("UpdaterTargetBranch") or ""
    check_icon = gui_app.texture("icons_mici/settings/device/up_to_date.png", 64, 64)

    buttons = []
    for branch in branches:
      btn = BigButton(branch, "", check_icon if branch == current_target else None, scroll=True)
      btn.set_click_callback(lambda b=branch: self.dismiss(lambda: on_select(b)))
      buttons.append(btn)
    self._scroller.add_widgets(buttons)


class TargetBranchButton(BigButton):
  def __init__(self, check_update_btn: CheckUpdateButton):
    super().__init__("target branch", ui_state.params.get("UpdaterTargetBranch") or "",
                     description="Select the software branch to download on the next update check.")
    self._check_update_btn = check_update_btn
    self.set_click_callback(self._on_click)
    self.set_visible(not ui_state.params.get_bool("IsTestedBranch"))
    self.set_enabled(lambda: ui_state.is_offroad())

  def _update_state(self):
    super()._update_state()

    target = ui_state.params.get("UpdaterTargetBranch") or ""
    if self.get_value() != target:
      self.set_value(target)

  def _on_click(self):
    if not ui_state.params.get("UpdaterAvailableBranches"):
      gui_app.push_widget(BigDialog("", tr("Failed to get available branches. Ensure you're connected to the internet and try again.")))
      return
    gui_app.push_widget(BranchSelectPage(self._on_select))

  def _on_select(self, branch: str):
    ui_state.params.put("UpdaterTargetBranch", branch, block=True)
    self.set_value(branch)
    self._check_update_btn.check_for_update()


class SoftwareLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()

    def uninstall_openpilot_callback():
      ui_state.params.put_bool("DoUninstall", True, block=True)

    uninstall_openpilot_btn = EngagedConfirmationButton("uninstall narupilot", "uninstall",
                                                        gui_app.texture("icons_mici/settings/device/uninstall.png", 64, 64),
                                                        uninstall_openpilot_callback, exit_on_confirm=False,
                                                        description="Remove narupilot from this device.",
                                                        description_icon=gui_app.texture("icons_mici/setup/factory_reset.png", 64, 64))

    check_update_btn = CheckUpdateButton()
    disable_updates = DisableUpdatesToggle()
    disable_updates.set_visible(lambda: ui_state.params.get_bool("ShowAdvancedControls"))
    self._scroller.add_widgets([
      SoftwareInfoLayoutMici(),
      check_update_btn,
      TargetBranchButton(check_update_btn),
      disable_updates,
      uninstall_openpilot_btn,
    ])


class DisableUpdatesToggle(BigToggle):
  def __init__(self):
    super().__init__("disable updates", initial_state=ui_state.params.get_bool("DisableUpdates"), toggle_callback=self._toggle,
                     description="Disable automatic updates. A reboot is required for the change to take effect.")
    self.set_enabled(lambda: ui_state.is_offroad() and not ui_state.engaged)

  def _toggle(self, enabled):
    self.set_checked(ui_state.params.get_bool("DisableUpdates"))
    if not ui_state.is_offroad() or ui_state.engaged:
      return

    def confirm():
      if ui_state.is_offroad() and not ui_state.engaged:
        ui_state.params.put_bool("DisableUpdates", enabled, block=True)
        ui_state.params.put_bool("DoReboot", True, block=True)

    icon = gui_app.texture("icons_mici/settings/device/reboot.png", 64, 70)
    gui_app.push_widget(BigConfirmationDialog("slide to change\nand reboot", icon, confirm, red=True))

  def _update_state(self):
    super()._update_state()
    self.set_checked(ui_state.params.get_bool("DisableUpdates"))
