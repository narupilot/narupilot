"""Only the optional Mirror supervisor is restarted after a crash."""

import time

from openpilot.common.swaglog import cloudlog
from openpilot.system.manager.process import PythonProcess


class MirrorProcess(PythonProcess):
  retry_at = 0.
  started_at = 0.
  retry_delay = 5.

  def _backoff(self, now: float) -> None:
    self.retry_at = now + self.retry_delay
    self.retry_delay = min(60., 2 * self.retry_delay)

  def start(self) -> None:
    # Called only while manager still wants Mirror. Never join a live child
    # or sleep in the manager loop, including during an asynchronous stop.
    now = time.monotonic()
    if self.proc is not None:
      if self.proc.exitcode is None:
        return
      requested = self.shutting_down
      self.stop()
      if not requested:
        if now - self.started_at >= 60.:
          self.retry_delay = 5.
        self._backoff(now)
        return
    if now < self.retry_at:
      return
    try:
      super().start()
      self.started_at = now
    except OSError:
      self.proc = None
      self._backoff(now)
      cloudlog.exception("Mirror launch deferred")
