# narupilot

`narupilot`은 [sunnypilot](https://github.com/sunnypilot/sunnypilot)을 직접 업스트림으로 삼는 독립 프로젝트입니다. 기반 코드는 [comma.ai openpilot](https://github.com/commaai/openpilot)에서 이어집니다. 순정 openpilot의 사용 경험을 최대한 유지하면서 한국 환경과 현대·기아차 지원을 우선합니다.

개발자는 패치 카탈로그를 통해 변경을 제안하고, 관리자는 업스트림 수용과 채널 운영을 맡습니다. 저장소 구조, 정책, 실제 개발 절차 및 운영 상태는 아래 문서를 기준으로 확인합니다.

## 설치 주소와 저장소 브랜치

comma four 설치 서비스에서 사용하는 주소는 개발 채널 [`narupilot/dev`](https://github.com/narupilot/narupilot/tree/dev)와 안정 채널 [`narupilot/main`](https://github.com/narupilot/narupilot/tree/main)입니다. 이 두 브랜치는 설치용 배포 산출물이며 소스 작업 대상이 아닙니다. 개발 PR은 `dev-source`, 안정 소스와 신뢰된 운영 자동화는 기본 브랜치 `main-source`, 승인된 원본 미러는 `upstream`에서 관리합니다. 브랜치별 역할과 이전 기록 호환성은 [업스트림 정책](docs/upstream-policy.md)을 따릅니다.

## 시작하기

- [개발 로드맵과 할 일](https://github.com/narupilot/narupilot/blob/main-source/ROADMAP.md)
- 개발 에이전트 진입점: [AGENTS.md](AGENTS.md)
- 개발·패치 제작과 dev-source PR: [패치 개발 안내](docs/patch-development.md)
- 브랜치·패치·업스트림·채널 정책: [업스트림 정책](docs/upstream-policy.md)
- Actions 운영·장애 대응·현재 hold: [운영 안내](docs/operations.md)

Python 개발 환경은 sunnypilot 저장소의 고정 설정을 따릅니다. 제품 설치 지침이나 실기기 시험 증빙을 제공하는 저장소가 아닙니다. 사전 빌드 provenance는 실기기 검증을 수행하지 않았음을 명시합니다. 최신 검증·staging hold 상태는 운영 안내와 신뢰된 GitHub Actions 실행을 확인하세요.

## 자체 패치 카탈로그

아래 목록은 main-source와 dev-source 카탈로그의 패치 ID 합집합을 표시하고, stable/dev 버전 열은 각 채널의 실제 series 선택을 반영합니다. 목록과 버전 링크는 자동 검증됩니다. `stable` 선택은 안정 승인 카탈로그 상태를 나타내며, 공개 릴리스 게시 완료를 뜻하지 않습니다. 승인 메타데이터는 카탈로그에서, 실제 공개 릴리스는 [GitHub Releases](https://github.com/narupilot/narupilot/releases)에서 각각 확인하세요.

<!-- narupilot-patch-catalog:start -->

### 제품 패치

stable 또는 dev에서 선택한 제품 패치입니다.

| ID | 명칭 | 간략 설명 | stable 선택 | dev 선택 |
| --- | --- | --- | --- | --- |
| `0001-branding` | [narupilot UI 워드마크](docs/patches/0001-branding.md) | 기본·sunnypilot 홈, 화면 보호기, 소프트웨어 삭제 메뉴와 Mici 초기 교육의 제품명을 narupilot으로 통일합니다. | [1.1.0](docs/patches/0001-branding.md#version-1-1-0) | [1.1.1](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/0001-branding.md#version-1-1-1) |
| `runtime-channel-contract` | [명시적 런타임 채널 및 업데이트 대상](docs/patches/runtime-channel-contract.md) | 빌드에 고정된 Narupilot 채널 메타데이터로 개발·안정 분류를 결정하고, 설치기 업데이트 대상을 dev/main 배포 브랜치로 제한합니다. | [1.0.1](docs/patches/runtime-channel-contract.md#version-1-0-1) | [1.0.3](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/runtime-channel-contract.md#version-1-0-3) |
| `vehicle-ui` | [Vehicle 설정 메뉴](docs/patches/vehicle-ui.md) | Mici Vehicle 메뉴에 Steering·Cruise 설정을 제공합니다. | [1.4.1](docs/patches/vehicle-ui.md#version-1-4-1) | [1.4.4](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/vehicle-ui.md#version-1-4-4) |
| `software-update-ui` | [업데이트 적용 상태](docs/patches/software-update-ui.md) | 다운로드 완료와 설치 완료를 구별하고 설치 대기 시 기본 버튼에서 재부팅을 요청합니다. | [1.0.3](docs/patches/software-update-ui.md#version-1-0-3) | [1.0.5](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/software-update-ui.md#version-1-0-5) |
| `vehicle-identity` | [공통 차량 식별](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/vehicle-identity.md) | 속도 학습과 운전자 위치 설정에 VIN 키와 ECU 구성 비교 함수를 제공합니다. | — | [1.0.0](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/vehicle-identity.md#version-1-0-0) |
| `driver-side` | [차량별 운전석 위치](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/driver-side.md) | 차량별로 최초 감지한 운전석을 기억하며 정차 중 왼쪽 또는 오른쪽을 직접 지정할 수 있습니다. | — | [1.2.9](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/driver-side.md#version-1-2-9) |
| `steering-angle-source` | [조향각 소스 선택 설정](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-source.md) | 현대 계열 CAN FD 조향각·각속도 소스를 선택하고 SunnyLink 및 주행 중 비활성 구간 전환을 지원합니다. | — | [1.3.16](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-source.md#version-1-3-16) |
| `jetlink` | [Jetlink 외부 연산기](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/jetlink.md) | USB로 연결한 연산기에 주행 모델 추론을 맡기고 연결 장애 시 로컬 모델로 복귀합니다. | — | [1.1.13](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/jetlink.md#version-1-1-13) |
| `mirror` | [narupilot Mirror](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/mirror.md) | 허용한 기기에 로컬 네트워크로 차량 화면과 카메라 영상을 전송합니다. | — | [1.0.21](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/mirror.md#version-1-0-21) |
| `steering-delay` | [조향 지연 선택](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-delay.md) | 조향 지연 자동 학습과 수동 설정을 모든 소비 경로에 동일하게 반영합니다. | — | [1.0.0](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-delay.md#version-1-0-0) |
| `opendbc-integration` | [차량 인터페이스 연동](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/opendbc-integration.md) | 검증된 차량 인터페이스 커밋을 고정하고 속도 관측 프레임 해독을 위임합니다. | — | [1.0.6](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/opendbc-integration.md#version-1-0-6) |
| `speed-source-selection` | [속도 소스 선택](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/speed-source-selection.md) | 차량별 계기판 속도를 추정하고 지원하는 아이오닉 5의 Dev 소프트웨어 크루즈에서도 선택 속도를 사용합니다. | — | [1.10.5](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/speed-source-selection.md#version-1-10-5) |
| `hyundai-lead-display` | [현대·기아 선행차 표시](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/hyundai-lead-display.md) | 기록된 CAN FD와 선행차 관측으로 예측·적응형 필터를 비교합니다. 차량 송신은 비활성입니다. | — | [1.0.7](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/hyundai-lead-display.md#version-1-0-7) |
| `maneuver-linked-turn-signals` | [메뉴버 연동 방향지시등 요청 상태 머신](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/maneuver-linked-turn-signals.md) | 원터치 요청과 운전자 조향 취소를 독립 모듈에서 검증합니다. 실제 차량 제어는 연결하지 않습니다. | — | [1.0.7](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/maneuver-linked-turn-signals.md#version-1-0-7) |
| `hyundai-cruise-engagement` | [현대·기아·제네시스 크루즈 시작 속도](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/hyundai-cruise-engagement.md) | 소프트웨어 종방향 제어에서 ＋는 기본 속도 이상으로, −는 현재 속도로 시작합니다. 중앙 버튼은 해제만 합니다. | — | [1.0.6](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/hyundai-cruise-engagement.md#version-1-0-6) |

<details>
<summary>이전 제품 패치 (현재 미선택)</summary>

| ID | 명칭 | 간략 설명 | stable 선택 | dev 선택 |
| --- | --- | --- | --- | --- |
| `steering-angle-sunnylink` | [SunnyLink 조향각 소스 설정](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-sunnylink.md) | [이전 분리 패치] SunnyLink 현대 계열 Vehicle 설정에서 조향각 소스를 변경합니다. steering-angle-source@1.2.0에 통합되었습니다. | — | — |
| `vehicle-settings-completion` | [Mici Vehicle 설정 보완](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/vehicle-settings-completion.md) | [이전 분리 패치] SunnyPilot Steering·Cruise의 누락 항목과 하위 설정을 Mici에 추가합니다. vehicle-ui@1.1.0에 통합되었습니다. | — | — |
| `steering-angle-engagement` | [횡방향 제어 세션별 조향각 선택](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-engagement.md) | [이전 분리 패치] 횡방향 제어 비활성 상태에서 검증된 조향각 소스를 선택합니다. steering-angle-source@1.2.0에 통합되었습니다. | — | — |

</details>

### 내부 인프라·운영 정책 패치

| ID | 명칭 | 간략 설명 | stable 선택 | dev 선택 |
| --- | --- | --- | --- | --- |
| `repo-initial-policy` | [저장소 초기 정책 문서](docs/patches/repo-initial-policy.md) | 독립 narupilot 저장소의 기본 README와 업스트림 정책 문서 seed를 제공합니다. | [1.0.0](docs/patches/repo-initial-policy.md#version-1-0-0) | [1.0.0](docs/patches/repo-initial-policy.md#version-1-0-0) |
| `baseline-validation` | [기준선 검증 정책](docs/patches/baseline-validation.md) | 초기 staging 기준선 확인과 검증 근거 보존을 위한 운영 문서 seed입니다. | [1.0.0](docs/patches/baseline-validation.md#version-1-0-0) | [1.0.0](docs/patches/baseline-validation.md#version-1-0-0) |
| `actions-safety-audit` | [Actions 권한 및 안전 점검](docs/patches/actions-safety-audit.md) | 상속된 GitHub Actions의 외부 쓰기와 배포 경로를 검토하는 운영 문서 seed입니다. | [1.0.0](docs/patches/actions-safety-audit.md#version-1-0-0) | [1.0.0](docs/patches/actions-safety-audit.md#version-1-0-0) |
| `branch-remote-scope` | [브랜치·원격 쓰기 경계](docs/patches/branch-remote-scope.md) | narupilot origin과 sunnypilot fetch-only upstream의 역할을 명시합니다. | [1.0.0](docs/patches/branch-remote-scope.md#version-1-0-0) | [1.0.0](docs/patches/branch-remote-scope.md#version-1-0-0) |
| `patch-based-integration` | [패치 기반 업스트림 통합](docs/patches/patch-based-integration.md) | 자체 변경을 불변 patch series로 재생하고 upstream 소스와 분리합니다. | [1.0.0](docs/patches/patch-based-integration.md#version-1-0-0) | [1.0.0](docs/patches/patch-based-integration.md#version-1-0-0) |
| `staging-independent-channels` | [staging 기반 독립 채널](docs/patches/staging-independent-channels.md) | 공식 staging 기준으로 dev와 stable을 독립 검증·게시하는 정책을 정의합니다. | [1.1.0](docs/patches/staging-independent-channels.md#version-1-1-0) | [1.1.0](docs/patches/staging-independent-channels.md#version-1-1-0) |
| `operations-status` | [운영 상태 명세](docs/patches/operations-status.md) | 문서상 자동화 상태를 검증된 구현 및 실행 근거와 일치시킵니다. | [1.0.0](docs/patches/operations-status.md#version-1-0-0) | — |

<!-- narupilot-patch-catalog:end -->

패치 상세 명세는 [`docs/patches/`](docs/patches/README.md)에 있습니다. 새 패치나 버전 갱신은 상세 명세와 이 목록을 함께 갱신해야 하며, 채널별 series를 참조한 `patch_docs.py validate`가 누락·불일치·깨진 링크를 차단합니다. 정확한 refs 지정 명령은 개발 안내를 따릅니다.

## 사용자 데이터와 안전 고지

기반 소프트웨어는 기본 설정에서 주행 데이터를 comma 서버로 업로드할 수 있습니다. 도로 방향 카메라, CAN, GPS, IMU, 자력계, 온도 센서, 충돌 정보와 운영체제 로그가 기록될 수 있습니다. 운전자 방향 카메라와 마이크는 설정에서 명시적으로 동의한 경우에만 기록됩니다. 데이터 수집은 설정에서 끌 수 있습니다. 사용자는 관련 서비스와 데이터 처리 조건을 직접 확인해야 합니다. narupilot 초기화는 이 동작을 변경하지 않았습니다.

이 프로젝트는 연구·개발용 소프트웨어입니다. 운전자는 항상 주행을 감독하고 차량을 제어할 책임이 있습니다. `dev`는 차량 시험 전 실험 기능을 포함할 수 있습니다. 안정 릴리스와의 차이는 [채널별 차량 검증 기준](docs/upstream-policy.md#채널별-차량-검증-기준)을 확인하세요. CI와 사전 빌드 검증은 실기기 시험이 아닙니다. 게시 산출물은 `device_validation_status: not_performed`로 이를 명시하며 특정 차량의 실기기 호환성은 보장하지 않습니다.

## 라이선스와 원본 고지

원본 `LICENSE`와 파일별 라이선스·저작권 고지를 보존합니다. sunnypilot은 MIT License로 배포되며, 일부 코드는 openpilot 및 별도 라이선스를 포함합니다. 자세한 조건은 [`LICENSE`](LICENSE)와 각 파일의 고지를 확인하세요.

> openpilot is released under the MIT license. Some parts of the software are released under other licenses as specified.
>
> Any user of this software shall indemnify and hold harmless Comma.ai, Inc. and its directors, officers, employees, agents, stockholders, affiliates, subcontractors and customers from and against all allegations, claims, actions, suits, demands, damages, liabilities, obligations, losses, settlements, judgments, costs and expenses (including without limitation attorneys’ fees and costs) which arise out of, relate to or result from any use of this software by user.
>
> **THIS IS ALPHA QUALITY SOFTWARE FOR RESEARCH PURPOSES ONLY. THIS IS NOT A PRODUCT.**
> **YOU ARE RESPONSIBLE FOR COMPLYING WITH LOCAL LAWS AND REGULATIONS. NO WARRANTY EXPRESSED OR IMPLIED.**

## 커뮤니티

- sunnypilot [문서](https://docs.sunnypilot.ai/)
- sunnypilot [커뮤니티](https://community.sunnypilot.ai/)
- sunnypilot [후원](https://github.com/sponsors/sunnyhaibin)
- comma.ai [connect](https://connect.comma.ai/)
