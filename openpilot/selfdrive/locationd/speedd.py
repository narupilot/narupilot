"""Optional read-only CAN observer. No actuator messages. Display estimates never replace physical speed."""
from collections import deque
import math
import os
import signal
from pathlib import Path
import time

from opendbc.narupilot.cluster import HONDA, HYUNDAI_CAN, HYUNDAI_FD, MQB, RIVIAN, observation, quantum
from opendbc.narupilot.speed import decode as decode
from openpilot.selfdrive.locationd.speed_data import observation_platform, OBSERVE, supported
from openpilot.selfdrive.locationd.speed_data.learner import Learner
from openpilot.selfdrive.locationd.speed_data.session import open_session, save_session
from openpilot.selfdrive.locationd.speed_data.static import StaticMap
from openpilot.selfdrive.locationd.speed_data.temporary import TripCorrection


def eligible(cs):
  return (cs.canValid and str(cs.gearShifter) == 'drive' and not cs.standstill and not cs.espActive
          and not cs.brakePressed and math.isfinite(cs.aEgo) and abs(cs.aEgo) < 3.5)


LAYOUTS = {"honda-digital": HONDA, "honda-accord": HONDA, "honda-bosch": HONDA, "hyundai-canfd-byte8": HYUNDAI_FD,
           "hyundai-can": HYUNDAI_CAN, "vw-mqb": MQB, "rivian": RIVIAN}


class Observer:
  def __init__(self, learner: Learner, bus: int):
    self.learner = learner
    self.static = StaticMap()
    self.trip = TripCorrection(learner.quantum)
    self.bus = bus
    self.layout = LAYOUTS[OBSERVE[learner.platform]]
    self.pair = (self.layout.wheel, self.layout.cluster)
    self.cluster_bus = 1 if self.layout == RIVIAN else bus
    self.unit_at = -1.
    self.wheels: deque[tuple[float, float]] = deque(maxlen=160)
    self.consumed = -1.
    self.last_model = 0
    self.offset = 0.
    self.last_speed: float | None = None
    self.last_display_time = -1.
    self.temp_target: float | None = None
    self.temp_time = -1.
    self.temp_wheel = None
    self.temp_offset = 0.
    self.last: dict[int, tuple[float, int, float]] = {}

  def invalidate(self):
    self.unit_at = -1.
    self.wheels.clear()
    self.last.clear()
    self.reset_estimates()

  def reset_estimates(self):
    self.learner.interrupt()
    self.static.reset()
    self.trip.reset()
    self.temp_wheel = self.temp_target = self.last_speed = None
    self.temp_offset = self.offset = 0.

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
      self.reset_estimates()
      return None, None
    x, y = wheel[2], int(cluster[2])
    raw = y*self.learner.quantum
    fresh = cluster[0] > self.consumed
    if fresh:
      nearest = next((row for row in reversed(self.wheels) if row[0] <= cluster[0]), (wheel[0], x))
      if not 0 <= cluster[0]-nearest[0] <= .03:
        self.reset_estimates()
        return y, None
      self.trip.observe(cluster[0], nearest[1], raw)
      self.consumed = cluster[0]
    target = self.trip.display(now, x, raw)
    self.temp_target = None
    if target == 0. and x < 3:
      self.temp_offset = -x
      self.temp_target = 0.
      self.temp_wheel = None
    elif target is not None:
      self.temp_offset = self.limit(now, x, target, self.temp_time, self.temp_wheel, self.temp_offset)
      self.temp_time, self.temp_wheel = now, x
      self.temp_target = x+self.temp_offset
    else:
      self.temp_wheel = None
    if fresh:
      self.learner.observe(cluster[0], nearest[1], raw, self.temp_target, [row for row in self.wheels if row[0] <= cluster[0]] or None)
    return y, self.learner.output if requested else None

  @staticmethod
  def limit(now, wheel, target, last_time, previous, offset):
    dt = now-last_time
    if previous is None or not 0 <= dt < .25:
      return target-wheel
    step = wheel-previous
    # Allow up to 0.3 km/h correction per nominal tick at steady creep;
    # keep the existing moving-speed limit and direction constraint.
    rate = max(.9*abs(step), (6. if wheel < 10 else 2.)*dt)
    change = min(rate, max(-rate, target-wheel-offset))
    if step and change*step < 0:
      change = math.copysign(min(abs(change), .9*abs(step)), change)
    return offset+change

  def transition(self, now, wheel, target):
    self.offset = self.limit(now, wheel, target, self.last_display_time, self.last_speed, self.offset)
    self.last_speed, self.last_display_time = wheel, now
    return wheel+self.offset

  def update_display(self, state, now, valid, identified, requested, fallback=None):
    # Identity scopes storage only. Every model must qualify on current data.
    raw_speed, personal = self.sample(now, valid, True)
    state.observed = raw_speed is not None
    state.defaultModel = state.partial = False
    state.returnOffset = state.clusterSpeed = 0.
    state.validated = state.ready = state.temporary = state.active = False
    target = personal if personal is not None else self.temp_target
    if (target is None or raw_speed is None or not supported(self.learner.platform)
        or not 0 <= target <= 255 or (fallback is not None and not 0 <= fallback <= 255)):
      self.last_speed = None
      return raw_speed
    wheel = self.last[self.pair[0]][2]
    state.validated = state.ready = personal is not None
    if requested:
      state.active = True
      state.temporary = personal is None
      if wheel < 3 and target == 0.:
        self.last_speed = None
      else:
        state.clusterSpeed = self.transition(now, wheel, target)/3.6
    else:
      self.last_speed = None
    return raw_speed


  def cruise(self, state, cs, now):
    self.static.publish(state, cs, now, self.consumed, self.learner, self.trip)

  def diagnostics(self, state, requested, fallback):
    learner = self.learner
    model = (1 if state.temporary else 2) if state.active else 0
    state.clusterRequested = requested
    state.displayModel = model
    state.modelChange = 0 if model == self.last_model else self.last_model*3+model
    self.last_model = model
    wheel = self.last.get(self.pair[0])
    state.wheelKph = wheel[2] if wheel and state.observed else -1.
    state.observedKph = state.rawCode*learner.quantum if state.observed else -1.
    state.speedBand = int(state.wheelKph//10) if state.wheelKph >= 0 else 255
    state.temporaryKph = self.temp_target if self.temp_target is not None else -1.
    state.candidateKph = learner.prediction if learner.prediction is not None else -1.
    state.approvedKph = learner.output if learner.output is not None else -1.
    state.displayKph = state.clusterSpeed*3.6 if state.active else fallback
    state.decisionMask = learner.reason
    state.approvedBands = sum(1 << i for i, b in learner.bands.items() if b.active is not None)
    state.pendingBands = sum(1 << i for i, b in learner.bands.items() if b.saved is not None)
    state.identityScope = {'vin': 1, 'ecu': 2, 'platform': 3}.get(learner.identity_scope, 0)
    state.restoreStatus = {'restored': 1, 'backup': 2, 'provisional': 3, 'invalid': 4}.get(learner.restore_status, 0)
    state.saveStatus = {'saved': 1, 'failed': 2}.get(learner.save_status, 0)
    band = learner.bands.get(learner.band)
    if band is not None:
      evidence = band.live if band.saved is not None else band.test
      state.trainingSamples = min(2**32-1, band.count+len(band.rows))
      state.validationSamples = evidence.n
      state.transitionSamples = evidence.edges
      state.validationMatch = 1-evidence.misses/evidence.n if evidence.n else -1.
      state.convergenceKph = evidence.delta
      state.validationMae = evidence.total*learner.quantum/evidence.n if evidence.n else -1.
      state.rejectionMask = band.last_rejection
      state.healthErrors = sum(e for e, _ in band.health)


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
  learner, cache = open_session(root, platform, vin, versions, step, drive)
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
      observer.diagnostics(state, requested, sm['carState'].vEgo*3.6)
      observer.cruise(state, sm['carState'], now)
      pm.send('speedStateSP', msg)
      if cache:
        save_session(learner, cache, now)
  finally:
    if cache:
      save_session(learner, cache, time.monotonic(), closing=True)


if __name__ == '__main__':
  main()
