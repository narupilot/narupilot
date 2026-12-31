"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import gzip
from unittest.mock import MagicMock, patch

from openpilot.sunnypilot.sunnylink.athena import sunnylinkd
from openpilot.common.test import OpenpilotTestCase


class TestSunnylinkdMethods(OpenpilotTestCase):
  def setup_method(self):
    self.saved_params = []
    self.capabilities_patch = patch.object(sunnylinkd, "generate_capabilities", return_value={
      "hyundai_steering_angle_source_available": True, "narupilot_mirror_available": True,
      "jetlink_available": True, "brand": "hyundai", "torque_allowed": True,
    })
    self.capabilities_patch.start()

    self.original_save = sunnylinkd.save_param_from_base64_encoded_string

    def mock_save_param(key, value, compression=False):
      self.saved_params.append((key, value, compression))

    sunnylinkd.save_param_from_base64_encoded_string = mock_save_param  # ty: ignore[invalid-assignment]

  def teardown_method(self):
    sunnylinkd.save_param_from_base64_encoded_string = self.original_save  # ty: ignore[invalid-assignment]
    self.capabilities_patch.stop()

  def test_saveParams_blocked(self):
    blocked_params = {
      "GithubUsername": "attacker",
      "GithubSshKeys": "ssh-rsa attacker_key",
    }

    sunnylinkd.saveParams(blocked_params)

    assert len(self.saved_params) == 0

  def test_saveParams_allowed(self):
    allowed_params = {
      "QuietMode": "MQ==",
      "IsMetric": "MQ==",
      "MyCustomParam": "MTIz"
    }

    sunnylinkd.saveParams(allowed_params)

    # verify content
    assert len(self.saved_params) == 2
    keys_saved = [p[0] for p in self.saved_params]
    assert "QuietMode" in keys_saved
    assert "IsMetric" in keys_saved

  def test_steering_angle_source_remote(self):
    key = "NarupilotSteeringAngleSource"
    for offroad, engaged, available, raw, compressed, expected in (
      (True, False, True, b"MDPS", False, True),
      (True, False, True, b"SAS", True, True),
      (False, False, True, b"MDPS", False, False),
      (None, False, True, b"MDPS", False, False),
      (True, True, True, b"MDPS", False, False),
      (True, False, True, b"invalid", False, False),
      (True, False, False, b"MDPS", False, False),
    ):
      mock_params = MagicMock()
      mock_params.get.side_effect = lambda name, offroad=offroad, engaged=engaged, **_: {"IsOffroad": offroad, "IsEngaged": engaged}.get(name)
      mock_params.get_bool.return_value = engaged
      payload = base64.b64encode(gzip.compress(raw) if compressed else raw).decode()
      with (patch.object(sunnylinkd, "params", mock_params),
            patch.object(sunnylinkd, "generate_capabilities", return_value={"hyundai_steering_angle_source_available": available, "brand": "hyundai"})):
        sunnylinkd.saveParams({key: payload}, compression=compressed)
      writes = [call for call in mock_params.put.call_args_list if call.args[0] == key]
      if expected:
        assert len(writes) == 1
        assert writes[0].args == (key, raw.decode())
        assert writes[0].kwargs == {"block": True}
      else:
        assert not writes
    assert not self.saved_params

  def test_manager_state_not_remotely_writable(self):
    sunnylinkd.saveParams({"IsOffroad": "MQ==", "IsEngaged": "MA==", "NarupilotMdpsRoute": "MQ=="})
    assert not self.saved_params

  def test_saveParams_mixed(self):
    mixed_params = {
      "GithubUsername": "attacker",
      "QuietMode": "MQ=="
    }

    sunnylinkd.saveParams(mixed_params)

    # should save allowed one
    assert len(self.saved_params) == 1
    assert self.saved_params[0][0] == "QuietMode"
    assert self.saved_params[0][1] == "MQ=="

  def test_cruise_picker_uses_display_units_and_integer_kph(self):
    device = sunnylinkd.Params()
    with patch.object(sunnylinkd, "params", device):
      for metric, first, last, count in ((True, 40, 145, 22), (False, 40, 145, 14)):
        device.put_bool("IsMetric", metric, block=True)
        options = sunnylinkd.setting_definitions(sunnylinkd.device_schema())["InitialCruiseSpeedKph"][0]["options"]
        assert len(options) == count
        assert options[0]["value"] == first
        assert options[-1]["value"] == last
        assert options[1]["value"] == (45 if metric else 48)
        assert options[1]["label"] == ("45 km/h" if metric else "30 mph")

  def test_real_settings_roundtrip(self):
    import json
    device = sunnylinkd.Params()
    with patch.object(sunnylinkd, "params", device):
      device.put_bool("IsOffroad", True, block=True)
      device.put_bool("IsEngaged", False, block=True)
      device.put_bool("ShowAdvancedControls", True, block=True)
      device.put_bool("AlwaysOnDMLock", True, block=True)
      device.put_bool("AlwaysOnDM", True, block=True)
      settings = {"LagdToggle": "False", "LagdToggleDelay": "0.25", "JetlinkLink": "2", "NarupilotSteeringAngleSource": "MDPS"}
      sunnylinkd.saveParams({k: base64.b64encode(gzip.compress(v.encode())).decode() for k, v in settings.items()}, compression=True)
      assert device.get("LagdToggle") is False
      assert abs(device.get("LagdToggleDelay") - 0.25) < 1e-6
      reply = sunnylinkd.getParams(list(settings))
      assert isinstance(reply, dict)
      assert {k: base64.b64decode(reply[k]).decode() for k in settings} == settings
      metadata = json.loads(gzip.decompress(base64.b64decode(sunnylinkd.getParamsMetadata())))
      assert metadata["capabilities"]["jetlink_available"]
      assert set(settings) <= sunnylinkd.writable_settings()
      sunnylinkd.saveParams({"JetlinkChargePhone": "MQ=="})
      assert device.get_bool("JetlinkChargePhone")
      device.put("JetlinkLink", 1, block=True)
      sunnylinkd.saveParams({"JetlinkChargePhone": "MA=="})
      assert device.get_bool("JetlinkChargePhone")
      device.put("JetlinkLink", 2, block=True)
      version = device.get("ParamsVersion")
      assert version is not None and version >= 2
      device.put_bool("IsOffroad", False, block=True)
      sunnylinkd.saveParams({"AlwaysOnDM": "MA==", "JetlinkLink": "MQ==", "LagdToggleDelay": "MC41MQ=="})
      assert device.get_bool("AlwaysOnDM")
      assert device.get("JetlinkLink") == 2
      assert device.get("ParamsVersion") == version

  def test_jetlink_mode_is_validated_on_device(self):
    for offroad, engaged, available, raw, expected in (
      (True, False, True, b"0", True), (True, False, True, b"1", True),
      (True, False, True, b"2", True), (True, False, True, b"3", False),
      (True, False, True, b"01", False), (False, False, True, b"1", False),
      (None, False, True, b"1", False), (True, True, True, b"1", False),
      (True, False, False, b"1", False),
    ):
      device = MagicMock()
      device.get.side_effect = lambda name, offroad=offroad, engaged=engaged, **_: {"IsOffroad": offroad, "IsEngaged": engaged}.get(name)
      device.get_bool.return_value = engaged
      with (patch.object(sunnylinkd, "params", device),
            patch.object(sunnylinkd, "generate_capabilities", return_value={"jetlink_available": available})):
        sunnylinkd.saveParams({"JetlinkLink": base64.b64encode(gzip.compress(raw)).decode()}, compression=True)
      writes = [c for c in device.put.call_args_list if c.args[0] == "JetlinkLink"]
      assert bool(writes) == expected
      if expected:
        assert writes[0].args == ("JetlinkLink", int(raw))
        assert writes[0].kwargs == {"block": True}

  def test_mirror_virtual_setting(self):
    for raw, available, expected in ((b"1", True, True), (b"0", True, True),
                                     (b"2", True, False), (b"1", False, False)):
      device = MagicMock()
      device.get.side_effect = lambda name, **_: {"IsOffroad": True, "IsEngaged": False}.get(name)
      device.get_bool.return_value = False
      with (patch.object(sunnylinkd, "params", device),
            patch.object(sunnylinkd.mirror_sunnylink, "available", return_value=available),
            patch.object(sunnylinkd.mirror_sunnylink, "set_enabled") as setter):
        sunnylinkd.saveParams({"NarupilotMirrorEnabled": base64.b64encode(raw).decode()})
      assert setter.called == expected
      if expected:
        setter.assert_called_once_with(raw == b"1")

  def test_mirror_is_read_through_service(self):
    device = MagicMock()
    device.all_keys.return_value = [b"Jetlink_BigModel", b"GithubSshKeys"]
    with (patch.object(sunnylinkd, "Params", return_value=device),
          patch.object(sunnylinkd.mirror_sunnylink, "available", return_value=True),
          patch.object(sunnylinkd.mirror_sunnylink, "read_enabled", return_value=False)):
      assert sunnylinkd.getParamsAllKeys() == ["NarupilotMirrorEnabled"]
      result = sunnylinkd.getParams(["NarupilotMirrorEnabled", "Jetlink_BigModel", "GithubSshKeys"])
      assert result["NarupilotMirrorEnabled"] == "MA=="
      assert "Jetlink_BigModel" not in result and "GithubSshKeys" not in result

  def test_delay_values_are_validated(self):
    device = MagicMock()
    device.get.side_effect = lambda name, **_: {"LagdToggle": False, "ShowAdvancedControls": True}.get(name)
    with patch.object(sunnylinkd, "params", device):
      for raw in (b"nan", b"inf", b"-1", b"0.51", b"invalid"):
        sunnylinkd.saveParams({"LagdToggleDelay": base64.b64encode(raw).decode()})
      assert not any(c.args[0] == "LagdToggleDelay" for c in device.put.call_args_list)
      sunnylinkd.saveParams({"LagdToggleDelay": base64.b64encode(b"0.25").decode()})
      assert any(c.args == ("LagdToggleDelay", 0.25) for c in device.put.call_args_list)

  def test_private_keys_are_not_readable_or_writable(self):
    private = {"NarupilotMdpsRoute", "LiveParametersMdpsV1", "LagdValueCache", "Jetlink_BigModel",
               "Jetlink_ModelCache", "GithubSshKeys", "SunnylinkDongleId", "IsNarupilotStable"}
    assert not (private & sunnylinkd.readable_settings())
    assert not (private & sunnylinkd.writable_settings())
    sunnylinkd.saveParams(dict.fromkeys(private, "MQ=="))
    assert not self.saved_params

  def test_recording_cannot_be_enabled_remotely(self):
    for key in ("RecordFront", "RecordAudio"):
      device = MagicMock()
      device.get.return_value = True
      device.get_bool.return_value = False
      with patch.object(sunnylinkd, "params", device):
        sunnylinkd.saveParams({key: "MQ=="})
      assert not device.put_bool.called

  def test_recording_lock_and_engagement(self):
    for engaged, locked in ((True, False), (False, True)):
      device = MagicMock()
      device.get.return_value = True
      device.get_bool.side_effect = lambda key, engaged=engaged, locked=locked: {"IsEngaged": engaged, "RecordFrontLock": locked}.get(key, False)
      with patch.object(sunnylinkd, "params", device):
        sunnylinkd.saveParams({"RecordFront": "MA=="})
      device.put_bool.assert_not_called()

  def test_saveParams_refuses_local_and_bluetooth_params(self):
    sunnylinkd.saveParams({
      "SunnylinkLocalBleGrants": "e30=",
      "SunnylinkLocalConnectPhoneRequest": "e30=",
      "AthenadUploadQueue": "W10=",
      "BluetoothAllowed": "MQ==",
      "BluetoothEnabled": "MQ==",
      "SpeedLimitOffset": "5",
      "IsMetric": "MQ==",
    })

    assert [p[0] for p in self.saved_params] == ["IsMetric"]

  def test_local_params_are_hidden(self, mocker):
    params = mocker.patch.object(sunnylinkd, "Params").return_value
    params.all_keys.return_value = [b"IsMetric", b"SunnylinkLocalBleGrants", b"SunnylinkLocalConnectPhoneWindow"]
    mocker.patch.object(sunnylinkd, "get_param_as_byte", return_value=b"1")

    assert sunnylinkd.getParamsAllKeys() == ["IsMetric"]
    response = sunnylinkd.getParams(["IsMetric", "SunnylinkLocalBleGrants", "SunnylinkLocalConnectPhoneWindow"])
    assert set(response) == {"IsMetric", "params"}
    assert "SunnylinkLocal" not in response["params"]

  def test_mirror_optional_and_bounded_decoding(self):
    device = MagicMock()
    device.all_keys.return_value = []
    with (patch.object(sunnylinkd, "Params", return_value=device),
          patch.object(sunnylinkd, "mirror_sunnylink", None)):
      assert "NarupilotMirrorEnabled" not in sunnylinkd.getParamsAllKeys()
      sunnylinkd.saveParams({"NarupilotMirrorEnabled": "MQ=="})
    with self.assertRaises(ValueError):
      sunnylinkd.decode_setting(base64.b64encode(gzip.compress(b"x" * 5000)).decode(), True)

  def test_toggleLogUpload_survives_session_process(self):
    sunnylinkd.DISALLOW_LOG_UPLOAD.clear()
    session = sunnylinkd.fork(sunnylinkd.toggleLogUpload, False)
    session.join()
    assert sunnylinkd.DISALLOW_LOG_UPLOAD.is_set()
    sunnylinkd.DISALLOW_LOG_UPLOAD.clear()
