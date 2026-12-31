from openpilot.common.params import Params
from openpilot.common.hardware import HARDWARE
from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.layouts.settings.driving import DrivingLayoutMici
from openpilot.selfdrive.ui.mici.layouts.settings.network.network_layout import NetworkLayoutMici
from openpilot.selfdrive.ui.mici.layouts.settings.device.device_layout import DeviceLayoutMici
from openpilot.selfdrive.ui.mici.layouts.settings.developer import DeveloperLayoutMici
from openpilot.selfdrive.ui.mici.layouts.settings.software import SoftwareLayoutMici
from openpilot.selfdrive.ui.mici.layouts.settings.firehose import FirehoseLayout
from openpilot.selfdrive.ui.mici.layouts.settings.vehicle import VehicleLayoutMici
from openpilot.selfdrive.ui.mici.layouts.settings.visuals import DisplayLayoutMici, VisualsLayoutMici
from openpilot.system.ui.lib.application import gui_app, FontWeight


class SettingsBigButton(BigButton):
  def _get_label_font_size(self):
    return 64


class SettingsLayout(NavScroller):
  def __init__(self):
    super().__init__()
    self._params = Params()

    driving_panel = DrivingLayoutMici()
    driving_btn = SettingsBigButton("driving", "", gui_app.texture("icons_mici/wheel.png", 64, 64))
    driving_btn.set_click_callback(lambda: gui_app.push_widget(driving_panel))

    network_panel = NetworkLayoutMici()
    self._network_button = SettingsBigButton("network", "", gui_app.texture("icons_mici/settings/network/wifi_strength_full.png", 76, 56))
    self._network_button.set_click_callback(lambda: gui_app.push_widget(network_panel))

    self._device_panel = DeviceLayoutMici()
    self._device_button = SettingsBigButton("device", "", gui_app.texture("icons_mici/settings/device_icon.png", 72, 58))
    self._device_button.set_click_callback(lambda: gui_app.push_widget(self._device_panel))

    software_panel = SoftwareLayoutMici()
    software_btn = SettingsBigButton("software", "", gui_app.texture("icons_mici/settings/software.png", 64, 75))
    software_btn.set_click_callback(lambda: gui_app.push_widget(software_panel))

    developer_panel = DeveloperLayoutMici()
    developer_btn = SettingsBigButton("developer", "", gui_app.texture("icons_mici/settings/developer_icon.png", 64, 60))
    developer_btn.set_click_callback(lambda: gui_app.push_widget(developer_panel))

    firehose_panel = FirehoseLayout()
    firehose_btn = SettingsBigButton("firehose", "", gui_app.texture("icons_mici/settings/firehose.png", 52, 62))
    firehose_btn.set_click_callback(lambda: gui_app.push_widget(firehose_panel))

    vehicle_panel = VehicleLayoutMici()
    vehicle_btn = SettingsBigButton("vehicle", "", gui_app.texture("icons_mici/longitudinal/car.png", 64, 64))
    vehicle_btn.set_click_callback(lambda: gui_app.push_widget(vehicle_panel))

    self._scroller.add_widgets([
      driving_btn,
      vehicle_btn,
      self._network_button,
      self._device_button,
      software_btn,
      firehose_btn,
      developer_btn,
    ])

    if gui_app.sunnypilot_ui():
      display_panel = DisplayLayoutMici()
      display_btn = SettingsBigButton("display", "", gui_app.texture("icons_mici/settings/software.png", 64, 75))
      display_btn.set_click_callback(lambda: gui_app.push_widget(display_panel))
      visuals_panel = VisualsLayoutMici()
      visuals_btn = SettingsBigButton("visuals", "", gui_app.texture("icons_mici/settings/device/info.png", 64, 64))
      visuals_btn.set_click_callback(lambda: gui_app.push_widget(visuals_panel))
      self._scroller.add_widget(display_btn)
      self._scroller.add_widget(visuals_btn)

    if HARDWARE.get_device_type() == "mici":
      mirror_btn = SettingsBigButton("Mirror", "", gui_app.texture("icons_mici/settings/software.png", 64, 75))
      def show_mirror():
        try:
          from openpilot.narupilot.mirror_sender.panel import MirrorLayout
          panel = MirrorLayout()
        except Exception:
          mirror_btn.set_value("Unavailable")
          return
        gui_app.push_widget(panel)
      mirror_btn.set_click_callback(show_mirror)
      self._scroller.add_widget(mirror_btn)

    self._font_medium = gui_app.font(FontWeight.MEDIUM)

  def show_pairing(self):
    gui_app.push_widget(self)
    # add settings in the back stack without showing its entrance animation.
    self._y_pos_filter.x = 0.0
    self.set_visible(lambda: self.enabled or self._device_panel.is_dismissing)
    self.set_shown_callback(self._scroll_to_device)
    gui_app.push_widget(self._device_panel)
    self._device_panel.set_shown_callback(self._on_pairing_shown)

  def _scroll_to_device(self):
    self._scroller._layout()
    offset = (self._device_button.rect.x + self._device_button.rect.width / 2) - (self._rect.x + self._rect.width / 2)
    self._scroller.scroll_to(offset, smooth=False)

  def _on_pairing_shown(self):
    self.set_visible(True)
    self._device_panel.scroll_to_pairing()
