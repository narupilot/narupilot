import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.sunnypilot.mici.layouts import maps


class TestOfflineMaps(unittest.TestCase):
  def test_region_and_final_write_guard(self):
    memory = Mock()
    memory.get.return_value = None
    page = Mock(memory=memory)
    params = Mock()
    params.get_bool.return_value = False
    state = SimpleNamespace(params=params, is_offroad=lambda: True, engaged=False)
    with patch.object(maps, "ui_state", state):
      maps.OfflineMaps.save(page, ("US", "United States"))
      params.put.assert_not_called()
      maps.OfflineMaps.save(page, ("US", "United States"), ("CA", "California"))
      params.put.assert_any_call("OsmStateName", "CA", block=True)
      params.put_bool.assert_called_with("OsmDbUpdatesCheck", True, block=True)
      maps.OfflineMaps.save(page, ("KR", "Korea"))
      params.remove.assert_any_call("OsmStateName")
      params.remove.assert_any_call("OsmStateTitle")
      params.reset_mock()
      state.engaged = True
      maps.OfflineMaps.save(page, delete=True)
      state.engaged = False
      memory.get.return_value = {"nations": ["KR"]}
      maps.OfflineMaps.save(page, ("US", "United States"), ("All", "All"))
      params.put.assert_not_called()
      params.put_bool.assert_not_called()

  def test_region_list_is_validated(self):
    with patch.object(maps.requests, "get") as get:
      get.return_value.json.return_value = {"CA": {"full_name": "California"}, "../": {"full_name": "invalid"}, "XX": {}}
      self.assertEqual(maps.regions(False), [("CA", "California")])
      self.assertEqual(maps.regions(True)[0][0], "All")
      get.side_effect = maps.requests.Timeout()
      self.assertEqual(maps.regions(False), [])
