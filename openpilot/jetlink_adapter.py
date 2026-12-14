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
