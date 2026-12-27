from types import SimpleNamespace
from unittest import TestCase
from unittest.mock import Mock, patch

from opendbc.sunnypilot.car.tesla.values import TeslaFlagsSP
from openpilot.selfdrive.ui.tests.test_vehicle_policy import make_state


class TestVehicleCycles(TestCase):
  def setUp(self):
    from openpilot.selfdrive.ui.mici.layouts.settings import vehicle
    from openpilot.selfdrive.ui.mici.widgets.button import BigToggle
    self.ui = vehicle
    self.state = make_state(brand="hyundai")
    self.state.is_metric = True
    self.state.CP.alphaLongitudinalAvailable = True
    self.model = SimpleNamespace(name="supported")
    self.state.CP_SP.neuralNetworkLateralControl = SimpleNamespace(model=self.model)
    self.values: dict[str, int] = {"Mads": True}
    self.state.params = Mock()
    self.state.params.get.side_effect = lambda key, **kw: self.values.get(key)
    self.state.params.put.side_effect = self.store
    self.state.params.put_bool.side_effect = self.store
    self.enterContext(patch.object(vehicle, "ui_state", self.state))
    self.enterContext(patch.object(vehicle.gui_app, "texture", return_value=Mock(width=64, height=64)))
    self.enterContext(patch.object(vehicle.gui_app, "font", return_value=Mock()))
    self.enterContext(patch.object(BigToggle, "_handle_mouse_release"))
    self.limited = self.enterContext(patch.object(vehicle.MadsSettingsLayout, "_mads_limited_settings", return_value=False))

  def store(self, key, value, *, block):
    assert block
    self.values[key] = value
    assert not (self.values.get("EnforceTorqueControl") and self.values.get("NeuralNetworkLateralControl"))

  def cycle(self, page, key, count):
    self.values[key] = 0
    widget = next(w for w in page._scroller._items if getattr(w, "_key", None) == key)
    assert isinstance(widget, self.ui.BigMultiToggle)
    widget._refresh()
    for value in [*range(1, count), 0]:
      widget._handle_mouse_release(Mock())
      assert self.values[key] == value
    return widget

  def test_brand_and_brake(self):
    brake = self.cycle(self.ui.MadsPage(), "MadsSteeringMode", 3)
    self.limited.return_value = True
    brake._select("pause")
    assert self.values["MadsSteeringMode"] == 0
    page = self.ui.BrandPage()
    tuning = self.cycle(page, "HyundaiLongitudinalTuning", 3)
    self.state.has_longitudinal_control = False
    tuning._select("dynamic")
    assert self.values["HyundaiLongitudinalTuning"] == 0
    self.state.CP.brand = "tesla"
    self.state.CP_SP.flags = TeslaFlagsSP.HAS_VEHICLE_BUS
    screen = self.cycle(page, "TeslaMadsScreenButton", 4)
    self.state.CP_SP.flags = 0
    screen._select("3 fingers")
    assert self.values["TeslaMadsScreenButton"] == 0

  def test_speed_limits(self):
    page = self.ui.SpeedLimitPage()
    self.cycle(page, "SpeedLimitPolicy", 5)
    mode = self.cycle(page, "SpeedLimitMode", 4)
    self.state.has_longitudinal_control = False
    mode._select("assist")
    assert self.values["SpeedLimitMode"] == 0
    self.cycle(page, "SpeedLimitMode", 3)
    self.state.has_icbm = True
    self.cycle(page, "SpeedLimitMode", 4)

  def test_controller_and_remote_refresh(self):
    page = self.ui.LateralPage()
    button = page._controller
    for label in ("Torque", "Neural Network", "Default"):
      button._handle_mouse_release(Mock())
      assert button.get_value() == label
      assert self.ui.torque_selected() == (label == "Torque")
      assert bool(self.values.get("NeuralNetworkLateralControl")) == (label == "Neural Network")
    self.values["NeuralNetworkLateralControl"] = True
    self.model.name = ""
    page._refresh_controller()
    assert button.get_value() == "Neural Network"
    button._handle_mouse_release(Mock())
    assert button.get_value() == "Default"
    assert not self.values["NeuralNetworkLateralControl"]

  def test_controller_interlocks(self):
    page = self.ui.LateralPage()
    for model, jerk in (("", False), ("MOCK", False), ("supported", True)):
      self.model.name = model
      self.values["LateralJerkTorqueController"] = jerk
      page._refresh_controller()
      page._controller._handle_mouse_release(Mock())
      assert self.ui.torque_selected()
      page._select_controller("Neural Network")
      assert self.ui.torque_selected()
      page._controller._handle_mouse_release(Mock())
      assert page._controller.get_value() == "Default"
    self.state.is_offroad = lambda: False
    page._select_controller("Torque")
    assert not self.values["EnforceTorqueControl"]
    self.state.is_offroad = lambda: True
    self.state.CP = make_state(torque=False).CP
    page._select_controller("Torque")
    assert not self.values["EnforceTorqueControl"]
