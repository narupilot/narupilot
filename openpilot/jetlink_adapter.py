# Adapted from Jetlink v0.11.0 docs/porting.md (see jetlink_repo/LICENSE).
import functools
import os

API = 4              # the jetlink.openpilot API this adapter is written to
OWNER = 'jetlinkd'   # manager's name for the gadget owner

def _adapter_class():
  from dataclasses import replace
  from jetlink.openpilot.stock import Stock

  class Adapter(Stock):
    KEYS = replace(Stock.KEYS, big_model='Jetlink_BigModel',
                   catalog='Jetlink_ModelCache', select='ModelManager_DownloadRef')
    IN_CONTROL_SERVICES = (*Stock.IN_CONTROL_SERVICES, 'selfdriveStateSP')

    def engaged(self, sm):
      mads = sm['selfdriveStateSP'].mads
      return super().engaged(sm) or mads.enabled or mads.active

  return Adapter

def adapter():
  return _adapter_class()()

def owner_config():
  return _adapter_class().owner_config()

def main():
  _adapter_class().main()

def link_on() -> bool:
  """The Jetlink setting, read as a file, so it works with no jetlink at all."""
  prefix = os.environ.get('OPENPILOT_PREFIX', '')
  root = os.environ.get('PARAMS_ROOT') or ('/data/params' if os.path.isfile('/AGNOS') else
                                           os.path.expanduser(f'~/.comma{prefix}/params'))
  try:
    with open(os.path.join(root, os.environ.get('OPENPILOT_PREFIX', 'd'), 'JetlinkLink')) as f:
      return f.read().strip() in ('1', '2')
  except (OSError, UnicodeError):
    return False

def compatible_bundle(model):
  """The SDK may hand the same frame back to the local runner, without remapping it."""
  return (set(model.vision_input_names) == {'img', 'big_img'} and model.desire_key.startswith('desire')
          and model.constants.DESIRE_LEN == 8 and model.constants.MODEL_FREQ == 20)


def _cloudlog():
  from openpilot.common.swaglog import cloudlog
  return cloudlog

@functools.cache
def hooks():
  """What every hook line calls, one per process. Never raises."""
  try:
    from jetlink.openpilot.hooks import Hooks
    return Hooks(API, adapter, link_on=link_on, log=_cloudlog)
  except Exception as e:
    try:
      from jetlink.openpilot.hooks import Off
    except Exception:
      return _NoJetlink(f"jetlink is missing: {e}")
    return Off(str(e), link_on=link_on)

def should_run(started, params, CP) -> bool:
  return hooks().should_run(started, params, CP)

class _NoJetlink:
  """The hooks with no usable jetlink checkout: the link off on every one."""
  def __init__(self, why): self._why = why
  def should_run(self, started, params, CP): return False
  def status(self): return None
  def reason(self): return self._why if link_on() else None
  def prepare(self, chestnut): return False
  def handed_over(self, model): return False
  def state(self, model): return 'none'
  def shutdown_step(self, should_shutdown, reason=''): return should_shutdown
  def runtime(self): return None
  def swap_events(self, tick_s): return None
  def lists_big_models(self): return False
  def big_catalog(self, selector): return None
  def listed_ref(self, ref): return None
  def model_state(self, ref): return None
  def request_shutdown(self, reason=''): return False
  def shutdown_pending(self): return False


class UsbLease:
  """Manager owns the saved setting, so even SIGKILL of jetlinkd is recoverable."""
  KEY = 'JetlinkAdbRestore'
  # AGNOS's adb-param-watcher asynchronously stops adbd and unbinds g1.
  ADB_TIMEOUT = 10
  INIT_TIMEOUT = 90  # allow both SDK root operations (gadget and NCM) plus retries

  def __init__(self, params, gadget):
    self.params = params
    self.gadget = gadget
    self.pending = False
    self.mode = None
    self.deadline = 0.
    self.failed = False

  @staticmethod
  def _bound(udc):
    try:
      return bool(udc.read_text().strip())
    except FileNotFoundError:
      return False

  def ready(self, proc, now, mode, started):
    """Poll without blocking the manager loop. Never infer protocol readiness here."""
    if self.failed or mode not in (1, 2):
      return False
    if not self.pending:
      if self.params.get(self.KEY):
        # Manager restarted with a durable receipt. Recover before acquiring again.
        self.restore()
        return False
      saved = 2 if self.params.get_bool('AdbEnabled') else 1
      self.params.put(self.KEY, saved, block=True)
      if self.params.get(self.KEY) != saved:
        raise OSError('cannot persist ADB restore setting')
      self.pending = True
      self.deadline = now + self.ADB_TIMEOUT
    if self.params.get_bool('AdbEnabled'):
      self.params.put_bool('AdbEnabled', False, block=True)
    if proc is None:
      if self.params.get_bool('AdbEnabled') or self._bound(self.gadget.GADGET_PATH.parent / 'g1/UDC'):
        if now >= self.deadline:
          self.failed = True
        return False
      self.mode = mode
      self.deadline = now + self.INIT_TIMEOUT
      return True
    if self.mode != mode:
      self.mode = mode
      self.deadline = now + self.INIT_TIMEOUT
    # Never interrupt an onroad modeld loan based on a setup diagnostic.
    if self.deadline and now >= self.deadline:
      if started and self.gadget.bound_udc():
        return True
      # No host, engine or HELLO is required for a working USB gadget.
      status = self.gadget.owner_status() or {}
      if (status.get('pid') != proc.pid or not self.gadget.owner_alive(status) or status.get('error')
          or not self.gadget.link_configured() or self.gadget.built_for_ios() != (mode == 2)
          or (mode == 2 and (not self.gadget.bound_udc() or not (status.get('net') or '').startswith('ok ')))
          or (mode == 1 and not self.gadget.bound_udc() and not status.get('dormant'))):
        self.failed = True
        return False
      self.deadline = 0.
    return True

  def restore(self):
    import fcntl
    saved = self.params.get(self.KEY)
    if saved is None:
      self.pending = False
      return
    if saved not in (1, 2):
      raise OSError('invalid ADB restore setting')
    # An orphaned live SDK owner must finish first. Only release Jetlink's UDC.
    lock = self.gadget.OWNER_LOCK
    lock.parent.mkdir(parents=True, exist_ok=True)
    with lock.open('a') as fd:
      fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
      udc = self.gadget.GADGET_PATH / 'UDC'
      if self._bound(udc):
        udc.write_text('\n')
        if self._bound(udc):
          raise OSError('Jetlink still owns the USB controller')
      self.params.put_bool('AdbEnabled', saved == 2, block=True)
      if self.params.get_bool('AdbEnabled') != (saved == 2):
        raise OSError('ADB setting restore failed')
      self.params.remove(self.KEY)
      self.pending = False
