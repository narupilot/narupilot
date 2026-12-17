"""Offer frames to the local sender only when its UI source has demand."""

import atexit
import time
from collections.abc import Callable

from .paths import UI_SOCKET

_adapter = None
_retry_at = 0.0
_private_frame = False



def begin_frame() -> None:
  global _private_frame
  _private_frame = False


def protect_frame() -> None:
  global _private_frame
  _private_frame = True


def capture(read_screen: Callable[[], object]) -> None:
  global _adapter, _retry_at
  if _private_frame:
    return
  now = time.monotonic()
  if now < _retry_at:
    return
  try:
    if _adapter is None:
      from openpilot.third_party.naru_mirror.zoompilot.ui_source import UiFrameSourceAdapter

      adapter = UiFrameSourceAdapter(str(UI_SOCKET), initially_active=False)
      adapter.start()
      atexit.register(adapter.close)
      _adapter = adapter
    _adapter.capture_if_active(read_screen)
  except Exception:
    _retry_at = now + 5
