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

card의 공통 carState 생성 지점에서 선택한 센서의 조향각과 각속도를 게시합니다. 원본 차량 인터페이스 상태는 보존하여 차량별 조향 고장 방지와 Panda 안전 검사를 변경하지 않습니다. MDPS 선택은 MDPS 자체의 정차 안정성과 유효성 검사를 통과해야 적용됩니다. 횡방향 제어가 비활성인 구간에만 검증된 전환을 허용하고, 선택한 각도 신호의 유효성을 독립적으로 검사합니다. 횡방향 제어가 활성 또는 미확인인 동안 선택 신호가 유효성을 잃으면 MDPS 재선택을 해당 주행 동안 차단하고, 제어 비활성 확인 후 SAS로 명시적으로 전환할 때까지 임시 고장으로 처리합니다. 원본 센서 진단은 carStateSP에 남기며 각 소스의 학습값은 분리합니다. MDPS 학습은 SAS 캐시를 덮어쓰지 않습니다. SunnyLink는 허용된 설정값만 offroad·비활성 상태에서 저장하고 내부 주행 상태의 원격 변경을 차단합니다.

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

실제 제어 피드백이 변경되는 실험 패치입니다. 50 ms 신선도, 정지 샘플 50개, 10도 정렬 범위, 0.5도 분산 범위, 2도 소스 차이는 미검증 설계값입니다. 차량별 신호 지원, 부호·오프셋·각속도와 전환 안정성을 검증합니다. 벤치·실차 시험은 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)에 따라 Stable 릴리스 전에 통과해야 합니다.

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

1.2.0의 조향 피드백 선택, 센서 유효성·신선도 검사, 제어 활성 중 전환 금지와 오류 후 재선택 금지를 유지합니다. 새 조향 동작이나 안전 정책 변경은 없습니다. 차량별 신호와 실차 폐루프 검증 범위는 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)을 따릅니다.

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

<a id="version-1-3-8"></a>
## 버전 1.3.8

### 변경 사항

- card에서 실제로 게시한 선택 결과를 carState와 같은 Event의 narupilotSteeringSource에 표시합니다. 설정 요청과 주행 중 한 번이라도 선택했는지를 나타내는 표식은 저장 키를 결정하지 않습니다.
- 기존 SAS의 LiveParametersV2 형식을 유지합니다. LiveParametersMdpsV1에는 차종 식별값과 MDPS 학습 이벤트를 함께 저장합니다. 첫 MDPS 사용은 감사의 분리 모사와 같이 공칭 조향비·평균 영점 0°·강성 1로 시작합니다. 17개 주행에서 같은 SAS 캐시가 반복된 기록이 있어 이를 MDPS의 초기값으로 복제하지 않습니다.
- 전환과 복귀 시 해당 소스의 최근 유효 조향비와 평균 영점만 이어받습니다. 자세 보정은 보존하고 필터의 순간 상태를 섞지 않습니다. 정상 주행의 강성 초기화와 1,200프레임 저장 주기를 유지합니다. 마지막 저장 이후의 미저장 값은 재부팅 시 소실될 수 있습니다.
- 롤백 시 Dev 목록에서 1.3.7 및 당시의 의존 버전 JetLink 1.1.3, Mirror 1.0.11을 함께 복원합니다. 조향 지연 패치는 독립적으로 유지할 수 있습니다.

### 의존성

`vehicle-ui@1.3.1`

### 안전 영향

신호 선택, 센서 고장 보호, 영점 학습식과 차량 제어는 그대로입니다. 실패한 검사 중 소스가 바뀌면 검사된 새 carState가 올 때까지 유효한 결과를 내지 않습니다. 무효·출처 불명·재생 표본으로 캐시를 갱신하지 않습니다. 이전 기록은 새 표식이 없으므로 실제 선택 분석에는 carStateSP 기록을 사용합니다.

### 검증 결과

원본 로그 688개 크기·SHA-256 일치. 기존 감사의 9상태 근사 모델을 재실행했습니다. 07 이후 5 m/s 이상 자이로 비교 9개 주행 52,010표본의 요레이트 RMSE는 캐시 반복 복원 2.893, 분리 모사 2.764 mrad/s였습니다. 이 모사는 관측된 종료값을 다음 주행에 전달합니다. 실제 저장 시점 또는 폐루프 성능을 재현하지 않습니다. 별도로 17개 주행의 모사 종료값을 캐시 코드에서 직렬화하고 재시작·전환·복귀를 확인했습니다. 실기기 및 초저속 진동 해소는 미검증입니다.

### 실제 패치 파일

- [`1.3.8.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.8.patch)
- SHA-256: `a10f556453c3dc242b73082c238b5711913333aaad9ef8dce7d9ea35e8739ac0`
- 원본 커밋: `ca1233c166c082a1fa89f40560f225f3942062f7`

<a id="version-1-3-9"></a>
## 버전 1.3.9

### 변경 사항

횡제어 중 조향 소스 변경 금지 원칙을 학습 응답까지 적용합니다. MDPS 전환 이후 carState와 vehicleParameters의 출처가 일치하고 응답이 전환 시각보다 이르지 않아야 전환이 완료됩니다. SAS 전용 차량과 출처 표식이 없는 과거 로그의 동작은 유지합니다.

### 의존성

`vehicle-ui@1.3.1`

### 안전 영향

새 학습 응답 전에는 횡제어 재활성화를 허용하지 않습니다. 기존 활성 조건을 모두 적용하며 새 영점 추정이나 토크 보정을 도입하지 않습니다. 소스 일치는 영점 수렴을 보장하지 않습니다.

### 검증 결과

비동기 응답, 연속 전환, 무효 응답과 복귀 시험을 추가했습니다. 합성 시험에서 첫 MDPS 영점과 실제 편차가 다르면 재활성 토크 차이가 남을 수 있습니다. 실제 차량 및 폐루프 미검증.

### 실제 패치 파일

- [`1.3.9.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.9.patch)
- SHA-256: `33f6bc65ec2a0857dc559cecec3f86f6f5b6506d3e3dc5129b0609b8fe3978a7`
- 원본 커밋: `f2c074eef5e569a70ea73effb7c0380e9cecece8`

<a id="version-1-3-10"></a>
## 버전 1.3.10

### 변경 사항

실제 SAS↔MDPS 전환 뒤 첫 횡제어 활성 프레임에서만 현재 일치하는 조향각과 차량 파라미터로 계산한 횡가속도로 지연 버퍼를 채웁니다. 기본 토크 제어기와 v0 모두 이전 소스의 지연 이력을 재사용하지 않습니다.

### 의존성

`vehicle-ui@1.3.1`

### 안전 영향

순정 비활성 reset, 곡률 제한, 제어 게인, 최초 영점 0°, 활성화 조건을 유지합니다. 다른 제어기 이력은 초기화하지 않습니다.

### 검증 결과

소스 전환, 지연 응답, 복귀, 같은 소스 재활성에 대한 버퍼 회귀 시험을 추가했습니다. 합성 시험에서 두 제어기의 첫 활성 직전 버퍼를 대조했습니다. 실제 차량 미검증입니다.

### 실제 패치 파일

- [`1.3.10.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.10.patch)
- SHA-256: `9eea5cb52b4e43d331167e9cdf6ef385b331e755959d2a787047e53e15b96164`
- 원본 커밋: `58b5ccc2b0f4e88ad74c1a1f4f59af4ef1e730d4`

<a id="version-1-3-11"></a>
## 버전 1.3.11

### 변경 사항

차량 설정 1.4.0에 맞춰 SAS/MDPS 선택을 재적용하고 SunnyLink의 설정별 읽기·쓰기 권한을 검증합니다. 차종과 offroad, 비제어 상태가 확인된 경우에만 조향각 선호값을 기록합니다. 원격 지연 설정은 Mici와 같은 초 단위와 고급 설정 조건을 사용합니다. 표시 조건, 상위 설정, 선택지 및 범위 검사를 기기에서도 수행합니다. 내부 상태 및 학습 캐시는 노출하지 않습니다.

### 의존성

`vehicle-ui@1.4.0`

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.11.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.11.patch)
- SHA-256: `94271c667ef3476ba00cf957ca5cfc3c1fee82f2a1660f6c748265d836d12208`
- 원본 커밋: `2277e8d7fb8beb6db479d99d8dd53652a429b80e`

<a id="version-1-3-12"></a>
## 버전 1.3.12

### 변경 사항

Vehicle UI 1.4.1에 맞춰 의존 버전을 고정합니다. 이전 버전의 기능 패치 본문은 동일합니다.

### 의존성

`vehicle-ui@1.4.1`

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.12.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.12.patch)
- SHA-256: `3cc6c7f2191c9fe20d8fb9239982727ada11e1ed658b00ca8c6a309daa5e6fc1`
- 원본 커밋: `7075678a0b301605a4969f8d1553c5590f999a9a`

<a id="version-1-3-13"></a>
## 버전 1.3.13

### 변경 사항

`IsNarupilotStable` 키를 사용하는 SunnyLink 검사와 파라미터 등록의 선행 패치를 명시합니다. 운전자 위치의 선택 여부에 영향을 받지 않도록 Vehicle 화면의 적용 문맥을 정리합니다.

### 의존성

`runtime-channel-contract@1.0.2`, `vehicle-ui@1.4.2`

### 안전 영향

조향각 및 각속도 입력, 제어 중 전환 제한과 오류 처리는 그대로 유지합니다.

### 검증 결과

기존 Dev 원본 `5a8d2ec8418f53834b002d0b6aff37d6d3c90ea1`에서 선언한 선행 패치와의 독립 재생, 이 패치와 후속 의존 패치 제거 후 재생, 전체 제품 트리 동일성 검사를 통과했습니다. 실기기 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.3.13.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.13.patch)
- SHA-256 `bdf50494e332a8abf277ae8a8593179a4cde3f02f3573a5066f001859f0e01b3`
- 원본 커밋 `57b71cccbb38a886dcf68c6ed7effea0731e70b5`

<a id="version-1-3-14"></a>
## 버전 1.3.14

### 변경 사항

공식 SunnyLink 로컬·Bluetooth 보호와 기존 쓰기 제한을 모두 유지합니다. 로컬 전용 키를 목록과 메타데이터에서도 제외하고 허용된 설정을 양성 대조군으로 검사합니다.

### 의존성

`runtime-channel-contract@1.0.3`, `vehicle-ui@1.4.2`

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

승인 원본과 기존 Dev의 변경 경로를 대조합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.3.14.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.14.patch)
- SHA-256 `fa2198b2a90009e95d721c050199a601d163d91eb64f78b17e802fba7374abb2`
- 원본 커밋 `4026482a82a719e9482f908074ace3321ea35d17`

<a id="version-1-3-15"></a>
## 버전 1.3.15

### 변경 사항

제품 diff를 그대로 유지하고 `steering-angle-source@1.3.14`의 선행 버전만 갱신합니다.

### 의존성

`runtime-channel-contract@1.0.3`, `vehicle-ui@1.4.3`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.3.15.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.15.patch)
- SHA-256 `56617e2ddf43a229425650c02747c00382d825c3489a8f8092ac6c45d2511e68`
- 원본 커밋 `675e95ba6fde9fa1efb32b6e76e9a3c75784a98d`

<a id="version-1-3-16"></a>
## 버전 1.3.16

### 변경 사항

제품 diff를 그대로 유지하고 `steering-angle-source@1.3.15`의 선행 버전만 갱신합니다.

### 의존성

`runtime-channel-contract@1.0.3`, `vehicle-ui@1.4.4`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.3.16.patch`](../../narupilot/patches/versions/steering-angle-source/1.3.16.patch)
- SHA-256 `f07b038389e9af40317b634595e8459efdb67f0a39f374e25fef3690bebcc860`
- 원본 커밋 `7e7f57bc2ca92132e4140aa648e206c0753897df`
