"""
Mici vehicle settings, based on the sunnypilot Steering and Cruise layouts.
Copyright (c) 2021-, Haibin Wen, sunnypilot, and contributors.
Licensed under the MIT License; see LICENSE.md.
"""
import json

from opendbc.car.structs import car
from opendbc.sunnypilot.car.interfaces import has_bsm
from openpilot.common.basedir import BASEDIR
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigMultiToggle, BigToggle, GreyBigButton
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.mads_settings import MadsSettingsLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.car.narupilot_steering_angle import is_hyundai_steering_angle_car
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller

STEERING_ANGLE_SOURCE_PARAM = "NarupilotSteeringAngleSource"
STEERING_ANGLE_SOURCES = ("SAS", "MDPS")


def steering_angle_preference(value: str | None) -> str:
  return value if value in STEERING_ANGLE_SOURCES else "SAS"


def offroad():
  return ui_state.is_offroad() and not ui_state.ignition and not ui_state.engaged


def torque_allowed():
  cp = ui_state.CP
  return cp is not None and cp.steerControlType == car.CarParams.SteerControlType.torque


def has_cruise_control():
  return ui_state.CP is not None and ui_state.CP_SP is not None and (ui_state.has_longitudinal_control or ui_state.has_icbm)


def custom_acc_allowed():
  cp = ui_state.CP
  return cp is not None and has_cruise_control() and ((ui_state.has_longitudinal_control and not cp.pcmCruise) or ui_state.has_icbm)


def assist_allowed():
  cp = ui_state.CP
  return cp is not None and has_cruise_control() and cp.brand != "rivian" and not (cp.brand == "tesla" and ui_state.is_sp_release)


def param_on(key):
  return bool(ui_state.params.get(key, return_default=True))


def source_menu_visible():
  cp = ui_state.CP
  bundle = ui_state.params.get("CarPlatformBundle")
  brand = cp.brand if cp is not None else (bundle.get("brand", "") if bundle else "")
  return not brand or brand == "hyundai"


def source_change_allowed():
  if not is_hyundai_steering_angle_car(ui_state.CP):
    return False
  if not ui_state.ignition and ui_state.is_offroad():
    return True
  return (ui_state.sm.all_checks(['carControl']) and ui_state.received_since_started('carControl')
          and not ui_state.sm['carControl'].latActive)


def source_status():
  cp = ui_state.CP
  if cp is None:
    return "Start vehicle to identify"
  if not is_hyundai_steering_angle_car(cp):
    return "Vehicle not supported"
  if not source_change_allowed():
    return "Disengage lateral control"
  if ui_state.started and ui_state.sm.all_checks(['carStateSP']):
    state = ui_state.sm['carStateSP']
    if state.narupilotMdpsFeedbackFault:
      return "Sensor fault; restart required"
    requested = steering_angle_preference(ui_state.params.get(STEERING_ANGLE_SOURCE_PARAM))
    selected = "MDPS" if state.narupilotMdpsSelected else "SAS"
    return f"Active: {selected}" if selected == requested else f"Pending: {requested}"
  return "Applies when validated"


class SettingToggle(BigToggle):
  def __init__(self, title, key, allowed=offroad, description="", integer=False):
    self._key = key
    self._allowed = allowed
    self._integer = integer
    super().__init__(title, initial_state=param_on(key), toggle_callback=self._save, description=description)
    self.set_enabled(allowed)

  def _save(self, checked):
    if self._allowed():
      if self._integer:
        ui_state.params.put(self._key, int(checked), block=True)
      else:
        ui_state.params.put_bool(self._key, checked, block=True)
    self.set_checked(param_on(self._key))

  def _update_state(self):
    super()._update_state()
    self.set_checked(param_on(self._key))


class SettingChoice(BigButton):
  def __init__(self, title, key, options, allowed=offroad, option_allowed=lambda _: True, description=""):
    super().__init__(title, "", description=description)
    self._key = key
    self._choices = options
    self._allowed = allowed
    self._option_allowed = option_allowed
    self.set_enabled(allowed)
    self.set_click_callback(self._open)
    self._refresh()

  def _refresh(self):
    raw = ui_state.params.get(self._key, return_default=True)
    value = next((label for label, candidate in self._choices if candidate == raw), str(raw))
    if value != self.get_value():
      self.set_value(value)

  def _update_state(self):
    super()._update_state()
    self._refresh()

  def _open(self):
    if not self._allowed():
      return
    page = NavScroller()
    for label, value in self._choices:
      button = BigButton(label, "")
      button.set_enabled(lambda v=value: self._allowed() and self._option_allowed(v))
      button.set_click_callback(lambda v=value: self._select(page, v))
      page._scroller.add_widgets([button])
    gui_app.push_widget(page)

  def _select(self, page, value):
    if self._allowed() and self._option_allowed(value):
      if value is None:
        ui_state.params.remove(self._key)
      else:
        ui_state.params.put(self._key, value, block=True)
      self._refresh()
      page.dismiss()


class SettingMultiChoice(BigMultiToggle):
  def __init__(self, title, key, choices, allowed=offroad, description=""):
    self._key = key
    self._choices = choices
    self._allowed = allowed
    super().__init__(title, [label for label, _ in choices], select_callback=self._select, description=description)
    self.set_enabled(allowed)
    self._refresh()

  def _refresh(self):
    raw = ui_state.params.get(self._key, return_default=True)
    value = next((label for label, candidate in self._choices if candidate == raw), self._choices[0][0])
    if value != self.get_value():
      self.set_value(value)

  def _update_state(self):
    super()._update_state()
    self._refresh()

  def _select(self, label):
    if not self._allowed():
      self._refresh()
      return
    choice = next((candidate for candidate in self._choices if candidate[0] == label), None)
    if choice is None:
      self._refresh()
      return
    value = choice[1]
    try:
      if value is None:
        ui_state.params.remove(self._key)
      else:
        ui_state.params.put(self._key, value, block=True)
    finally:
      self._refresh()


class SettingRange(BigButton):
  def __init__(self, title, key, low, high, step=1, scale=1, allowed=offroad, suffix=lambda: "", description=""):
    super().__init__(title, "", description=description)
    self._key = key
    self._low, self._high, self._step, self._scale = low, high, step, scale
    self._allowed, self._suffix = allowed, suffix
    self.set_enabled(allowed)
    self.set_click_callback(self._open)
    self._refresh()

  def _number(self):
    raw = ui_state.params.get(self._key, return_default=True)
    return round(float(raw if raw is not None else self._low / self._scale) * self._scale)

  def _refresh(self):
    value = f"{self._number() / self._scale:g}{self._suffix()}"
    if value != self.get_value():
      self.set_value(value)

  def _update_state(self):
    super()._update_state()
    self._refresh()

  def _open(self):
    if not self._allowed():
      return
    page = NavScroller()
    lower = BigButton("decrease", self.get_value())
    upper = BigButton("increase", self.get_value())
    lower.set_enabled(lambda: self._allowed() and self._number() > self._low)
    upper.set_enabled(lambda: self._allowed() and self._number() < self._high)

    def change(direction):
      if self._allowed():
        number = max(self._low, min(self._high, self._number() + direction * self._step))
        value = number if self._scale == 1 else number / self._scale
        ui_state.params.put(self._key, value, block=True)
        self._refresh()
        lower.set_value(self.get_value())
        upper.set_value(self.get_value())

    lower.set_click_callback(lambda: change(-1))
    upper.set_click_callback(lambda: change(1))
    page._scroller.add_widgets([lower, upper])
    gui_app.push_widget(page)


def submenu(title, page, allowed=lambda: True, icon=None):
  button = BigButton(title, "", icon)
  button.set_enabled(allowed)
  button.set_click_callback(lambda: gui_app.push_widget(page))
  return button


class VehicleSettingsPage(NavScroller):
  def show_event(self):
    super().show_event()
    ui_state.update_params()


class MadsPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()

    def allowed():
      return offroad() and ui_state.CP is not None and param_on("Mads") and not MadsSettingsLayout._mads_limited_settings()

    steering_mode = SettingChoice("steering mode on brake", "MadsSteeringMode",
                                  [("remain active", 0), ("pause", 1), ("disengage", 2)], allowed)
    self._scroller.add_widgets([
      SettingToggle("toggle with main cruise", "MadsMainCruiseAllowed", allowed),
      SettingToggle("unified engagement mode", "MadsUnifiedEngagementMode", allowed),
      steering_mode,
    ])


class LaneChangePage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()

    def bsm_allowed():
      cp = ui_state.CP
      return offroad() and cp is not None and has_bsm(cp, ui_state.CP_SP) and ui_state.params.get("AutoLaneChangeTimer", return_default=True) > 0

    auto_lane_change = SettingChoice("auto lane change by blinker", "AutoLaneChangeTimer",
                                     [("off", -1), ("nudge", 0), ("nudgeless", 1), ("0.5 s", 2), ("1 s", 3),
                                      ("2 s", 4), ("3 s", 5)],
                                     description="Only use the blinker when traffic and road conditions permit.")
    self._scroller.add_widgets([
      auto_lane_change,
      SettingToggle("delay with blind spot", "AutoLaneChangeBsmDelay", bsm_allowed),
      SettingToggle("block road edge", "RoadEdgeLaneChangeEnabled"),
    ])


class TorquePage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()

    def allowed():
      return offroad() and torque_allowed() and param_on("EnforceTorqueControl")

    def custom():
      return allowed() and param_on("CustomTorqueParams")

    with open(BASEDIR + "/openpilot/sunnypilot/selfdrive/controls/lib/latcontrol_torque_versions.json") as f:
      versions = json.load(f)
    choices = [("default (v1.0)", None)] + [(label, float(info["version"])) for label, info in versions.items()]
    tune_version = SettingMultiChoice("torque tune version", "TorqueControlTune", choices, allowed)
    self._scroller.add_widgets([
      SettingToggle("lateral jerk torque controller", "LateralJerkTorqueController",
                    lambda: allowed() and not param_on("NeuralNetworkLateralControl")),
      tune_version,
      SettingToggle("self-tune", "LiveTorqueParamsToggle", allowed),
      SettingToggle("less restrictive self-tune", "LiveTorqueParamsRelaxedToggle",
                    lambda: allowed() and param_on("LiveTorqueParamsToggle")),
      SettingToggle("enable custom tuning", "CustomTorqueParams", allowed),
      SettingToggle("manual real-time tuning", "TorqueParamsOverrideEnabled", custom),
      SettingRange("lateral acceleration factor", "TorqueParamsOverrideLatAccelFactor", 1, 500, scale=100, allowed=custom),
      SettingRange("friction", "TorqueParamsOverrideFriction", 1, 100, scale=100, allowed=custom),
    ])


class SteeringLayoutMici(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    source = SettingChoice("steering angle source", STEERING_ANGLE_SOURCE_PARAM,
                           [(value, value) for value in STEERING_ANGLE_SOURCES],
                           source_change_allowed,
                           description="Experimental. Disengage lateral control to change. MDPS requires prior stationary MDPS validation.")
    source.set_visible(source_menu_visible)
    self._source_notice = GreyBigButton("", source_status())
    self._source_notice.set_visible(source_menu_visible)
    min_speed = SettingRange("minimum blinker pause speed", "BlinkerMinLateralControlSpeed", 0, 255, 5,
                             suffix=lambda: " km/h" if ui_state.is_metric else " mph")
    delay = SettingRange("post-blinker delay", "BlinkerLateralReengageDelay", 0, 10, suffix=lambda: " s")
    min_speed.set_visible(lambda: param_on("BlinkerPauseLateralControl"))
    delay.set_visible(lambda: param_on("BlinkerPauseLateralControl"))
    self._scroller.add_widgets([
      source,
      self._source_notice,
      SettingToggle("modular assistive driving system", "Mads", lambda: offroad() and ui_state.CP is not None),
      submenu("customize MADS", MadsPage(), lambda: offroad() and param_on("Mads")),
      submenu("customize lane change", LaneChangePage()),
      SettingToggle("pause lateral control with blinker", "BlinkerPauseLateralControl", integer=True),
      min_speed,
      delay,
      SettingToggle("enforce torque lateral control", "EnforceTorqueControl",
                    lambda: offroad() and torque_allowed() and not param_on("NeuralNetworkLateralControl")),
      submenu("customize torque params", TorquePage(), lambda: torque_allowed() and param_on("EnforceTorqueControl")),
      SettingToggle("neural network lateral control", "NeuralNetworkLateralControl",
                    lambda: offroad() and torque_allowed() and not param_on("EnforceTorqueControl")
                    and not param_on("LateralJerkTorqueController")),
      SettingToggle("lane departure warnings", "IsLdwEnabled"),
    ])

  def _update_state(self):
    super()._update_state()
    status = source_status()
    if status != self._source_notice.get_value():
      self._source_notice.set_value(status)


class CruiseLayoutMici(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    initial = InitialCruiseSpeedButton()
    initial.set_visible(lambda: ui_state.CP is not None and ui_state.has_longitudinal_control and not ui_state.CP.pcmCruise)
    initial.set_enabled(offroad)
    self._initial_speed = initial
    personality = SettingMultiChoice("driving personality", "LongitudinalPersonality",
                                     [("aggressive", 0), ("standard", 1), ("relaxed", 2)],
                                     lambda: offroad() and ui_state.has_longitudinal_control)
    long_press = SettingMultiChoice("long press increment", "CustomAccLongPressIncrement", [("1", 1), ("5", 5), ("10", 10)],
                                    lambda: offroad() and custom_acc_allowed() and param_on("CustomAccIncrementsEnabled"))
    speed_limit_mode = SettingChoice("speed limit assist mode", "SpeedLimitMode",
                                     [("off", 0), ("info", 1), ("warning", 2), ("assist", 3)],
                                     option_allowed=lambda value: value != 3 or assist_allowed())
    speed_limit_source = SettingChoice("speed limit source", "SpeedLimitPolicy",
                                       [("car only", 0), ("map only", 1), ("car priority", 2),
                                        ("map priority", 3), ("combined", 4)])
    speed_limit_offset = SettingMultiChoice("speed limit offset", "SpeedLimitOffsetType",
                                            [("off", 0), ("fixed", 1), ("percent", 2)])
    self._scroller.add_widgets([
      personality,
      initial,
      SettingToggle("disengage cruise on accelerator", "DisengageOnAccelerator"),
      SettingToggle("intelligent cruise button management", "IntelligentCruiseButtonManagement",
                    lambda: offroad() and ui_state.CP_SP is not None and ui_state.CP_SP.intelligentCruiseButtonManagementAvailable
                    and not ui_state.has_longitudinal_control),
      SettingToggle("smart cruise control - vision", "SmartCruiseControlVision", lambda: offroad() and has_cruise_control()),
      SettingToggle("smart cruise control - map", "SmartCruiseControlMap", lambda: offroad() and has_cruise_control()),
      SettingToggle("custom ACC speed increments", "CustomAccIncrementsEnabled", lambda: offroad() and custom_acc_allowed()),
      SettingRange("short press increment", "CustomAccShortPressIncrement", 1, 10,
                   allowed=lambda: offroad() and custom_acc_allowed() and param_on("CustomAccIncrementsEnabled")),
      long_press,
      speed_limit_mode,
      speed_limit_source,
      speed_limit_offset,
      SettingRange("speed limit offset value", "SpeedLimitValueOffset", -30, 30,
                   allowed=lambda: offroad() and param_on("SpeedLimitOffsetType"),
                   suffix=lambda: "%" if ui_state.params.get("SpeedLimitOffsetType") == 2 else (" km/h" if ui_state.is_metric else " mph")),
    ])

  def show_event(self):
    super().show_event()
    self._initial_speed.refresh()


class VehicleLayoutMici(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    self._scroller.add_widgets([
      submenu("steering", SteeringLayoutMici(), icon=gui_app.texture("icons_mici/wheel.png", 64, 64)),
      submenu("cruise", CruiseLayoutMici(), icon=gui_app.texture("icons_mici/longitudinal/speed_dial.png", 75, 64)),
    ])
