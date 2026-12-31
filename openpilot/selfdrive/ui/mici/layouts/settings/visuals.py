"""Mici display and visual preferences backed by the existing sunnypilot settings."""
from openpilot.selfdrive.ui.mici.layouts.settings.vehicle import SettingChoice, SettingRange, SettingToggle
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller


def _enabled():
  return gui_app.sunnypilot_ui()


def _timer_label(seconds):
  return f"{seconds} s" if seconds < 60 else f"{seconds // 60} min"


class DisplayLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    brightness = [("auto", 0), ("auto (dark)", 1), ("screen off", 2)]
    brightness += [(f"{percent}%", percent // 5 + 2) for percent in range(5, 101, 5)]
    delays = [3, 5, 7, 10, 15, 30, *range(60, 601, 60)]
    delay = SettingChoice("onroad brightness delay", "OnroadScreenOffTimer",
                          [(_timer_label(v), v) for v in delays],
                          lambda: _enabled() and self._brightness_uses_delay(),
                          description="Time before the selected onroad brightness takes effect.")
    saver_duration = SettingRange("screen saver duration", "ScreenSaverTimeout", 60, 600, step=60,
                                 allowed=lambda: _enabled() and self._screen_saver_enabled(),
                                 suffix=lambda: " s")
    self._scroller.add_widgets([
      SettingChoice("onroad brightness", "OnroadScreenOffBrightness", brightness, _enabled,
                    description="Choose automatic brightness, screen off, or a fixed brightness while driving."),
      delay,
      SettingRange("interactivity timeout", "InteractivityTimeout", 0, 120, step=10, allowed=_enabled,
                   suffix=lambda: " s", description="Time before settings close when idle. Zero uses the default."),
      SettingToggle("screen saver", "ScreenSaverEnabled", _enabled,
                    "Show the screen saver when the device is offroad and idle."),
      saver_duration,
    ])

  @staticmethod
  def _brightness_uses_delay():
    from openpilot.selfdrive.ui.ui_state import ui_state
    return ui_state.params.get("OnroadScreenOffBrightness", return_default=True) not in (0, 1)

  @staticmethod
  def _screen_saver_enabled():
    from openpilot.selfdrive.ui.ui_state import ui_state
    return ui_state.params.get_bool("ScreenSaverEnabled")


class VisualsLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._scroller.add_widgets([
      SettingToggle("blind spot warnings", "BlindSpot", _enabled,
                    "Show blind spot indicators when supported by the vehicle."),
      SettingToggle("rainbow path", "RainbowMode", _enabled,
                    "Display a rainbow effect on the predicted driving path."),
    ])
