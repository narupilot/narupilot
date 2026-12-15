"""Manager-owned sender lifecycle for comma four."""

import argparse
from datetime import datetime, timedelta, UTC
import fcntl
import ipaddress
import json
import os
from pathlib import Path
import signal
import stat
import subprocess
import tempfile
import threading

from openpilot.common.swaglog import cloudlog
from openpilot.third_party.naru_mirror.zoompilot.driver_source import DriverFeedSource, VisionIpcCabinReader
from openpilot.third_party.naru_mirror.zoompilot.road_source import VisionIpcRoadSource

from .paths import BRIDGE, CONTROL_SOCKET, ENCODER, ROOT, STATE, UI_SOCKET
from openpilot.third_party.naru_mirror.zoompilot.feed_dispatcher import (
  CabinVideoOnly, DEFAULT_HTTP_LISTEN, DEFAULT_PUBLISHER_LISTEN, EncoderShutdownPending, _run_generation,
)
from openpilot.third_party.naru_mirror.zoompilot.lan_supervisor import LANAddressLost, LANEnrollment, PRIVATE_NETWORKS
from openpilot.third_party.naru_mirror.zoompilot.native_v4l2_backend import NativeV4L2Error, PRODUCT_DEVICE, validate_helper_runtime

WIFI = "wlan0"
PORT = 8769
RETRY_SECONDS = 5.0


def private_directory(path: Path) -> None:
  path.mkdir(mode=0o700, exist_ok=True)
  info = path.lstat()
  if not stat.S_ISDIR(info.st_mode) or info.st_uid != os.geteuid() or stat.S_IMODE(info.st_mode) != 0o700:
    raise OSError("NaruPilot Mirror data directory must be owner-private")


def private_read(path: Path) -> bytes:
  with open(path, "rb", opener=lambda name, flags: os.open(name, flags | os.O_NOFOLLOW | os.O_NONBLOCK)) as stream:
    info = os.fstat(stream.fileno())
    if not stat.S_ISREG(info.st_mode) or info.st_uid != os.geteuid() or stat.S_IMODE(info.st_mode) != 0o600:
      raise OSError("NaruPilot Mirror data file must be owner-private")
    data = stream.read(65537)
    if not 1 <= len(data) <= 65536:
      raise ValueError("Invalid NaruPilot Mirror data file size")
    return data


def private_write(path: Path, data: bytes) -> None:
  with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as stream:
    pending = Path(stream.name)
    try:
      stream.write(data)
      stream.flush()
      os.fsync(stream.fileno())
      pending.replace(path)
    finally:
      pending.unlink(missing_ok=True)


def wifi_address() -> ipaddress.IPv4Interface | None:
  try:
    result = subprocess.run(["ip", "-j", "-4", "address", "show", "dev", WIFI], capture_output=True, check=True, timeout=0.8)
    if len(result.stdout) > 65536:
      return None
    link, = json.loads(result.stdout)
    if link["ifname"] != WIFI or "UP" not in link["flags"]:
      return None
    eligible = []
    for item in link["addr_info"]:
      if item["family"] != "inet" or {"tentative", "dadfailed"}.intersection(item.get("flags", [])):
        continue
      address = ipaddress.IPv4Interface((item["local"], max(24, item["prefixlen"])))
      subnet = address.network
      if subnet.prefixlen <= 30 and address.ip not in (subnet.network_address, subnet.broadcast_address):
        if any(subnet.subnet_of(block) for block in PRIVATE_NETWORKS):
          eligible.append(address)
    return eligible[0] if len(eligible) == 1 else None
  except (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError):
    return None


def tls_identity(state: Path, subnet: ipaddress.IPv4Network, now: datetime) -> tuple[Path, Path, bytes]:
  from cryptography import x509
  from cryptography.hazmat.primitives import hashes, serialization
  from cryptography.hazmat.primitives.asymmetric import ec

  key_path = state / "tls.key"
  cert_path = state / "tls.crt"
  try:
    key = serialization.load_pem_private_key(private_read(key_path), password=None)
    if not isinstance(key, ec.EllipticCurvePrivateKey) or not isinstance(key.curve, ec.SECP256R1):
      raise ValueError("Invalid NaruPilot Mirror TLS key")
  except FileNotFoundError:
    key = ec.generate_private_key(ec.SECP256R1())
    private_write(key_path, key.private_bytes(serialization.Encoding.PEM, serialization.PrivateFormat.PKCS8, serialization.NoEncryption()))

  expected = frozenset(subnet.hosts())
  try:
    pem = private_read(cert_path)
    cert = x509.load_pem_x509_certificate(pem)
    ips = cert.extensions.get_extension_for_class(x509.SubjectAlternativeName).value.get_values_for_type(x509.IPAddress)
    cert.verify_directly_issued_by(cert)
    if (cert.not_valid_before_utc <= now < cert.not_valid_after_utc - timedelta(days=7)
        and set(ips) == expected and cert.public_key() == key.public_key()):
      return cert_path, key_path, pem
  except (FileNotFoundError, ValueError, x509.ExtensionNotFound):
    pass

  name = x509.Name([x509.NameAttribute(x509.NameOID.COMMON_NAME, "NaruPilot Mirror")])
  cert = (x509.CertificateBuilder()
          .subject_name(name).issuer_name(name).public_key(key.public_key()).serial_number(x509.random_serial_number())
          .not_valid_before(now - timedelta(days=1)).not_valid_after(now + timedelta(days=365))
          .add_extension(x509.SubjectAlternativeName([x509.IPAddress(address) for address in sorted(expected)]), critical=False)
          .add_extension(x509.BasicConstraints(ca=False, path_length=None), critical=True)
          .add_extension(x509.ExtendedKeyUsage([x509.ExtendedKeyUsageOID.SERVER_AUTH]), critical=False)
          .sign(key, hashes.SHA256()))
  pem = cert.public_bytes(serialization.Encoding.PEM)
  private_write(cert_path, pem)
  return cert_path, key_path, pem


def enrollment(address: ipaddress.IPv4Interface, *, state: Path = STATE) -> LANEnrollment:
  cert, key, pem = tls_identity(state, address.network, datetime.now(UTC))
  endpoint = f"{address.ip}:{PORT}"
  configuration = state / "lan.json"
  configuration_bytes = json.dumps({
    "bind": endpoint, "scope": str(address.network), "interface": WIFI,
    "certificate": str(cert), "private_key": str(key), "browser_viewer": True,
  }).encode()
  private_write(configuration, configuration_bytes)
  private_write(state / "viewer-enrollment.json", json.dumps({
    "schema": 1, "host": str(address.ip), "port": PORT, "endpoint": f"https://{endpoint}/v1/pair",
    "certificate_pem": pem.decode("ascii"),
  }).encode())
  return LANEnrollment.load(configuration, ROOT)


def main() -> None:
  os.nice(5)
  stop = threading.Event()
  for signum in (signal.SIGINT, signal.SIGTERM):
    signal.signal(signum, lambda *_: stop.set())
  try:
    private_directory(STATE)
    lock = os.open(STATE / "sender.lock", os.O_CREAT | os.O_RDONLY | os.O_NOFOLLOW | os.O_CLOEXEC | os.O_NONBLOCK, 0o600)
  except OSError:
    cloudlog.exception("NaruPilot Mirror data directory unavailable")
    stop.wait()
    return

  with os.fdopen(lock, "rb") as lock_file:
    # The native children inherit only this lock, never the TLS key or a
    # control socket. A supervisor crash cannot overlap a draining encoder.
    while not stop.is_set():
      try:
        fcntl.flock(lock_file, fcntl.LOCK_EX | fcntl.LOCK_NB)
        break
      except BlockingIOError:
        stop.wait(RETRY_SECONDS)
    else:
      return

    args = argparse.Namespace(
      managed=True, owner_lock=lock_file.fileno(), go_binary=str(BRIDGE), go_workdir=ROOT, http_listen=DEFAULT_HTTP_LISTEN,
      publisher_listen=DEFAULT_PUBLISHER_LISTEN, mici_socket=CONTROL_SOCKET, ui_socket=str(UI_SOCKET),
      encoder_backend="native-v4l2", encoder_binary=ENCODER, v4l2_device=PRODUCT_DEVICE,
      ready_timeout=10.0, synthetic=False, road_source="nv12", encoder=None, ffmpeg=None,
      poll_interval=0.01, demand_poll_interval=0.20,
    )
    # VisionIPC clients hold a reader slot after logical release. Reuse them
    # across network generations and never acquire a camera without demand.
    road = VisionIpcRoadSource()
    driver = DriverFeedSource(VisionIpcCabinReader(), CabinVideoOnly())
    while not stop.is_set():
      address = wifi_address()
      try:
        validate_helper_runtime(ENCODER)
        if UI_SOCKET.is_socket():
          UI_SOCKET.unlink()
        lan = enrollment(address) if address else None
        if lan is None:
          (STATE / "viewer-enrollment.json").unlink(missing_ok=True)

        renewal = None
        if lan is not None:
          from cryptography import x509
          cert = x509.load_pem_x509_certificate(private_read(lan.certificate))
          renewal = cert.not_valid_after_utc - timedelta(days=7)

        def network_status(address=address, renewal=renewal):
          if wifi_address() != address:
            return "Wi-Fi address changed"
          if renewal is not None and datetime.now(UTC) >= renewal:
            return "LAN identity renewal"
          return None

        _run_generation(args, stop, lan, network_status=network_status, managed_road=road, managed_driver=driver)
      except EncoderShutdownPending:
        cloudlog.warning("Mirror awaiting encoder shutdown before recovery")
        return
      except LANAddressLost:
        stop.wait(0.5)
        continue
      except (OSError, ImportError, ValueError, NativeV4L2Error):
        cloudlog.exception("NaruPilot Mirror generation could not start")
      stop.wait(RETRY_SECONDS)
