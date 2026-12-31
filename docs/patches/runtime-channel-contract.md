<!-- patch-doc
id: runtime-channel-contract
category: product
name: 명시적 런타임 채널 및 업데이트 대상
summary: 빌드에 고정된 Narupilot 채널 메타데이터로 개발·안정 분류를 결정하고, 설치기 업데이트 대상을 dev/main 배포 브랜치로 제한합니다.
-->

# runtime-channel-contract — 명시적 런타임 채널 및 업데이트 대상

브랜치 명칭 변경과 런타임 동작을 분리하기 위한 제품 패치입니다. 빌드 산출물에 채널 manifest를 포함해 `dev`와 `stable`을 명시하고, Narupilot updater의 선택 목록을 실제 배포 브랜치로 한정합니다.

## 개발 목적

설치 주소 `narupilot/dev`와 `narupilot/main`을 개발·안정 배포 경로로 사용하면서 소스 브랜치 `dev-source`와 `main-source`가 사용자 업데이트 대상으로 노출되지 않도록 합니다. 업스트림 sunnypilot 브랜치 분류는 Narupilot이 아닌 원격에서는 기존 동작을 유지합니다.

## 작동 원리

ARM64/AGNOS 빌드가 신뢰된 채널 입력 `dev` 또는 `stable`을 `narupilot-channel.json`으로 산출물에 기록합니다. 런타임 `BuildMetadata`는 이 명시 정보를 우선 사용하며, marker가 없는 과거 이미지에서는 상속된 브랜치 이름 fallback을 유지합니다. marker가 있으나 형식이 잘못되면 분류를 추측하지 않고 실패합니다. marker가 있는 Narupilot 배포 updater는 분기 목록에서 `dev`와 `main`만 노출하고 다른 target 설정을 거부합니다. marker 없는 소스 체크아웃과 sunnypilot은 기존 브랜치 분류 및 마이그레이션 동작을 유지합니다.

## 변경 범위

| 파일 | 변경 |
| --- | --- |
| `openpilot/common/version.py` | 런타임 marker 읽기, 개발·안정 채널 분류와 Narupilot 업데이트 target 허용 목록 |
| `openpilot/system/manager/manager.py` | 별도 `IsNarupilotStable` 상태 기록. `IsReleaseBranch`와 `IsReleaseSpBranch`에는 영향 없음 |
| `openpilot/common/params_keys.h` | `IsNarupilotStable`의 manager 시작 시 초기화되는 boolean 선언 |
| `openpilot/selfdrive/ui/sunnypilot/layouts/settings/developer.py` | 안정 채널에서 기존 Quickboot 비노출 동작을 보존 |
| `openpilot/system/updated/updated.py` | Narupilot updater가 배포 브랜치만 선택·가져오도록 제한 |
| 빌드 산출물 | 채널별 `narupilot-channel.json` marker와 검증된 provenance 일치 |

기존 `IsReleaseSpBranch`, 운전자 모니터링, 차량 제어 및 안전 관련 코드는 변경하지 않습니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

- 명시적 `dev` marker는 `IsDevelopmentBranch=true`, 명시적 `stable` marker는 `false`로 분류합니다. 안정 marker는 상속된 release 안전 플래그와 별도 boolean으로 전달됩니다.
- 기존 설치기에 표시되던 Quickboot 설정은 안정 채널에서도 계속 숨깁니다. SunnyLink의 `is_development`는 stable에서 false입니다.
- Narupilot 원격의 Software 브랜치 선택 목록은 `dev`/`main`만 포함하며, `dev-source`, `main-source`, `upstream` 및 이전 prebuilt 별칭을 직접 target으로 지정하면 fail-closed 합니다.
- marker가 없는 역사적 이미지와 공개 Release는 기존 메타데이터 해석 및 검증 경로를 유지합니다. marker가 포함된 신규 산출물은 archive, channel provenance 및 공개 Release 검증에서 채널을 대조합니다.

### 의존성

없음. 이 버전은 현재 dev 채널에 등록되어 있으며 stable 편입은 별도 승인 기록과 stable.series 갱신이 필요합니다.

### 안전 영향

변경은 채널 식별, updater 브랜치 선택 및 개발자 설정 표시로 제한됩니다. `IsReleaseBranch`, `IsReleaseSpBranch`, `IsTestedBranch`, startup event 및 차량 제어 입력은 변경하지 않습니다. 코드 조사에서 `IsDevelopmentBranch` 소비자는 개발자 메뉴와 SunnyLink capability이며 차량 제어 사용은 확인되지 않았습니다. 회귀 검증은 일반 Linux/AGNOS 검증을 보완하며 실기기 검증으로 간주하지 않습니다.

### 검증 결과

- unit 회귀 테스트에서 explicit `dev`/`stable`, 역사적 marker 부재, 손상 marker fail-closed, branch selector 필터, 유효하지 않은 source target 거부 및 공개 산출물 채널 mismatch를 검사합니다.
- `staging_pipeline.verify_build_provenance`, 공개 Release 검사 및 배포 ref 준비 경로가 산출물 내부 marker와 provenance channel의 일치를 검사합니다.
- PR의 Linux·ARM64/AGNOS 채널 검증은 각 산출물을 대상으로 실행되어야 합니다. 이 명세 갱신 자체는 실기기 설치·주행 검증을 의미하지 않습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/runtime-channel-contract/1.0.0.patch)
- SHA-256: `f8bbcb6ee04be53861d49eceaa50b91a7f4cbbd37e9f4c0ebdcef43f1b69f0f0`
- 패치 작성 커밋: `65b4ac6f19b51f635b1a7e7912d2ca74020b423d`
- 적용 기준: `upstream` 브랜치의 원본 파일

<a id="version-1-0-1"></a>
## 버전 1.0.1

### 변경 사항

- 업데이트 대상 검증은 빌드에 포함된 유효한 `narupilot-channel.json` marker가 있을 때만 적용합니다. marker 없는 소스 트리에서 sunnypilot의 기존 `staging-tici`, `master-tici`, `release-tizi` 등 브랜치 마이그레이션 테스트와 동작을 보존합니다.
- 검증 시 존재하지 않을 수 있는 `/data/safe_staging/merged` 경로에서 origin을 읽지 않고 실제 설치 소스인 `BASEDIR`을 사용합니다.
- 분기 목록도 marker가 있는 Narupilot 이미지에만 `dev`/`main` 필터를 적용합니다.

### 의존성

없음. 이는 `runtime-channel-contract@1.0.0`의 완전한 대체 버전입니다. `1.0.0` 패치 바이트와 해시는 변경하지 않았습니다.

### 안전 영향

marker가 포함된 Narupilot 배포 이미지는 계속 `dev`/`main`만 선택할 수 있으며, 금지된 source target은 fail-closed 합니다. marker 없는 sunnypilot 및 소스 테스트에서는 기존 분류가 유지됩니다. 차량 제어, 안전 제한, 운전자 모니터링과 실기기 검증 상태는 변경하지 않습니다.

### 검증 결과

- sunnypilot의 `test_sp_branch_migrations.py`가 marker 없는 소스 checkout에서 기존 파라미터별 branch migration 결과를 유지하는지 검사합니다.
- `test_narupilot_version.py`가 Narupilot 배포용 target 필터 및 금지 branch 거부를 검증합니다.
- PR의 Linux·ARM64/AGNOS 채널 검증이 다시 실행되어야 합니다. 현재 stable 승인과 실기기 검증은 완료되지 않았습니다.

### 실제 패치 파일

- [`1.0.1.patch`](../../narupilot/patches/versions/runtime-channel-contract/1.0.1.patch)
- SHA-256: `c88d1c19d56b9fb191bd61ca63ced223cb6b1d9f8c507c50ce0d9a6eed936263`
- 패치 작성 커밋: `5df82418b4016ccefbfb3d9b707e71d22bf98ccc`
- 적용 기준: `upstream` 브랜치의 원본 파일

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

`version.py`에서 채널 상수와 무관한 교육 약관 줄을 패치 문맥에서 제외합니다. 기존 채널 식별 코드와 갱신 대상은 같습니다.

### 의존성

없음.

### 안전 영향

채널 분류, 설치 브랜치 검사와 안전 설정은 그대로 유지합니다.

### 검증 결과

기존 Dev 원본 `5a8d2ec8418f53834b002d0b6aff37d6d3c90ea1`에서 선언한 선행 패치와의 독립 재생, 이 패치와 후속 의존 패치 제거 후 재생, 전체 제품 트리 동일성 검사를 통과했습니다. 실기기 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/runtime-channel-contract/1.0.2.patch)
- SHA-256 `1241a6af2694cb2e6c81134a99e5ab2a1f5519f4ad346f2da99fc699623e9b8f`
- 원본 커밋 `d8579d984494c3070e57f96889a63a2697678d24`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

공식 tici 브랜치 통합과 AGNOS 매니페스트 분기를 수용하고 기존 narupilot 설치 채널 분류를 유지합니다.

### 의존성

없음

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

승인 원본과 기존 Dev의 변경 경로를 대조합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/runtime-channel-contract/1.0.3.patch)
- SHA-256 `944f8a4d76424554fbe8565374aa6151dc2e942b49305f81cb69eeb1457a5801`
- 원본 커밋 `9d5b3c83a14fbb67dadf99508d40f106ff6e9489`
