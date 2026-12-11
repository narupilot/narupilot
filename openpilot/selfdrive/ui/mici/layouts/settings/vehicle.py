from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigMultiParamToggle, BigParamControl
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller


class SteeringLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._lane_departure = BigParamControl(
      "lane departure warnings", "IsLdwEnabled",
      description="Warn when you drift across a detected lane line. Only above 31 mph (50 km/h), with no turn signal.",
    )
    self._scroller.add_widgets([
      self._lane_departure,
    ])
    self._refresh()

  def _refresh(self):
    self._lane_departure.refresh()

  def show_event(self):
    super().show_event()
    self._refresh()


class CruiseLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._personality = BigMultiParamToggle(
      "driving personality", "LongitudinalPersonality", ["aggressive", "standard", "relaxed"],
      description="Standard is recommended. Aggressive follows closer with firmer gas and braking. "
                  "Relaxed follows at the standard distance with gentler acceleration.",
    )
    self._personality.set_visible(lambda: ui_state.CP is not None and ui_state.has_longitudinal_control)
    self._initial_speed = InitialCruiseSpeedButton()
    self._initial_speed.set_visible(lambda: ui_state.CP is not None and ui_state.has_longitudinal_control and not ui_state.CP.pcmCruise)
    self._scroller.add_widgets([self._personality, self._initial_speed])

  def show_event(self):
    super().show_event()
    ui_state.update_params()
    self._personality._load_value()
    self._initial_speed.refresh()


class VehicleLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    steering = SteeringLayoutMici()
    cruise = CruiseLayoutMici()
    steering_btn = BigButton("steering", "", gui_app.texture("icons_mici/wheel.png", 64, 64))
    cruise_btn = BigButton("cruise", "", gui_app.texture("icons_mici/longitudinal/speed_dial.png", 75, 64))
    steering_btn.set_click_callback(lambda: gui_app.push_widget(steering))
    cruise_btn.set_click_callback(lambda: gui_app.push_widget(cruise))
    self._scroller.add_widgets([steering_btn, cruise_btn])
