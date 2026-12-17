"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time

import raylib_nb as rl

from openpilot.cereal import custom
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationDialog, BigDialog
from openpilot.sunnypilot.models.helpers import ACTIVE_BUNDLE_KEYS, get_ui_selected_bundle, jetlink_big_catalog_active
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigParamControl
from openpilot.selfdrive.ui.mici.widgets.button import GreyBigButton
from openpilot.selfdrive.ui.mici.layouts.settings.vehicle import SettingRange, SettingToggle
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedPicker
from openpilot.common.constants import CV
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.jetlink import JetlinkLayoutMici
from openpilot.selfdrive.ui.ui_state import ui_state, device
from openpilot.selfdrive.ui.sunnypilot.model_info import (active_source, big_model_state, bundles_for_source, carrying_model,
                                                           default_model_name, model_cache_size_mb, model_info, queued_name,
                                                           refresh_in_progress, refresh_model_list)
from openpilot.system.ui.lib.application import FontWeight, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.label import UnifiedLabel
from openpilot.system.ui.widgets.scroller import NavScroller

def _model_info() -> tuple[str, str, str]:
  """(active model, info header, info text) for the panel. Runner-matched: the
  active line names what actually drives, and a notable big-model state takes
  the info pair."""
  source, active_name, other_name = model_info()
  state = big_model_state()
  _, _, carry_display = carrying_model()
  if carry_display is None:
    big = get_ui_selected_bundle(ui_state.params, "chestnut")
    carry_display = big.displayName if big else default_model_name("chestnut")
  active_text = (carry_display or active_name).lower()
  if state == 'failed':
    return active_text, tr("big model"), tr("unavailable")
  if state == 'loading':
    return active_text, tr("big model"), tr("getting ready")
  if source == "qcom" and jetlink_big_catalog_active():
    return active_text, tr("Jetlink selection"), other_name
  header = tr("small model") if source == "chestnut" else tr("big model")
  return active_text, header, other_name.lower()


class CurrentModelInfo(Widget):
  def __init__(self):
    super().__init__()

    self.set_rect(rl.Rectangle(0, 0, 360, 180))

    header_color = rl.Color(255, 255, 255, int(255 * 0.9))
    subheader_color = rl.Color(255, 255, 255, int(255 * 0.9 * 0.65))
    max_width = int(self._rect.width - 20)
    active_text, info_header, info_text = _model_info()
    self.current_model_header = UnifiedLabel(tr("active model"), 48, max_width=max_width, text_color=header_color, font_weight=FontWeight.DISPLAY)
    self.current_model_text = UnifiedLabel(active_text, 32, max_width=max_width, text_color=subheader_color, font_weight=FontWeight.ROMAN, scroll=True)

    self.info_header = UnifiedLabel(info_header, 48, max_width=max_width, text_color=header_color, font_weight=FontWeight.DISPLAY)
    self.info_text = UnifiedLabel(info_text, 32, max_width=max_width, text_color=subheader_color, font_weight=FontWeight.ROMAN, scroll=True)

  def _render(self, _):
    self.current_model_header.set_position(self._rect.x + 20, self._rect.y - 10)
    self.current_model_header.render()

    self.current_model_text.set_position(self._rect.x + 20, self._rect.y + 68 - 25)
    self.current_model_text.render()

    self.info_header.set_position(self._rect.x + 20, self._rect.y + 114 - 30)
    self.info_header.render()

    self.info_text.set_position(self._rect.x + 20, self._rect.y + 161 - 25)
    self.info_text.render()


class LaneTurnSpeedRange(SettingRange):
  def _speed_label(self, value):
    return round(value / 100 * (CV.MPH_TO_KPH if ui_state.is_metric else 1))

  def _refresh(self):
    value = f"{self._speed_label(self._number())} {'km/h' if ui_state.is_metric else 'mph'}"
    if value != self.get_value():
      self.set_value(value)

  def _open(self):
    if not self._allowed():
      return
    metric = ui_state.is_metric
    # Store hundredths of mph, as expected by LaneTurnController.
    values = sorted({max(500, min(2000, round(v / (CV.MPH_TO_KPH if metric else 1) * 100)))
                     for v in (range(8, 33) if metric else range(5, 21))})
    def read():
      return values, min(range(len(values)), key=lambda i: abs(values[i] - self._number()))

    def allowed():
      return self._allowed() and ui_state.is_metric == metric

    def save(value):
      if allowed() and value in values:
        ui_state.params.put(self._key, value / 100, block=True)

    gui_app.push_widget(InitialCruiseSpeedPicker(self._refresh, options=read, save=save, allowed=allowed,
                                                display=lambda v: str(round(v / 100 * (CV.MPH_TO_KPH if metric else 1))),
                                                unit=lambda: "km/h" if metric else "mph"))


class DelayStatus(GreyBigButton):
  def _update_state(self):
    super()._update_state()
    if ui_state.params.get_bool("LagdToggle"):
      if ui_state.started and ui_state.sm.all_checks(['lateralDelay']):
        value = f"live {ui_state.sm['lateralDelay'].lateralDelay:.3f} s"
      else:
        value = "live delay unavailable"
    elif ui_state.CP is not None:
      software = ui_state.params.get("LagdToggleDelay", return_default=True)
      value = f"fixed {ui_state.CP.steerActuatorDelay + software:.2f} s"
    else:
      value = "vehicle not identified"
    if self.get_value() != value:
      self.set_value(value)

class ModelsLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self.focused_widget = None

    self.current_model_info = CurrentModelInfo()
    self._download_progress = "."
    self._download_frame = 0
    self._was_downloading = False
    self._selection_source: str | None = None

    self.select_model_btn = BigButton(tr("select model"))
    self.select_model_btn.set_click_callback(self._show_folders)

    self.jetlink_btn = BigButton(tr("JetLink"))
    self.jetlink_btn.set_click_callback(lambda: gui_app.push_widget(JetlinkLayoutMici()))

    self.refresh_btn = BigButton(tr("refresh models"))
    self.refresh_btn.set_click_callback(self._refresh_models)
    self._refresh_start: float | None = None

    self.cancel_download_btn = BigButton(tr("cancel download"))
    self.cancel_download_btn.set_click_callback(lambda: ui_state.params.remove("ModelManager_DownloadRef"))

    self.clear_cache_btn = BigButton(tr("clear cache"), value=f"{model_cache_size_mb():.1f} MB")
    self.clear_cache_btn.set_click_callback(self._confirm_clear_cache)
    self._cache_size_time = 0.0

    self.blendful_toggle = BigParamControl(tr("blendful (alpha)"), "Blendful",
                                           description=tr("Adds a gentle nudge toward lane center on top of the model's own steering, stronger when " +
                                                          "lane lines are clear. Yields around obstacles. Not available with the Default model."))

    self.lane_turn_toggle = SettingToggle("lane turn desires", "LaneTurnDesire", description="With a turn signal at low speed, " +
                                         "plan a turn toward the nearest drivable path when the side is clear.")
    self.lane_turn_range = LaneTurnSpeedRange("lane turn speed", "LaneTurnValue", 500, 2000, step=100, scale=100,
                                             allowed=lambda: ui_state.params.get_bool("ShowAdvancedControls") and ui_state.params.get_bool("LaneTurnDesire"),
                                             description="Maximum speed for lane turn desires.")
    self.delay_toggle = SettingToggle("live learning steer delay", "LagdToggle", description="Learn and adapt steering response time. " +
                                      "When disabled, use the vehicle actuator delay plus the configured software delay.")
    self.delay_range = SettingRange("adjust software delay", "LagdToggleDelay", 5, 50, scale=100,
                                    allowed=lambda: ui_state.params.get_bool("ShowAdvancedControls") and not ui_state.params.get_bool("LagdToggle"),
                                    suffix=lambda: " s", description="Software delay used when live learning is off. Default is 0.20 s.")
    self.delay_status = DelayStatus("steering delay", "")
    self.camera_offset = SettingRange("adjust camera offset", "CameraOffset", -35, 35, scale=100,
                                      allowed=lambda: ui_state.active_bundle is not None, suffix=lambda: " m",
                                      description="Shift the model camera perspective left with positive values or right with negative values.")

    self.main_items = [self.current_model_info, self.select_model_btn, self.cancel_download_btn, self.jetlink_btn,
                       self.refresh_btn, self.clear_cache_btn, self.blendful_toggle, self.lane_turn_toggle, self.lane_turn_range,
                       self.delay_toggle, self.delay_range, self.delay_status, self.camera_offset]
    self._scroller.add_widgets(self.main_items)

  @property
  def model_manager(self):
    return ui_state.sm["modelManagerSP"]

  def _get_grouped_bundles(self, bundles, favorites = None):
    folders = {}
    for bundle in bundles:
      folder = next((override.value for override in bundle.overrides if override.key == "folder"), "")
      folders.setdefault(folder, []).append(bundle)

    if favorites:
      for fav_bundle in [bundle for bundle in bundles if bundle.ref in favorites]:
        folders.setdefault("favorites", []).append(fav_bundle)

    return folders

  def _push_selection_view(self, items):
    scroller = NavScroller()
    scroller._scroller.add_widgets(items)
    gui_app.push_widget(scroller)

  def _show_folders(self):
    self.focused_widget = self.select_model_btn

    hardware_btns = []
    active = active_source()
    for source, label in (("qcom", tr("small models")), ("chestnut", tr("big models"))):
      bundle = get_ui_selected_bundle(ui_state.params, source)
      value = (bundle.internalName if bundle else default_model_name(source)).lower()
      if source == active:
        value += f" ({tr('active')})"
      btn = BigButton(label.lower(), value=value)
      btn.set_click_callback(lambda s=source: self._select_hardware(s))
      hardware_btns.append(btn)
    self._push_selection_view(hardware_btns)

  def _select_hardware(self, source):
    self._selection_source = source

    favs = ui_state.params.get("ModelManager_Favs")
    favorites = set(favs.split(';')) if favs else set()

    bundles = bundles_for_source(source)
    if not bundles:
      gui_app.push_widget(BigDialog(title=tr("No models available"),
                                    description=tr("No models are available for this hardware yet. Connect to the internet and refresh the model list.")))
      return
    folders = self._get_grouped_bundles(bundles, favorites)

    folder_buttons = []
    default_btn = BigButton(default_model_name(source).lower())
    default_btn.set_click_callback(lambda s=source: self._select_default(s))
    folder_buttons.append(default_btn)

    for folder in sorted(folders.keys(), key=lambda f: max((bundle.index for bundle in folders[f]), default=-1), reverse=True):
      btn = BigButton(folder.lower())
      btn.set_click_callback(lambda f=folder: self._select_folder(f))
      if folder.lower() == "favorites":
        folder_buttons.insert(0, btn)
      else:
        folder_buttons.append(btn)
    self._push_selection_view(folder_buttons)

  def _pop_to_main(self):
    gui_app.pop_widgets_to(self)
    self._scroller.scroll_panel.set_offset(0.0)

  def _select_model(self, bundle):
    ui_state.params.put("ModelManager_DownloadRef", bundle.ref)
    self._pop_to_main()

  def _select_default(self, source):
    if source == "chestnut" and jetlink_big_catalog_active():
      ui_state.params.remove("Jetlink_BigModel")
    else:
      ui_state.params.remove(ACTIVE_BUNDLE_KEYS[source])
    self._pop_to_main()

  def _confirm_clear_cache(self):
    icon = gui_app.texture("icons_mici/settings/network/new/trash.png", 54, 64)
    gui_app.push_widget(BigConfirmationDialog(f"{tr('slide to')}\n{tr('clear cache')}", icon,
                                              lambda: ui_state.params.put_bool("ModelManager_ClearCache", True), red=True))

  def _refresh_models(self):
    refresh_model_list()
    self._refresh_start = time.monotonic()

  def _select_folder(self, folder_name):
    source = self._selection_source
    if source is None:  # folders are only reachable after picking a hardware
      return
    favs = ui_state.params.get("ModelManager_Favs")
    favorites = set(favs.split(';')) if favs else set()

    folders = self._get_grouped_bundles(bundles_for_source(source), favorites)
    bundles = sorted(folders.get(folder_name, []), key=lambda b: b.index, reverse=True)

    btns = []
    for bundle in bundles:
      btn = BigButton(bundle.displayName.lower())
      btn.set_click_callback(lambda b=bundle: self._select_model(b))
      btns.append(btn)
    self._push_selection_view(btns)

  def hide_event(self):
    super().hide_event()
    if self._was_downloading:
      device.set_override_interactive_timeout(None)
      self._was_downloading = False

  def show_event(self):
    super().show_event()
    self.blendful_toggle.refresh()

  def _update_state(self):
    super()._update_state()

    advanced = ui_state.params.get_bool("ShowAdvancedControls")
    self.lane_turn_range.set_visible(advanced and ui_state.params.get_bool("LaneTurnDesire"))
    self.delay_range.set_visible(advanced and not ui_state.params.get_bool("LagdToggle"))
    self.camera_offset.set_visible(ui_state.active_bundle is not None)

    self.select_model_btn.set_enabled(ui_state.is_offroad())
    self.cancel_download_btn.set_visible(False)
    self.current_model_info.current_model_header._shimmer = False
    self.current_model_info.info_header._shimmer = False

    blendful_allowed = ui_state.active_runner_tinygrad
    if blendful_allowed:
      self.blendful_toggle.set_checked(ui_state.params.get_bool("Blendful"))
      self.blendful_toggle.set_enabled(True)
    else:
      self.blendful_toggle.set_checked(False)
      self.blendful_toggle.set_enabled(False)
    blendful_value = "" if blendful_allowed else tr("custom model only")
    if self.blendful_toggle.value != blendful_value:
      self.blendful_toggle.set_value(blendful_value)

    manager = self.model_manager
    self._download_frame += 1
    should_update = self._download_frame % (gui_app.target_fps / 2) == 0
    if should_update:
      self._download_progress = self._download_progress + "." if len(self._download_progress) < 3 else ""

    is_downloading = (manager.selectedBundle
                      and manager.selectedBundle.status == custom.ModelManagerSP.DownloadStatus.downloading)
    if self._was_downloading and not is_downloading:
      device.set_override_interactive_timeout(None)
    self._was_downloading = is_downloading

    # manager is offroad-only, so an onroad clear would never be serviced
    clearing = ui_state.params.get_bool("ModelManager_ClearCache")
    self.clear_cache_btn.set_enabled(ui_state.is_offroad() and not is_downloading and not clearing)
    if clearing:
      self.clear_cache_btn.set_value(tr("clearing..."))
      self._cache_size_time = 0.0  # refresh the size as soon as clearing finishes
    elif (now := time.monotonic()) - self._cache_size_time > 0.5:
      self._cache_size_time = now
      self.clear_cache_btn.set_value(f"{model_cache_size_mb():.1f} MB")

    # manager is offroad-only, so a refresh queued onroad would never be serviced
    refreshing = refresh_in_progress(self._refresh_start)
    self.refresh_btn.set_enabled(ui_state.is_offroad() and not is_downloading and not refreshing)
    self.refresh_btn.set_value(tr("fetching...") if refreshing else "")

    self.current_model_info.current_model_header.set_text(tr("active model"))
    active_text, info_header, info_text = _model_info()
    self.current_model_info.current_model_text.set_text(active_text)
    self.current_model_info.info_header.set_text(info_header)
    self.current_model_info.info_text.set_text(info_text)

    if manager.selectedBundle and manager.selectedBundle.status == custom.ModelManagerSP.DownloadStatus.failed:
      self.current_model_info.info_header.set_text(tr("error"))
      self.current_model_info.info_text.set_text(f"{manager.selectedBundle.internalName.lower()}  |  {tr('download failed')}")

    elif manager.selectedBundle and manager.selectedBundle.status == custom.ModelManagerSP.DownloadStatus.downloading:
      self.cancel_download_btn.set_visible(ui_state.params.get("ModelManager_DownloadRef") is not None)
      device.set_override_interactive_timeout(5)
      progress = 0.0
      count = 0
      verifying = False
      canceling = False
      resuming = False
      speed = 0.0
      for model in manager.selectedBundle.models:
        count += 1
        p = model.artifact.downloadProgress
        if p.status in (custom.ModelManagerSP.DownloadStatus.downloading,
                        custom.ModelManagerSP.DownloadStatus.verifying):
          progress += p.progress
          verifying = verifying or p.status == custom.ModelManagerSP.DownloadStatus.verifying
          canceling = canceling or p.canceling
          resuming = resuming or p.resuming
          speed = max(speed, p.speed)  # only one file downloads at a time, so the non-zero speed is the live one
        elif p.status in (custom.ModelManagerSP.DownloadStatus.downloaded,
                          custom.ModelManagerSP.DownloadStatus.cached):
          progress += 100.0

      header = tr("canceling...") if canceling else tr("verifying") if verifying else tr("resuming...") if resuming else tr("downloading")
      self.current_model_info.current_model_header.set_text(header)
      self.cancel_download_btn.set_text(tr("cancel verification") if verifying else tr("cancel download"))
      self.current_model_info.current_model_header._shimmer = True
      name_text = manager.selectedBundle.internalName.lower()
      if queued := queued_name(manager.selectedBundle.ref):
        name_text += f"  |  {queued.lower()} {tr('queued')}"
      self.current_model_info.current_model_text.set_text(name_text)
      self.current_model_info.info_header.set_text(tr("progress") + self._download_progress)
      self.current_model_info.info_header._shimmer = True
      progress_text = f"{progress/count:.2f}%"
      if not verifying and not canceling:
        progress_text += f"  |  {speed / 1024 ** 2:.1f} MB/s" if speed > 0 else "  |  --.- MB/s"
      self.current_model_info.info_text.set_text(progress_text)

    elif manager.selectedBundle and manager.selectedBundle.status == custom.ModelManagerSP.DownloadStatus.downloaded:
      self.current_model_info.info_header.set_text(tr("downloaded"))
      self.current_model_info.info_text.set_text(tr("downloaded"))
