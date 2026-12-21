"""Optional read-only CAN observer. No control subscribers or actuator messages."""
from collections import deque
import hashlib
import math
import os
import signal
from pathlib import Path
import time

from opendbc.narupilot.cluster import HONDA, HYUNDAI_CAN, HYUNDAI_FD, MQB, RIVIAN, observation, quantum
from opendbc.narupilot.speed import decode as decode
from openpilot.selfdrive.locationd.speed_data import observation_platform, OBSERVE, supported
from openpilot.selfdrive.locationd.speed_data.learner import Learner
from openpilot.selfdrive.locationd.speed_data.session import cache_path as cache_path, open_session
from openpilot.selfdrive.locationd.speed_data.temporary import TripCorrection


def eligible(cs):
  return (cs.canValid and str(cs.gearShifter) == 'drive' and not cs.standstill and not cs.espActive
          and not cs.brakePressed and math.isfinite(cs.aEgo) and abs(cs.aEgo) < 3.5)


LAYOUTS = {"honda-digital": HONDA, "honda-accord": HONDA, "honda-bosch": HONDA, "hyundai-canfd-byte8": HYUNDAI_FD,
           "hyundai-can": HYUNDAI_CAN, "vw-mqb": MQB, "rivian": RIVIAN}


class Observer:
  def __init__(self, learner: Learner, bus: int):
    self.learner = learner
    self.trip = TripCorrection(learner.quantum)
    self.bus = bus
    self.layout = LAYOUTS[OBSERVE[learner.platform]]
    self.pair = (self.layout.wheel, self.layout.cluster)
    self.cluster_bus = 1 if self.layout == RIVIAN else bus
    self.unit_at = -1.
    self.wheels: deque[tuple[float, float]] = deque(maxlen=20)
    self.consumed = -1.
    self.offset = 0.
    self.trip_transition = False
    self.last_speed: float | None = None
    self.last_display_time = -1.
    self.last_bands: set[int] = set()
    self.last_default: set[int] = set()
    self.return_band: int | None = None
    self.return_anchor = 0.
    self.last: dict[int, tuple[float, int, float]] = {}

  def invalidate(self):
    self.unit_at = -1.
    self.wheels.clear()
    self.last.clear()
    self.learner.interrupt()
    self.trip.reset()

  def receive(self, event):
    if not event.valid:
      self.invalidate()
      return
    for frame in event.can:
      address = frame.address
      if address not in (*self.pair, self.layout.unit):
        continue
      if frame.src != (self.bus if address == self.layout.wheel else self.cluster_bus):
        continue
      t = event.logMonoTime * 1e-9
      if address == self.layout.unit:
        if quantum(self.layout, frame.dat) != self.learner.quantum or t < self.unit_at:
          self.invalidate()
          continue
        self.unit_at = t
        if address != self.layout.cluster:
          continue
      row = observation(self.layout, address, frame.dat, self.learner.quantum)
      if row is None:
        self.invalidate()
        continue
      number, counter, modulus = row
      prev = self.last.get(address)
      limit = .23 if self.layout == HYUNDAI_CAN and address == self.layout.cluster else .15
      if prev and (not 0 <= t-prev[0] <= limit or (modulus and (counter-prev[1]) % modulus != 1)):
        self.invalidate()
        continue
      self.last[address] = (t, counter, number)
      if address == self.pair[0]:
        self.wheels.append((t, number))

  def sample(self, now, valid, requested):
    wheel = self.last.get(self.pair[0])
    cluster = self.last.get(self.pair[1])
    if (not valid or not wheel or not cluster or not 0 <= now-wheel[0] < .08
        or not 0 <= now-cluster[0] < self.layout.max_age
        or (self.layout == HYUNDAI_CAN and not 0 <= now-self.unit_at < .15)):
      self.trip.reset()
      self.learner.interrupt()
      return None, None
    x, y = wheel[2], int(cluster[2])
    # A 10 Hz cluster sample can span several 20 Hz display ticks.
    if cluster[0] > self.consumed:
      nearest = min(self.wheels, key=lambda item: abs(item[0]-cluster[0]), default=(wheel[0], x))
      if abs(nearest[0]-cluster[0]) <= .03:
        self.learner.observe(cluster[0], nearest[1], y*self.learner.quantum)
        self.trip.observe(cluster[0], nearest[1], y*self.learner.quantum)
        self.consumed = cluster[0]
    # Display uses the current wheel sample, never the historical alignment buffer.
    display = self.learner.display(x, y*self.learner.quantum) if requested else None
    return y, display

  def transition(self, now, wheel, target):
    # Change only the display offset. While moving, never remove more
    # correction against the direction of travel than the speed change.
    previous = self.last_speed
    dt = now-self.last_display_time
    self.last_speed, self.last_display_time = wheel, now
    if previous is None or not 0 <= dt < .15:
      self.offset = 0.
      return wheel
    step = wheel-previous
    rate = max(.9*abs(step), 2.*dt)
    change = min(rate, max(-rate, target-wheel-self.offset))
    if step and change*step < 0:
      change = math.copysign(min(abs(change), .9*abs(step)), change)
    self.offset += change
    return wheel+self.offset

  def update_display(self, state, now, valid, identified, requested, fallback=None):
    # Learn even with Wheel Sensors selected. Training seeds alone cannot authorize display.
    raw_speed, available = self.sample(now, valid, identified)
    state.observed = raw_speed is not None
    state.ready = identified and self.learner.ready
    state.partial = identified and self.learner.qualified and not state.ready
    state.returnOffset = 0.
    base = self.last[self.pair[0]][2] if raw_speed is not None and fallback is None else fallback
    default = self.learner.default_curve
    state.defaultModel = bool(identified and default and not self.learner.qualified)
    bands = self.learner.approved.copy()
    default_bands = set(range(int(default.wheel[0])+5, int(default.wheel[-1]), 10)) if default else set()
    bands.update(default_bands)
    was_trip = self.trip_transition
    self.trip_transition = False
    state.temporary = False
    if raw_speed is None or base is None or not math.isfinite(base) or not 0 <= base <= 255:
      self.last_speed = self.return_band = None
      self.offset = 0.
      available = None
    else:
      c = int(base//10)*10+5
      raw = raw_speed*self.learner.quantum
      if available is not None:
        # Use the same axis as the unmodified UI fallback (filtered vEgo).
        available = self.learner.display(base, raw)
      if (requested and available is None and supported(self.learner.platform) and
          self.learner.reasons.get(c) not in ("accuracy", "convergence", "drift") and
          c not in bands and c not in self.learner.quarantined and c not in self.last_bands and self.return_band is None):
        available = self.trip.display(now, base, raw)
        state.temporary = available is not None
        self.trip_transition = state.temporary
      if not requested:
        self.last_speed = self.return_band = None
        self.offset = 0.
      elif available is not None:
        self.return_band = None
        if self.last_speed is None and c in self.last_bands:
          self.offset = available-base
          self.last_speed, self.last_display_time = base, now
        available = self.transition(now, base, available)
      else:
        # Decay only the previous visual offset on a statistical withdrawal
        # within the SAME band. Never query a revoked model for a new target.
        if c in self.last_bands:
          self.return_anchor = self.offset
        if (was_trip and self.offset and 3 <= base <= 255 and 0 <= raw < 255
            and abs(base+self.offset-raw) <= 1.5*self.learner.quantum):
          self.transition(now, base, base)
          self.trip_transition = bool(self.offset)
          state.returnOffset = self.offset/3.6
        elif (c not in bands and (c in self.last_bands or c == self.return_band)
            and (self.learner.reasons.get(c) in ("convergence", "accuracy") or c in self.last_default or c == self.return_band)
            and self.offset and abs(base+self.return_anchor-raw) <= 1.5*self.learner.quantum):
          self.transition(now, base, base)
          state.returnOffset = self.offset/3.6
          self.return_band = c
        else:
          self.offset = 0.
          self.return_band = None
          self.last_speed, self.last_display_time = base, now
    self.last_default = default_bands
    self.last_bands = bands
    state.validated = available is not None and not state.temporary
    state.active = requested and available is not None
    state.clusterSpeed = available / 3.6 if requested and available is not None else 0.
    return raw_speed


def main():
  from opendbc.narupilot.cluster import hyundai_fd_bus
  from opendbc.car.structs import car
  from openpilot.cereal import messaging
  from openpilot.common.hardware import PC
  from openpilot.common.hardware.hw import Paths
  from openpilot.common.params import Params

  stopping = False

  def stop(signum, frame):
    nonlocal stopping
    stopping = True

  signal.signal(signal.SIGTERM, stop)
  parent = os.getppid()
  params = Params()
  raw = params.get("CarParams")
  if not raw:
    return
  with car.CarParams.from_bytes(raw) as cp:
    platform = observation_platform(cp)
    layout = LAYOUTS.get(OBSERVE.get(platform, ""))
    if layout is None:
      return
    if layout == HONDA:
      from opendbc.car.honda.hondacan import CanBus as HondaBus
      bus = HondaBus(cp).pt
    elif layout == MQB:
      from opendbc.car.volkswagen.values import CanBus as VWBus
      bus = VWBus(cp).pt
    elif layout in (HYUNDAI_CAN, RIVIAN):
      bus = 0
    else:
      bus = hyundai_fd_bus(cp)
      if bus is None:
        return
    # No VIN, addresses or firmware bytes in the public state or filenames.
    versions = sorted((int(f.address), int(f.subAddress), bytes(f.fwVersion).hex()) for f in cp.carFw)
    firmware = hashlib.sha256(repr(versions).encode()).hexdigest()
    vin = cp.carVin
  sm = messaging.SubMaster(['carState', 'deviceState'], poll='carState')
  sock = messaging.sub_sock('can')
  pm = messaging.PubMaster(['speedStateSP'])
  start = time.monotonic()
  while not sm.seen['deviceState'] and time.monotonic()-start < 3:
    sm.update(100)
  drive = sm['deviceState'].startedMonoTime
  if not drive or not sm['deviceState'].started:
    return
  step = quantum(layout, b"")
  if layout.unit is not None:
    unit_bus = 1 if layout == RIVIAN else bus
    deadline = time.monotonic() + 2
    while time.monotonic() < deadline:
      readings = [quantum(layout, f.dat) for e in messaging.drain_sock(sock) if e.valid for f in e.can
                  if f.src == unit_bus and f.address == layout.unit]
      if readings and readings[-1] is not None:
        step = readings[-1]
        break
      time.sleep(.02)
  if step is None:
    return
  root = Path(Paths.comma_home() if PC else "/data") / "speedd"
  learner, cache = open_session(root, platform, vin, firmware, step, drive)
  observer = Observer(learner, bus)
  publish = 0.
  requested = False
  last_read = -1.
  try:
    while not stopping and os.getppid() == parent and sm['deviceState'].started and sm['deviceState'].startedMonoTime == drive:
      sm.update(100)
      for event in messaging.drain_sock(sock):
        observer.receive(event)
      now = time.monotonic()
      if not sm.alive['deviceState'] and now-start > 6:
        return
      if now < publish:
        continue
      publish = now + .045
      if now-last_read > .5:
        requested = params.get("SpeedSource", return_default=True) == 1
        last_read = now
      valid = sm.all_checks(['carState','deviceState']) and eligible(sm['carState'])
      msg = messaging.new_message('speedStateSP', valid=True)
      state = msg.speedStateSP
      state.platform = platform
      # The UI can record a preference without a VIN. Never persist or apply
      # personalized data without the vehicle-specific cache identity.
      state.supported = supported(platform)
      raw_speed = observer.update_display(state, now, valid, cache is not None, requested, sm['carState'].vEgo*3.6)
      state.rawByte = (raw_speed or 0) if layout != MQB else 0
      state.rawCode = raw_speed or 0
      state.coverage = learner.coverage
      state.progress = learner.progress
      state.samples = learner.count
      state.matchRate = learner.matches/max(1, learner.count)
      state.meanError = learner.total/max(1, learner.count)
      state.maxError = learner.worst * learner.quantum
      state.trips = len(learner.trips)
      state.shifted = learner.shifted
      pm.send('speedStateSP', msg)
      if cache:
        learner.save(cache, now)
  finally:
    if cache:
      learner.save(cache, time.monotonic(), closing=True)


if __name__ == '__main__':
  main()
