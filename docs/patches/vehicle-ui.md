<!-- patch-doc
id: vehicle-ui
category: product
name: Vehicle 설정 메뉴
summary: Mici 설정에 Vehicle과 Steering·Cruise 하위 메뉴를 추가합니다.
-->

# vehicle-ui — Vehicle 설정 메뉴

## 개발 목적

Mici 설정에 Vehicle과 Steering·Cruise 하위 메뉴를 추가합니다.

## 작동 원리

기존 Mici NavScroller, BigButton 및 파라미터 위젯을 재사용합니다. 기존 Driving 메뉴는 보존합니다.

## 변경 범위

- Mici settings/settings.py: Vehicle 진입점 추가.
- Mici settings/vehicle.py: Steering, Cruise 및 기존 파라미터 제어 추가.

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
