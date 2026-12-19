"""Display calibration only. All curve coordinates are in km/h."""
import json
import math
from bisect import bisect_right
from dataclasses import dataclass
from pathlib import Path
import itertools


MAX_KPH = 255


@dataclass(frozen=True)
class Curve:
  wheel: tuple[float, ...]
  cluster: tuple[float, ...]

  def __post_init__(self):
    if len(self.wheel) != len(self.cluster) or len(self.wheel) < 2:
      raise ValueError("incomplete speed table")
    for axis in (self.wheel, self.cluster):
      if any(not math.isfinite(v) or not 0 <= v <= MAX_KPH for v in axis) or any(b <= a for a, b in itertools.pairwise(axis)):
        raise ValueError("invalid or non-monotone speed table")
    if any(abs(y - x) > 12 for x, y in zip(self.wheel, self.cluster, strict=True)):
      raise ValueError("implausible speed difference")

  @staticmethod
  def _at(x, knots, values):
    if not knots[0] <= x <= knots[-1]:
      return None
    i = min(bisect_right(knots, x), len(knots) - 1)
    t = (x - knots[i - 1]) / (knots[i] - knots[i - 1])
    return values[i - 1] + t * (values[i] - values[i - 1])

  def forward(self, kph: float) -> float | None:
    return self._at(kph, self.wheel, self.cluster)

  def inverse(self, kph: float) -> float | None:
    return self._at(kph, self.cluster, self.wheel)


try:
  profiles = json.loads(Path(__file__).with_name('profiles.json').read_text())
  if profiles['schema'] != 1:
    raise ValueError("unknown profile schema")
  OBSERVE = {p: k for k, spec in profiles["signals"].items() for p in spec["platforms"]}
  VERIFIED = {p for p, k in OBSERVE.items() if profiles["signals"][k]["identity_verified"] is True}
except (OSError, ValueError, KeyError, TypeError, AttributeError):
  OBSERVE = {}
  VERIFIED = set()


def observation_platform(cp) -> str:
  platform = cp.carFingerprint
  if OBSERVE.get(platform) == "hyundai-canfd-byte8":
    from opendbc.narupilot.cluster import hyundai_fd_bus
    if hyundai_fd_bus(cp) is None:
      return ""
  if platform == "RIVIAN_R1":
    from opendbc.car.rivian.values import RivianFlags
    if getattr(cp, 'flags', RivianFlags.GEN2) & RivianFlags.GEN2:
      return ""
  return platform


def supported(platform: str) -> bool:
  return platform in VERIFIED


def priors(platform: str, quantum: float = 1.) -> dict[str, Curve]:
  try:
    models = json.loads(Path(__file__).with_name("priors.json").read_text())
    if models["schema"] == 1:
      return {row["name"]: Curve(tuple(row["wheel"]), tuple(row["cluster"])) for row in models["platforms"].get(platform, [])
              if row.get("quantum", quantum) == quantum}
  except (OSError, ValueError, TypeError, KeyError, AttributeError):
    pass
  return {}
