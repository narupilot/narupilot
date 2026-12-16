<!-- patch-doc
id: steering-angle-source
category: product
name: 조향각 소스 선택 설정
summary: 현대 계열 CAN FD 조향각·각속도 소스를 선택하고 SunnyLink 및 주행 중 비활성 구간 전환을 지원합니다.
-->

# steering-angle-source — 조향각 소스와 선택 흐름

## 개발 목적

현대 계열 CAN FD 토크 조향 차량에서 SAS 또는 모터 위치 기반 MDPS 추정각을 공통 소프트웨어 조향 피드백으로 선택합니다. 설정은 Mici와 SunnyLink 양쪽에서 제공하며, 횡방향 제어가 비활성인 구간에는 검증된 전환을 허용합니다.

## 작동 원리

card의 공통 carState 생성 지점에서 선택한 센서의 조향각과 각속도를 게시합니다. 원본 차량 인터페이스 상태는 보존하여 차량별 조향 고장 방지와 Panda 안전 검사를 변경하지 않습니다. MDPS 선택은 MDPS 자체의 정차 안정성과 유효성 검사를 통과해야 적용됩니다. 횡방향 제어가 비활성인 구간에만 검증된 전환을 허용하고, 선택한 각도 신호의 유효성을 독립적으로 검사합니다. 횡방향 제어가 활성 또는 미확인인 동안 선택 신호가 유효성을 잃으면 MDPS 재선택을 해당 주행 동안 차단하고, 제어 비활성 확인 후 SAS로 명시적으로 전환할 때까지 임시 고장으로 처리합니다. 원본 센서 진단은 carStateSP에 남기며 기존 SAS 학습 캐시를 덮어쓰지 않습니다. SunnyLink는 허용된 설정값만 offroad·비활성 상태에서 저장하고 내부 주행 상태의 원격 변경을 차단합니다.

## 변경 범위

- Mici Vehicle의 조향각 선택 컨트롤 및 상태 표시, SunnyLink Vehicle 설정 YAML/JSON, 원격 저장 검증, 영구 파라미터, card, carStateSP, 조향각 선택 헬퍼, paramsd 및 회귀 테스트.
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

<a id="version-1-1-1"></a>
## 버전 1.1.1

### 변경 사항

정적 분석 실패 수정: 설명 문자열을 단일 리터럴로 변경하고 선택 결과가 None이 아님을 검증한 뒤 수치 연산을 수행하도록 테스트를 정정합니다. 센서 선택 및 제어 안전 동작은 1.1.0과 동일합니다.

### 의존성

`vehicle-ui@1.0.0`.

### 안전 영향

1.1.0의 안전 제한 및 차량별 검증 필요 조건을 유지합니다. 실차 폐루프 및 센서 신호 검증은 미실시입니다.

### 검증 결과

2026-12-12 기준 head `30d6f55314d754a58be3b8301aa8425e13172d4d`의 [Linux CI 실행 48828151991](https://github.com/narupilot/narupilot/actions/runs/48828151991)에서 패치 재생, 정적 분석, Linux 빌드, UI 렌더링, 단위·통합 테스트 및 차량·안전 회귀 테스트 단계가 성공했습니다. 문서 필수 제목 검사에서 실패하여 전체 실행은 실패로 기록되었습니다. 이 문서 수정 후 최종 CI 재검증이 필요합니다. 실기기 검증은 미완료입니다.

### 실제 패치 파일

- [`1.1.1.patch`](../../narupilot/patches/versions/steering-angle-source/1.1.1.patch)
- SHA-256: `bba58b50cdde72e38e0f9d0e27a3c550f6033d032545e17d032f50b3da9cff18`
- 원본 커밋: `d424ad06ffb870ca99fb215943fc5b6d84e95037`

<!-- Aggregate version 1.2.0: steering-angle-source@1.1.1 + steering-angle-sunnylink@1.1.1 + steering-angle-engagement@1.0.0. -->
<a id="version-1-2-0"></a>
## 버전 1.2.0

### 변경 사항

`steering-angle-source@1.1.1`, `steering-angle-sunnylink@1.1.1`, `steering-angle-engagement@1.0.0`을 통합해 조향각 소스 선택, SunnyLink 설정, 횡방향 제어 비활성 구간 전환을 제공합니다. 세 버전의 제품 동작은 바꾸지 않으며 패치 구성을 하나의 ID로 통합합니다. 정차 정렬, 선택 소스 유효성, 활성 상태 및 재활성화 경계를 검사합니다.

### 의존성

`vehicle-ui@1.1.0`.

### 안전 영향

실제 조향 피드백을 선택하는 실험 패치입니다. 정차 정렬, 센서 유효성·신선도·범위 검사, 제어 활성 상태 확인 및 오류 후 재선택 금지를 유지합니다. 횡방향 제어 중 전환하지 않으며 Panda 하드웨어 안전 입력과 조향 명령 제한은 수정하지 않습니다. 차량별 신호, 전환 타이밍, 제어 연속성 및 실차 폐루프 검증은 별도로 필요합니다.

### 검증 결과

통합 전후 전체 패치 시리즈를 재생해 제품 트리가 `adc1b73f99ecd3abb916f51b790de70fe74c69ef`로 일치하는 것을 확인했습니다. Linux CI, SunnyLink 연동 및 실기기·실차 검증은 아직 수행하지 않았습니다.

### 실제 패치 파일

- [`1.2.0.patch`](../../narupilot/patches/versions/steering-angle-source/1.2.0.patch)
- SHA-256: `d3dab04efa980466f53eb2d7e1c7bd16bfc31f397c357c25cdc3c0279f352828`
- 원본 커밋: `1c785241dd5da55888fe720dd41fefec49a46e34`

<a id="version-1-2-1"></a>
## 버전 1.2.1

### 변경 사항

버전 1.2.0의 조향각 소스 선택, SunnyLink 설정 및 횡방향 제어 비활성 구간 전환 기능을 `vehicle-ui@1.2.0` 기준으로 재기반화합니다. 조향 로직의 제품 동작은 변경하지 않습니다.

### 의존성

`vehicle-ui@1.2.0`.

### 안전 영향

1.2.0의 조향 피드백 선택, 센서 유효성·신선도 검사, 제어 활성 중 전환 금지와 오류 후 재선택 금지를 유지합니다. 새 조향 동작이나 안전 정책 변경은 없습니다. 차량별 신호와 실차 폐루프 검증 필요 조건도 그대로입니다.

### 검증 결과

수용된 `origin/upstream` 기준으로 갱신한 전체 `dev.series`를 plain `git am` 재생해 새 결과 트리 `0bd5043dfda988c16d98221bae5ed03da1efc24d`를 만들었습니다. 이 결과는 이 작업의 polished product tree와 일치하며 `patch_stack.py verify`를 통과했습니다. SunnyLink 연동, Linux CI 및 실기기·실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.2.1.patch`](../../narupilot/patches/versions/steering-angle-source/1.2.1.patch)
- SHA-256: `2ee3f7801cf15a38729a28d4d3785bbad0ba756f88f4d17e1a5aa95114c4a4ea`
- 원본 커밋: `b301e2e26d8893c41bd17ec0179f9db340eace5e`

<a id="version-1-3-0"></a>
## 버전 1.3.0

### 변경 사항

SAS를 선택하면 sunnypilot 차량 인터페이스의 원본 CarState를 그대로 게시합니다. MDPS는 보정된 절대 추정각과 서로 다른 프레임의 시간차로 구한 부호 있는 각속도를 사용합니다. SAS로 영점을 맞추거나 두 값의 차이로 MDPS를 거부하지 않습니다. carStateSP의 narupilotMdpsMinusSasDeg와 narupilotMdpsDeltaValid는 진단 전용입니다.

### 의존성

`vehicle-ui@1.2.0`.

### 안전 영향

정차 중 별도 시각의 MDPS 50개를 요구하며 분산 범위 0.5도, 준비 중 각속도 1도/초, 운전자 조향 입력을 확인합니다. 프레임 유효 범위·예약값·시간 연속성·50ms 신선도·CAN 유효성·EPS 고장을 확인합니다. 1016도/초는 고정 DBC의 조향 속도 표현 상한을 적용한 방어적 한계로 실차 보정값이 아닙니다. 고정 오프셋이나 고착 신호는 이 검사만으로 판별하지 못합니다. 제어 활성 또는 상태 미확인 시 전환을 허용하지 않습니다. MDPS 사용 이력이 있는 주행에서는 혼합 학습 결과로 SAS 영구 캐시를 덮어쓰지 않습니다. 다음 onroad 전환에서 주행 표식을 초기화해 SAS 전용 주행의 저장을 복원합니다. 차량 인터페이스 원본과 Panda 제한은 유지합니다.

### 검증 결과

로컬 조향각 시험 14개가 통과했으나 PR 정적 분석에서 시험 도우미 C408 오류가 발생해 1.3.1로 대체했습니다. SAS 오류 보존, MDPS 독립성, 단절과 전환 제한을 확인했습니다. 실기기, 차량별 보정, 실제 신호 재생과 폐루프 주행은 미검증입니다.

### 실제 패치 파일

- [`1.3.0.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.0.patch)
- SHA-256: `208d2d998d8e80b342fd408a9581cc03d88c11a33f444b98a744621260fd228e`
- 원본 커밋: `b1740889bf3599d13a45d55dce758f41d07ab215`

<a id="version-1-3-1"></a>
## 버전 1.3.1

### 변경 사항

1.3.0의 SAS 원본 게시, MDPS 독립 검증 및 진단 동작을 유지하며 시험 데이터 생성 시 사전 리터럴을 사용합니다.

### 의존성

`vehicle-ui@1.2.0`.

### 안전 영향

1.3.0과 동일합니다. 제품 동작과 기존 차량·하드웨어 보호는 변경하지 않았습니다.

### 검증 결과

로컬 조향각 시험 14개와 해당 시험 파일의 Ruff 검사를 통과했습니다. [Linux PR 검증](https://github.com/narupilot/narupilot/actions/runs/48964270175)에서 단위·통합 1,846개, 안전·차량 325개가 통과했습니다. [채널 빌드](https://github.com/narupilot/narupilot/actions/runs/48966001488)에서 Linux와 ARM64/AGNOS 검증 후 [dev 사전 릴리스](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-dev-124a01ad2e290ad8ef248119c890fc334b2d67d6)로 게시했습니다. 실기기와 폐루프 주행은 미검증입니다.

### 실제 패치 파일

- [`1.3.1.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.1.patch)
- SHA-256: `433f3f8180c5dea2b86c867a2dd207f07bd3d7f501403d7f7587130b5a9073cd`
- 원본 커밋: `53c1b0e116cd0bef5d9fa180bdea71ab624e062b`

<a id="version-1-3-2"></a>
## 버전 1.3.2

### 변경 사항

SunnyLink의 Toyota BSM 항목과 로그 업로드 시험이 추가된 원본에서도 재생되도록 Hyundai capability 선언과 시험 함수의 위치를 옮겼습니다.

### 의존성

`vehicle-ui@1.2.0`.

### 안전 영향

조향 신호, 오류 판정, 전환 조건 및 원격 쓰기 제한을 변경하지 않았습니다. 두 파일 모두 행의 내용과 개수가 동일합니다.

### 검증 결과

승인 원본 `b12d757`과 후속 staging 대응 원본 `8058a22`에 대한 격리 재생을 확인했습니다. 후속 기준선의 운영 수용과 실기기 시험은 별도입니다.

### 실제 패치 파일

- [`1.3.2.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.2.patch)
- SHA-256: `27fa747fe4d792dc52d354bc07505dc17f07100f5cc9975675a635e5a0bcf565`
- 원본 커밋: `6a026ac844260968d309ff777385620feaca45c6`

<a id="version-1-3-3"></a>
## 버전 1.3.3

### 변경 사항

선행 Vehicle 화면의 버전 고정만 갱신했습니다. 1.3.2와 같은 조향각 소스를 재생합니다.

### 의존성

`vehicle-ui@1.2.1`.

### 안전 영향

센서 선택, 오류 처리, 안전 제한과 차량 제어는 변경하지 않습니다.

### 검증 결과

이전 버전과 제품 파일 변경이 없음을 확인했습니다. 실차 안전 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.3.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.3.patch)
- SHA-256: `fc515d2f2ad8a78774bfbe0192be7fa502af6f14b5e8dc76cae264125a4d9008`
- 원본 커밋: `df14fe9866dcb67861818815e8a5c6cfccdc545a`

<a id="version-1-3-4"></a>
## 버전 1.3.4

### 변경 사항

선행 패치의 정확한 버전 고정만 갱신했습니다. 직전 버전과 제품 코드는 동일합니다.

### 의존성

`vehicle-ui@1.2.2`.

### 안전 영향

센서 선택, 오류 처리, 안전 제한과 차량 제어는 변경하지 않습니다.

### 검증 결과

이전 버전과 제품 파일 변경이 없음을 확인했습니다. 실차 안전 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.4.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.4.patch)
- SHA-256: `08c687e021ef59556ffd1fef15ab92aa054cceda95dca405813bbcb1c6faf216`
- 원본 커밋: `43a6856968105bb76e90c2986060d07311c7dad4`

<a id="version-1-3-5"></a>
## 버전 1.3.5

### 변경 사항

기능별 Steering 메뉴의 첫 항목에 순정 BigMultiToggle로 SAS와 MDPS를 표시합니다.

### 의존성

`vehicle-ui@1.3.0`

### 안전 영향

센서 유효성, 오류 처리, 횡제어 상태 확인과 전환 보호를 유지합니다. 센서 선택 시 저장 직전에 허용 조건을 재확인합니다.

### 검증 결과

UI 회귀 시험과 기존 센서 처리 코드의 변경 여부를 확인했습니다. 실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.5.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.5.patch)
- SHA-256: `41c6f5dabc10fda11b086be92298beced8ff812a1aee583dee4e204794c96fc1`
- 원본 커밋: `c89e5f1627b933c700a41517edb7874e91df462e`

<a id="version-1-3-6"></a>
## 버전 1.3.6

### 변경 사항

Vehicle 테스트 호환 버전으로 의존성을 고정했습니다. 센서 코드는 동일합니다.

### 의존성

`vehicle-ui@1.3.1`

### 안전 영향

센서 유효성, 오류 처리, 횡제어 상태 확인과 전환 보호를 유지합니다. 센서 선택 시 저장 직전에 허용 조건을 재확인합니다.

### 검증 결과

UI 회귀 시험과 기존 센서 처리 코드의 변경 여부를 확인했습니다. 실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.6.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.6.patch)
- SHA-256: `755173fc1e1aab21ee587cd365a652a2d979df90f02294f6058363ff85fd8c3f`
- 원본 커밋: `9d39bc6250e59b03c4450b97c690a743701eee00`

<a id="version-1-3-7"></a>
## 버전 1.3.7

### 변경 사항

SAS는 원본 상태를 사용하고 MDPS는 조향각과 시간차로 계산한 각속도만 교체합니다. 이미 선택한 MDPS 측정이 유효하면 순정 EPS 임시·영구 고장 비트를 그대로 전달합니다. EPS 오류만으로 SAS로 전환하고 오류가 사라진 뒤에도 임시 고장을 유지하던 중복 처리를 제거했습니다.

### 의존성

`vehicle-ui@1.3.1`

### 안전 영향

- 순정 횡제어 차단과 오류 복구, 영점 보정, 차량 인터페이스와 Panda 입력은 그대로입니다. 오류 중 MDPS 신규 선택은 금지합니다.
- 정차 중 비조작 상태의 50개 안정 표본, CAN 유효성, 유한값과 예약값, 50 ms 신선도, 시간 순서, 각속도 범위와 전환 보호를 유지합니다. SAS와의 차이는 진단용입니다.
- 실제 피드백 손실은 순정 EPS 비트만으로 검출할 수 없습니다. 제어 활성 또는 상태 미확인 중 손실은 주행 단위 MDPS 잠금과 임시 고장을 유지합니다. 비활성 확인 후 명시적 SAS 선택만 추가 고장을 해제합니다. 혼합 주행의 SAS 학습 캐시 보호도 유지합니다.

### 검증 결과

- 아이오닉 5 로그의 CAN 파서 MDPS 갱신 시점마다 원본 SAS, 1.3.6, 1.3.7을 비교했습니다. 18번 47,609회 중 순정 임시 고장 12회를 모두 전달했고 추가 고장은 2,378회에서 0회로 감소했습니다. 19번 37,501회에서는 양쪽 모두 추가 고장이 없었습니다.
- 순정 오류는 MDPS_LkaFailSta에서 복원하고 최신 carState 및 현재·직전 carControl의 횡제어 상태를 사용했습니다. 두 로그 각각 마지막 불완전 메시지는 제외했습니다. 전체 프로세스의 시간 동기 재생은 아닙니다.
- 로컬 18개 시험에서 고장 주입·복구와 순정 토크 제어기·차량 모델 기반 600주기 모의 폐루프를 확인했습니다. 동일 입력에서 세 경로 출력은 일치했습니다. macOS 로컬 시험의 Params 불리언 조회는 False로 대체했습니다. 실차 및 하드웨어 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.7.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.7.patch)
- SHA-256: `b5691619119f9092d78ccc7eeb6ebeeac946e1bf3c31137d6b8d12f58dccaebe`
- 원본 커밋: `dbd17645b994d446c8977c2b809a69cbf1258fe7`
