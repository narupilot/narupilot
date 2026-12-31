<!-- patch-doc
id: vehicle-ui
category: product
name: Vehicle 설정 메뉴
summary: Mici Vehicle 메뉴에 Steering·Cruise 설정을 제공합니다.
-->

# vehicle-ui — Vehicle 설정 메뉴와 항목

## 개발 목적

Mici 설정의 Vehicle 진입점과 Steering·Cruise 하위 메뉴를 제공하고, SunnyPilot Vehicle 설정 항목을 Mici에서 사용할 수 있도록 합니다.

## 작동 원리

기존 Mici NavScroller, BigButton 및 파라미터 위젯을 재사용합니다. 기존 Driving 메뉴를 보존하며 원본 파라미터 이름·값·범위와 차량별 활성화 조건을 유지합니다. 조향각 선택 컨트롤과 지원 상태 표시는 `steering-angle-source`가 소유합니다. 속도 소스의 메뉴 등록과 선택 처리는 `speed-source-selection`, 운전석 위치의 메뉴 등록과 변경 검사는 `driver-side`에서 담당합니다.

## 변경 범위

- Mici settings/settings.py: Vehicle 진입점 추가.
- Mici settings/vehicle.py: Steering·Cruise 진입점 및 MADS·차선 변경·토크 튜닝·방향지시등·NNLC·크루즈·제한속도 설정 추가.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

Vehicle > Steering: 차선 이탈 경고. Vehicle > Cruise: 주행 성향 및 초기 설정 속도(지원 차량 조건 유지).

### 의존성

없음.

### 안전 영향

기존 설정의 추가 진입점만 제공합니다. 안전 정책, 센서 및 차량 제어 코드 자체는 수정하지 않습니다.

### 검증 결과

원격 제품 커밋과 변경 범위를 확인했습니다. 전체 patch replay, Linux CI, 렌더링 및 실기기 검증은 아직 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/vehicle-ui/1.0.0.patch)
- SHA-256: `40cc924b204e45ce25d0e6236718917cf2fcd122c9c3f96b96c65b3cc12fd2b8`
- 원본 커밋: `a6cce3244d5a552b883ff9ad3fc2c8ec54191b1d`

<!-- Aggregate version 1.1.0: vehicle-ui@1.0.0 + vehicle-settings-completion@1.0.0. -->
<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

`vehicle-ui@1.0.0`과 `vehicle-settings-completion@1.0.0`을 통합해 Vehicle 설정 메뉴의 SunnyPilot Steering·Cruise 항목을 제공합니다. 두 버전에서 제공하던 제품 동작은 바꾸지 않으며, 조향각 선택 컨트롤은 `steering-angle-source`에서 추가합니다.

### 의존성

없음.

### 안전 영향

설정 UI만 추가하며 조향 피드백, Panda 안전 로직 및 차량 제어 코드는 변경하지 않습니다. 원본 차량별 제한을 보존합니다.

### 검증 결과

통합 전후 전체 패치 시리즈를 재생해 제품 트리가 `adc1b73f99ecd3abb916f51b790de70fe74c69ef`로 일치하는 것을 확인했습니다. Linux CI, UI 렌더링 및 실기기 검증은 아직 수행하지 않았습니다.

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/vehicle-ui/1.1.0.patch)
- SHA-256: `717835cf718477c7881e041920b4555684724b2ead591073abf1882c1e2d9e15`
- 원본 커밋: `a98c2ebcec4c6ffa51f903e913a9b6682e134aef`

<a id="version-1-2-0"></a>
## 버전 1.2.0

### 변경 사항

Vehicle 진입점을 Driving 바로 뒤로 옮기고 차량 아이콘을 사용합니다. Steering·Cruise 진입점에 각각 조향·속도 아이콘을 표시합니다. 주행 성향, 토크 튜닝 버전, 크루즈 장기 누름 속도 증가량, 제한 속도 오프셋 종류는 `BigMultiToggle`로 바꾸고, 제한 속도 설정은 Cruise 화면에 표시합니다. 차량 지원·오프로드 제한이나 여러 단계 선택이 필요한 항목은 기존 선택 화면을 유지합니다.

### 의존성

없음.

### 안전 영향

설정 UI와 배치만 변경합니다. 기존 파라미터 이름·값, 저장 동작 및 차량별 활성화 조건을 보존합니다. 조향 센서 해석, 조향 제어 및 차량 제어 안전 코드는 변경하지 않습니다.

### 검증 결과

수용된 `origin/upstream` 기준으로 갱신한 전체 `dev.series`를 plain `git am` 재생해 새 결과 트리 `0bd5043dfda988c16d98221bae5ed03da1efc24d`를 만들었습니다. 이 결과는 이 작업의 polished product tree와 일치하며 `patch_stack.py verify`를 통과했습니다. 메뉴 사양 회귀 검증도 통과했습니다. Linux CI, UI 실기기 렌더링 및 실기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.2.0.patch`](../../narupilot/patches/versions/vehicle-ui/1.2.0.patch)
- SHA-256: `e40fce271523bcb2379c2603feb8b5bc339adf355697531b1d8baee545dc6825`
- 원본 커밋: `83766eb034f4a5b9a4a30fca092abc9c278488b6`

<a id="version-1-2-1"></a>
## 버전 1.2.1

### 변경 사항

Vehicle 추가 후 Network가 Device를 열던 문제를 수정했습니다. SettingsLayoutSP에서 인덱스 기반 콜백 재등록을 제거해 부모 화면의 Network와 Device 연결을 유지합니다.

### 의존성

없음.

### 안전 영향

메뉴 탐색만 변경합니다. 차량 설정값과 제어 로직은 유지합니다.

### 검증 결과

Vehicle 삽입 후 Network와 Device 클릭이 각각 원래 패널을 여는지 단위 시험으로 확인했습니다. 실차 안전 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.2.1.patch`](../../narupilot/patches/versions/vehicle-ui/1.2.1.patch)
- SHA-256: `6f8f81d6e88004d71eef2e76e3380471fd2612f61fcafea33f6a809bfe0b66d1`
- 원본 커밋: `35b2f06c7d07ab28a62863fd2275d9efe48d4e7b`

<a id="version-1-2-2"></a>
## 버전 1.2.2

### 변경 사항

1.2.1의 Network 수정은 유지하고, 탐색 시험의 모의 버튼을 해당 모듈에만 적용해 후속 Raylib 화면 생성에 영향을 주지 않도록 했습니다.

### 의존성

없음.

### 안전 영향

메뉴 탐색만 변경합니다. 차량 설정값과 제어 로직은 유지합니다.

### 검증 결과

모의 탐색 직후 실제 버튼 클래스의 인스턴스 할당을 두 차례 확인했습니다. 실차 안전 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.2.2.patch`](../../narupilot/patches/versions/vehicle-ui/1.2.2.patch)
- SHA-256: `d380b98cd8bcf02aafff29c2ab9951682a73627d06b8d1f04a77043a5819e3e1`
- 원본 커밋: `20e88b5e827ff025ffe1e01fa46ac0c83ba9d4bd`

<a id="version-1-3-0"></a>
## 버전 1.3.0

### 변경 사항

Steering과 Cruise의 기능별 하위 메뉴, 길게 누르기 설명, 저장값 표시와 공통 숫자 스크롤러를 적용했습니다. Driving과 성향·최초 설정 속도·차선 이탈 경고를 공유합니다.

### 의존성

없음

### 안전 영향

차종·제어기·상위 설정 조건을 표시와 입력 시점에 확인합니다. 제어기 구현과 파라미터 형식은 유지합니다.

### 검증 결과

시동·주행 상태, 실시간 튜닝, SCC, 속도 제한과 스크롤 중 단위·권한 변경을 모의 시험했습니다.

### Vehicle 설정의 상태 조건 대조

승인 업스트림 `3c60e59e061500e6049ccf6206a33381a1a84e18`의 Steering·Cruise·Toggles와 Mici Driving, 변경 전 `dev-source`의 `345b0ecf92f89b44f696f0fbbe4e7488221ef3fe`, 이 버전의 Mici Vehicle을 대조했습니다. 설정을 저장하는 파라미터 키를 기준으로 Vehicle에서 **35개**를 확인했습니다. Vehicle과 Driving에 함께 나타나는 키는 한 번씩 셌습니다. 메뉴, 설명, 선택지의 개수는 집계에서 제외했습니다.

- 변경 전 Vehicle에서 업스트림이 주행 상태에서도 허용하는 설정에 **19개**의 상태 제한이 붙었습니다. 이 가운데 Steering·Cruise 계열이 15개이고 공용 Driving·Toggles 계열이 4개입니다. 초기 최고속도는 변경 전 Vehicle에서 선택창 진입만 제한했습니다. Driving에서 함께 제공하던 `LongitudinalPersonality`, `InitialCruiseSpeedKph`, `IsLdwEnabled`에는 그 제한이 없었습니다.
- 업스트림부터 오프로드 전용이던 **15개**는 변경 전 Vehicle에서 시동 꺼짐까지 요구했습니다. 이 버전은 업스트림처럼 UI 오프로드 상태에서 편집을 허용합니다. `is_offroad()`는 `not started`이며 `started`는 `deviceState.started and ignition`입니다. `ui_state.engaged`는 `started`를 전제로 하므로 기존 `not engaged` 조건은 오프로드 확인과 중복됐습니다. 실질적인 차이는 시동이 켜져 있으나 기기가 오프로드인 구간입니다. 시동 직후의 준비 구간과 강제 오프로드가 여기에 해당합니다.
- 남은 **1개**인 조향각 소스는 narupilot 고유 설정입니다. 지원 현대 계열 차량에서 시동이 꺼진 오프로드 상태이거나, 현재 시작 이후 유효한 `carControl`을 수신했고 `latActive`가 거짓일 때 변경할 수 있습니다. 종방향 제어 및 차량 속도에는 별도 UI 조건이 없습니다. MDPS 적용 시의 정차 검증과 센서 검증 경로는 기존과 같습니다.

여기서 주행 상태에서 편집을 허용한다는 것은 설정 자체가 `started`, 시동 또는 제어 활성 상태로 입력을 막지 않는다는 뜻입니다. Mici는 주행 상태 진입 직후와 정차 상태를 벗어날 때 설정 화면을 닫습니다. 이 화면 전환과 파라미터 저장 시점, 제어 프로세스가 실제로 값을 읽는 시점은 각각 별개입니다.

#### 기존 Vehicle이 오프로드 조건을 추가했던 19개

| 파라미터 | 이 버전의 편집 조건 및 업스트림 근거 |
| --- | --- |
| `AutoLaneChangeTimer` | 별도 상태 조건 없이 변경합니다. `lane_change_settings.py`가 옵션 범위 `-1`부터 `5`까지를 제공합니다. |
| `AutoLaneChangeBsmDelay` | 차량을 식별했고 BSM이 지원되며 타이머가 `Nudge`보다 큰 경우에만 변경합니다. 같은 파일의 `_update_toggles()`와 같은 활성화 조건입니다. |
| `RoadEdgeLaneChangeEnabled` | 별도 상태 조건 없이 변경합니다. 같은 파일의 토글 정의에 활성 제한이 없습니다. |
| `BlinkerPauseLateralControl` | 별도 상태 조건 없이 변경합니다. `steering.py`가 방향지시등에 따른 횡제어 일시 정지 토글을 제공합니다. |
| `BlinkerMinLateralControlSpeed` | 위 토글이 켜져야 표시하고 저장할 수 있습니다. 업스트림 `steering.py`는 같은 조건을 표시 여부에 적용합니다. |
| `BlinkerLateralReengageDelay` | 위 토글이 켜져야 표시하고 저장할 수 있습니다. 업스트림 `steering.py`는 같은 조건을 표시 여부에 적용합니다. |
| `TorqueControlTune` | 토크 조향 지원 차량에서 토크 강제가 켜져 있고 NNLC가 꺼져 있으면 저장할 수 있습니다. 업스트림 `torque_settings.py`의 버전 선택에는 오프로드 제한이 없습니다. 제어기는 `controlsd_ext.py`의 초기화에서 버전을 읽습니다. |
| `TorqueParamsOverrideLatAccelFactor` | 위의 토크 튜닝 진입 조건과 커스텀 튜닝 켜짐이 필요합니다. UI 오프로드 또는 수동 실시간 튜닝 켜짐일 때 저장합니다. `torque_settings.py`의 슬라이더 조건을 따릅니다. |
| `TorqueParamsOverrideFriction` | 횡가속도 계수와 같은 조건입니다. 수동 실시간 튜닝을 켜지 않은 주행 상태에서는 두 수치를 편집할 수 없습니다. |
| `SmartCruiseControlVision` | CP와 CP_SP가 있고 종방향 제어 또는 활성 ICBM을 사용할 수 있어야 합니다. `cruise.py`는 이 조건에서 토글을 활성화합니다. |
| `SmartCruiseControlMap` | Vision과 같은 조건입니다. 두 항목 모두 별도 오프로드 제한이 없습니다. |
| `SpeedLimitMode` | Off, Info, Warning은 상태·차종 제한 없이 선택합니다. Assist는 CP와 CP_SP가 있고 종방향 제어 또는 활성 ICBM이 있어야 하며 Rivian과 Tesla 릴리스 브랜치에서는 선택할 수 없습니다. 차량이 식별된 뒤 지원되지 않는 저장 Assist는 Warning으로 바꿉니다. `speed_limit_settings.py`의 모드 조건을 따릅니다. |
| `SpeedLimitPolicy` | 별도 상태 조건 없이 차량 전용·지도 전용·차량 우선·지도 우선·결합을 선택합니다. `speed_limit_policy.py`의 저장 항목을 따릅니다. |
| `SpeedLimitOffsetType` | 별도 상태 조건 없이 끔·고정·비율을 선택합니다. `speed_limit_settings.py`에 같은 옵션이 있습니다. |
| `SpeedLimitValueOffset` | 오프셋이 고정 또는 비율일 때만 값을 변경합니다. `speed_limit_settings.py`는 이 두 모드에서 수치를 표시합니다. Mici는 열린 선택창에서도 저장 시점의 모드와 단위를 확인합니다. |
| `LongitudinalPersonality` | 차량 미식별 상태이거나 종방향 제어가 가능할 때 표시합니다. Vehicle과 Driving이 같은 버튼을 사용합니다. 주행 상태의 표시에는 `selfdriveState.personality`를 반영합니다. 근거는 업스트림 Mici `driving.py`입니다. |
| `InitialCruiseSpeedKph` | 차량을 식별했고 종방향 제어를 사용하며 `pcmCruise`가 거짓일 때 표시합니다. Vehicle과 Driving이 같은 선택창과 저장 함수를 사용합니다. 근거는 업스트림 Mici `driving.py`와 `initial_cruise_speed.py`입니다. |
| `IsLdwEnabled` | 별도 상태 조건 없이 변경합니다. Vehicle과 Driving이 같은 버튼을 사용합니다. 근거는 업스트림 Mici `driving.py`입니다. |
| `DisengageOnAccelerator` | 별도 상태 조건 없이 변경합니다. 근거는 업스트림 `layouts/settings/toggles.py`의 재시작이 필요 없는 토글입니다. |

#### 업스트림부터 오프로드 전용인 15개

| 파라미터 | 오프로드 외 편집 조건 및 업스트림 근거 |
| --- | --- |
| `Mads` | 추가 차량 식별 조건 없이 편집합니다. `steering.py`의 부모 토글이 같은 방식입니다. |
| `MadsMainCruiseAllowed` | MADS가 켜져 있고 차량에 제한형 MADS 정책이 적용되지 않아야 합니다. `steering.py`의 MADS 페이지 진입과 `mads_settings.py`의 차량 조건에 해당합니다. |
| `MadsUnifiedEngagementMode` | 위와 같습니다. 제한형에서는 켜짐으로 고정합니다. |
| `MadsSteeringMode` | 위와 같습니다. 제한형에서는 브레이크 입력 시 해제 모드로 고정합니다. |
| `EnforceTorqueControl` | 토크 조향 지원 차량에서 NNLC가 꺼져야 켤 수 있습니다. 이미 켜진 값을 끌 수 있습니다. 근거는 `steering.py`의 호환성 조건입니다. |
| `NeuralNetworkLateralControl` | 토크 조향 지원 차량에서 토크 강제와 jerk 제어가 모두 꺼져야 켤 수 있습니다. 이미 켜진 값을 끌 수 있습니다. 근거는 `steering.py`의 호환성 조건입니다. |
| `LateralJerkTorqueController` | 토크 조향을 지원하고 토크 강제가 켜져 있으며 NNLC가 꺼져야 합니다. 근거는 `steering.py`의 토크 메뉴와 `torque_settings.py`의 jerk 조건입니다. |
| `LiveTorqueParamsToggle` | 토크 튜닝 진입 조건이 필요합니다. 근거는 `torque_settings.py`입니다. |
| `LiveTorqueParamsRelaxedToggle` | 토크 튜닝 진입 조건과 Self-Tune 켜짐이 필요합니다. 상위 설정이 꺼지면 저장된 값을 지웁니다. 근거는 `torque_settings.py`입니다. |
| `CustomTorqueParams` | 토크 튜닝 진입 조건이 필요합니다. 근거는 `torque_settings.py`입니다. |
| `TorqueParamsOverrideEnabled` | 토크 튜닝 진입 조건과 커스텀 튜닝 켜짐이 필요합니다. 실시간 수치의 오프로드 예외와 달리 이 토글 자체는 오프로드에서만 바꿉니다. 근거는 `torque_settings.py`입니다. |
| `IntelligentCruiseButtonManagement` | CP와 CP_SP가 있고 ICBM이 지원되며 종방향 제어가 꺼져 있어야 합니다. 근거는 `cruise.py`입니다. |
| `CustomAccIncrementsEnabled` | CP와 CP_SP가 있고 PCM이 관리하지 않는 종방향 제어 또는 활성 ICBM이 필요합니다. 근거는 `cruise.py`입니다. |
| `CustomAccShortPressIncrement` | 커스텀 증분 토글이 켜져 있어야 하며 위의 차량 조건을 함께 적용합니다. 근거는 `cruise.py`입니다. |
| `CustomAccLongPressIncrement` | 짧게 누르기와 같은 조건이며 기존 선택값 `1`, `5`, `10`을 사용합니다. 근거는 `cruise.py`입니다. |

제한형 MADS는 Rivian과 차량 버스 또는 활성 MADS 화면 버튼이 없는 Tesla에 적용합니다. Mici는 오프로드에서 활성 MADS 메뉴를 열 때 메인 크루즈 연동을 초기화하고 통합 진입과 브레이크 해제 모드를 저장합니다. 토크 계열에서는 유효한 토크 조향 구성에서 설정을 표시하고 변경 시점에 조건을 다시 확인합니다. Driving에만 있는 `AlwaysOnDM`의 `AlwaysOnDMLock` 및 `OpenpilotEnabledToggle`의 비활성 제어 조건은 35개 집계 밖에 있는 별도 조건입니다.

대조 파일은 [Mici Vehicle](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/mici/layouts/settings/vehicle.py), [Mici 조건 함수](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/mici/layouts/settings/vehicle_policy.py), [Mici Driving](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/mici/layouts/settings/driving.py), [업스트림 Steering](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/sunnypilot/layouts/settings/steering.py), [업스트림 Cruise](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/sunnypilot/layouts/settings/cruise.py), [UI 상태](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/ui_state.py), [Mici 메인 화면](https://github.com/narupilot/narupilot/blob/512fd498f60d7ec2abb813677945fae47e246758/openpilot/selfdrive/ui/mici/layouts/main.py)입니다. 위 집계는 소스 비교와 파라미터 키 추출 결과입니다. 실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.0.patch`](../../narupilot/patches/versions/vehicle-ui/1.3.0.patch)
- SHA-256: `6d156f41c51bbafc4f4a7636855387a324e6292b328d4f68d1b62f23e1f43e30`
- 원본 커밋: `656edea109dd29114936998e5b1ed2baef332bd9`

<a id="version-1-3-1"></a>
## 버전 1.3.1

### 변경 사항

정적 검사 단계에서 pytest 없이도 실행하도록 기존 회귀 사례를 Python 표준 unittest로 옮겼습니다. 설정 동작은 동일합니다.

### 의존성

없음

### 안전 영향

차종·제어기·상위 설정 조건을 표시와 입력 시점에 확인합니다. 제어기 구현과 파라미터 형식은 유지합니다.

### 검증 결과

시동·주행 상태, 실시간 튜닝, SCC, 속도 제한과 스크롤 중 단위·권한 변경을 모의 시험했습니다. 실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.1.patch`](../../narupilot/patches/versions/vehicle-ui/1.3.1.patch)
- SHA-256: `3985175aa1b09566c055dafd39d0c726d99a17279e56e3613b4e1f000ef8176e`
- 원본 커밋: `cfa96471aab0c35e47dfd1341295946ec13110fc`

<a id="version-1-4-0"></a>
## 버전 1.4.0

### 변경 사항

Mici에서 실제 소비하는 설정을 복원합니다. 기존 파라미터와 순정 위젯을 사용합니다.

| 메뉴 | 복원한 항목 | 적용 조건 |
|---|---|---|
| Models | LaneTurnDesire, LaneTurnValue, LagdToggle, LagdToggleDelay, CameraOffset | 속도는 5~20 mph로 저장하고 미터 단위로 환산합니다. 속도는 차선 회전 활성 시, 수동 지연은 자동 학습 해제 시 고급 설정에서 표시합니다. 카메라 오프셋은 모델 번들 선택 시 ±0.35 m입니다. |
| Device | DeviceBootMode, MaxTimeOffroad, QuietMode, OnroadUploads | 부팅 동작과 전원 제한은 기존 기기 설정에 저장합니다. |
| Developer | ShowAdvancedControls, EnableCopyparty | 파일 서버는 고급 설정에서 기기 조작으로만 활성화합니다. |
| Display | OnroadScreenOffBrightness, OnroadScreenOffTimer, InteractivityTimeout, ScreenSaverEnabled, ScreenSaverTimeout | 자동 밝기에서는 지연값을 잠그며 화면 보호 시간은 보호기 활성 시에만 바꿉니다. |
| Visuals | BlindSpot, RainbowMode | sunnypilot 화면에서 사용합니다. 사각지대 신호는 지원 차량에 한합니다. |
| Vehicle | HyundaiLongitudinalTuning, SubaruStopAndGo, SubaruStopAndGoManualParkingBrake, TeslaCoopSteering, TeslaMadsScreenButton, ToyotaEnforceStockLongitudinal, ToyotaStopAndGoHack, ToyotaEnhancedBsm, ToyotaTSS2Smooth | 브랜드, 차량 지원 플래그, 종방향 제어, 제어 활성 여부와 Toyota 확인 절차를 적용합니다. |
| Offline maps | 국가·미국 주 선택, 데이터베이스 갱신·삭제 | 순정 mapd 국가 목록과 지역 파라미터를 사용합니다. 오프로드에서 다운로드 중복과 제어 중 명령을 차단하고 마지막 확인 시점에 재검사합니다. 지역 다운로드와 삭제는 기기에서만 실행합니다. |
| Software | DisableUpdates | software-update-ui 1.0.3에서 제공하며 고급 설정, 오프로드 및 재부팅 확인이 필요합니다. |

Driving과 Vehicle이 공유하는 차선 경고·초기 속도·주행 성향은 기존 키를 유지합니다. SunnyLink 초기 속도는 Mici의 5 km/h 또는 5 mph 간격을 따르며 정수 km/h로 저장합니다. BSM 지연은 순정 NUDGE(0)를 초과하는 값에만 허용합니다. 수동 지연은 0.05~0.50초, 0.01초 단위이며 기본 0.20초입니다. 자동 학습 기본값은 켜짐입니다. 화면에 표시하는 총 지연은 액추에이터 지연을 포함합니다.

Mici 전용 렌더러가 없는 TorqueBar 선택, ShowTurnSignals, RoadNameToggle, StandstillTimer, RocketFuel, ChevronInfo, DevUIInfo, TrueVEgoUI, HideVEgoUI, GreenLightAlert, LeadDepartAlert는 추가하지 않습니다. 언어 정보, 기기 인증, 네트워크 자격증명, 모델 캐시·즐겨찾기 및 센서 학습값은 일반 원격 입력이 아닙니다. QuickBootToggle은 prebuilt 파일 관리용이고 EnableGithubRunner는 기기 소비 경로가 확인되지 않았습니다. 기존 모델 패널의 원격 비활성 정책을 유지하며 지연 설정만 원격 Steering에서 제공합니다.

### 의존성

없음

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.4.0.patch`](../../narupilot/patches/versions/vehicle-ui/1.4.0.patch)
- SHA-256: `91aa3630300ba41aada093bb3de65c87842526161185791f8cde420d392260b8`
- 원본 커밋: `e98ea74ad6f5bf4dd58699d8f179b635914d6243`

<a id="version-1-4-1"></a>
## 버전 1.4.1

### 변경 사항

Mici Vehicle의 브레이크 조향 모드, 현대 종방향 튜닝, Tesla MADS 화면 활성화, 제한속도 모드와 출처를 순정 BigMultiToggle로 순환합니다. Assist를 지원하지 않는 차량은 해당 선택지를 건너뜁니다.

Lateral Controller의 Default는 두 강제 설정을 끈 차량 기본값입니다. Torque와 Neural Network는 기존 EnforceTorqueControl과 NeuralNetworkLateralControl 중 하나만 켭니다. 전환할 때 이전 설정부터 해제하고 차량의 토크 지원과 오프로드 상태를 재확인합니다. 지원 모델이 없거나 횡방향 저크 제어가 켜져 있으면 Neural Network로 진입하지 않습니다. 기존 선택은 읽기만으로 변경하지 않으며 Torque 튜닝의 노출 조건과 SunnyLink 키를 유지합니다.

### 의존성

없음

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.4.1.patch`](../../narupilot/patches/versions/vehicle-ui/1.4.1.patch)
- SHA-256: `c013b8bba3ffd801fe477bf2056c0253b43da3c3bfa1b51e4a13b72453791736`
- 원본 커밋: `ffc523910510e9a0e41df8b6fa0ed09c7f3af90c`

<a id="version-1-4-2"></a>
## 버전 1.4.2

### 변경 사항

Vehicle 화면에서 공통으로 사용하는 시간·번역 가져오기, 속도 항목의 이름·상태 조회 함수와 스크롤 안내 문구를 묶습니다. 각 설정의 실제 메뉴 등록과 동작은 해당 기능에서 담당합니다.

### 의존성

없음.

### 안전 영향

이 패치만으로 센서 선택, 속도 서비스, 운전자 위치 변경을 활성화하지 않습니다.

### 검증 결과

기존 Dev 원본 `5a8d2ec8418f53834b002d0b6aff37d6d3c90ea1`에서 선언한 선행 패치와의 독립 재생, 이 패치와 후속 의존 패치 제거 후 재생, 전체 제품 트리 동일성 검사를 통과했습니다. 실기기 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.4.2.patch`](../../narupilot/patches/versions/vehicle-ui/1.4.2.patch)
- SHA-256 `98af0f7d70525b627d1ba01f15e7a84dbfc812d83307bc130e8cf050047e1a13`
- 원본 커밋 `6ac579c9af6a17f778327e66340f78698285c284`

<a id="version-1-4-3"></a>
## 버전 1.4.3

### 변경 사항

승인 원본의 Bluetooth 패널을 Vehicle 삽입 후에도 Network 바로 뒤에 배치합니다. 고정 순번 대신 실제 Network 버튼을 참조하고, 설정 화면 시험에서 Bluetooth 패널을 다른 패널과 같은 방식으로 분리합니다.

### 의존성

없음

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

Network·Bluetooth·Device 세 버튼의 순서와 각 패널 연결을 확인했습니다. 기존 Network·Device 단일 콜백 검사는 유지했습니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.4.3.patch`](../../narupilot/patches/versions/vehicle-ui/1.4.3.patch)
- SHA-256 `8e667583e441be0c929290a612363c661bf6187e4b47d36c951f77c9bca61c89`
- 원본 커밋 `e04b58062feb6f8db08f6835069920265d7f7fdb`

<a id="version-1-4-4"></a>
## 버전 1.4.4

### 변경 사항

Network 다음에 Bluetooth를 배치하는 동작과 콜백 검사를 보존합니다. 1.4.3 검토 중 발견된 시험의 타입 오류를 해결하기 위해 실제 스크롤러의 속성으로 모의 객체 기록을 조회하던 방식을 시험용 목록 기록으로 바꿉니다. 1.4.3은 게시되지 않았습니다.

### 의존성

없음

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

Network·Bluetooth·Device 세 버튼의 순서와 각 패널 연결을 확인했습니다. 기존 Network·Device 단일 콜백 검사는 유지했습니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.4.4.patch`](../../narupilot/patches/versions/vehicle-ui/1.4.4.patch)
- SHA-256 `90dcccb447d4ca454bf4f9b12dc2e3a2655e5fce5c5a5bdc052be1208d7e574f`
- 원본 커밋 `c953b17b530e09f9d8969146e5cc36c4e2a51eeb`
