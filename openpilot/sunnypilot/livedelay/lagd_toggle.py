"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

from openpilot.cereal import log

from opendbc.car import structs
from openpilot.common.params import Params


class LagdToggle:
  def __init__(self, CP: structs.CarParams):
    self.CP = CP
    self.params = Params()
    self.lag = 0.0

    self.lagd_toggle = self.params.get_bool("LagdToggle")
    self.software_delay = self.params.get("LagdToggleDelay", return_default=True)

  def read_params(self) -> None:
    self.lagd_toggle = self.params.get_bool("LagdToggle")
    self.software_delay = self.params.get("LagdToggleDelay", return_default=True)

  def selected_delay(self, lag_msg: log.LateralDelay) -> float:
    if self.lagd_toggle:
      # get_msg has already applied the estimator's status and bounds.
      lag = lag_msg.lateralDelay.lateralDelay
      return lag if lag_msg.valid and math.isfinite(lag) else self.CP.steerActuatorDelay + 0.2
    # Match the existing settings range and default if a stored value is corrupt.
    delay = self.software_delay
    if not isinstance(delay, (float, int)) or not 0.05 <= delay <= 0.5:
      delay = 0.2
    return self.CP.steerActuatorDelay + delay

  def update(self, lag_msg: log.LateralDelay) -> None:
    self.read_params()
    self.lag = self.selected_delay(lag_msg)
    self.params.put("LagdValueCache", self.lag)
