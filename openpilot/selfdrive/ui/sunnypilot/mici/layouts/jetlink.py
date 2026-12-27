"""Mici settings for Jetlink's supported USB transports."""
import raylib_nb as rl

from openpilot.selfdrive.ui.mici.widgets.button import BigMultiToggle
from openpilot.selfdrive.ui.mici.layouts.settings.vehicle import SettingToggle
from openpilot.selfdrive.ui.mici.widgets.dialog import BigDialog
from openpilot.selfdrive.ui.mici.widgets.info import InfoLayoutMici
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.jetlink_state import LINK_MODES, link_mode, status_lines


LINK_PARAM = "JetlinkLink"
STATUS_POLL_INTERVAL = 0.2


class JetlinkLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._last_status_poll = -STATUS_POLL_INTERVAL
    self._status_info = InfoLayoutMici(tr("status"), tr("unavailable"), tr("details"), tr("status unavailable"))
    self._mode_toggle = BigMultiToggle(
      tr("connection"), [tr(mode) for mode in LINK_MODES], select_callback=self._select_mode,
      description=tr("Connect a Jetson, computer, or Android phone over USB, or an iPhone or iPad over USB."),
    )
    self._mode_toggle.set_value(tr(link_mode(ui_state.params.get(LINK_PARAM))))
    def ios():
      return ui_state.params.get(LINK_PARAM) == LINK_MODES.index("iOS")

    def charge_allowed():
      return ios() and ui_state.is_offroad() and ui_state.params.get("IsOffroad") is True and ui_state.params.get("IsEngaged") is False

    charge = SettingToggle(tr("charge phone"), "JetlinkChargePhone", charge_allowed,
                           tr("Reconnect the direct cable after changing this setting. Some phones may lose the link when charging."))
    charge.set_visible(ios)
    self._scroller.add_widgets([self._mode_toggle, self._status_info, charge])

  def _select_mode(self, value: str):
    if not ui_state.is_offroad() or ui_state.params.get("IsOffroad") is not True or ui_state.params.get_bool("IsEngaged"):
      self._mode_toggle.set_value(tr(link_mode(ui_state.params.get(LINK_PARAM))))
      return
    selected = self._mode_toggle._options.index(value)
    if 0 <= selected < len(LINK_MODES):
      was_off = link_mode(ui_state.params.get(LINK_PARAM)) == "off"
      ui_state.params.put(LINK_PARAM, selected)
      if was_off and selected:
        gui_app.push_widget(BigDialog(tr("USB power warning"), tr("Use harness or power\nport. No USB-C power.")))

  def _update_state(self):
    super()._update_state()
    offroad = ui_state.is_offroad()
    self._mode_toggle.set_enabled(offroad)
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
    state, detail = status_lines(status)
    self._status_info.subtext1.set_text(tr(state))
    if detail in ("connected", "empty", "device", "waiting for USB host", "status unavailable"):
      detail = tr(detail)
    self._status_info.subtext2.set_text(detail)
