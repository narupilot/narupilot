<!-- patch-doc
id: steering-angle-source
category: product
name: 조향각 소스 선택 설정
summary: 현대 계열 CAN FD 조향각·각속도 소스를 공통 차량 상태에서 선택합니다.
-->

# steering-angle-source — 조향각 소스 선택 설정

## 개발 목적

현대 계열 CAN FD 토크 조향 차량에서 SAS 또는 모터 위치 기반 MDPS 추정각을 공통 소프트웨어 조향 피드백으로 선택합니다.

## 작동 원리

card의 공통 carState 생성 지점에서 선택한 센서의 조향각과 각속도를 게시합니다. 원본 차량 인터페이스 상태는 보존하여 차량별 조향 고장 방지와 Panda 안전 검사를 변경하지 않습니다. MDPS 선택은 다음 주행의 정지 상태 검증 후 적용됩니다. 신호 오류 후 재활성화를 금지하고 횡방향 제어에 사용한 후의 오류는 해당 주행에서 임시 조향 고장으로 처리합니다. 원본 센서 진단은 carStateSP에 남기며 기존 SAS 학습 캐시를 덮어쓰지 않습니다.

## 변경 범위

- Mici Steering 설정, 영구 파라미터, card, carStateSP, 조향각 선택 헬퍼, paramsd, 회귀 테스트.
- 고정 opendbc의 MDPS_EstStrAnglVal 사용. opendbc 및 Panda 안전 코드 변경 없음.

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

<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

현대 계열 CAN FD 토크 조향 전용. 실제 MDPS 신호를 읽고 정지 샘플 검증, 오프셋 정렬, 신선도·유효범위 검사, 각속도 계산을 거쳐 공통 carState 조향각·각속도를 교체합니다. 초기 검증 실패 시 SAS 유지. 제어 사용 후 신호 오류 시 횡방향 제어 제한.

### 의존성

`vehicle-ui@1.0.0`.

### 안전 영향

실제 제어 피드백이 변경되는 실험 패치입니다. 50 ms 신선도, 정지 샘플 50개, 10도 정렬 범위, 0.5도 분산 범위, 2도 소스 차이는 미검증 설계값입니다. 차량별 신호 지원, 부호·오프셋·각속도, 전환 안정성 및 벤치·실기기 검증 전 병합 및 배포하지 않습니다.

### 검증 결과

원격 제품 커밋과 변경 범위를 확인했습니다. 회귀 테스트는 추가했으나 실행하지 않았습니다. 전체 git am 재생, Linux CI, 실제 로그 재생 및 실기기 검증은 미실시입니다.

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/steering-angle-source/1.1.0.patch)
- SHA-256: `28503f8cfbfef2baacd2d899ae0c829adb28c5d80dc2d3147385dabb0f2bb50b`
- 원본 커밋: `3398c8ae82f9b99f73820b2711a544b2e291a3d9`
