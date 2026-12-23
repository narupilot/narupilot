"""Preserve Hyundai non-PCM button intent across the card → selfdrived → controlsd round trip."""
from opendbc.car import DT_CTRL
from opendbc.car.structs import car

Button = car.CarState.ButtonEvent.Type
SET_BUTTONS = (Button.accelCruise, Button.decelCruise)


def mapped_cruise(cp, channel):
  return channel == "dev" and cp.brand == "hyundai" and cp.openpilotLongitudinalControl and not cp.pcmCruise


def resume_requested(events, mapped):
  # Hyundai + is an initial SET request, never a request to restore history.
  return any(b.type == Button.resumeCruise or (b.type == Button.accelCruise and not mapped) for b in events)


class HyundaiEngagement:
  def __init__(self):
    self.pressed: int | None = None
    self.released: int | None = None
    self.release_frame = -100

  def update(self, cs, sm):
    # CC.enabled tracks selfdrive engagement even during gas override. MADS
    # lateral-only operation does not set it. Never synthesize buttonEnable.
    events = cs.buttonEvents
    age = (sm.frame - self.release_frame) * DT_CTRL
    if sm['carControl'].enabled:
      button = self.released
      self.pressed = self.released = None
      return button if age <= .5 else None

    permit = (cs.canValid and cs.cruiseState.available and not cs.brakePressed
              # onroadEvents also publishes on changes, so its rate can exceed 1 Hz.
              and sm.all_checks(['carControl']) and sm.alive['onroadEvents'] and sm.valid['onroadEvents']
              and not any(e.noEntry or e.userDisable or e.immediateDisable or e.softDisable for e in sm['onroadEvents']))
    if not permit or age > .5 or any(b.type in (Button.cancel, Button.mainCruise) for b in events):
      self.released = None

    if not permit or len(events) > 1:
      self.pressed = None
    elif events:
      event = events[0]
      if event.pressed and event.type in SET_BUTTONS:
        if self.pressed != event.type.raw:
          self.pressed = event.type.raw if self.pressed is None and age > .1 else None
      elif not event.pressed and event.type.raw == self.pressed and cs.buttonEnable:
        self.released = self.pressed
        self.release_frame = sm.frame
        self.pressed = None
        return None
      else:
        self.pressed = None
    cs.buttonEnable = False
    return None
