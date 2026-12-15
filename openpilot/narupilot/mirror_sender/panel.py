"""Local mirroring settings for comma four."""

from __future__ import annotations

from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationDialog, BigInputDialog
from openpilot.system.ui.lib.application import gui_app

from openpilot.third_party.naru_mirror.zoompilot.mici_control import MiciControlClient

from .capture import protect_frame


class MirrorStatusButton(BigButton):
  def __init__(self, title: str):
    super().__init__(title, "--")
    self._sub_label.set_font_size(27)


class MirrorLayout(NavScroller):
  """Manage mirroring and viewer permissions on the device."""

  def __init__(self):
    super().__init__()
    self._client: MiciControlClient | None = None
    self._selected_device: str | None = None
    self._media_button = BigButton("mirroring", "Unavailable")
    self._media_button.set_click_callback(self._request_toggle)
    self._driver = BigButton("cabin cam", "Off", description="Share live cabin video with viewers who have cabin access.")
    self._driver.set_click_callback(self._request_driver_toggle)
    self._connection = BigButton("sender", "--")
    self._network = MirrorStatusButton("network")
    self._viewers = BigButton("viewers", "--")
    self._performance = MirrorStatusButton("FPS P/S")
    self._pairing_gen5w = BigButton("Gen5W", "Create PIN")
    self._pairing_gen5w.set_click_callback(lambda: self._request_pairing("gen5w"))
    self._pairing_browser = BigButton("web PIN", "Create PIN")
    self._pairing_browser.set_click_callback(lambda: self._request_pairing("browser"))
    self._devices = BigButton("devices", "0")
    self._devices.set_click_callback(self._select_device)
    self._device_label = BigButton("name", "Select device")
    self._device_label.set_click_callback(self._rename_selected)
    self._permission = BigButton("access", "Select device")
    self._permission.set_click_callback(self._toggle_scope)
    self._revoke = BigButton("revoke", "Select device")
    self._revoke.set_click_callback(self._revoke_selected)
    self._revoke.set_enabled(False)
    self._scroller.add_widgets([self._media_button, self._driver, self._connection, self._network,
                                self._viewers, self._performance, self._pairing_gen5w,
                                self._pairing_browser,
                                self._devices, self._device_label, self._permission, self._revoke])

  def _open_client(self):
    try:
      self._client = MiciControlClient()
    except Exception:
      self._client = None

  def _request_toggle(self):
    if self._client is None or self._client.busy:
      return
    state = self._client.state
    if not state or state.get("ok") is not True or state.get("service_ready") is not True:
      return
    target = not bool(state.get("enabled"))
    # The button never mutates its displayed state; only a later Sender response does.
    self._client.set_enabled(target)

  def _request_driver_toggle(self):
    client = self._client
    if client is None or client.busy:
      return
    state = client.state or {}
    if state.get("driver_enabled") is True:
      client.set_driver_enabled(False)
    elif state.get("enabled") is True and self._lan_listener_ready(state):
      def confirm() -> None:
        client.set_driver_enabled(True)

      icon = gui_app.texture("icons_mici/setup/green_info.png", 64, 64)
      gui_app.push_widget(BigConfirmationDialog(
        "Share cabin\nvideo?",
        icon,
        confirm_callback=confirm,
      ))

  def _request_pairing(self, target):
    if self._client is not None and not self._client.busy:
      state = self._client.state or {}
      if state.get("pairing_active") and state.get("pairing_target") == target:
        self._client.revoke_pairing()
      elif self._lan_listener_ready(state):
        self._client.issue_pairing(target)

  @staticmethod
  def _lan_listener_ready(state):
    return bool(state.get("interface")) and bool(state.get("bind_address"))

  @staticmethod
  def _feed_ingress_value(fps, age_ms):
    if age_ms is None:
      return "--"
    if age_ms > 2000:
      return "-"
    if fps is None:
      return "..."
    return f"{fps:.0f}"

  def _select_device(self):
    state = self._client.state if self._client is not None else None
    devices = state.get("devices", []) if state else []
    if not devices:
      self._selected_device = None
      return
    ids = [item["id"] for item in devices]
    try:
      index = ids.index(self._selected_device) + 1
    except ValueError:
      index = 0
    self._selected_device = ids[index % len(ids)]

  def _revoke_selected(self):
    if self._client is not None and self._selected_device is not None and not self._client.busy:
      self._client.revoke_device(self._selected_device)

  def _selected_record(self):
    state = self._client.state if self._client is not None else None
    if not state:
      return None
    return next((device for device in state.get("devices", [])
                 if device.get("id") == self._selected_device), None)

  def _save_label(self, device_id, label):
    client = self._client
    if client is not None:
      client.set_device_label(device_id, label)

  def _save_scope(self, device_id, expected_scope, expected_revision, new_scope):
    client = self._client
    if client is not None:
      client.set_device_scope(device_id, expected_scope, expected_revision, new_scope)

  def _rename_selected(self):
    device = self._selected_record()
    if device is None or self._client is None or self._client.busy:
      return
    device_id = device["id"]
    try:
      dialog = BigInputDialog(
        "1-24 letters, digits, spaces, . _ -",
        default_text=device["label"],
        text_validator=lambda value: (1 <= len(value) <= 24 and value.isascii()
                                      and value.strip() == value
                                      and all(char.isalnum() or char in " ._-" for char in value)),
        confirm_callback=lambda value: self._save_label(device_id, value),
      )
      gui_app.push_widget(dialog)
    except Exception:
      # A missing optional dialog must not disturb the stock Settings UI.
      return

  def _toggle_scope(self):
    device = self._selected_record()
    if device is None:
      return
    scope = {"ui": "road", "road": "driver", "driver": "ui"}[device["scope"]]
    device_id, revision = device["id"], device["policy_revision"]
    if scope == "ui":
      self._save_scope(device_id, device["scope"], revision, scope)
      return

    icon = gui_app.texture("icons_mici/setup/green_info.png", 64, 64)
    permission = "Road cams" if scope == "road" else "Cabin cam"
    gui_app.push_widget(BigConfirmationDialog(
      f"{permission}\nfor {device['label']}?",
      icon,
      confirm_callback=lambda: self._save_scope(device_id, device["scope"], revision, scope),
    ))

  def _render(self, rect):
    # Pairing PIN and local consent controls stay on the physical display.
    protect_frame()
    super()._render(rect)

  def _update_state(self):
    super()._update_state()
    client = self._client
    state = client.poll() if client is not None else None
    if client is None or not state or state.get("ok") is not True:
      self._media_button.set_text("mirroring")
      self._media_button.set_value("Unavailable")
      self._media_button.set_enabled(False)
      self._driver.set_enabled(False)
      self._driver.set_value("Unavailable")
      self._connection.set_value("--")
      self._network.set_value("--")
      self._viewers.set_value("--")
      self._performance.set_value("--")
      self._devices.set_value("--")
      self._device_label.set_value("--")
      self._permission.set_value("--")
      self._revoke.set_value("Unavailable")
      self._revoke.set_enabled(False)
      self._device_label.set_enabled(False)
      self._permission.set_enabled(False)
      self._pairing_gen5w.set_value("Unavailable")
      self._pairing_browser.set_value("Unavailable")
      self._pairing_gen5w.set_enabled(False)
      self._pairing_browser.set_enabled(False)
      return

    applied = state.get("enabled")
    ready = state.get("service_ready") is True
    if client.pending:
      self._media_button.set_value("Changing")
      self._media_button.set_enabled(False)
    else:
      self._media_button.set_value("On" if applied is True else "Off" if applied is False else "--")
      self._media_button.set_enabled(ready and applied is not None and not client.busy)

    sharing_driver = state.get("driver_enabled") is True
    self._driver.set_value("On" if sharing_driver else "Off")
    self._driver.set_enabled(
      not client.busy and (sharing_driver or (applied is True and self._lan_listener_ready(state)))
    )

    connected = state.get("publisher_connected")
    if not ready:
      connection_text = "Unavailable"
    elif connected is not True:
      connection_text = "Sharing off" if applied is False else "Waiting"
    else:
      connection_text = "Streaming"
    self._connection.set_value(connection_text)
    host, _, port = (state.get("bind_address") or "").rpartition(":")
    self._network.set_value(f"{host}\nPort {port}" if self._lan_listener_ready(state) else "Wi-Fi needed")
    viewers = state.get("active_viewers")
    self._viewers.set_value(str(viewers) if isinstance(viewers, int) else "--")
    ingress = {row["feed"]: row for row in state.get("feed_ingress", [])}
    feed_values = []
    for feed, label in (("ui", "UI"), ("wide", "W"), ("narrow", "N"), ("driver", "C")):
      row = ingress.get(feed, {})
      primary = self._feed_ingress_value(row.get("primary_ingress_fps"), row.get("primary_frame_age_ms"))
      secondary = self._feed_ingress_value(row.get("secondary_ingress_fps"), row.get("secondary_frame_age_ms"))
      feed_values.append(f"{label}{primary}/{secondary}")
    self._performance.set_value(f"{feed_values[0]} {feed_values[1]}\n{feed_values[2]} {feed_values[3]}")
    devices = state.get("devices", [])
    identifiers = [item["id"] for item in devices]
    if self._selected_device not in identifiers:
      self._selected_device = identifiers[0] if identifiers else None
    self._devices.set_value(f"{len(devices)} paired\nTap to select" if devices else "No devices")
    selected = self._selected_record()
    self._device_label.set_value(selected["label"] if selected else "No devices")
    scope = selected["scope"] if selected else None
    self._permission.set_value({
      "ui": "Screen", "road": "Screen + road", "driver": "Screen + road\n+ cabin",
    }.get(scope, "No devices"))
    editable = selected is not None and not client.busy
    self._device_label.set_enabled(editable)
    self._permission.set_enabled(editable)
    self._revoke.set_value(selected["label"] if selected else "No devices")
    self._revoke.set_enabled(editable)
    active_target = state.get("pairing_target", "")
    active_code = client.pair_code
    for target, button in (("gen5w", self._pairing_gen5w), ("browser", self._pairing_browser)):
      if active_target == target and active_code:
        button.set_value(f"{active_code}\n{client.pair_expires_seconds}s / cancel")
      elif active_target == target:
        button.set_value("PIN active\nTap to cancel")
      elif not self._lan_listener_ready(state):
        button.set_value("Wi-Fi needed")
      elif active_target:
        button.set_value("Replace PIN")
      else:
        button.set_value("Create PIN")
      # Cancellation is local and must remain available during a LAN outage.
      button.set_enabled(not client.busy and
                         (active_target == target or self._lan_listener_ready(state)))

  def show_event(self):
    super().show_event()
    if self._client is None:
      self._open_client()

  def hide_event(self):
    super().hide_event()
    client, self._client = self._client, None
    if client is not None:
      try:
        client.close()
      except Exception:
        pass
