"""Mici settings for Jetlink's supported USB transports."""
import raylib_nb as rl

from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigMultiToggle
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import FontWeight, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.label import UnifiedLabel
from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.jetlink_state import LINK_MODES, link_mode, status_lines


LINK_PARAM = "JetlinkLink"
STATUS_POLL_INTERVAL = 0.2


class JetlinkStatusInfo(Widget):
  def __init__(self):
    super().__init__()
    self.set_rect(rl.Rectangle(0, 0, 360, 180))
    header_color = rl.Color(255, 255, 255, int(255 * 0.9))
    subheader_color = rl.Color(255, 255, 255, int(255 * 0.9 * 0.65))
    max_width = int(self._rect.width - 20)
    self.state_header = UnifiedLabel(tr("Jetlink connection"), 48, max_width=max_width, text_color=header_color,
                                     font_weight=FontWeight.DISPLAY)
    self.state_text = UnifiedLabel(tr("unavailable"), 32, max_width=max_width, text_color=subheader_color,
                                   font_weight=FontWeight.ROMAN, scroll=True)
    self.detail_header = UnifiedLabel(tr("connection details"), 48, max_width=max_width, text_color=header_color,
                                      font_weight=FontWeight.DISPLAY)
    self.detail_text = UnifiedLabel(tr("status unavailable"), 32, max_width=max_width, text_color=subheader_color,
                                    font_weight=FontWeight.ROMAN, scroll=True)

  def set_status(self, status):
    state, detail = status_lines(status)
    self.state_text.set_text(tr(state))
    if detail in ("connected", "empty", "device", "waiting for USB host", "status unavailable"):
      detail = tr(detail)
    self.detail_text.set_text(detail)

  def _render(self, _):
    self.state_header.set_position(self._rect.x + 20, self._rect.y - 10)
    self.state_header.render()
    self.state_text.set_position(self._rect.x + 20, self._rect.y + 68 - 25)
    self.state_text.render()
    self.detail_header.set_position(self._rect.x + 20, self._rect.y + 114 - 30)
    self.detail_header.render()
    self.detail_text.set_position(self._rect.x + 20, self._rect.y + 161 - 25)
    self.detail_text.render()


class JetlinkPowerWarning(Widget):
  def __init__(self):
    super().__init__()
    self.set_rect(rl.Rectangle(0, 0, 360, 170))
    color = rl.Color(255, 255, 255, int(255 * 0.9))
    warning_color = rl.Color(245, 210, 70, 255)
    self.header = UnifiedLabel(tr("USB power warning"), 40, max_width=340, text_color=warning_color,
                               font_weight=FontWeight.DISPLAY)
    self.text = UnifiedLabel(
      tr("With Jetlink on, power the comma from the car harness or its power port. Do not power it through USB-C."),
      24, max_width=340, text_color=color, font_weight=FontWeight.ROMAN,
    )

  def _render(self, _):
    self.header.set_position(self._rect.x + 20, self._rect.y)
    self.header.render()
    self.text.set_position(self._rect.x + 20, self._rect.y + 48)
    self.text.render()


class JetlinkLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._last_status_poll = -STATUS_POLL_INTERVAL
    self._status_info = JetlinkStatusInfo()
    self._mode_toggle = BigMultiToggle(
      tr("Jetlink connection"), [tr("off"), tr("USB"), tr("iOS")], select_callback=self._select_mode,
      description=tr("Connect a Jetson, computer, or Android phone over USB, or an iPhone or iPad over USB."),
    )
    self._mode_toggle.set_value(tr(link_mode(ui_state.params.get(LINK_PARAM))))
    self._power_warning = JetlinkPowerWarning()
    self._models = BigButton(tr("models"))
    self._models.set_click_callback(self._show_models)
    self._scroller.add_widgets([self._status_info, self._mode_toggle, self._power_warning, self._models])

  def _show_models(self):
    if ui_state.is_offroad():
      from openpilot.selfdrive.ui.sunnypilot.mici.layouts.models import ModelsLayoutMici
      gui_app.push_widget(ModelsLayoutMici())

  def _select_mode(self, value: str):
    if not ui_state.is_offroad() or ui_state.params.get("IsOffroad") is not True or ui_state.params.get_bool("IsEngaged"):
      self._mode_toggle.set_value(tr(link_mode(ui_state.params.get(LINK_PARAM))))
      return
    selected = self._mode_toggle._options.index(value)
    if 0 <= selected < len(LINK_MODES):
      ui_state.params.put(LINK_PARAM, selected)

  def _update_state(self):
    super()._update_state()
    offroad = ui_state.is_offroad()
    self._mode_toggle.set_enabled(offroad)
    self._models.set_enabled(offroad)
    raw_mode = ui_state.params.get(LINK_PARAM)
    saved_mode = link_mode(raw_mode)
    if offroad and raw_mode != LINK_MODES.index(saved_mode):
      # An unknown persisted value must never be allowed to select another transport.
      ui_state.params.put(LINK_PARAM, 0)
    self._mode_toggle.set_value(tr(saved_mode))

    if not offroad:
      return

    now = rl.get_time()
    if now - self._last_status_poll < STATUS_POLL_INTERVAL:
      return
    self._last_status_poll = now
    try:
      from openpilot.jetlink_adapter import hooks
      status = hooks().status()
    except Exception:
      status = None
    self._status_info.set_status(status)
