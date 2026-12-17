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

기존 Mici NavScroller, BigButton 및 파라미터 위젯을 재사용합니다. 기존 Driving 메뉴를 보존하며 원본 파라미터 이름·값·범위와 차량별 활성화 조건을 유지합니다. 조향각 선택 컨트롤과 지원 상태 표시는 `steering-angle-source`가 소유합니다.

## 변경 범위

- Mici settings/settings.py: Vehicle 진입점 추가.
- Mici settings/vehicle.py: Steering·Cruise 진입점 및 MADS·차선 변경·토크 튜닝·방향지시등·NNLC·크루즈·제한속도 설정 추가.

<a id="version-1-3-1"></a>
## 버전 1.3.1

### 변경 사항

Steering·Cruise 하위 메뉴, 길게 누르기 설명, 현재 선택값 표시, 공통 숫자 스크롤러와 Driving 설정 동기화를 포함합니다. 조향각 센서 선택은 포함하지 않습니다. 정적 검사 단계에서 pytest 없이도 실행하도록 기존 회귀 사례를 Python 표준 unittest로 옮겼습니다. 설정 동작은 동일합니다.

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
