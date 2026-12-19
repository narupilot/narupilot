"""Optional read-only CAN observer. No control subscribers or actuator messages."""
from collections import deque
import hashlib
import math
import os
from pathlib import Path
import time

from openpilot.selfdrive.locationd.speed_data import OBSERVE, supported
from openpilot.selfdrive.locationd.speed_data.learner import Learner


def cache_path(root: Path, platform: str, vin: str) -> Path | None:
  if len(vin) != 17 or not vin.isalnum() or len(set(vin)) < 3:
    return None
  return root / (hashlib.sha256((platform + "\0" + vin).encode()).hexdigest() + ".json")


def eligible(cs):
  return (cs.canValid and str(cs.gearShifter) == 'drive' and not cs.standstill and not cs.espActive
          and not cs.brakePressed and math.isfinite(cs.aEgo) and abs(cs.aEgo) < 3.5)


def decode(address: int, data: bytes):
  if address in (464, 777):
    from opendbc.car.honda.hondacan import honda_checksum
    if len(data) != 8 or honda_checksum(address, None, bytearray(data)) != data[-1] & 15:
      return None
    if address == 777:
      return data[3] if data[3] < 255 else None
    packed = int.from_bytes(data, 'big')
    wheels = [((packed >> shift) & 0x7fff) * .01 for shift in (49, 34, 19, 4)]
    return sum(wheels) / 4 if max(wheels) <= 200 and max(wheels)-min(wheels) < 3 else None
  from opendbc.car.hyundai.hyundaicanfd import hkg_can_fd_checksum
  if (address, len(data)) not in ((0xA0, 24), (0x1AA, 16)):
    return None
  if hkg_can_fd_checksum(address, None, bytearray(data)) != int.from_bytes(data[:2], "little"):
    return None
  if address == 0x1AA:
    return data[8] if data[8] < 255 else None
  values = [(int.from_bytes(data[i:i+2], 'little') & 0x3fff) / 32 for i in (8, 10, 12, 14)]
  return sum(values) / 4 if max(values) <= 200 and max(values)-min(values) < 3 else None


class Observer:
  def __init__(self, learner: Learner, bus: int):
    self.learner = learner
    self.bus = bus
    self.honda = learner.platform == "HONDA_ACCORD"
    self.pair = (464, 777) if self.honda else (0xA0, 0x1AA)
    self.wheels: deque[tuple[float, float]] = deque(maxlen=20)
    self.consumed = -1.
    self.last: dict[int, tuple[float, int, float]] = {}

  def invalidate(self):
    self.wheels.clear()
    self.last.clear()
    self.learner.interrupt()

  def receive(self, event):
    if not event.valid:
      self.invalidate()
      return
    for frame in event.can:
      if frame.src != self.bus or frame.address not in self.pair:
        continue
      address = frame.address
      t = event.logMonoTime * 1e-9
      data = frame.dat
      number = decode(address, data)
      prev = self.last.get(address)
      counter = modulus = 0
      if number is not None:
        if self.honda:
          if address == 777:
            counter, modulus = (data[7] >> 4) & 3, 4
            quantum = 1.609344 if data[7] & 128 else 1.
            if self.learner.quantum != quantum:
              number = None
        else:
          counter, modulus = data[2], 256
      missed = prev and modulus and (counter-prev[1]) % modulus != 1
      if number is None or missed or (prev and (t < prev[0] or t-prev[0] > .15)):
        self.invalidate()
        continue
      self.last[address] = (t, counter, number)
      if address == self.pair[0]:
        self.wheels.append((t, number))

  def sample(self, now, valid, requested):
    wheel = self.last.get(self.pair[0])
    cluster = self.last.get(self.pair[1])
    if (not valid or not wheel or not cluster or not 0 <= now-wheel[0] < .08
        or not 0 <= now-cluster[0] < (.15 if self.honda else .08)):
      self.learner.interrupt()
      return None, None
    x, y = wheel[2], int(cluster[2])
    # A 10 Hz cluster sample can span several 20 Hz display ticks.
    if cluster[0] > self.consumed:
      nearest = min(self.wheels, key=lambda item: abs(item[0]-cluster[0]), default=(wheel[0], x))
      if abs(nearest[0]-cluster[0]) <= .03:
        self.learner.observe(cluster[0], nearest[1], y*self.learner.quantum)
        self.consumed = cluster[0]
    # Display uses the current wheel sample, never the historical alignment buffer.
    display = self.learner.display(x, y*self.learner.quantum) if requested else None
    return y, display


def main():
  from opendbc.car.hyundai.hyundaicanfd import CanBus
  from opendbc.car.structs import car
  from openpilot.cereal import messaging
  from openpilot.common.hardware import PC
  from openpilot.common.hardware.hw import Paths
  from openpilot.common.params import Params

  parent = os.getppid()
  params = Params()
  raw = params.get("CarParams")
  if not raw:
    return
  with car.CarParams.from_bytes(raw) as cp:
    platform = cp.carFingerprint
    if platform not in OBSERVE:
      return
    if platform == "HONDA_ACCORD":
      from opendbc.car.honda.hondacan import CanBus as HondaBus
      bus = HondaBus(cp).pt
    else:
      bus = CanBus(cp).ECAN
    cache = cache_path(Path(Paths.comma_home() if PC else "/data") / "speedd", platform, cp.carVin)
  sm = messaging.SubMaster(['carState', 'deviceState'], poll='carState')
  sock = messaging.sub_sock('can')
  pm = messaging.PubMaster(['speedStateSP'])
  start = time.monotonic()
  while not sm.seen['deviceState'] and time.monotonic()-start < 3:
    sm.update(100)
  drive = sm['deviceState'].startedMonoTime
  if not drive or not sm['deviceState'].started:
    return
  quantum = 1.
  if platform == "HONDA_ACCORD":
    deadline = time.monotonic() + 2
    while time.monotonic() < deadline:
      frames = [f.dat for e in messaging.drain_sock(sock) if e.valid for f in e.can
                if f.src == bus and f.address == 777 and decode(777, f.dat) is not None]
      if frames:
        quantum = 1.609344 if frames[-1][7] & 128 else 1.
        break
      time.sleep(.02)
    else:
      return
  if cache:
    cache = cache.with_name(f"{cache.stem}-{'mph' if quantum > 1 else 'kph'}.json")
  learner = Learner(platform, str(drive), quantum=quantum)
  if cache:
    learner.restore(cache)
  observer = Observer(learner, bus)
  publish = 0.
  requested = False
  last_read = -1.
  try:
    while os.getppid() == parent and sm['deviceState'].started and sm['deviceState'].startedMonoTime == drive:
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
      raw_speed, display = observer.sample(now, valid, requested)
      msg = messaging.new_message('speedStateSP', valid=True)
      state = msg.speedStateSP
      state.platform = platform
      state.supported = supported(platform) and cache is not None
      state.active = display is not None
      state.clusterSpeed = (display or 0.) / 3.6
      state.observed = raw_speed is not None
      state.rawByte = raw_speed or 0
      state.coverage = learner.coverage
      state.progress = learner.progress
      state.samples = learner.count
      state.validated = learner.qualified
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
