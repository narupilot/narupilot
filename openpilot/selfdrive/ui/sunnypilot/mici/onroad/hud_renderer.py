"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import raylib_nb as rl

from openpilot.selfdrive.ui.mici.onroad.hud_renderer import HudRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.blind_spot_indicators import BlindSpotIndicators
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.jetlink_state import onroad_phase
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.multilang import tr


JETLINK_STATUS_POLL_INTERVAL = 0.2


class HudRendererSP(HudRenderer):
  def __init__(self):
    super().__init__()
    self.blind_spot_indicators = BlindSpotIndicators()
    self._sp_engaged: bool = False
    self._jetlink_status_poll_t = -JETLINK_STATUS_POLL_INTERVAL
    self._jetlink_phase: str | None = None

  def _update_state(self) -> None:
    super()._update_state()
    self.blind_spot_indicators.update()
    self._update_jetlink_status()

    sp_engaged = ui_state.engaged
    if sp_engaged != self._sp_engaged:
      self._chestnut_fade_time = rl.get_time() if sp_engaged else 0
    self._sp_engaged = sp_engaged

  def _render(self, rect: rl.Rectangle) -> None:
    super()._render(rect)
    self.blind_spot_indicators.render(rect)
    self._draw_jetlink_status(rect)

  def _update_jetlink_status(self) -> None:
    if not ui_state.is_onroad():
      self._jetlink_phase = None
      return

    try:
      now = rl.get_time()
      if now - self._jetlink_status_poll_t < JETLINK_STATUS_POLL_INTERVAL:
        return
      self._jetlink_status_poll_t = now
      if ui_state.params.get("JetlinkLink") not in (1, 2):
        self._jetlink_phase = None
        return

      from openpilot.jetlink_adapter import hooks
      status = hooks().status()
    except Exception:
      status = None

    self._jetlink_phase = onroad_phase(status)

  def _draw_jetlink_status(self, rect: rl.Rectangle) -> None:
    if self._jetlink_phase is None:
      return

    label = f"JETLINK  {tr(self._jetlink_phase)}"
    x = int(rect.x + 14 + 76)
    y = int(rect.y + rect.height - 10 - 40)
    badge = rl.Rectangle(x, y, 220, 36)
    rl.draw_rectangle_rounded(badge, 0.35, 6, rl.Color(0, 0, 0, 150))
    rl.draw_text_ex(self._font_medium, label, rl.Vector2(x + 12, y + 7), 20, 0, rl.WHITE)
