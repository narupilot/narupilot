"""Server-side checks for the settings actually exposed by SunnyLink."""
import json
from pathlib import Path
import unittest

from openpilot.sunnypilot.sunnylink.settings_access import setting_definitions, setting_allowed


class FakeParams:
  def __init__(self, **values):
    self.values = values

  def get(self, key, return_default=False):
    return self.values.get(key)


class TestSettingsAccess(unittest.TestCase):
  @classmethod
  def setUpClass(cls):
    path = Path(__file__).resolve().parents[1] / "settings_ui.json"
    cls.definitions = setting_definitions(json.loads(path.read_text()))

  def setUp(self):
    self.params = FakeParams(IsOffroad=True, IsEngaged=False, LagdToggle=False, ShowAdvancedControls=True,
                             NeuralNetworkLateralControl=False, EnforceTorqueControl=False,
                             LateralJerkTorqueController=False)
    self.caps = {"brand": "hyundai", "torque_allowed": True, "hyundai_steering_angle_source_available": True,
                     "narupilot_mirror_available": True, "jetlink_available": True}

  def allowed(self, key, value):
    return setting_allowed(self.definitions.get(key, ({}, [])), value, self.params, self.caps)

  def test_private_and_nonremote_keys(self):
    for key in ("LiveParametersMdpsV1", "NarupilotMdpsRoute", "Jetlink_BigModel", "Jetlink_ModelCache",
                "GithubSshKeys", "ModelManager_DownloadRef"):
      self.assertNotIn(key, self.definitions)

  def test_source_and_transport_require_offroad_and_capability(self):
    for key, good, cap in (("NarupilotSteeringAngleSource", b"MDPS", "hyundai_steering_angle_source_available"),
                           ("JetlinkLink", b"2", "jetlink_available"),
                           ("NarupilotMirrorEnabled", b"1", "narupilot_mirror_available")):
      with self.subTest(key=key):
        self.assertTrue(self.allowed(key, good))
        self.params.values["IsOffroad"] = False
        self.assertFalse(self.allowed(key, good))
        self.params.values["IsOffroad"] = True
        self.params.values["IsEngaged"] = True
        self.assertFalse(self.allowed(key, good))
        self.params.values["IsEngaged"] = False
        self.caps[cap] = False
        self.assertFalse(self.allowed(key, good))
        self.caps[cap] = True
        self.assertFalse(self.allowed(key, b"999"))

  def test_speed_mode_can_be_changed_from_off(self):
    self.params.values["SpeedLimitMode"] = 0
    self.assertTrue(self.allowed("SpeedLimitMode", b"2"))
    self.assertFalse(self.allowed("SpeedLimitMode", b"3"))

  def test_phone_charging_requires_ios(self):
    for mode in (0, 1, 2):
      self.params.values["JetlinkLink"] = mode
      self.assertEqual(self.allowed("JetlinkChargePhone", b"1"), mode == 2)
    self.params.values["IsEngaged"] = True
    self.assertFalse(self.allowed("JetlinkChargePhone", b"1"))

  def test_delay_bounds_and_dependencies(self):
    self.assertTrue(self.allowed("LagdToggleDelay", b"0.25"))
    for value in (b"nan", b"inf", b"-1", b"0.51", b"0.055"):
      self.assertFalse(self.allowed("LagdToggleDelay", value))
    self.params.values["LagdToggle"] = True
    self.assertFalse(self.allowed("LagdToggleDelay", b"0.25"))
    self.params.values["LagdToggle"] = False
    self.params.values["ShowAdvancedControls"] = False
    self.assertFalse(self.allowed("LagdToggleDelay", b"0.25"))

  def test_lateral_mutual_exclusion(self):
    # The models panel is not remotely configurable, so NNLC cannot be enabled here.
    self.assertFalse(self.allowed("NeuralNetworkLateralControl", b"1"))
    self.assertTrue(self.allowed("EnforceTorqueControl", b"1"))
    self.params.values["NeuralNetworkLateralControl"] = True
    self.assertFalse(self.allowed("EnforceTorqueControl", b"1"))
    self.assertFalse(self.allowed("LateralJerkTorqueController", b"1"))
    self.params.values["NeuralNetworkLateralControl"] = False
    self.assertFalse(self.allowed("LateralJerkTorqueController", b"1"))
    self.params.values["EnforceTorqueControl"] = True
    self.assertTrue(self.allowed("LateralJerkTorqueController", b"1"))

  def test_option_rules_and_attestation(self):
    schema = {"panels": [
      {"remote_configurable": False, "items": [{"key": "local", "widget": "toggle"}]},
      {"remote_configurable": True, "sections": [
        {"attestation_required": True, "items": [{"key": "test", "widget": "toggle"}]},
        {"enablement": [{"type": "offroad_only"}], "items": [
          {"key": "choice", "widget": "multiple_button", "options": [
            {"value": 0}, {"value": 1, "enablement": [{"type": "capability", "field": "torque_allowed", "equals": True}]}
          ]}
        ]}
      ]}
    ]}
    definitions = setting_definitions(schema)
    self.assertNotIn("local", definitions)
    self.assertNotIn("test", definitions)
    self.assertTrue(setting_allowed(definitions["choice"], b"1", self.params, self.caps))
    self.caps["torque_allowed"] = False
    self.assertFalse(setting_allowed(definitions["choice"], b"1", self.params, self.caps))
    self.assertFalse(setting_allowed(definitions["choice"], b"2", self.params, self.caps))

  def test_unknown_state_fails_closed(self):
    self.params.values.pop("IsEngaged")
    self.assertFalse(self.allowed("JetlinkLink", b"1"))
    self.params.values["IsEngaged"] = False
    self.caps.pop("jetlink_available")
    self.assertFalse(self.allowed("JetlinkLink", b"1"))


if __name__ == "__main__":
  unittest.main()
