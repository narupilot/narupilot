import io
import struct
import unittest
from types import SimpleNamespace
from unittest.mock import patch

from openpilot.selfdrive.locationd.speed_data.census import extract_stream, messages, spread_routes


def message(words):
  return struct.pack("<II", 0, words) + bytes(words * 8)


class TestSpeedCensus(unittest.TestCase):
  def test_frames(self):
    a, b = message(1), message(3)
    self.assertEqual(list(messages(io.BytesIO(a + b))), [a, b])
    # 두 세그먼트의 길이 표에는 정렬 패딩이 필요하다.
    c = struct.pack("<IIII", 1, 1, 2, 0) + bytes(24)
    self.assertEqual(list(messages(io.BytesIO(c))), [c])

  def test_truncated_and_oversize(self):
    for raw in (b"abc", message(3)[:-1], struct.pack("<I", 9999)):
      with self.assertRaises((EOFError, ValueError)):
        list(messages(io.BytesIO(raw)))

  def test_spread_and_dedup(self):
    paths = ["a/r1/1/s", "a/r1/2/s", "a/r2/1/s", "b/r3/1/s", "a/r1/1/s"]
    result = list(spread_routes(paths))
    self.assertEqual(result[:2], ["a/r1/1/s", "b/r3/1/s"])
    self.assertEqual(result[2:], ["a/r2/1/s", "a/r1/2/s"])
    self.assertEqual(len(set(result)), 4)

  def test_units_and_bus(self):
    try:
      from opendbc.narupilot.cluster import HYUNDAI_CAN, MPH
    except ImportError:
      self.skipTest("opendbc 필요")
    def frame(addr, data, bus=1):
      return SimpleNamespace(address=addr, dat=data, src=bus)
    def event(frames):
      return SimpleNamespace(which=lambda: "can", logMonoTime=1000000000, can=frames)
    class Schema:
      def from_bytes(self, msg, **kwargs):
        class Context:
          def __enter__(self):
            return msg
          def __exit__(self, *args):
            return False
        return Context()
    wheel = frame(902, bytes(8))
    cluster = frame(1322, bytes([30]) + bytes(7))
    unit = frame(1265, bytes([0, 0, 2, 0]))
    metric = frame(1265, bytes(4))
    def run(frames):
      with patch("openpilot.selfdrive.locationd.speed_data.census.messages", return_value=iter([event(frames)])):
        return extract_stream(None, Schema(), HYUNDAI_CAN, "HYUNDAI_SONATA")
    result, _ = run([unit, wheel, cluster])
    self.assertAlmostEqual(float(result[0]["quantum"]), MPH)
    self.assertAlmostEqual(float(result[0]["cluster"][0]), 19 * MPH)
    self.assertIsNone(run([wheel, cluster])[0])
    self.assertIsNone(run([unit, wheel, frame(1322, bytes(8), bus=2)])[0])
    self.assertIsNone(run([unit, wheel, cluster, metric])[0])


if __name__ == "__main__":
  unittest.main()


def test_correlated_byte_is_research_only():
  import numpy as np
  from openpilot.selfdrive.locationd.speed_data import supported
  from openpilot.selfdrive.locationd.speed_data.census import probe_bytes
  x = np.arange(20, 80)
  t = np.arange(len(x))*.02
  frames = {(0, 170, 8): (t, np.tile(x*100+6767, (4, 1)).T.astype('>u2').tobytes()),
            (0, 523, 1): (t, (x+2).astype('uint8').tobytes())}
  assert probe_bytes(frames) == [[0, 523, 0, 1., 60, 2., 0.]]
  assert not supported("TOYOTA_RAV4_TSS2")
