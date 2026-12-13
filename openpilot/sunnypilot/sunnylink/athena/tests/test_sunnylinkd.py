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

    self.original_save = sunnylinkd.save_param_from_base64_encoded_string

    def mock_save_param(key, value, compression=False):
      self.saved_params.append((key, value, compression))

    sunnylinkd.save_param_from_base64_encoded_string = mock_save_param  # ty: ignore[invalid-assignment]

  def teardown_method(self):
    sunnylinkd.save_param_from_base64_encoded_string = self.original_save  # ty: ignore[invalid-assignment]

  def test_saveParams_blocked(self):
    blocked_params = {
      "GithubUsername": "attacker",
      "GithubSshKeys": "ssh-rsa attacker_key",
    }

    sunnylinkd.saveParams(blocked_params)

    assert len(self.saved_params) == 0

  def test_saveParams_allowed(self):
    allowed_params = {
      "SpeedLimitOffset": "5",
      "MyCustomParam": "123"
    }

    sunnylinkd.saveParams(allowed_params)

    # verify content
    assert len(self.saved_params) == 2
    keys_saved = [p[0] for p in self.saved_params]
    assert "SpeedLimitOffset" in keys_saved
    assert "MyCustomParam" in keys_saved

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
      mock_params.get.side_effect = lambda name, offroad=offroad: offroad if name == "IsOffroad" else 0
      mock_params.get_bool.return_value = engaged
      payload = base64.b64encode(gzip.compress(raw) if compressed else raw).decode()
      with (patch.object(sunnylinkd, "params", mock_params),
            patch.object(sunnylinkd, "generate_capabilities", return_value={"hyundai_steering_angle_source_available": available})):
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
      "SpeedLimitOffset": "10"
    }

    sunnylinkd.saveParams(mixed_params)

    # should save allowed one
    assert len(self.saved_params) == 1
    assert self.saved_params[0][0] == "SpeedLimitOffset"
    assert self.saved_params[0][1] == "10"

  def test_toggleLogUpload_survives_session_process(self):
    sunnylinkd.DISALLOW_LOG_UPLOAD.clear()
    session = sunnylinkd.fork(sunnylinkd.toggleLogUpload, False)
    session.join()
    assert sunnylinkd.DISALLOW_LOG_UPLOAD.is_set()
    sunnylinkd.DISALLOW_LOG_UPLOAD.clear()
