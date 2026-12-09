# 업스트림·저장소 운영 정책

## 기준선과 저장소 연결

- 직접 업스트림: `https://github.com/sunnypilot/sunnypilot.git`
- 추적 트리거: sunnypilot `staging` 신규 배포; 소스 기준선은 해당 배포에 기록된 `master` 커밋
- 초기화 때 확인한 기준 커밋: `06cb6648da62c769298699260cc43589b15434cd` (2026-12-08)
- 독립 저장소: `https://github.com/narupilot/narupilot.git`
- 영구 소스 브랜치: `upstream`(staging 대응 원본), `dev`(개발 패치 채널), `main`(GitHub 기본 브랜치 및 승인된 안정 패치 채널)
- `origin`은 narupilot, `upstream`은 sunnypilot으로 설정합니다. 업스트림 원격에는 fetch만 수행하고 push하지 않습니다.

로컬 `upstream` 원격에는 sunnypilot의 공개 브랜치와 태그를 fetch했습니다. origin에는 `main`, `dev` 및 `upstream`을 게시합니다. `upstream`에는 sunnypilot 원본 커밋만 포함되며, `dev`와 `main`은 그 계보를 보존합니다. GitHub 기본 브랜치는 `main`으로 유지합니다. shallow clone, squash, 이력 재작성 및 기존 커밋 작성자 변경은 허용하지 않습니다. 초기 기준 SHA를 변경할 때는 새 기준을 이 문서와 README에 기록합니다.

## 구조와 주요 구성 요소

저장소는 openpilot의 차량 내 주행 보조 프로그램 구조를 바탕으로 합니다. `selfdrive`, `system`, `common`, `cereal` 등의 상위 코드가 주행 프로세스·시스템 서비스·공통 라이브러리·메시지 정의를 구성합니다. 차량 인터페이스와 CAN 데이터베이스, 메시지 큐, 추정 라이브러리, WebRTC 텔레오퍼레이션, tinygrad 코드 및 신경망 차량 데이터 일부는 서브모듈로 고정됩니다. 모델·이미지 등 일부 자산은 Git LFS 포인터로 관리됩니다.

초기 단계에서는 구조를 대량 제거하거나 사용자를 위한 순정 openpilot 경험, 안전 정책, 주행 모델과 차량 제어를 임의 변경하지 않습니다. 자체 개발은 `dev`에서 작고 추적 가능한 변경으로 시작하고, 차량별 동작 변경은 별도 설계와 실차 이전 검증 계획을 먼저 마련합니다.

## 서브모듈 고정 커밋

아래 SHA는 초기 기준선의 gitlink이며, 각 원격에서 해당 커밋을 받아 일치 여부를 확인했습니다.

| 경로 | 원격 | 고정 SHA |
| --- | --- | --- |
| `panda` | `https://github.com/sunnyhaibin/panda.git` | `bb6cef0d604324b515f60f48cf1aba281b3f4e9d` |
| `opendbc_repo` | `https://github.com/sunnypilot/opendbc.git` | `c9f9841e508f38872f9d3ca309c0eb3680f74c3e` |
| `msgq_repo` | `https://github.com/sunnypilot/msgq.git` | `5ae2281f6f2af3b3540eacd37c3365db88638b8d` |
| `rednose_repo` | `https://github.com/commaai/rednose.git` | `b0113ffe5e0cd161275c9216351c75ded5230cdc` |
| `teleoprtc_repo` | `https://github.com/commaai/teleoprtc` | `f19ceb4553d1d9ccd46cc86f47483564814423ec` |
| `tinygrad_repo` | `https://github.com/sunnypilot/tinygrad.git` | `611a8f6b5e8af1618595b84c70d1c79f8e9d9ae8` |
| `openpilot/sunnypilot/neural_network_data` | `https://github.com/sunnypilot/neural-network-data.git` | `03cac2d30e111e0689c0429cb8c1fe6cb5a905af` |

확인 명령:

```sh
git submodule update --init --recursive
git submodule status --recursive
```

각 행의 SHA가 부모 gitlink와 일치해야 합니다. 업스트림 갱신 과정에서 서브모듈 SHA가 바뀌면 변경 이유와 접근성을 검토하고, 잠금 변경을 별도로 기록합니다.

## Git LFS 정책

기준 `.lfsconfig`는 다운로드 URL과 `pushurl` 모두 Hugging Face의 `sunnypilot/sunnypilot-lfs`를 가리키며, 잠금 검증은 꺼져 있습니다. 따라서 평범한 LFS push 또는 LFS pre-push 훅도 narupilot이 아닌 해당 Hugging Face 저장소에 쓰기를 시도할 수 있습니다. 이 저장소는 기존 Hugging Face 업스트림에 쓰지 않습니다. LFS 업로드·동기화 워크플로를 실행하거나 `git lfs push`를 호출하지 않습니다.

기준선에서 LFS 포인터 282개를 확인했고, 대표 객체 `docs/assets/favicon.svg` 하나를 Hugging Face에서 다운로드해 읽기 접근을 확인했습니다. 나머지 포인터 전체를 다운로드하지는 않았습니다. 모델·자산이 필요할 때만 읽기 fetch를 사용하고, 업로드가 필요해 보이면 먼저 LFS 저장소 소유자와 별도 저장 위치·권한을 확정합니다. origin Git 이력에는 LFS 객체 대신 기존 포인터가 보존됩니다.

## Actions·배포·외부 서비스

상속된 sunnypilot top-level workflow 20개는 원본 내용을 그대로 보존해 `.github/workflows/inherited-disabled/`로 이동했습니다. 경로별 검토자·사유와 보관본 SHA-256은 `narupilot/patches/suppressed-upstream-workflows.json`에 고정합니다. verifier는 등록되지 않은 top-level workflow, 운영 glob과 업스트림 경로의 미검토 충돌, 보관본 내용 변경을 차단합니다. 새 upstream workflow는 목록을 검토·갱신하기 전 통합을 중단합니다. GitHub Actions는 검토된 narupilot 전용 workflow에서 실행되며 상속 workflow는 보관 상태로 유지합니다.

위험이 확인된 작업 예:

- `lfs-maintenance.yaml`: 매일 실행되고 `HF_TOKEN`으로 sunnypilot Hugging Face LFS 저장소에 객체를 업로드합니다. 제3자 포크 PR 제한은 narupilot 자체 브랜치나 schedule의 쓰기를 막지 않습니다.
- 모델 빌드·업로드: `build-default-models.yaml`, `build-single-tinygrad-model.yaml`, `build-all-tinygrad-models.yaml`, `sunnypilot-build-model.yaml`, `compile-warp-kernels.yaml`, `test_models.yml` 등이 Hugging Face 토큰 또는 모델 저장소 접근을 사용합니다.
- prebuilt/release: `sunnypilot-build-prebuilt.yaml`, `release.yaml`은 빌드, 태그·릴리스 또는 알림 경로를 포함합니다. 일부 조건만 원본 저장소를 검사하므로 저장소 이전만으로 안전하다고 가정하지 않습니다.
- Pages·문서·미리보기: `docs.yaml`, `ui_preview.yaml` 및 모델 빌드 작업 일부는 `gh-pages`나 다른 브랜치에 push할 수 있습니다.
- 브랜치 관리·PR 자동화: `sunnypilot-master-dev-prep.yaml`, `repo-maintenance.yaml`, `auto_pr_review.yaml`, `diff_report.yaml` 등은 브랜치·PR·이슈 상태에 영향을 줄 수 있습니다.
- Jenkins·Discourse·GitLab 및 GitHub 외부 연동도 포함되어 있습니다.

상속 workflow에서 조사된 비밀 이름은 `HF_TOKEN`, `CI_SUNNYPILOT_DOCS_PRIVATE_KEY`, `CI_ARTIFACTS_DEPLOY_KEY`, `OPENPILOT_DOCS_KEY`, `CI_GITHUB_ACTIONS_TOKEN_APP_ID`, `CI_GITHUB_ACTIONS_TOKEN_APP_PRIVATE_KEY`, `ACTIONS_CREATE_PR_PAT`, `DISCOURSE_API_KEY`입니다. 이 값은 narupilot에 복사하지 않았으며, Hugging Face LFS 저장소에는 읽기만 허용합니다. 검토된 narupilot workflow는 필요한 단계에서만 `GITHUB_TOKEN` 최소 권한을 사용합니다. 사용자 비밀이나 외부 저장소 쓰기 권한은 설정하지 않았습니다.

### 검증된 GitHub 실행

- staging mapping dry-run [#48079985650](https://github.com/narupilot/narupilot/actions/runs/48079985650)은 2026-12-08 `workflow_dispatch`로 성공했습니다. main의 `054133941e0478ac255888d15821612d130c9c36`에서 staging `e762f4d43681a5a7e6b6d3a5b0274a7fbb2056b5`와 원본 master SHA `06cb6648da62c769298699260cc43589b15434cd`의 매핑·원본 계보를 재확인했습니다. read-only 실행이라 어떤 ref나 산출물도 쓰지 않았습니다.
- dev Linux CI [#48084572506](https://github.com/narupilot/narupilot/actions/runs/48084572506)은 2026-12-08 push 이벤트에서 정확한 dev SHA `58f07d81ac546d9982ddae15e18d50036ebd80dd`로 성공했습니다. 전체 이력 및 패치 트리 재생, 서브모듈/LFS, 정적 검사, Linux 빌드, 단위·통합·안전/차량 회귀와 자동화 회귀 단계가 모두 통과했습니다.
- 위 두 실행은 staging의 자동 수용에서 독립적인 dev/main 채널 검증과 ARM64/AGNOS 사전 빌드·게시까지 이어지는 성공을 증명하지 않습니다. schedule 기반 staging intake와 채널 게시의 end-to-end 실행은 후속 검증 대상으로 남습니다.

narupilot 전용 workflow는 최소 권한을 유지하고, 상속 workflow는 아카이브에서 실행하지 않습니다. staging 출처·패치 선택·검증 게이트가 실패하거나 취소되면 해당 채널 쓰기를 중단합니다. 기기 적격성 manifest가 승인 전 상태인 동안 prebuilt 설치/업데이트·기기 배포 ref는 게시하지 않습니다.

## staging 추적 및 채널별 독립 자동 배포

이 절은 확정된 운영 계약이다. 2026-12-09 현재 GitHub 실행 증거는 Actions 절에 기록한 staging mapping dry-run 성공과 dev Linux CI `58f07d81ac546d9982ddae15e18d50036ebd80dd` 성공이다. 이 CI는 해당 dev SHA의 필수 Linux·정적·회귀 검증을 통과했다. 예약 staging intake에서 양 채널의 독립 후보 검증, ARM64/AGNOS 빌드, 게시까지 자동으로 이어지는 성공은 아직 확인되지 않았다. `device-eligibility.json`은 `blocked`이며 comma four, AGNOS, installer, rollback 검증이 완료되지 않아 설치·업데이트와 실제 기기 배포 경로는 활성화하지 않는다. 기존 master HEAD 추적, dev 기본 브랜치 지정 및 dev 전체의 main 승격 정책은 폐기합니다.

### 1. 기준선 수용

- sunnypilot staging의 신규 배포를 예약 실행 또는 수동 실행으로 감지한다. staging 커밋 메시지/배포 메타데이터의 master commit SHA를 실제 sunnypilot 원본 이력과 대조하고 고정한다. staging 자체는 사전 빌드 스냅샷이므로 소스 기준선으로 사용하지 않는다.
- 초기 확인(2026-12-08): staging `e762f4d43681a5a7e6b6d3a5b0274a7fbb2056b5`, v2026.003.000, 대응 소스 `06cb6648da62c769298699260cc43589b15434cd`. 현재 초기 소스와 일치한다.
- 검증된 대응 소스 커밋만 origin/upstream에 fast-forward한다. 매핑 실패, 원본 이력 역행·분기 또는 출처 불일치는 실패로 처리한다. master HEAD를 별도로 자동 수용하지 않는다. 같은 기준선/채널 입력의 재실행은 멱등적이어야 한다.

### 2. 패치 카탈로그와 승인

- `narupilot/patches/catalog.json`은 단일 패치 카탈로그이며 `dev.series`, `stable.series`가 채널별 순서를 고정한다. 패치 ID, 버전, 파일 SHA-256, 원본 커밋, 의존성, 승인 메타데이터를 기록하고 `scripts/narupilot/patch_stack.py`가 이를 검증한다. 승인된 버전은 불변이며 변경은 새 버전으로 추가한다.
- dev 목록에는 안정 버전 및 미승인 개발 버전을 선택할 수 있다. stable 목록은 관리자에게 명시적으로 승인된 버전만 선택한다. 두 목록은 각각 완전한 적용 순서를 정의하고 패치 ID당 한 버전만 선택한다.
- 초기 자체 변경 5개와 최신 채널 정책 커밋 1개를 원래 순서와 원본 커밋 메타데이터로 재현하도록 마이그레이션했다. 운영 파일은 명시적 목록으로 관리한다. 생성된 제품 코드만 수정하지 않는다. 미승인 의존성, 해시 불일치, 중복 적용, 경로 충돌은 차단한다.
- 관리자는 새 자체 패치의 정확한 버전을 검증하고 승인한다. 이미 승인된 버전은 신규 staging마다 자동 적용한다. 패치 내용 변경(충돌 해소 포함)은 새 버전으로 취급하고, stable은 이전 승인본을 유지한다. 신규 upstream에서 기존 승인본이 적용 불가능하면 안정 배포는 차단하며 임의 수정하지 않는다.

### 3. 두 채널의 자동 후보 생성과 배포

| 채널 | 패치 선택 | 배포 |
| --- | --- | --- |
| dev | dev.series | 필수 검증 성공 시 개발용 사전 빌드 자동 게시 |
| main | stable.series | 필수 검증 성공 시 안정용 사전 빌드 자동 게시 |

- 신규 staging 기준선 또는 해당 채널의 패치 집합 변경을 감지하면 그 채널의 후보를 격리 환경에서 생성한다. 두 채널은 같은 수용 기준선을 사용하되 별도 후보와 검증 결과를 갖는다.
- 기존 채널 이력과 새 upstream 이력을 모두 보존하며, 후보 트리와 패치 재생 결과가 일치해야 한다. dev 전체를 main으로 병합하거나 fast-forward하지 않는다. 승인된 자체 변경의 원 작성자·커밋 계보를 가능한 범위에서 보존하되, 잔디 집계를 위해 미승인 dev 이력을 섞거나 작성자를 변경하지 않는다.
- Linux 빌드, ARM64/AGNOS 사전 빌드, 정적 검사, 단위·통합·안전 회귀 테스트, 서브모듈 및 필요한 LFS 객체 검증을 채널별 필수 게이트로 둔다. 필요한 기기·벤치·차량 검증도 충족해야 하며 일반 CI만으로 안전성을 보장하지 않는다.
- 모든 필수 게이트를 통과한 정확한 후보 SHA/패치 집합/산출물만 해당 채널에 게시한다. 실패·취소·미실행·검증 불능·입력 변경은 해당 배포를 막고 마지막 정상 배포본을 유지한다. dev 실패는 독립적으로 통과한 main을 막지 않고, 반대도 동일하다. 공통 upstream 검증 실패는 양쪽을 차단한다.
- 이미 검증한 자체 패치의 정상 업스트림 재적용에는 반복적인 관리자 승인 단계를 두지 않는다. 신규 패치 안정 편입, 실패/충돌 해결 및 필요한 추가 검증에만 관리자가 개입한다.
- 배포 ref/산출물은 세 영구 소스 브랜치와 구분하고, 설치·갱신 경로, 버전/소스 SHA/패치 해시/모델·의존성/체크섬 및 롤백 정책을 검증한다. 실기기 적격성 증거는 채널별로 분리하고 정확한 upstream source SHA와 그 채널의 patchset fingerprint, 모델 및 차량·하드웨어·펌웨어, AGNOS, 설치기와 롤백 검증 tuple에 결합한다. 안전·차량 제어·모델·보정·CAN·펌웨어에 영향을 주는 upstream source 또는 patchset 변경은 이전 승인을 무효화하며, 변경된 정확한 조합에 대해 전체 hardware/bench/실차 및 rollback 근거를 새로 제출·승인해야 한다. 과거 적격성 결과를 다음 source SHA나 patchset으로 넘겨 쓰지 않는다. 실제 기기 배포 적격성이 확인되기 전 설치·업데이트 경로를 활성화하지 않는다.
- 채널별 동시 실행 잠금과 게시 직전 입력·ref 재검증, 중복 방지, 부분 실패 복구를 구현한다. 후보 코드는 쓰기 자격 증명 없이 실행하고 신뢰된 게시 경로에만 최소 권한을 준다. 상속 Actions 위험을 차단한 후 narupilot 전용 작업만 활성화한다. GITHUB_TOKEN push로 후속 워크플로가 실행되지 않을 수 있으므로 전체 실행 연결을 검증한다.

임시 브랜치는 작업 후 정리한다. 장기 소스 브랜치 강제 push 및 이력 재작성은 금지한다. 일반 개발 PR은 dev를 대상으로 하며 main에는 미승인 개발 변경을 직접 넣지 않는다.

커밋 기여도는 작성자 이메일이 GitHub 계정에 확인된 주소와 정확히 일치할 때 집계됩니다. 초기 확인에서 로컬 Git 작성자 이름은 `SangUk Lee`였고, 설정 이메일은 연결된 GitHub 프로필 이메일과 일치했습니다. 공개 저장소 신규 커밋은 개인 메일 대신 이 계정의 GitHub noreply 주소(`37734227+dltkddnr04@users.noreply.github.com`)를 사용합니다. 기존 upstream 커밋의 작성자는 바꾸지 않습니다.

## 기준선 검증 기록

- 전체 Git 이력: `upstream/master`부터 19,322개 커밋, 저장소는 shallow가 아닙니다.
- upstream 기준 SHA: `06cb6648da62c769298699260cc43589b15434cd`
- LFS: 282개 포인터 확인. `docs/assets/favicon.svg`(OID `9e019ed5af500e8820d05934d47e0380728e1b30e01a179f786dc4edb1eccbd7`)를 Hugging Face에서 읽어 다운로드하고 SHA-256을 확인했습니다. 전체 객체는 다운로드하지 않았습니다.
- 서브모듈: 7개 고정 커밋 모두 접근 및 gitlink 일치 확인.
- Actions: 20개 sunnypilot top-level workflow를 byte-identical 보관 사본으로 이동하고 정확한 suppression manifest를 검증했습니다. 검토된 narupilot workflow만 활성 상태입니다. staging dry-run #48079985650 및 dev Linux CI #48084572506 성공; scheduled intake/channel publication end-to-end 실행은 아직 확인하지 않았습니다.
- 환경: Python 3.12.16, `uv sync --locked --extra testing --extra tools` 성공.
- 정적 검사: upstream `scripts/lint/lint.sh ruff` 통과. `ty check openpilot`은 macOS에서 제공되지 않는 Linux 전용 `os.sched_*`, `os.getxattr` API 때문에 15개 진단으로 실패.
- 단위 테스트: 격리된 `/private/tmp` 홈·Params 경로에서 `openpilot/common/tests/test_markdown.py` 1개 통과.
- 빌드: `scons -Q`가 msgq·cereal·공통 코드를 포함해 빌드를 진행했으나, tinygrad의 Metal 워프 커널 생성 중 `Cannot allocate a new command queue`로 중단. GPU/Metal 실행 환경이 필요한 기준선 빌드는 완료하지 못했습니다.
- 검증 한계: dev Linux CI는 SHA `58f07d81ac546d9982ddae15e18d50036ebd80dd`의 검증 결과이며 다른 SHA로 일반화하지 않습니다. scheduled staging intake, ARM64/AGNOS channel publication, comma four/실차 적격성 및 설치/rollback은 아직 성공 검증하지 않았습니다.

## 승인 기준선 재빌드와 staging 회귀 기록

신규 staging 수용과 기존 승인 기준선의 패치 재빌드는 별도 작업 경로입니다. `.github/workflows/narupilot-staging.yml`만 공식 staging 메타데이터에서 기준선을 수용하고 `upstream`을 fast-forward합니다. `.github/workflows/narupilot-rebuild.yml`은 신뢰된 `main`의 패치 카탈로그 변경, 입력 없는 관리자 수동 실행, 또는 성공한 동일 저장소 `dev` push CI 이후 동작합니다. `workflow_run` 입력은 정해진 workflow ID·이벤트·브랜치·저장소를 확인하고 실행 시점의 `origin/dev` SHA와 일치할 때만 씁니다. dev 커밋에서는 패치 카탈로그·series·참조 패치 파일만 비실행 데이터로 가져오며, 검증 스크립트와 안전·운영 정책 파일은 신뢰된 main에서 가져옵니다. 임의 SHA·채널·패치 버전·검증 생략 입력을 받지 않습니다. 두 경로는 동일한 비취소 동시성 잠금을 사용합니다.

`narupilot/deployment/staging-baseline.json`은 현재 부트스트랩 상태입니다. 검증된 이후 상태는 소스 브랜치를 추가하거나 움직이지 않는 `narupilot/staging-ledger/<run-id>-<attempt>-accepted|regression` 불변 태그의 ledger-only 커밋에 append-only로 저장합니다. 각 승인 기록에는 staging SHA, 대응 원본 SHA, sunnypilot staging 버전, 검증 당시 공식 master SHA, workflow commit, run ID/URL, 이벤트 및 UTC 시각이 포함됩니다. 회귀 관측은 staging/source/accepted SHA, 공식 master와 관측 출처를 남기며 같은 관측의 재시도는 중복을 만들지 않습니다. 태그 push는 기존 source ref 또는 장기 브랜치를 갱신하지 않으며 강제 push를 사용하지 않습니다.

기존 기준선 재빌드도 승인 기준선 ledger와 `origin/upstream`의 일치, 현재 공식 staging 상태 및 회귀 hold를 확인한 뒤 기존 reusable channel workflow를 통과해야 합니다. dev patch snapshot은 후보 생성 시와 게시 직전에 모두 SHA-256 및 최신 `origin/dev` 일치를 재검증합니다. dev와 stable은 각자의 고정 series로 독립 후보를 만들어 동일한 patch hash/replay, Linux, ARM64/AGNOS, 정적·단위·통합·안전 회귀, artifact checksum/provenance 및 정확한 후보 SHA 검증을 적용합니다. 한쪽의 실패는 다른 쪽의 검증을 막지 않으며, 실패한 채널의 소스 ref 및 마지막 정상 산출물은 갱신하지 않습니다.

현재 공식 staging(`1fabc6d385224166e7b0541a147b02f034be1d66`)은 source `8c35e9a5408346363142cc752cf4e8d3b06020b7`를 가리키며 마지막 승인 source `7892ef827a7be3f86205ee77cd4599aae2d72d63`보다 뒤에 있습니다. 이 회귀 관측은 Actions 실행 [#48258475909](https://github.com/narupilot/narupilot/actions/runs/48258475909)에서 확인되었고, 안전상 롤백일 가능성이 아직 해소되지 않아 기준선 재빌드를 보류합니다. 보류 해제는 동일 staging으로 되돌아온 것만으로 처리하지 않습니다. 운영자는 조사 근거의 원문 스냅샷과 일치하는 SHA-256을 기록하고 `reviewed_not_safety_rollback` 또는 `keep_hold`를 명시적으로 승인해야 합니다. 원장 snapshot 태그는 annotated tag의 대상 커밋·ledger SHA-256 및 단일 append-only 부모 계보를 검증하고, tag 이름 정렬에 의존하지 않고 계보상 최신 상태를 선택합니다. tag update는 force를 사용하지 않습니다. GitHub의 `narupilot/staging-ledger/*` tag protection ruleset도 삭제·갱신 제한으로 유지해야 합니다. 새로운 forward staging은 새 기준선으로 별도 승인됩니다. 기존 승인 패치의 내용/승인 상태 및 마지막 정상 산출물은 이 관측으로 변경되지 않습니다.

재빌드·intake 실패나 취소는 배포/소스 ref 쓰기를 차단합니다. 자동 게시 결과는 run-scoped 검증 artifact 및 exact candidate provenance로 보존됩니다. comma four 실기기 설치/업데이트 적격성은 계속 `blocked`이며, ARM64/AGNOS 빌드 성공만으로 실기기 적격성을 대체하지 않습니다.
