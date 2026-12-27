from openpilot.cereal import log

from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.mici.widgets.button import BigParamControl, BigMultiParamToggle
from openpilot.system.ui.lib.application import gui_app
from openpilot.selfdrive.ui.layouts.settings.common import restart_needed_callback
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton
from openpilot.selfdrive.ui.mici.layouts.settings.vehicle_policy import initial_speed_allowed

PERSONALITY_TO_INT = log.LongitudinalPersonality.schema.enumerants


class DrivingLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()

    self._personality_toggle = PersonalityButton()
    self._initial_cruise_speed = initial_speed_button()
    ldw_toggle = LaneWarningButton()
    always_on_dm_toggle = BigParamControl("always-on driver monitor", "AlwaysOnDM", description="Monitor the driver even when sunnypilot is not engaged.")
    enable_openpilot = BigParamControl("enable sunnypilot", "OpenpilotEnabledToggle", toggle_callback=restart_needed_callback,
                                       description="Enable to use sunnypilot driver assistance.\n" +
                                                   "Disable to use your car's stock driver assistance.")


    self._scroller.add_widgets([
      self._personality_toggle,
      self._initial_cruise_speed,
      always_on_dm_toggle,
      ldw_toggle,
      enable_openpilot,
    ])

    # Toggle lists
    self._refresh_toggles = (
      ("IsLdwEnabled", ldw_toggle),
      ("AlwaysOnDM", always_on_dm_toggle),
      ("OpenpilotEnabledToggle", enable_openpilot),
    )

    enable_openpilot.set_enabled(lambda: not ui_state.engaged)
    always_on_dm_toggle.set_enabled(not ui_state.params.get_bool("AlwaysOnDMLock"))

    if ui_state.params.get_bool("ShowDebugInfo"):
      gui_app.set_show_touches(True)
      gui_app.set_show_fps(True)

    ui_state.add_engaged_transition_callback(self._update_toggles)

  def show_event(self):
    super().show_event()
    self._update_toggles()

  def _update_toggles(self):
    ui_state.update_params()
    self._initial_cruise_speed.refresh()

    # Refresh toggles from params to mirror external changes
    for key, item in self._refresh_toggles:
      item.set_checked(ui_state.params.get_bool(key))

class PersonalityButton(BigMultiParamToggle):
  def __init__(self):
    super().__init__("driving personality", "LongitudinalPersonality", ["aggressive", "standard", "relaxed"],
                     description="Standard is recommended.\nAggressive follows closer, with firmer gas and braking.\n"+
                                 "Relaxed follows at the same distance as Standard, with gentler acceleration.\n"+
                                 "Use the steering wheel distance button on supported cars.")
    self.set_visible(lambda: ui_state.CP is None or ui_state.has_longitudinal_control)

  def show_event(self):
    super().show_event()
    self._load_value()

  def _update_state(self):
    super()._update_state()
    if ui_state.started and ui_state.sm.updated["selfdriveState"]:
      personality = PERSONALITY_TO_INT[ui_state.sm["selfdriveState"].personality]
      if self.get_value() != self._options[personality]:
        self.set_value(self._options[personality])
      ui_state.personality = personality


def initial_speed_button():
  button = InitialCruiseSpeedButton()
  button.set_visible(lambda: initial_speed_allowed(ui_state))
  return button


class LaneWarningButton(BigParamControl):
  def __init__(self):
    super().__init__("lane departure warnings", "IsLdwEnabled",
                     description="Warn when you drift across a detected lane line.\nOnly above 31 mph (50 km/h), with no turn signal.")

  def show_event(self):
    super().show_event()
    self.set_checked(ui_state.params.get_bool("IsLdwEnabled"))
