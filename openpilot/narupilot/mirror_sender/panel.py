"""comma four의 로컬 미러링 설정."""

from __future__ import annotations

from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationDialog, BigInputDialog
from openpilot.system.ui.lib.application import gui_app

from openpilot.third_party.naru_mirror.zoompilot.mici_control import MiciControlClient

from .capture import protect_frame


class MirrorLayout(NavScroller):
  """로컬에서 영상 공유와 시청 기기의 권한을 관리합니다."""

  def __init__(self):
    super().__init__()
    self._client: MiciControlClient | None = None
    self._selected_device: str | None = None
    self._media_button = BigButton("영상 공유", "송신기를 사용할 수 없음")
    self._media_button.set_click_callback(self._request_toggle)
    self._driver = BigButton("실내 카메라 공유", "꺼짐")
    self._driver.set_click_callback(self._request_driver_toggle)
    self._connection = BigButton("송신기", "--")
    self._network = BigButton("네트워크", "--")
    self._viewers = BigButton("시청 중", "--")
    self._performance = BigButton("수신 FPS · 기본/보조", "--")
    self._pairing_gen5w = BigButton("Gen5W 연결 PIN", "일회용 PIN 발급")
    self._pairing_gen5w.set_click_callback(lambda: self._request_pairing("gen5w"))
    self._pairing_browser = BigButton("브라우저 연결 PIN", "일회용 PIN 발급")
    self._pairing_browser.set_click_callback(lambda: self._request_pairing("browser"))
    self._devices = BigButton("등록된 기기", "0")
    self._devices.set_click_callback(self._select_device)
    self._device_label = BigButton("시청 기기 이름", "기기 선택")
    self._device_label.set_click_callback(self._rename_selected)
    self._permission = BigButton("시청 권한", "기기 선택")
    self._permission.set_click_callback(self._toggle_scope)
    self._revoke = BigButton("기기 권한 해제", "기기 선택")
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
        "실내 영상을 권한이 있는 시청 기기와 공유할까요?",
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
      return "대기"
    if fps is None:
      return "측정 중"
    return f"{fps:.1f}"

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
        "영문, 숫자, 공백, . _ - 조합 1~24자",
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
    permission = "화면과 전방 카메라" if scope == "road" else "화면, 전방 및 실내 카메라"
    gui_app.push_widget(BigConfirmationDialog(
      f"{device['label']} 기기에 {permission} 시청을 허용할까요?",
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
      self._media_button.set_text("영상 공유")
      self._media_button.set_value("송신기를 사용할 수 없음")
      self._media_button.set_enabled(False)
      self._driver.set_enabled(False)
      self._driver.set_value("사용할 수 없음")
      self._connection.set_value("--")
      self._network.set_value("--")
      self._viewers.set_value("--")
      self._performance.set_value("--")
      self._devices.set_value("--")
      self._device_label.set_value("--")
      self._permission.set_value("--")
      self._revoke.set_value("송신기를 사용할 수 없음")
      self._revoke.set_enabled(False)
      self._device_label.set_enabled(False)
      self._permission.set_enabled(False)
      self._pairing_gen5w.set_value("송신기를 사용할 수 없음")
      self._pairing_browser.set_value("송신기를 사용할 수 없음")
      self._pairing_gen5w.set_enabled(False)
      self._pairing_browser.set_enabled(False)
      return

    applied = state.get("enabled")
    ready = state.get("service_ready") is True
    if client.pending:
      self._media_button.set_value("변경 중")
      self._media_button.set_enabled(False)
    else:
      self._media_button.set_value("켜짐" if applied is True else "꺼짐" if applied is False else "--")
      self._media_button.set_enabled(ready and applied is not None and not client.busy)

    sharing_driver = state.get("driver_enabled") is True
    self._driver.set_value("켜짐" if sharing_driver else "꺼짐")
    self._driver.set_enabled(
      not client.busy and (sharing_driver or (applied is True and self._lan_listener_ready(state)))
    )

    connected = state.get("publisher_connected")
    if not ready:
      connection_text = "서비스를 사용할 수 없음"
    elif connected is not True:
      connection_text = "시청 대기 중"
    elif applied is False:
      connection_text = "공유 꺼짐"
    else:
      connection_text = "영상 송신 중"
    self._connection.set_value(connection_text)
    interface = state.get("interface") or "--"
    address = state.get("bind_address") or "--"
    self._network.set_value(f"{interface}  {address}"
                            if self._lan_listener_ready(state) else "Wi-Fi 연결 필요")
    viewers = state.get("active_viewers")
    self._viewers.set_value(str(viewers) if isinstance(viewers, int) else "--")
    ingress = {row["feed"]: row for row in state.get("feed_ingress", [])}
    feed_values = []
    for feed, label in (("ui", "화면"), ("wide", "광각"), ("narrow", "협각"), ("driver", "실내")):
      row = ingress.get(feed, {})
      primary = self._feed_ingress_value(row.get("primary_ingress_fps"), row.get("primary_frame_age_ms"))
      secondary = self._feed_ingress_value(row.get("secondary_ingress_fps"), row.get("secondary_frame_age_ms"))
      feed_values.append(f"{label} {primary}/{secondary}")
    self._performance.set_value(" · ".join(feed_values))
    devices = state.get("devices", [])
    identifiers = [item["id"] for item in devices]
    if self._selected_device not in identifiers:
      self._selected_device = identifiers[0] if identifiers else None
    self._devices.set_value(f"{len(devices)}대 등록됨. 탭하여 선택")
    selected = self._selected_record()
    self._device_label.set_value(f"{selected['client_type']} · {selected['label']}"
                                 if selected else "등록된 기기 없음")
    scope = selected["scope"] if selected else None
    self._permission.set_value({
      "ui": "화면", "road": "화면 및 전방 카메라", "driver": "화면, 전방 및 실내 카메라",
    }.get(scope, "등록된 기기 없음"))
    editable = selected is not None and not client.busy
    self._device_label.set_enabled(editable)
    self._permission.set_enabled(editable)
    self._revoke.set_value(f"{selected['label']} 해제"
                           if selected else "등록된 기기 없음")
    self._revoke.set_enabled(editable)
    active_target = state.get("pairing_target", "")
    active_code = client.pair_code
    for target, button, label in (("gen5w", self._pairing_gen5w, "Gen5W"),
                                  ("browser", self._pairing_browser, "Browser")):
      if active_target == target and active_code:
        button.set_value(f"{active_code}   {client.pair_expires_seconds}초 · 탭하여 취소")
      elif active_target == target:
        button.set_value(f"{label} 연결 대기 중 · 탭하여 취소")
      elif not self._lan_listener_ready(state):
        button.set_value("Wi-Fi 연결 필요")
      elif active_target:
        button.set_value(f"{label} PIN 재발급")
      else:
        button.set_value("일회용 PIN 발급")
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
