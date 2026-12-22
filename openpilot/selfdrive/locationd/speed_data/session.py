"""Local speed learning storage. Restored data always requires live validation."""
import hashlib
import json
import math
import os
import re
import secrets
import tempfile
from pathlib import Path

from openpilot.selfdrive.locationd.speed_data.learner import Learner

SCHEMA = 1
MAX_BYTES = 4 * 1024 * 1024
MIN_ANCHORS = 2
MAX_RECORDS = 256
HEX = re.compile(r"[0-9a-f]{64}")


def digest(value) -> str:
  return hashlib.sha256(json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode()).hexdigest()


def cache_path(root: Path, platform: str, vin: str) -> Path | None:
  if (not isinstance(vin, str) or not re.fullmatch(r"[A-HJ-NPR-Z0-9]{17}", vin)
      or len(set(vin)) < 3 or vin.endswith('XXXXXX')):
    return None
  # Retain the existing VIN filename derivation.
  return root / (hashlib.sha256((platform + "\0" + vin).encode()).hexdigest() + ".json")


def drive_id(started_mono_time: int) -> str:
  try:
    boot = Path('/proc/sys/kernel/random/boot_id').read_text().strip()
  except OSError:
    boot = ''
  return f"{boot}:{started_mono_time}" if boot else str(started_mono_time)


def anchors(firmware) -> dict[str, str]:
  # Hash addresses and versions separately. Duplicate addresses with different
  # versions are ambiguous and cannot be used as identity evidence.
  found, ambiguous = {}, set()
  if not isinstance(firmware, (list, tuple)):
    return {}
  for row in firmware:
    try:
      address, sub, version = row
      if type(address) is not int or type(sub) is not int or not 0 <= address <= 0xFFFFFFFF or not 0 <= sub <= 255:
        continue
      if not isinstance(version, str) or not version or len(version) > 4096 or len(version) % 2:
        continue
      if not re.fullmatch(r'[0-9a-fA-F]+', version):
        continue
      key = digest(['ecu', address, sub])
      value = digest(['version', address, sub, version.lower()])
      if key in found and found[key] != value:
        ambiguous.add(key)
      found[key] = value
    except (TypeError, ValueError):
      continue
  # Conflicting versions are evidence of ambiguity, not missing data.
  return {} if ambiguous else dict(sorted(found.items()))


def compatible(a: dict, b: dict) -> bool:
  return all(a[k] == b[k] for k in a.keys() & b.keys())


def _read(path: Path, primary: Path | None = None):
  # A backup or pending record is bound to the primary filename.
  primary = primary or (path if path.suffix == '.json' else path.with_suffix('.json'))
  try:
    if path.stat().st_size > MAX_BYTES or path.is_symlink():
      return None
    envelope = json.loads(path.read_text())
    if not isinstance(envelope, dict) or set(envelope) != {'record', 'sha256'}:
      return None
    record = envelope['record']
    if not isinstance(record, dict) or digest(record) != envelope['sha256']:
      return None
    if set(record) != {'schema', 'name', 'identity', 'data'} or record['schema'] != SCHEMA or record['name'] != primary.name:
      return None
    identity = record['identity']
    if (not isinstance(identity, dict) or set(identity) != {'scope', 'platform', 'step', 'vin', 'anchors', 'pending'}
        or identity['scope'] not in ('vin', 'ecu', 'platform') or not isinstance(identity['platform'], str)
        or type(identity['step']) not in (int, float) or not math.isfinite(identity['step']) or identity['step'] <= 0
        or type(identity['pending']) is not bool):
      return None
    vin, ecu = identity['vin'], identity['anchors']
    if vin is not None and (not isinstance(vin, str) or not HEX.fullmatch(vin)):
      return None
    if (identity['scope'] == 'vin') != (vin is not None):
      return None
    if not isinstance(ecu, dict) or len(ecu) > 1024 or not all(
        isinstance(k, str) and isinstance(v, str) and HEX.fullmatch(k) and HEX.fullmatch(v) for k, v in ecu.items()):
      return None
    if (identity['scope'] == 'ecu' and len(ecu) < MIN_ANCHORS) or (identity['pending'] and identity['scope'] != 'vin'):
      return None
    if not isinstance(record['data'], dict):
      return None
    return record
  except (OSError, ValueError, TypeError, OverflowError, RecursionError):
    return None


def _load(path: Path):
  return _read(path) or _read(path.with_suffix('.bak'))


def _restore(learner, record) -> bool:
  try:
    learner.restore_data(record['data'])
    return True
  except Exception:
    # Deserialization can also fail in the numeric solver on damaged data.
    return False


def _claim(path: Path, vin: str) -> bool:
  # A provisional record may be promoted to at most one VIN. Never modify
  # its learning payload. An incomplete claim fails closed.
  claim = path.with_suffix('.claim')
  try:
    fd = os.open(claim, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
  except FileExistsError:
    try:
      return not claim.is_symlink() and claim.read_text() == vin
    except OSError:
      return False
  except OSError:
    return False
  try:
    with os.fdopen(fd, 'w') as f:
      f.write(vin)
      f.flush()
      os.fsync(f.fileno())
    _sync_dir(claim.parent)
    return True
  except OSError:
    return False


def _sync_dir(root: Path):
  fd = os.open(root, os.O_RDONLY | os.O_DIRECTORY)
  try:
    os.fsync(fd)
  finally:
    os.close(fd)


def _matching_ecu(root: Path, prefix: str, platform: str, step: float, ecu: dict):
  if len(ecu) < MIN_ANCHORS:
    return []
  try:
    paths = set(root.glob(f"ecu-{prefix}-*.json"))
    paths.update(p.with_suffix('.json') for p in root.glob(f"ecu-{prefix}-*.bak"))
  except OSError:
    return []
  if len(paths) > MAX_RECORDS:
    return []
  matches = []
  for path in paths:
    record = _load(path)
    if not record:
      continue
    ident = record['identity']
    stored = ident['anchors']
    if (ident['scope'] == 'ecu' and ident['platform'] == platform and ident['step'] == step
        and compatible(stored, ecu) and len(stored.keys() & ecu.keys()) >= MIN_ANCHORS):
      matches.append((path, record))
  return matches


def open_session(root: Path, platform: str, vin: str, firmware: list, step: float, drive: int) -> tuple[Learner, Path | None]:
  learner = Learner(platform, drive_id(drive), quantum=step)
  learner.restore_status = 'new'
  learner.save_status = 'idle'
  ecu = anchors(firmware)
  vin_path = cache_path(root, platform, vin)
  prefix = digest([platform, step])[:32]
  vin_hash = vin_path.stem if vin_path else None
  identity = {'scope': 'vin' if vin_hash else 'ecu' if len(ecu) >= MIN_ANCHORS else 'platform',
              'platform': platform, 'step': step, 'vin': vin_hash, 'anchors': ecu, 'pending': False}
  learner.identity_scope = identity['scope']
  suffix = 'mph' if step == 1.609344 else 'kph' if step == 1. else f"q-{digest(step)[:12]}"
  matches = _matching_ecu(root, prefix, platform, step, ecu)
  if vin_path:
    assert vin_hash is not None
    path = vin_path.with_name(f"ts1-{vin_path.stem}-{suffix}.json")
    sources = ((path, 'restored'), (path.with_suffix('.bak'), 'backup'),
               (path.with_suffix('.pending'), 'provisional'), (path.with_suffix('.pending-bak'), 'backup'))
    for source, status in sources:
      if source.exists() or source.is_symlink():
        learner.restore_status = 'invalid'
      record = _read(source, path)
      if not record:
        continue
      stored = record['identity']
      if (stored['scope'] == 'vin' and stored['vin'] == vin_hash and stored['platform'] == platform
          and stored['step'] == step and compatible(stored['anchors'], ecu) and _restore(learner, record)):
        identity['pending'] = stored['pending']
        identity['anchors'] = stored['anchors']
        learner.restore_status = 'provisional' if stored['pending'] and status == 'restored' else status
        learner._speed_session = (path, identity, -1e6, ecu)
        return learner, path
    # A unique ECU match can be associated with one VIN. Platform-only
    # snapshots are never promoted.
    if len(matches) == 1 and _claim(matches[0][0], vin_hash) and _restore(learner, matches[0][1]):
      identity['pending'] = True
      learner.restore_status = 'provisional'
    learner._speed_session = (path, identity, -1e6, ecu)
    return learner, path
  if len(ecu) >= MIN_ANCHORS:
    usable = [(p, r) for p, r in matches if not p.with_suffix('.claim').exists()]
    if len(usable) == 1:
      path, record = usable[0]
      if not _restore(learner, record):
        backup = _read(path.with_suffix('.bak'))
        stored = backup['identity'] if backup else {}
        if (backup and stored.get('scope') == 'ecu' and stored.get('platform') == platform and stored.get('step') == step
            and compatible(stored['anchors'], ecu) and len(stored['anchors'].keys() & ecu.keys()) >= MIN_ANCHORS
            and _restore(learner, backup)):
          record = backup
          learner.restore_status = 'backup'
        else:
          usable = []
      if usable:
        identity['anchors'] = record['identity']['anchors']
        if learner.restore_status != 'backup':
          learner.restore_status = 'restored' if _read(path) else 'backup'
    if len(usable) != 1:
      # Ambiguous matches receive a separate record and cannot be reused
      # confidently on a subsequent drive.
      path = root / f"ecu-{prefix}-{secrets.token_hex(16)}.json"
      if matches:
        learner.restore_status = 'invalid'
  else:
    # This is a quarantine for observations with insufficient identity.
    # It is never eligible for VIN promotion.
    path = root / f"platform-{prefix}.json"
    for source, status in ((path, 'restored'), (path.with_suffix('.bak'), 'backup')):
      if source.exists() or source.is_symlink():
        learner.restore_status = 'invalid'
      record = _read(source, path)
      if (record and record['identity']['scope'] == 'platform' and record['identity']['platform'] == platform
          and record['identity']['step'] == step and compatible(record['identity']['anchors'], ecu) and _restore(learner, record)):
        learner.restore_status = status
        break
  learner._speed_session = (path, identity, -1e6, ecu)
  return learner, path


def save_session(learner: Learner, path: Path | None, now: float, closing=False) -> bool:
  session = getattr(learner, '_speed_session', None)
  if path is None or session is None or path != session[0]:
    if path is not None:
      learner.save_status = 'failed'
    return False
  _, identity, written, observed = session
  if not closing and now-written < 300:
    return False
  tmp = None
  try:
    data = learner.snapshot()
    if not data or not (data.get('bands') or data.get('trips')):
      return False
    identity = dict(identity)
    if learner.qualified and identity['scope'] != 'platform' and compatible(identity['anchors'], observed):
      identity['anchors'] = identity['anchors'] | observed
    target = path
    if identity['pending']:
      if learner.qualified:
        identity['pending'] = False
      else:
        target = path.with_suffix('.pending')
    record = {'schema': SCHEMA, 'name': path.name, 'identity': identity, 'data': data}
    payload = json.dumps({'record': record, 'sha256': digest(record)}, sort_keys=True, allow_nan=False)
    if len(payload.encode()) > MAX_BYTES:
      learner.save_status = 'failed'
      return False
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile('w', dir=target.parent, delete=False) as f:
      tmp = Path(f.name)
      f.write(payload)
      f.flush()
      os.fsync(f.fileno())
    # A backup may be the only usable record after recovery. Keep it until
    # the recovered state has been written successfully.
    recovering = learner.restore_status == 'backup' and written == -1e6
    if _read(target) and not recovering:
      os.replace(target, target.with_suffix('.bak') if target.suffix == '.json' else target.with_suffix('.pending-bak'))
    os.replace(tmp, target)
    _sync_dir(target.parent)
    learner._speed_session = (path, identity, now, observed)
    learner.save_status = 'saved'
    return True
  except (OSError, ValueError, TypeError, OverflowError, RecursionError):
    learner.save_status = 'failed'
    return False
  finally:
    if tmp:
      try:
        tmp.unlink(missing_ok=True)
      except OSError:
        pass
