from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigMultiParamToggle, BigMultiToggle, BigParamControl, GreyBigButton
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller


STEERING_ANGLE_SOURCE_PARAM = "NarupilotSteeringAngleSource"
STEERING_ANGLE_SOURCES = ("SAS", "MDPS")


def steering_angle_preference(value: str | None) -> str:
  return value if value in STEERING_ANGLE_SOURCES else "SAS"


class SteeringLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._angle_source = BigMultiToggle(
      "steering angle source", list(STEERING_ANGLE_SOURCES),
      select_callback=self._save_angle_source,
      description="Saved experimental preference only. SAS: Steering Angle Sensor. "
                  "MDPS: Motor Driven Power Steering. The active control input is unchanged.",
    )
    self._angle_source.set_enabled(lambda: not ui_state.started and not ui_state.ignition)
    self._lane_departure = BigParamControl(
      "lane departure warnings", "IsLdwEnabled",
      description="Warn when you drift across a detected lane line. Only above 31 mph (50 km/h), with no turn signal.",
    )
    self._scroller.add_widgets([
      self._angle_source,
      GreyBigButton("", "Source preference only. Active steering input is unchanged."),
      self._lane_departure,
    ])
    self._refresh()

  def _save_angle_source(self, value: str):
    if not ui_state.started and not ui_state.ignition and value in STEERING_ANGLE_SOURCES:
      ui_state.params.put(STEERING_ANGLE_SOURCE_PARAM, value, block=True)
    self._refresh()

  def _refresh(self):
    self._angle_source.set_value(steering_angle_preference(ui_state.params.get(STEERING_ANGLE_SOURCE_PARAM)))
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
