"""Mici frontend for sunnypilot's existing offline map manager."""
import platform
from concurrent.futures import ThreadPoolExecutor
from functools import partial

import requests

from openpilot.common.params import Params
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationDialog
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller

_LOOKUP = ThreadPoolExecutor(max_workers=1)


def regions(states: bool) -> list[tuple[str, str]]:
  filename = "us_states_bounding_boxes.json" if states else "nation_bounding_boxes.json"
  try:
    response = requests.get("https://raw.githubusercontent.com/pfeiferj/openpilot-mapd/main/" + filename, timeout=10)
    response.raise_for_status()
    data = response.json()
    if not isinstance(data, dict):
      return []
    choices = [(k, v["full_name"]) for k, v in data.items() if isinstance(k, str) and k.isascii() and k.isalpha()
               and isinstance(v, dict) and isinstance(v.get("full_name"), str) and v["full_name"]]
    if not choices:
      return []
    return ([("All", "all states (~6 GB)")] if states else []) + sorted(choices, key=lambda pair: pair[1])
  except (requests.RequestException, ValueError):
    return []


def editable(memory):
  return (ui_state.is_offroad() and not ui_state.engaged and not memory.get("OSMDownloadLocations")
          and not ui_state.params.get_bool("OsmDbUpdatesCheck") and not ui_state.params.get_bool("Mapd_ClearCache"))


class RegionPicker(NavScroller):
  def __init__(self, maps, country=None):
    super().__init__()
    self.maps = maps
    self.country = country
    self.pending = _LOOKUP.submit(regions, country is not None)
    self.status = BigButton("loading regions", "")
    self.status.set_enabled(False)
    self._scroller.add_widget(self.status)

  def _select(self, code, label):
    if not editable(self.maps.memory):
      return
    if self.country is not None:
      self.dismiss(lambda: self.maps.confirm(self.country, (code, label)))
    elif code == "US":
      self.dismiss(lambda: gui_app.push_widget(RegionPicker(self.maps, (code, label))))
    else:
      self.dismiss(lambda: self.maps.confirm((code, label)))

  def _update_state(self):
    super()._update_state()
    if self.pending is None or not self.pending.done():
      return
    choices = self.pending.result()
    self.pending = None
    if not choices:
      self.status.set_text("regions unavailable")
      return
    self.status.set_visible(False)
    current = ui_state.params.get("OsmStateName" if self.country else "OsmLocationName")
    for code, label in choices:
      button = BigButton(label, "selected" if code == current else "", scroll=True)
      button.set_enabled(lambda: editable(self.maps.memory))
      button.set_click_callback(partial(self._select, code, label))
      self._scroller.add_widget(button)


class OfflineMaps(NavScroller):
  def __init__(self):
    super().__init__()
    self.memory = ui_state.params if platform.system() == "Darwin" else Params("/dev/shm/params")
    self.country = BigButton("country", "", description="Choose an offline map. For the United States, select a state next.")
    self.country.set_click_callback(lambda: gui_app.push_widget(RegionPicker(self)))
    self.state = BigButton("state", "")
    self.state.set_visible(lambda: ui_state.params.get("OsmLocationName") == "US")
    self.state.set_click_callback(lambda: gui_app.push_widget(RegionPicker(self, ("US", ui_state.params.get("OsmLocationTitle") or "US"))))
    self.update = BigButton("update maps", "", description="Download the selected offline map. This can take a while.")
    self.update.set_click_callback(self.confirm)
    self.update.set_visible(lambda: bool(ui_state.params.get("OsmLocationName")))
    delete = BigButton("delete maps", "", description="Remove all downloaded offline maps and reset the region.")
    delete.set_click_callback(lambda: self.confirm(delete=True))
    for button in (self.country, self.state, self.update, delete):
      button.set_enabled(lambda: editable(self.memory))
      self._scroller.add_widget(button)

  def save(self, country=None, state=None, delete=False):
    if not editable(self.memory):
      return
    params = ui_state.params
    if delete:
      params.put_bool("Mapd_ClearCache", True, block=True)
      return
    if country:
      if (country[0] == "US") != bool(state):
        return
      for key, selection in (("OsmLocation", country), ("OsmState", state)):
        for suffix, index in (("Name", 0), ("Title", 1)):
          if selection:
            params.put(key + suffix, selection[index], block=True)
          else:
            params.remove(key + suffix)
      params.put_bool("OsmLocal", True, block=True)
    if params.get("OsmLocationName"):
      params.put_bool("OsmDbUpdatesCheck", True, block=True)

  def confirm(self, country=None, state=None, delete=False):
    if not editable(self.memory):
      return
    label = (state or country or ("", ui_state.params.get("OsmStateTitle") or ui_state.params.get("OsmLocationTitle")))[1]
    title = "delete all maps?" if delete else f"download map?\n{label}"
    icon = gui_app.texture("icons_mici/settings/device/update.png", 64, 64)
    gui_app.push_widget(BigConfirmationDialog(title, icon, partial(self.save, country, state, delete), red=delete))

  def _update_state(self):
    super()._update_state()
    progress = ui_state.params.get("OSMDownloadProgress") or {}
    total = progress.get("total_files", 0)
    status = "downloading" if self.memory.get("OSMDownloadLocations") else ""
    if status and total:
      status = f"{progress.get('downloaded_files', 0)} / {total}"
    for button, value in ((self.country, ui_state.params.get("OsmLocationTitle") or "select"),
                          (self.state, ui_state.params.get("OsmStateTitle") or "select"), (self.update, status)):
      if button.get_value() != value:
        button.set_value(value)
