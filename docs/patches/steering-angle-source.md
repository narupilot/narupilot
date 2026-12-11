<!-- patch-doc
id: steering-angle-source
category: product
name: 조향각 소스 선택 설정
summary: SAS·MDPS 선택값을 저장하는 실험 설정을 추가하며 실제 제어 입력은 변경하지 않습니다.
-->

# steering-angle-source — 조향각 소스 선택 설정

## 개발 목적

SAS·MDPS 선택값을 저장하는 실험 설정을 추가하며 실제 제어 입력은 변경하지 않습니다.

## 작동 원리

영구 문자열 파라미터 NarupilotSteeringAngleSource에 SAS 또는 MDPS를 기록합니다. 기본값 및 알 수 없는 값의 표시 fallback은 SAS입니다. 시동이 꺼진 상태에서만 선택을 저장하며, 실제 차량 입력은 변경하지 않는다는 안내를 표시합니다.

## 변경 범위

- openpilot/common/params_keys.h: 영구 파라미터 등록.
- Mici settings/vehicle.py: 조향각 소스 선택 및 상태 안내.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

SAS/MDPS 실험 선호값 선택 및 저장. MDPS 실제 신호 해석, 제어 입력 연결 및 차량별 적격성 검증은 포함하지 않습니다.

### 의존성

`vehicle-ui@1.0.0`.

### 안전 영향

선택값 저장만 구현합니다. 실제 조향 제어 입력 및 안전 정책은 변경하지 않습니다. 차량 신호의 의미, 유효성, 단위, 동기화 및 실패 처리는 별도 구현과 시험이 필요합니다.

### 검증 결과

원격 제품 커밋과 변경 범위를 확인했습니다. 전체 patch replay, Linux CI, 렌더링 및 실기기 검증은 아직 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/steering-angle-source/1.0.0.patch)
- SHA-256: `afd444f354b3c26d264bdcc02a0054d830ea35747805a191cb3610dc3f101767`
- 원본 커밋: `0f779e021c9c22f5435e04d42ec4a1776d8e3d86`
