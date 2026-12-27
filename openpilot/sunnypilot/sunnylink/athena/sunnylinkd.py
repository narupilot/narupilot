#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import base64
import errno
import gzip
import io
import json
import math
import multiprocessing
import os
import ssl
import sys
import threading
import time

from functools import partial
from openpilot.system.athena.rpc import boolean, dict_of, dispatcher, list_of, regex
from openpilot.common.params import Params, ParamKeyType
from openpilot.common.realtime import set_core_affinity
from openpilot.common.swaglog import cloudlog
from openpilot.common.hardware.hw import Paths
from openpilot.system.athena.athenad import ws_send, jsonrpc_handler, die_with_parent, fork, get_route_source, \
  recv_queue, UploadQueueCache, upload_queue, backoff, ws_manage, log_handler, start_local_proxy_shim, upload_handler, stat_handler
from websocket import (ABNF, WebSocket, WebSocketException, WebSocketTimeoutException,
                       create_connection, WebSocketConnectionClosedException)

import openpilot.cereal.messaging as messaging
from openpilot.sunnypilot.models.model_name import DEFAULT_MODEL, DEFAULT_BIG_MODEL
from openpilot.sunnypilot.selfdrive.car.sync_sunnylink_params import update_car_list_param
from openpilot.sunnypilot.sunnylink.api import SunnylinkApi
from openpilot.sunnypilot.sunnylink.utils import sunnylink_need_register, sunnylink_ready, get_param_as_byte, save_param_from_base64_encoded_string
from openpilot.sunnypilot.sunnylink.capabilities import generate_capabilities, CAPABILITY_LABELS, CAR_CAPABILITY_FIELDS
from openpilot.sunnypilot.sunnylink.tools.generate_settings_schema import generate_schema, collect_all_keys
from openpilot.sunnypilot.sunnylink.settings_access import setting_definitions, setting_allowed

try:
  from openpilot.narupilot.mirror_sender import sunnylink as mirror_sunnylink
except ImportError:
  mirror_sunnylink = None

SUNNYLINK_ATHENA_HOST = os.getenv('SUNNYLINK_ATHENA_HOST', 'wss://athena.sunnylink.ai')

# upstream's rpc dispatcher rejects any param without a validator (#39190)
PARAM_KEY = regex(r'[A-Za-z0-9_]+')
BASE64 = regex(r'[A-Za-z0-9+/]*={0,2}')
# startLocalProxy sends the sunnylink token to this uri: only sunnypilot/sunnylink hosts (ssh.sunnypilot.ai)
SUNNYLINK_PROXY_URI = regex(r'wss://([a-z0-9-]+\.)*(sunnypilot|sunnylink)\.ai(:[0-9]{1,5})?(/[A-Za-z0-9._~/-]*)?')
HANDLER_THREADS = int(os.getenv('HANDLER_THREADS', "4"))
LOCAL_PORT_WHITELIST = {8022}
SUNNYLINK_LOG_ATTR_NAME = "user.sunny.upload"
SUNNYLINK_RECONNECT_TIMEOUT_S = 70  # FYI changing this will also would require a change on sidebar.cc
# set by an RPC inside a session process, read by the next session after a reconnect
DISALLOW_LOG_UPLOAD = multiprocessing.get_context("fork").Event()

params = Params()

# Parameters that should never be remotely modified
BLOCKED_PARAMS = {
  "AdbEnabled",
  "CompletedSunnylinkConsentVersion",
  "CompletedTrainingVersion",
  "CompletedTrainingVersionSP",
  "GithubUsername",  # Could grant SSH access
  "GithubSshKeys",   # Direct SSH key injection
  "HasAcceptedTerms",
  "HasAcceptedTermsSP",
  "IsOffroad",  # Manager-owned state, not a remote setting
  "IsEngaged",  # Manager-owned state, not a remote setting
  "NarupilotMdpsRoute",  # Route-owned state, not a remote setting
  "LiveParametersMdpsV1",  # Local sensor learning, not a remote setting
  "OnroadCycleRequested",      # Prevent remote cycle trigger
  "ParamsVersion",         # Device-managed version counter
  "IsNarupilotStable",
  "LagdValueCache",
  "SshEnabled",           # Remote access requires local authorization
  "AlwaysOnDMLock",
  "QuickBootToggle",
  "EnableGithubRunner",
  "EnableCopyparty",
  "AlphaLongitudinalEnabled",  # Local warning and confirmation required
  "JoystickDebugMode",
}


def handle_long_poll(ws: WebSocket, exit_event: threading.Event | None) -> None:
  cloudlog.info("sunnylinkd.handle_long_poll started")
  sm = messaging.SubMaster(['deviceState'])
  end_event = threading.Event()
  comma_prime_cellular_end_event = threading.Event()

  threads = [
              threading.Thread(target=ws_manage, args=(ws, end_event), name='ws_manage'),
              threading.Thread(target=ws_recv, args=(ws, end_event), name='ws_recv'),
              threading.Thread(target=ws_send, args=(ws, end_event), name='ws_send'),
              threading.Thread(target=ws_ping, args=(ws, end_event), name='ws_ping'),
              threading.Thread(target=upload_handler, args=(end_event,), name='upload_handler'),
              threading.Thread(target=sunny_log_handler, args=(end_event, comma_prime_cellular_end_event), name='log_handler'),
              threading.Thread(target=stat_handler, args=(end_event, Paths.stats_sp_root(), True), name='stat_handler'),
            ] + [
              threading.Thread(target=jsonrpc_handler, args=(end_event, partial(startLocalProxy, end_event), SUNNYLINK_PROXY_URI), name=f'worker_{x}')
              for x in range(HANDLER_THREADS)
            ]

  for thread in threads:
    thread.daemon = True
    thread.start()
  try:
    while not end_event.wait(0.1):
      if not sunnylink_ready(params):
        cloudlog.warning("Exiting sunnylinkd.handle_long_poll as SunnylinkEnabled is False")
        break

      sm.update(0)
      if exit_event is not None and exit_event.is_set():
        end_event.set()
        comma_prime_cellular_end_event.set()

      prime_type = params.get("PrimeType") or 0
      metered = sm['deviceState'].networkMetered

      if DISALLOW_LOG_UPLOAD.is_set() and not comma_prime_cellular_end_event.is_set():
        cloudlog.debug("sunnylinkd.handle_long_poll: DISALLOW_LOG_UPLOAD, setting comma_prime_cellular_end_event")
        comma_prime_cellular_end_event.set()
      elif metered and int(prime_type) > 2:
        cloudlog.debug(f"sunnylinkd.handle_long_poll: PrimeType({prime_type}) > 2 and networkMetered({metered})")
        comma_prime_cellular_end_event.set()
      elif comma_prime_cellular_end_event.is_set() and not DISALLOW_LOG_UPLOAD.is_set():
        cloudlog.debug(
          f"sunnylinkd.handle_long_poll: comma_prime_cellular_end_event is set and not PrimeType({prime_type}) > 2 or not networkMetered({metered})")
        comma_prime_cellular_end_event.clear()
  finally:
    end_event.set()
    comma_prime_cellular_end_event.set()


def ws_recv(ws: WebSocket, end_event: threading.Event) -> None:
  last_ping = int(time.monotonic() * 1e9)
  while not end_event.is_set():
    try:
      opcode, data = ws.recv_data(control_frame=True)
      if opcode in (ABNF.OPCODE_TEXT, ABNF.OPCODE_BINARY):
        if opcode == ABNF.OPCODE_TEXT:
          data = data.decode("utf-8")
        recv_queue.put_nowait(data)
        cloudlog.debug(f"sunnylinkd.ws_recv.recv {data}")
      elif opcode in (ABNF.OPCODE_PING, ABNF.OPCODE_PONG):
        cloudlog.debug("sunnylinkd.ws_recv.pong")
        last_ping = int(time.monotonic() * 1e9)
        Params().put("LastSunnylinkPingTime", last_ping, block=True)
    except WebSocketTimeoutException:
      ns_since_last_ping = int(time.monotonic() * 1e9) - last_ping
      if ns_since_last_ping > SUNNYLINK_RECONNECT_TIMEOUT_S * 1e9:
        cloudlog.warning("sunnylinkd.ws_recv.timeout")
        end_event.set()
    except Exception as e:
      if isinstance(e, WebSocketConnectionClosedException):
        cloudlog.warning(f"sunnylinkd.ws_recv.{type(e).__name__}")
      else:
        cloudlog.exception("sunnylinkd.ws_recv.exception")
      end_event.set()


def ws_ping(ws: WebSocket, end_event: threading.Event) -> None:
  ws.ping()  # Send the first ping
  while not end_event.wait(SUNNYLINK_RECONNECT_TIMEOUT_S * 0.7):  # Sleep about 70% before a timeout
    try:
      ws.ping()
      cloudlog.debug("sunnylinkd.ws_recv.ws_ping: Pinging")
    except Exception:
      cloudlog.exception("sunnylinkd.ws_ping.exception")
      end_event.set()
  cloudlog.debug("sunnylinkd.ws_ping.end_event is set, exiting ws_ping thread")


def sunny_log_handler(end_event: threading.Event, comma_prime_cellular_end_event: threading.Event) -> None:
  while not end_event.wait(0.1):
    if not comma_prime_cellular_end_event.is_set():
      log_handler(comma_prime_cellular_end_event, SUNNYLINK_LOG_ATTR_NAME)
  comma_prime_cellular_end_event.set()


@dispatcher.add_method(enabled=boolean)
def toggleLogUpload(enabled: bool):
  DISALLOW_LOG_UPLOAD.clear() if enabled and DISALLOW_LOG_UPLOAD.is_set() else DISALLOW_LOG_UPLOAD.set()


VIRTUAL_MIRROR_KEY = "NarupilotMirrorEnabled"
EXCLUDED_SETTINGS = BLOCKED_PARAMS


def device_schema():
  # Use the same displayed 5-unit steps and integer km/h storage as the Mici picker.
  from openpilot.common.constants import CV
  from openpilot.selfdrive.car.cruise import V_CRUISE_INITIAL, V_CRUISE_MAX
  schema = generate_schema()
  metric = params.get_bool("IsMetric")
  conversion = 1 if metric else CV.KPH_TO_MPH
  for panel in schema["panels"]:
    for section in panel.get("sections", []):
      for item in section.get("items", []):
        if item.get("key") == "InitialCruiseSpeedKph":
          unit = "km/h" if metric else "mph"
          item["unit"] = unit
          item["options"] = [{"value": round(n / conversion), "label": f"{n} {unit}"}
                             for n in range(round(V_CRUISE_INITIAL * conversion), round(V_CRUISE_MAX * conversion) + 1, 5)]
          for field in ("min", "max", "step"):
            item.pop(field)
  return schema


def readable_settings() -> set[str]:
  keys = collect_all_keys(generate_schema()) - EXCLUDED_SETTINGS
  # Only connection and iOS charging preferences are public. Other Jetlink keys contain internal state.
  return {key for key in keys if not key.startswith(("Jetlink", "Offroad_Jetlink")) or key in ("JetlinkLink", "JetlinkChargePhone")}


def writable_settings() -> set[str]:
  keys = setting_definitions(generate_schema()).keys() - BLOCKED_PARAMS
  return {key for key in keys if not key.startswith(("Jetlink", "Offroad_Jetlink")) or key in ("JetlinkLink", "JetlinkChargePhone")}


def decode_setting(value: str, compression: bool) -> bytes:
  if len(value) > 8192:
    raise ValueError("setting value too long")
  raw = base64.b64decode(value, validate=True)
  if compression:
    with gzip.GzipFile(fileobj=io.BytesIO(raw)) as stream:
      raw = stream.read(4097)
  if len(raw) > 4096:
    raise ValueError("setting value too long")
  return raw


@dispatcher.add_method
def getParamsAllKeys() -> list[str]:
  keys = readable_settings() & {k.decode("utf-8") for k in Params().all_keys()}
  if mirror_sunnylink is not None and mirror_sunnylink.available():
    keys.add(VIRTUAL_MIRROR_KEY)
  return sorted(keys)


@dispatcher.add_method
def getParamsMetadata() -> str:
  """Return settings_ui.json + live capabilities as gzip-compressed, base64-encoded string.

  Reads settings_ui.json, injects live capabilities from CarParams, compresses,
  and returns. Single RPC for the frontend to get the complete settings UI and
  runtime capabilities.
  """
  try:
    schema = device_schema()
    schema["capabilities"] = generate_capabilities()
    for panel in schema["panels"]:
      for section in panel.get("sections", []):
        if "items" in section:
          section["items"] = [item for item in section["items"] if item.get("key") not in BLOCKED_PARAMS]
      panel["sections"] = [section for section in panel.get("sections", []) if section.get("items") or section.get("sub_panels")]
    schema["capability_labels"] = CAPABILITY_LABELS
    schema["car_capability_fields"] = CAR_CAPABILITY_FIELDS
    schema["default_model"] = DEFAULT_MODEL
    schema["default_big_model"] = DEFAULT_BIG_MODEL
    schema["chestnut_active"] = params.get_bool("ChestnutActive")
    raw = json.dumps(schema, separators=(",", ":")).encode("utf-8")
    return base64.b64encode(gzip.compress(raw)).decode("utf-8")
  except Exception:
    cloudlog.exception("sunnylinkd.getParamsMetadata.exception")
    raise


@dispatcher.add_method(params_keys=list_of(PARAM_KEY), compression=boolean)
def getParams(params_keys: list[str], compression: bool = False) -> str | dict[str, str]:
  params = Params()
  available_keys = readable_settings() & {k.decode("utf-8") for k in params.all_keys()}

  try:
    zero_values: dict[int, bytes] = {
      ParamKeyType.STRING.value: b"",
      ParamKeyType.BOOL.value: b"0",
      ParamKeyType.INT.value: b"0",
      ParamKeyType.FLOAT.value: b"0.0",
      ParamKeyType.TIME.value: b"",
      ParamKeyType.JSON.value: b"{}",
      ParamKeyType.BYTES.value: b"",
    }

    if mirror_sunnylink is not None and mirror_sunnylink.available():
      available_keys.add(VIRTUAL_MIRROR_KEY)
    param_keys_validated = [key for key in params_keys if key in available_keys]
    params_dict: dict[str, list[dict[str, str | bool | int]]] = {"params": []}
    for key in param_keys_validated:
      if key == VIRTUAL_MIRROR_KEY:
        if mirror_sunnylink is None:
          continue
        enabled = mirror_sunnylink.read_enabled()
        if enabled is None:
          continue
        value = b"1" if enabled else b"0"
        param_type = ParamKeyType.BOOL
      else:
        value = get_param_as_byte(key)
        param_type = params.get_type(key)
      if value is None:
        value = get_param_as_byte(key, get_default=True)
      if value is None:
        param_type = params.get_type(key)
        value = zero_values.get(param_type.value, b"")

      params_dict["params"].append({
        "key": key,
        "value": base64.b64encode(gzip.compress(value) if compression else value).decode('utf-8'),
        "type": int(param_type.value),
        "is_compressed": compression
      })

    response = {str(param.get('key')): str(param.get('value')) for param in params_dict.get("params", [])}
    response |= {"params": json.dumps(params_dict.get("params", []))} # Upcoming for settings v1
    return response

  except Exception as e:
    cloudlog.exception("sunnylinkd.getParams.exception", e)
    raise


@dispatcher.add_method(params_to_update=dict_of(PARAM_KEY, BASE64), compression=boolean)
def saveParams(params_to_update: dict[str, str], compression: bool = False) -> None:
  definitions = setting_definitions(device_schema())
  allowed = {key for key in definitions if key not in BLOCKED_PARAMS
             and (not key.startswith(("Jetlink", "Offroad_Jetlink")) or key in ("JetlinkLink", "JetlinkChargePhone"))}
  saved = False
  for key, value in params_to_update.items():
    # Never accept arbitrary parameter names, internal state or credentials.
    if key not in allowed:
      cloudlog.warning(f"sunnylinkd.saveParams.blocked: Attempted to modify blocked parameter '{key}'")
      continue

    try:
      raw_value = decode_setting(value, compression)
      capabilities = generate_capabilities(params)
      if not setting_allowed(definitions[key], raw_value, params, capabilities):
        cloudlog.warning(f"sunnylinkd.saveParams: setting unavailable or invalid '{key}'")
        continue
      if key == "InitialCruiseSpeedKph" and not setting_allowed(setting_definitions(device_schema())[key], raw_value, params, capabilities):
        continue
      if key == "AlwaysOnDM" and params.get_bool("AlwaysOnDMLock"):
        continue
      if key in ("LagdToggle", VIRTUAL_MIRROR_KEY, "RecordFront", "RecordAudio"):
        raw_value = {b"true": b"1", b"false": b"0"}.get(raw_value.lower(), raw_value)
      if key == VIRTUAL_MIRROR_KEY:
        if params.get("IsOffroad") is not True or params.get_bool("IsEngaged"):
          continue
        if raw_value in (b"0", b"1") and mirror_sunnylink is not None and mirror_sunnylink.available():
          saved = mirror_sunnylink.set_enabled(raw_value == b"1") or saved
        continue
      if key in ("LagdToggle", "LagdToggleDelay"):
        if key == "LagdToggle":
          if raw_value in (b"0", b"1"):
            params.put_bool(key, raw_value == b"1", block=True)
            saved = True
        else:
          delay = float(raw_value)
          if math.isfinite(delay) and 0.05 <= delay <= 0.5:
            params.put(key, delay, block=True)
            saved = True
        continue
      if key in ("JetlinkLink", "JetlinkChargePhone"):
        if (params.get("IsOffroad") is not True or params.get_bool("IsEngaged")
            or not capabilities["jetlink_available"]):
          continue
        if key == "JetlinkChargePhone":
          if params.get("JetlinkLink") == 2 and raw_value.lower() in (b"0", b"1", b"true", b"false"):
            params.put_bool(key, raw_value.lower() in (b"1", b"true"), block=True)
            saved = True
          continue
        if raw_value in (b"0", b"1", b"2"):
          params.put(key, int(raw_value), block=True)
          saved = True
        continue
      if key in ("RecordFront", "RecordAudio"):
        if params.get("IsOffroad") is None or params.get_bool("IsEngaged"):
          continue
        if key == "RecordFront" and params.get_bool("RecordFrontLock"):
          continue
        # Enabling recording requires local consent through the device UI.
        if raw_value not in (b"0", b"1") or (raw_value == b"1" and not params.get_bool(key)):
          continue
        params.put_bool(key, raw_value == b"1", block=True)
        saved = True
        continue
      if key == "NarupilotSteeringAngleSource":
        # Fail closed when manager state is unknown or onroad. This is a saved
        # preference only; it must not switch active steering inputs.
        if params.get("IsOffroad") is not True or params.get_bool("IsEngaged"):
          cloudlog.warning("sunnylinkd.saveParams: steering angle preference requires offroad")
          continue
        if not capabilities["hyundai_steering_angle_source_available"]:
          cloudlog.warning("sunnylinkd.saveParams: steering angle preference requires Hyundai vehicle")
          continue
        if raw_value not in (b"SAS", b"MDPS"):
          cloudlog.warning("sunnylinkd.saveParams: invalid steering angle preference")
          continue
        params.put(key, raw_value.decode("ascii"), block=True)
        saved = True
        continue
      if key.startswith("Toyota") and raw_value.lower() in (b"true", b"1"):
        # Enabling these modes requires local confirmation and an onroad cycle.
        continue
      save_param_from_base64_encoded_string(key, value, compression)
      saved = True
    except Exception as e:
      cloudlog.error(f"sunnylinkd.saveParams.exception {e}")

  if not saved:
    return

  # Increment version counter for frontend change detection
  try:
    current = int(params.get("ParamsVersion") or "0")
    params.put("ParamsVersion", current + 1, block=True)
  except Exception:
    cloudlog.exception("sunnylinkd.saveParams: version update failed")


def startLocalProxy(global_end_event: threading.Event, remote_ws_uri: str, local_port: int) -> dict[str, int]:
  sunnylink_dongle_id = params.get("SunnylinkDongleId")
  sunnylink_api = SunnylinkApi(sunnylink_dongle_id)

  cloudlog.debug("athena.startLocalProxy.starting")
  ws = create_connection(
    remote_ws_uri, header={"Authorization": f"Bearer {sunnylink_api.get_token()}"}, enable_multithread=True, sslopt={"cert_reqs": ssl.CERT_NONE}
  )

  return start_local_proxy_shim(global_end_event, local_port, ws)


def run_session(ws_uri: str, retries: int) -> None:
  # each connection gets a fresh process, as in athenad: killing it on a network change drops all of its sockets and threads at once
  die_with_parent()
  start = time.monotonic()
  try:
    cloudlog.event("sunnylinkd.main.connecting_ws", ws_uri=ws_uri, retries=retries)
    ws = create_connection(
      ws_uri,
      header={"Authorization": f"Bearer {SunnylinkApi(params.get('SunnylinkDongleId')).get_token()}"},
      enable_multithread=True,
      sslopt={"cert_reqs": ssl.CERT_NONE if "localhost" in ws_uri else ssl.CERT_REQUIRED},
      timeout=SUNNYLINK_RECONNECT_TIMEOUT_S,
    )
    cloudlog.event("sunnylinkd.main.connected_ws", ws_uri=ws_uri, retries=retries, duration=time.monotonic() - start)
    UploadQueueCache.initialize(upload_queue)
    handle_long_poll(ws, None)
  except Exception as e:
    if isinstance(e, (ConnectionError, TimeoutError, WebSocketException)):
      cloudlog.warning(f"sunnylinkd.main.{type(e).__name__}")
    elif isinstance(e, OSError):
      name = errno.errorcode.get(e.errno or -1, "UNKNOWN")
      msg = f"sunnylinkd.main.OSError.{name} ({e.errno})"
      is_expected_error = e.errno in (errno.ENETDOWN, errno.ENETRESET, errno.ENETUNREACH)
      cloudlog.warning(msg) if is_expected_error else cloudlog.exception(msg)
    else:
      cloudlog.exception("sunnylinkd.main.exception")
    sys.exit(1)


def main(exit_event: threading.Event | None = None):
  exit_event = exit_event or threading.Event()
  try:
    set_core_affinity([0, 1, 2, 3])
  except Exception:
    cloudlog.exception("failed to set core affinity")

  while sunnylink_need_register(params):
    cloudlog.info("Waiting for sunnylink registration to complete")
    time.sleep(10)

  update_car_list_param()

  # this process only supervises, it has no threads so forking is safe
  session = route_source = None
  conn_retries = 0
  try:
    while not exit_event.is_set() and sunnylink_ready(params):
      if (new_source := get_route_source()) != route_source:
        route_source, conn_retries = new_source, 0

      session, started = fork(run_session, SUNNYLINK_ATHENA_HOST, conn_retries), time.monotonic()
      retry_at = math.inf
      while time.monotonic() < retry_at and get_route_source() == route_source and not exit_event.wait(0.1):
        if retry_at == math.inf and not session.is_alive():
          conn_retries = 0 if session.exitcode == 0 and time.monotonic() - started > 10 else conn_retries + 1
          if conn_retries:
            params.remove("LastSunnylinkPingTime")
          retry_at = time.monotonic() + backoff(conn_retries)
      session.kill()
      session.join()
  finally:
    if session is not None:
      session.kill()

  if not sunnylink_ready(params):
    cloudlog.debug("Reached end of sunnylinkd.main while sunnylink is not ready. Waiting 60s before retrying")
    time.sleep(60)


if __name__ == "__main__":
  main()
