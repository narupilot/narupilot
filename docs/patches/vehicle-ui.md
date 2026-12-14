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
