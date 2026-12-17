"""Mici 차량 설정의 업스트림 기능 및 상태 조건."""
from opendbc.car.structs import car
from opendbc.sunnypilot.car.interfaces import has_bsm


def offroad(state) -> bool:
  return state.is_offroad()


def torque_allowed(state) -> bool:
  return state.CP is not None and state.CP.steerControlType == car.CarParams.SteerControlType.torque


def has_cruise_control(state) -> bool:
  return state.CP is not None and state.CP_SP is not None and (state.has_longitudinal_control or state.has_icbm)


def custom_acc_allowed(state) -> bool:
  return has_cruise_control(state) and ((state.has_longitudinal_control and not state.CP.pcmCruise) or state.has_icbm)


def assist_allowed(state) -> bool:
  return (has_cruise_control(state) and state.CP.brand != "rivian"
          and not (state.CP.brand == "tesla" and state.is_sp_release))


def torque_values_allowed(state, custom: bool, override: bool) -> bool:
  # 실시간 값은 수동 실시간 튜닝이 활성화된 경우 주행 중에도 변경할 수 있다.
  return torque_allowed(state) and custom and (offroad(state) or override)


def icbm_allowed(state) -> bool:
  return (state.CP is not None and state.CP_SP is not None
          and state.CP_SP.intelligentCruiseButtonManagementAvailable and not state.has_longitudinal_control)


def bsm_delay_allowed(state, timer: int) -> bool:
  return state.CP is not None and has_bsm(state.CP, state.CP_SP) and timer > 0


def initial_speed_allowed(state) -> bool:
  return state.CP is not None and state.has_longitudinal_control and not state.CP.pcmCruise
