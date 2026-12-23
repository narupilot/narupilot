"""
Mici vehicle settings, based on the sunnypilot Steering and Cruise layouts.
Copyright (c) 2021-, Haibin Wen, sunnypilot, and contributors.
Licensed under the MIT License; see LICENSE.md.
"""
import json
import time

from opendbc.sunnypilot.car.interfaces import has_bsm
from openpilot.common.basedir import BASEDIR
from openpilot.selfdrive.ui.mici.layouts.settings import vehicle_policy as policy
from openpilot.selfdrive.ui.mici.layouts.settings.driving import LaneWarningButton, PersonalityButton, initial_speed_button
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedPicker
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigMultiToggle, BigToggle, GreyBigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationCircleButton
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.mads_settings import MadsSettingsLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.widgets import Widget
from openpilot.sunnypilot.selfdrive.car.narupilot_steering_angle import is_hyundai_steering_angle_car
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets.scroller import NavScroller

STEERING_ANGLE_SOURCE_PARAM = "NarupilotSteeringAngleSource"
STEERING_ANGLE_SOURCES = ("SAS", "MDPS")
SPEED_SOURCE_PARAM = "SpeedSource"


def driver_side_change_allowed(key, reader=None):
  # Require live evidence from this driving session before changing monitoring.
  if not key or not ui_state.is_onroad() or ui_state.CP is None:
    return False
  if reader is None:
    from openpilot.selfdrive.monitoring.driver_side import SideReader
    reader = SideReader()
  current_key, _ = reader.read(ui_state.params, repair=True)
  if current_key != key or reader.identity.platform != ui_state.CP.carFingerprint or reader.identity.vin != ui_state.CP.carVin:
    return False
  sm = ui_state.sm
  services = ("carState", "carControl", "selfdriveState", "selfdriveStateSP")
  now = time.monotonic()
  if (not sm.all_checks(list(services)) or
      any(not ui_state.received_since_started(s) or not 0 <= now - sm.logMonoTime[s] * 1e-9 < .5 for s in services)):
    return False
  car = sm["carState"]
  control = sm["carControl"]
  return (car.standstill and abs(car.vEgo) < .1 and not control.latActive and not control.longActive
          and not sm["selfdriveState"].enabled and not sm["selfdriveStateSP"].mads.enabled)


class DriverSideToggle(BigMultiToggle):
  def _get_label_font_size(self):
    # Use the native long-title size for the two-line session label in both languages.
    return 42 if "\n" in self.text else super()._get_label_font_size()


  def __init__(self):
    from openpilot.selfdrive.monitoring.driver_side import SideReader
    self._reader = SideReader()
    self._failed_key = None
    self._side_key = None
    self._side = None
    super().__init__(tr("Driver Side"), [tr("Left"), tr("Right")], select_callback=self._select_side)
    self.set_enabled(self._allowed)
    self._refresh()

  def _read(self):
    return self._reader.read(ui_state.params, repair=True)

  def _allowed(self):
    key, _ = self._read()
    return driver_side_change_allowed(key, self._reader)

  def _refresh(self):
    self._side_key, self._side = self._read()
    if self._side_key != self._failed_key:
      self._failed_key = None
    self._options = [tr("Left"), tr("Right")]
    identity = getattr(self._reader, "identity", None)
    session_only = self._side_key is not None and identity is not None and not identity.persistent
    self.set_text(tr("Driver Side\n(this drive)") if session_only else tr("Driver Side"))
    if self._side_key is None:
      value = tr("Vehicle unavailable")
    elif self._failed_key or self._reader.damaged:
      value = tr("Error")
    elif self._side is None:
      value = tr("Not selected")
    else:
      value = self._options[int(self._side)]
    if self.get_value() != value:
      self.set_value(value)

  def _update_state(self):
    super()._update_state()
    self._refresh()

  def _draw_content(self, btn_y):
    if self.value in self._options:
      super()._draw_content(btn_y)
    else:
      BigButton._draw_content(self, btn_y)
      x = self._rect.x + self._rect.width - self._txt_enabled_toggle.width
      for i in range(2):
        self._draw_pill(x, btn_y + 35 * i, False)

  def _save_side(self, key, right):
    from openpilot.selfdrive.monitoring.driver_side import set_side
    current_key, _ = self._read()
    allowed = key is not None and current_key == key and driver_side_change_allowed(key, self._reader)
    saved = allowed and set_side(ui_state.params, key, right)
    self._retry_right = right
    self._failed_key = key if allowed and not saved else None
    self._refresh()
    return saved

  def _select_side(self, label):
    if label in self._options:
      self._save_side(self._side_key, label == self._options[1])
    else:
      self._refresh()

  def _handle_mouse_release(self, mouse_pos):
    if not self._allowed():
      self._refresh()
      return
    if self._failed_key:
      self._save_side(self._failed_key, self._retry_right)
      return
    if self._side is not None:
      super()._handle_mouse_release(mouse_pos)
      return
    Widget._handle_mouse_release(self, mouse_pos)
    self._save_side(self._side_key, False)


def speed_source_name(cluster: bool):
  return tr("Instrument Cluster") if cluster else tr("Wheel Sensors")


def show_speed_source_help():
  from openpilot.selfdrive.ui.mici.widgets.dialog import SettingDescriptionDialog
  gui_app.push_widget(SettingDescriptionDialog(
    tr("Speed Source"), tr("Choose wheel sensors or the instrument cluster. Disengage control to change."),
    hint=tr("scroll for details")))


def speed_source_state():
  """Return a fresh onroad status for the current vehicle, if available."""
  cp = ui_state.CP
  if cp is None or not ui_state.is_onroad():
    return None
  service = "speedStateSP"
  sm = ui_state.sm
  if (service not in sm.alive or not sm.alive[service] or not sm.valid[service]
      or not ui_state.received_since_started(service) or not 0 <= time.monotonic() - sm.logMonoTime[service] * 1e-9 < .15):
    return None
  state = sm[service]
  return state if state.platform == cp.carFingerprint else None


def speed_source_supported():
  cp = ui_state.CP
  if cp is None:
    return False
  if ui_state.is_onroad():
    state = speed_source_state()
    if state is not None:
      return state.supported
  from openpilot.selfdrive.locationd.speed_data import observation_platform, supported
  return supported(observation_platform(cp))


def speed_source_change_allowed():
  if not ui_state.ignition and ui_state.is_offroad():
    interlock = True
  else:
    interlock = (ui_state.sm.all_checks(['carControl']) and ui_state.received_since_started('carControl')
                 and not ui_state.sm['carControl'].latActive and not ui_state.sm['carControl'].longActive)
  # Permit restoring wheel sensors even if the cluster is no longer supported.
  return interlock and (speed_source_supported() or ui_state.params.get(SPEED_SOURCE_PARAM, return_default=True) == 1)


def speed_source_choices():
  state = speed_source_state()
  if state is not None and state.supported and state.ready:
    label = tr("Instrument Cluster (Ready)")
  else:
    label = tr("Instrument Cluster (Learning)")
  return [(tr("Wheel Sensors"), 0), (label, 1)]


def speed_source_status():
  requested = ui_state.params.get(SPEED_SOURCE_PARAM, return_default=True)
  selected = speed_source_name(requested == 1)
  state = speed_source_state()
  if state is not None:
    applied = speed_source_name(state.active and state.supported and state.observed and (state.validated or getattr(state, "temporary", False)))
    status = tr("Selected: {}\nApplied: {}").format(selected, applied)
    if not state.supported:
      return status + "\n" + tr("Vehicle not supported")
  else:
    status = tr("Selected: {}\nApplied: {}").format(selected, tr("Unavailable"))
    if ui_state.CP is None:
      return status + "\n" + tr("Start vehicle to identify")
    if ui_state.is_onroad():
      return status + "\n" + tr("Speed source status unavailable")
    if not speed_source_supported():
      return status + "\n" + tr("Vehicle not supported")
  if not speed_source_change_allowed():
    return status + "\n" + tr("Disengage control to change")
  return status


def steering_angle_preference(value: str | None) -> str:
  return value if value in STEERING_ANGLE_SOURCES else "SAS"


def available():
  return True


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
  def __init__(self, title, key, allowed=available, description="", integer=False):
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
  def __init__(self, title, key, options, allowed=available, option_allowed=lambda _: True, description=""):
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
      selected = ui_state.params.get(self._key, return_default=True) == value
      button = BigButton(label, "", gui_app.texture("icons_mici/settings/device/up_to_date.png", 64, 64) if selected else None)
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
  def __init__(self, title, key, choices, allowed=available, description="", *, option_allowed=lambda _: True):
    self._option_allowed = option_allowed
    self._key = key
    self._choices = choices
    self._allowed = allowed
    super().__init__(title, [label for label, _ in choices], select_callback=self._select, description=description)
    self.set_enabled(allowed)
    if key == SPEED_SOURCE_PARAM:
      self.set_long_press_callback(show_speed_source_help)
    self._refresh()

  def _refresh(self):
    if self._key == SPEED_SOURCE_PARAM:
      title = tr("Speed Source")
      if self.text != title:
        self.set_text(title)
      self._choices = speed_source_choices()
    raw = ui_state.params.get(self._key, return_default=True)
    value = next((label for label, candidate in self._choices if candidate == raw), self._choices[0][0])
    # BigMultiToggle indexes the current label even while capability data is changing.
    self._options = [label for label, v in self._choices if label == value or self._option_allowed(v)]
    if value != self.get_value():
      self.set_value(value)
    if self._key == SPEED_SOURCE_PARAM:
      # Use the stock long-title size to leave two lines for the status.
      self._label.set_font_size(42)

  def _update_state(self):
    super()._update_state()
    self._refresh()

  def _select(self, label):
    if not self._allowed():
      self._refresh()
      return
    choice = next((candidate for candidate in self._choices if candidate[0] == label), None)
    if choice is None or not self._option_allowed(choice[1]):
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
  def __init__(self, title, key, low, high, step=1, scale=1, allowed=available, suffix=lambda: "", description=""):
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
    def read():
      values = list(range(self._low, self._high + 1, self._step))
      return values, min(range(len(values)), key=lambda i: abs(values[i] - self._number()))

    unit = self._suffix()
    def save(number):
      if self._allowed() and self._suffix() == unit and self._low <= number <= self._high:
        ui_state.params.put(self._key, number if self._scale == 1 else number / self._scale, block=True)

    picker = InitialCruiseSpeedPicker(self._refresh, options=read, save=save,
                                      allowed=lambda: self._allowed() and self._suffix() == unit,
                                      display=lambda n: f"{n / self._scale:g}", unit=lambda: unit.strip() or self.text)
    gui_app.push_widget(picker)


def submenu(title, page, description, icon=None, visible=available):
  button = BigButton(title, "", icon, description=description)
  button.set_visible(visible)
  button.set_click_callback(lambda: gui_app.push_widget(page))
  return button


class VehicleSettingsPage(NavScroller):
  def show_event(self):
    super().show_event()
    ui_state.update_params()

  def children(self, visible, *widgets):
    for widget in widgets:
      widget.set_visible(visible)
    self._scroller.add_widgets(list(widgets))


class MadsPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def enabled():
      return param_on("Mads")

    def allowed():
      return enabled() and policy.offroad(ui_state) and not MadsSettingsLayout._mads_limited_settings()

    self._scroller.add_widget(SettingToggle("modular assistive driving system", "Mads", lambda: policy.offroad(ui_state),
                                           "Separate lateral assistance from cruise engagement. Disable for stock sunnypilot engagement."))
    notice = GreyBigButton("", "Limited MADS: unified engagement, disengage on brake")
    notice.set_visible(lambda: enabled() and MadsSettingsLayout._mads_limited_settings())
    self._scroller.add_widget(notice)
    self.children(enabled,
                  SettingToggle("toggle with main cruise", "MadsMainCruiseAllowed", allowed,
                                "Use the main cruise switch to toggle automatic lane centering."),
                  SettingToggle("unified engagement mode", "MadsUnifiedEngagementMode", allowed,
                                "Engage lateral and longitudinal control together."),
                  SettingMultiChoice("steering mode on brake", "MadsSteeringMode",
                                     [("remain active", 0), ("pause", 1), ("disengage", 2)], allowed,
                                     description="Choose how automatic lane centering behaves when you press the brake pedal."))

  def show_event(self):
    super().show_event()
    if policy.offroad(ui_state) and param_on("Mads") and MadsSettingsLayout._mads_limited_settings():
      ui_state.params.remove("MadsMainCruiseAllowed")
      ui_state.params.put_bool("MadsUnifiedEngagementMode", True, block=True)
      ui_state.params.put("MadsSteeringMode", 2, block=True)


class LaneChangePage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    self._scroller.add_widgets([
      SettingChoice("auto lane change by blinker", "AutoLaneChangeTimer",
                    [("off", -1), ("nudge", 0), ("nudgeless", 1), ("0.5 s", 2), ("1 s", 3), ("2 s", 4), ("3 s", 5)],
                    description="Set a delay for automatic lane changes. A timer needs no steering nudge. Default is Nudge. "+
                                "Only use the blinker when traffic and road conditions permit."),
      SettingToggle("delay with blind spot", "AutoLaneChangeBsmDelay",
                    lambda: policy.bsm_delay_allowed(ui_state, ui_state.params.get("AutoLaneChangeTimer", return_default=True)),
                    "Delay lane changes when blind spot monitoring detects an obstructing vehicle."),
      SettingToggle("block road edge", "RoadEdgeLaneChangeEnabled",
                    description="Block the lane change if the model sees a road edge on your signaled side."),
    ])

  def show_event(self):
    super().show_event()
    if ui_state.CP is not None and not has_bsm(ui_state.CP, ui_state.CP_SP) and param_on("AutoLaneChangeBsmDelay"):
      ui_state.params.remove("AutoLaneChangeBsmDelay")


class BlinkerPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def enabled():
      return param_on("BlinkerPauseLateralControl")

    self._scroller.add_widget(SettingToggle("pause lateral control with blinker", "BlinkerPauseLateralControl", integer=True,
                                           description="Pause lateral control with the blinker below the selected speed."))
    self.children(enabled,
                  SettingRange("minimum pause speed", "BlinkerMinLateralControlSpeed", 0, 255, 5, allowed=enabled,
                               suffix=lambda: " km/h" if ui_state.is_metric else " mph", description="Speed threshold for blinker pause."),
                  SettingRange("post-blinker delay", "BlinkerLateralReengageDelay", 0, 10, allowed=enabled,
                               suffix=lambda: " s", description="Delay before lateral control resumes after the turn signal ends."))


def torque_selected():
  return policy.torque_allowed(ui_state) and param_on("EnforceTorqueControl") and not param_on("NeuralNetworkLateralControl")


class TorquePage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def allowed():
      return torque_selected() and policy.offroad(ui_state)

    def custom():
      return torque_selected() and param_on("CustomTorqueParams")

    def live():
      return policy.torque_values_allowed(ui_state, custom(), param_on("TorqueParamsOverrideEnabled"))

    with open(BASEDIR + "/openpilot/sunnypilot/selfdrive/controls/lib/latcontrol_torque_versions.json") as f:
      versions = json.load(f)
    choices = [("default (v1.0)", None)] + [(label, float(info["version"])) for label, info in versions.items()]
    self._scroller.add_widgets([
      SettingMultiChoice("torque tune version", "TorqueControlTune", choices, torque_selected, "Choose the torque control tune version."),
      SettingToggle("lateral jerk torque controller", "LateralJerkTorqueController", allowed, "Look ahead to reduce abrupt steering corrections."),
      SettingToggle("self-tune", "LiveTorqueParamsToggle", allowed, "Learn torque parameters for cars without default torque control."),
    ])
    self.children(lambda: param_on("LiveTorqueParamsToggle"),
                  SettingToggle("less restrictive self-tune", "LiveTorqueParamsRelaxedToggle",
                                lambda: allowed() and param_on("LiveTorqueParamsToggle"), "Allow more forgiving self-tune learning."))
    self._scroller.add_widget(SettingToggle("enable custom tuning", "CustomTorqueParams", allowed,
                                           "Override offline acceleration factor and friction. Manual real-time tuning applies the values live."))
    self.children(custom,
                  SettingToggle("manual real-time tuning", "TorqueParamsOverrideEnabled", lambda: custom() and allowed(),
                                "Use fixed values instead of values learned by Self-Tune."),
                  SettingRange("lateral acceleration factor", "TorqueParamsOverrideLatAccelFactor", 1, 500, scale=100, allowed=live,
                               suffix=lambda: " m/s²", description="Custom lateral acceleration factor. Manual override applies changes live."),
                  SettingRange("friction", "TorqueParamsOverrideFriction", 1, 100, scale=100, allowed=live,
                               description="Custom steering friction. Manual override applies changes live."))

  def _update_state(self):
    super()._update_state()
    if not param_on("LiveTorqueParamsToggle") and param_on("LiveTorqueParamsRelaxedToggle"):
      ui_state.params.remove("LiveTorqueParamsRelaxedToggle")


class LateralPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    self._controller = BigMultiToggle("lateral controller", ["Default", "Torque", "Neural Network"],
                                      select_callback=self._select_controller,
                                      description="Default uses the vehicle tuning. Torque enforces torque control. " +
                                                  "Neural Network requires a compatible model and lateral jerk control off.")
    self._controller.set_enabled(self._editable)
    self._refresh_controller()
    self._scroller.add_widgets([
      self._controller,
      submenu("torque tuning", TorquePage(), "Advanced torque controller settings.", visible=torque_selected),
    ])

  @staticmethod
  def _editable():
    return policy.offroad(ui_state) and policy.torque_allowed(ui_state)

  @staticmethod
  def _nnlc_allowed():
    cp_sp = ui_state.CP_SP
    return (cp_sp is not None and cp_sp.neuralNetworkLateralControl.model.name not in ("", "MOCK")
            and not param_on("LateralJerkTorqueController"))

  def _refresh_controller(self):
    torque = param_on("EnforceTorqueControl")
    neural = param_on("NeuralNetworkLateralControl")
    value = "Default" if torque == neural else ("Torque" if torque else "Neural Network")
    options = ["Default", "Torque"]
    if value == "Neural Network" or self._nnlc_allowed():
      options.append("Neural Network")
    self._controller._options = options
    if self._controller.get_value() != value:
      self._controller.set_value(value)

  def _update_state(self):
    super()._update_state()
    self._refresh_controller()

  def _select_controller(self, label):
    try:
      if not self._editable() or label not in ("Default", "Torque", "Neural Network"):
        return
      if label == "Neural Network" and not self._nnlc_allowed():
        return
      # Disable the old override first. Never present two enabled modes to the car interface.
      for key, mode in (("EnforceTorqueControl", "Torque"), ("NeuralNetworkLateralControl", "Neural Network")):
        if mode != label and param_on(key):
          ui_state.params.put_bool(key, False, block=True)
      if not self._editable():
        return
      if label == "Torque" and not param_on("NeuralNetworkLateralControl"):
        ui_state.params.put_bool("EnforceTorqueControl", True, block=True)
      elif label == "Neural Network" and self._nnlc_allowed() and not param_on("EnforceTorqueControl"):
        ui_state.params.put_bool("NeuralNetworkLateralControl", True, block=True)
    finally:
      self._refresh_controller()


class SteeringLayoutMici(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    source = SettingMultiChoice("steering angle source", STEERING_ANGLE_SOURCE_PARAM,
                           [(value, value) for value in STEERING_ANGLE_SOURCES],
                           source_change_allowed,
                           description="Experimental. Disengage lateral control to change. MDPS requires prior stationary MDPS validation.")
    source.set_visible(source_menu_visible)
    self._source_notice = GreyBigButton("", source_status())
    self._source_notice.set_visible(source_menu_visible)
    self._scroller.add_widgets([
      source, self._source_notice,
      submenu("MADS", MadsPage(), "Modular Assistive Driving System and brake behavior."),
      submenu("lane change", LaneChangePage(), "Automatic lane changes, blind spots and road edges."),
      submenu("blinker control", BlinkerPage(), "Pause lateral control when signaling."),
      submenu("lateral control", LateralPage(), "Select and configure the steering controller."),
      LaneWarningButton(),
    ])

  def _update_state(self):
    super()._update_state()
    status = source_status()
    if status != self._source_notice.get_value():
      self._source_notice.set_value(status)


class SmartCruisePage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def allowed():
      return policy.has_cruise_control(ui_state)

    self._scroller.add_widgets([
      SettingToggle("smart cruise control - vision", "SmartCruiseControlVision", allowed,
                    "Use vision path predictions to estimate the appropriate speed through turns ahead."),
      SettingToggle("smart cruise control - map", "SmartCruiseControlMap", allowed,
                    "Use map data to estimate the appropriate speed through turns ahead."),
    ])


class IncrementPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def allowed():
      return policy.offroad(ui_state) and policy.custom_acc_allowed(ui_state)

    def enabled():
      return param_on("CustomAccIncrementsEnabled")

    self._scroller.add_widget(SettingToggle("custom ACC speed increments", "CustomAccIncrementsEnabled", allowed,
                                           "Customize cruise button increments with supported longitudinal or cruise button control."))
    self.children(enabled,
                  SettingRange("short press increment", "CustomAccShortPressIncrement", 1, 10, allowed=lambda: enabled() and allowed(),
                               description="Speed adjustment for one short cruise button press."),
                  SettingMultiChoice("long press increment", "CustomAccLongPressIncrement", [("1", 1), ("5", 5), ("10", 10)],
                                     lambda: enabled() and allowed(), "Speed adjustment for a long cruise button press."))


class SpeedLimitPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def offset():
      return ui_state.params.get("SpeedLimitOffsetType") in (1, 2)

    def unit():
      return "%" if ui_state.params.get("SpeedLimitOffsetType") == 2 else (" km/h" if ui_state.is_metric else " mph")

    self._scroller.add_widgets([
      SettingMultiChoice("speed limit mode", "SpeedLimitMode", [("off", 0), ("info", 1), ("warning", 2), ("assist", 3)],
                         option_allowed=lambda value: value != 3 or policy.assist_allowed(ui_state),
                         description="Show the speed limit, warn when exceeding it, or assist with speed control on supported vehicles."),
      SettingMultiChoice("speed limit source", "SpeedLimitPolicy", [("car only", 0), ("map only", 1), ("car priority", 2),
                                                                   ("map priority", 3), ("combined", 4)],
                         description="Choose vehicle or map data, a preferred source with fallback, or combined limits."),
      SettingMultiChoice("speed limit offset", "SpeedLimitOffsetType", [("off", 0), ("fixed", 1), ("percent", 2)],
                         description="Adjust the limit by a fixed speed or a percentage."),
    ])
    self.children(offset, SettingRange("speed limit offset value", "SpeedLimitValueOffset", -30, 30, allowed=offset, suffix=unit,
                                       description="Amount added to the speed limit. Negative values reduce the target."))

  def _update_state(self):
    super()._update_state()
    if ui_state.CP is not None and ui_state.CP_SP is not None and not policy.assist_allowed(ui_state):
      if ui_state.params.get("SpeedLimitMode") == 3:
        ui_state.params.put("SpeedLimitMode", 2, block=True)


class CruiseLayoutMici(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    self._initial_speed = initial_speed_button()
    speed_source = SettingMultiChoice(tr("Speed Source"), SPEED_SOURCE_PARAM, speed_source_choices(),
                                      speed_source_change_allowed,
                                      option_allowed=lambda value: value == 0 or speed_source_supported())
    self._speed_source_notice = GreyBigButton("", "")
    self._refresh_speed_notice()
    self._scroller.add_widgets([
      PersonalityButton(), self._initial_speed, speed_source, self._speed_source_notice,
      SettingToggle("disengage on accelerator", "DisengageOnAccelerator",
                    description="Disengage cruise assistance when you press the accelerator pedal."),
      SettingToggle("intelligent cruise button management", "IntelligentCruiseButtonManagement",
                    lambda: policy.offroad(ui_state) and policy.icbm_allowed(ui_state),
                    "Manage cruise buttons on compatible vehicles without openpilot longitudinal control."),
      submenu("smart cruise control", SmartCruisePage(), "Estimate curve speeds using vision or maps."),
      submenu("cruise speed increments", IncrementPage(), "Change short and long button increments."),
      submenu("speed limit", SpeedLimitPage(), "Choose mode, source and offset."),
    ])

  def _update_state(self):
    super()._update_state()
    self._refresh_speed_notice()

  def _refresh_speed_notice(self):
    notice = self._speed_source_notice
    status = speed_source_status()
    if status != notice.get_value():
      notice.set_value(status)
      # A third line of guidance can wrap under both full English names.
      for size in (36, 32, 28, 24):
        notice._sub_label.set_font_size(size)
        if notice._sub_label.get_content_height(notice._subtitle_width_hint()) <= notice.rect.height - 2*notice.LABEL_VERTICAL_PADDING:
          break

  def show_event(self):
    super().show_event()
    self._initial_speed.refresh()
    if ui_state.CP is not None and ui_state.CP_SP is not None:
      if not policy.icbm_allowed(ui_state):
        ui_state.params.remove("IntelligentCruiseButtonManagement")
      if not policy.has_cruise_control(ui_state):
        for key in ("CustomAccIncrementsEnabled", "SmartCruiseControlVision", "SmartCruiseControlMap"):
          ui_state.params.remove(key)



class BrandConfirmationPage(VehicleSettingsPage):
  def __init__(self, title, description, confirm):
    super().__init__()
    self._scroller.add_widgets([
      GreyBigButton(title, "scroll to continue", gui_app.texture("icons_mici/setup/warning.png", 64, 64)),
      GreyBigButton("", description),
      BigConfirmationCircleButton("confirm change", gui_app.texture("icons_mici/setup/driver_monitoring/dm_check.png", 64, 64),
                                  lambda: self.dismiss(confirm)),
    ])


def vehicle_brand():
  bundle = ui_state.params.get("CarPlatformBundle")
  if bundle:
    return bundle.get("brand", "")
  return ui_state.CP.brand if ui_state.CP is not None else ""


def brand_offroad(brand):
  return vehicle_brand() == brand and policy.offroad(ui_state)


def toyota_flag(flag):
  from opendbc.car.toyota.values import ToyotaFlags
  return ui_state.CP is not None and ui_state.CP.brand == "toyota" and bool(ui_state.CP.flags & getattr(ToyotaFlags, flag))


def subaru_stop_allowed():
  from opendbc.car.subaru.values import SubaruFlags
  return (brand_offroad("subaru") and ui_state.CP is not None and ui_state.CP.brand == "subaru"
          and not ui_state.CP.flags & (SubaruFlags.GLOBAL_GEN2 | SubaruFlags.HYBRID))


def hyundai_tuning_allowed():
  from opendbc.car.hyundai.values import CAR, UNSUPPORTED_LONGITUDINAL_CAR
  if not brand_offroad("hyundai") or not ui_state.has_longitudinal_control:
    return False
  bundle = ui_state.params.get("CarPlatformBundle")
  if bundle:
    platform = CAR.__members__.get(bundle.get("platform", ""))
    return platform is not None and platform not in set().union(*UNSUPPORTED_LONGITUDINAL_CAR.values())
  return ui_state.CP is not None and ui_state.CP.alphaLongitudinalAvailable


def tesla_screen_allowed():
  from opendbc.sunnypilot.car.tesla.values import TeslaFlagsSP
  return brand_offroad("tesla") and ui_state.CP_SP is not None and bool(ui_state.CP_SP.flags & TeslaFlagsSP.HAS_VEHICLE_BUS)


class ToyotaToggle(SettingToggle):
  def __init__(self, title, key, allowed, description):
    self._title = title
    self._description = description
    super().__init__(title, key, allowed, description)

  def _save(self, checked):
    def apply():
      if not self._allowed():
        return
      if checked and self._key == "ToyotaEnforceStockLongitudinal":
        ui_state.params.put_bool("AlphaLongitudinalEnabled", False, block=True)
        ui_state.params.put_bool("ToyotaStopAndGoHack", False, block=True)
        ui_state.params.put_bool("ToyotaTSS2Smooth", False, block=True)
      ui_state.params.put_bool(self._key, checked, block=True)
      ui_state.params.put_bool("OnroadCycleRequested", True, block=True)

    if checked and self._allowed():
      gui_app.push_widget(BrandConfirmationPage(self._title, self._description, apply))
    elif not checked:
      apply()
    self.set_checked(param_on(self._key))


class BrandPage(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    def toyota_available():
      return (vehicle_brand() == "toyota" and ui_state.CP is not None and ui_state.CP.brand == "toyota"
              and not ui_state.engaged)

    def toyota_long():
      return (toyota_available() and ui_state.CP is not None and ui_state.CP.openpilotLongitudinalControl
              and not param_on("ToyotaEnforceStockLongitudinal"))

    self.children(lambda: vehicle_brand() == "hyundai",
                  SettingMultiChoice("custom longitudinal tuning", "HyundaiLongitudinalTuning",
                                     [("off", 0), ("dynamic", 1), ("predictive", 2)], hyundai_tuning_allowed,
                                     description="Choose default, dynamic or predictive Hyundai longitudinal tuning. " +
                                                 "Change while offroad with sunnypilot longitudinal control enabled."))
    self.children(lambda: vehicle_brand() == "subaru",
                  SettingToggle("stop and go (beta)", "SubaruStopAndGo", subaru_stop_allowed,
                                "Experimental auto-resume for supported Subaru Global platforms. Change while offroad."),
                  SettingToggle("stop and go manual parking brake (beta)", "SubaruStopAndGoManualParkingBrake", subaru_stop_allowed,
                                "For models with a manual handbrake. Keep disabled on vehicles with an electric parking brake."))
    self.children(lambda: vehicle_brand() == "tesla",
                  SettingToggle("cooperative steering (beta)", "TeslaCoopSteering", lambda: brand_offroad("tesla"),
                                "Allows limited driver steering input while engaged. Steering oscillations may occur below 48 km/h during turns. " +
                                "Disable if these occur. Works above 23 km/h."),
                  SettingMultiChoice("MADS screen activation", "TeslaMadsScreenButton",
                                     [("off", 0), ("3 fingers", 1), ("4 fingers", 2), ("5 fingers", 3)], tesla_screen_allowed,
                                     description="Use a multi-finger press on the infotainment screen to toggle MADS. " +
                                                 "Higher finger counts reduce accidental activation. Setting off resets MADS settings to default."))
    self.children(lambda: vehicle_brand() == "toyota",
                  ToyotaToggle("enforce factory longitudinal control", "ToyotaEnforceStockLongitudinal",
                               toyota_available,
                               "Use factory Toyota longitudinal control. Enabling disables alpha longitudinal, stop and go hack and TSS2 smooth. " +
                               "An onroad cycle is required."),
                  ToyotaToggle("stop and go hack (alpha)", "ToyotaStopAndGoHack", toyota_long,
                               "Allow supported Toyota and Lexus vehicles to auto-resume in stop and go traffic. Experimental. An onroad cycle is required."),
                  ToyotaToggle("enhanced blind spot monitoring (alpha)", "ToyotaEnhancedBsm",
                               lambda: toyota_available() and not toyota_flag("SECOC"),
                               "Read blind spot status directly from sensors on vehicles that do not report it. " +
                               "Works above 11 km/h. Experimental. An onroad cycle is required."),
                  ToyotaToggle("TSS2 smooth longitudinal (alpha)", "ToyotaTSS2Smooth",
                               lambda: toyota_long() and toyota_flag("TSS2"),
                               "Use a speed-dependent integral gain curve for smoother TSS2 longitudinal control. An onroad cycle is required."))

class VehicleLayoutMici(VehicleSettingsPage):
  def __init__(self):
    super().__init__()
    self._scroller.add_widgets([
      DriverSideToggle(),
      submenu("vehicle specific", BrandPage(), "Settings for the selected vehicle brand.",
              visible=lambda: vehicle_brand() in ("hyundai", "subaru", "tesla", "toyota")),
      submenu("steering", SteeringLayoutMici(), "Lateral control and steering settings.", gui_app.texture("icons_mici/wheel.png", 64, 64)),
      submenu("cruise", CruiseLayoutMici(), "Longitudinal control and cruise settings.",
              gui_app.texture("icons_mici/longitudinal/speed_dial.png", 75, 64)),
    ])
