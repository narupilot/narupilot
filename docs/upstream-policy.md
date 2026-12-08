# 업스트림·저장소 운영 정책

## 기준선과 저장소 연결

- 직접 업스트림: `https://github.com/sunnypilot/sunnypilot.git`
- 업스트림 기준 브랜치: `master`
- 초기화 때 확인한 기준 커밋: `06cb6648da62c769298699260cc43589b15434cd` (2026-12-08)
- 독립 저장소: `https://github.com/narupilot/narupilot.git`
- 영구 브랜치: `upstream`(원본 미러), `dev`(개발 및 패치 통합), `main`(GitHub 기본 브랜치, 검증된 안정 버전 및 자동 배포)
- `origin`은 narupilot, `upstream`은 sunnypilot으로 설정합니다. 업스트림 원격에는 fetch만 수행하고 push하지 않습니다.

로컬 `upstream` 원격에는 sunnypilot의 공개 브랜치와 태그를 fetch했습니다. origin에는 `main`, `dev` 및 `upstream`을 게시합니다. `upstream`에는 sunnypilot 원본 커밋만 포함되며, `dev`와 `main`은 그 계보를 보존합니다. GitHub 기본 브랜치는 `main`으로 유지합니다. shallow clone, squash, 이력 재작성 및 기존 커밋 작성자 변경은 허용하지 않습니다. 초기 기준 SHA를 변경할 때는 새 기준을 이 문서와 README에 기록합니다.

GitHub의 기본 PR 대상은 기본 브랜치인 `main`으로 표시될 수 있습니다. 일반 기능 개발 및 업스트림 통합 PR은 반드시 `dev`를 대상으로 하며 자동 base-branch 검사가 이를 강제합니다. `main`에는 개발 PR을 병합하지 않고, 통과한 정확한 `dev` SHA를 자동 fast-forward 승격하는 경로만 허용합니다.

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

기준선 `.github/workflows`의 워크플로 파일과 재사용 action은 초기화 과정에서 수정하거나 제거하지 않았습니다. 파일별 트리거와 쓰기 작업을 조사한 결과, 기본 브랜치 지정·pull request·`pull_request_target`·`workflow_dispatch`·schedule 및 태그 이벤트가 섞여 있습니다. 첫 푸시 전 GitHub 저장소의 Actions 실행을 비활성화했고, 상속 워크플로의 외부 쓰기와 배포 경로를 조사한 뒤에도 이 워크플로들은 비활성 상태를 유지합니다. `main` 기본 브랜치의 schedule 동작도 고려하여 narupilot 전용 자동화만 별도 allowlist로 켭니다.

위험이 확인된 작업 예:

- `lfs-maintenance.yaml`: 매일 실행되고 `HF_TOKEN`으로 sunnypilot Hugging Face LFS 저장소에 객체를 업로드합니다. 제3자 포크 PR 제한은 narupilot 자체 브랜치나 schedule의 쓰기를 막지 않습니다.
- 모델 빌드·업로드: `build-default-models.yaml`, `build-single-tinygrad-model.yaml`, `build-all-tinygrad-models.yaml`, `sunnypilot-build-model.yaml`, `compile-warp-kernels.yaml`, `test_models.yml` 등이 Hugging Face 토큰 또는 모델 저장소 접근을 사용합니다.
- prebuilt/release: `sunnypilot-build-prebuilt.yaml`, `release.yaml`은 빌드, 태그·릴리스 또는 알림 경로를 포함합니다. 일부 조건만 원본 저장소를 검사하므로 저장소 이전만으로 안전하다고 가정하지 않습니다.
- Pages·문서·미리보기: `docs.yaml`, `ui_preview.yaml` 및 모델 빌드 작업 일부는 `gh-pages`나 다른 브랜치에 push할 수 있습니다.
- 브랜치 관리·PR 자동화: `sunnypilot-master-dev-prep.yaml`, `repo-maintenance.yaml`, `auto_pr_review.yaml`, `diff_report.yaml` 등은 브랜치·PR·이슈 상태에 영향을 줄 수 있습니다.
- Jenkins·Discourse·GitLab 및 GitHub 외부 연동도 포함되어 있습니다.

조사된 비밀 값 이름은 `HF_TOKEN`, `CI_SUNNYPILOT_DOCS_PRIVATE_KEY`, `CI_ARTIFACTS_DEPLOY_KEY`, `OPENPILOT_DOCS_KEY`, `CI_GITHUB_ACTIONS_TOKEN_APP_ID`, `CI_GITHUB_ACTIONS_TOKEN_APP_PRIVATE_KEY`, `ACTIONS_CREATE_PR_PAT`, `DISCOURSE_API_KEY`입니다. `GITHUB_TOKEN`은 Actions가 자동 제공하며, `DISCOURSE_URL`, `DISCOURSE_GENERAL_UPDATE_NOTICE` 등의 repository variable도 참조됩니다. 비밀 값이 narupilot에 존재하는지 여부는 확인하거나 복사하지 않았습니다. 처음에는 비밀 및 변수도 만들지 말고, 각 워크플로를 저장소 이름·권한·목적 기준으로 검토한 후 꼭 필요한 최소 권한만 설정합니다.

Actions를 다시 켜기 전 확인할 사항:

1. `on` 이벤트, 브랜치·태그 필터, `pull_request_target` 사용을 파일 단위로 검토합니다.
2. `permissions`를 최소화하고 포크 PR에서 비밀·쓰기 토큰이 노출되지 않는지 확인합니다.
3. Hugging Face, `gh-pages`, Discourse, Jenkins, GitLab, 릴리스·태그 push 등 외부 쓰기 대상과 자격 증명을 제거하거나 narupilot용으로 재설계합니다.
4. 게시·배포가 없는 테스트 워크플로부터 별도 allowlist로 활성화합니다.
5. 첫 실행과 권한을 확인하고, 이후에만 나머지 자동화를 한 건씩 검증합니다.

## 업스트림 통합 및 자동 승격

이 절은 목표 운영 계약이다. 자동화의 구현·검증·활성화 완료를 의미하지 않는다.

1. 예약 실행 또는 수동 실행으로 sunnypilot master를 fetch하고 SHA를 고정한다. origin의 `upstream`은 원본 커밋과 동일하게 fast-forward한다. non-fast-forward 또는 원본 이력 변경은 자동 차단한다.
2. 자체 변경은 목적별 패치로 관리한다. `narupilot/patches/series`의 순서 있는 패치 목록과 명시적 운영 파일 목록을 단일 진실 공급원으로 설계한다. 경로와 기존 자체 변경의 마이그레이션은 최초 구현에서 검증한다. dev의 제품 소스는 업스트림에 패치를 재생한 결과이며 패치 갱신과 생성 결과를 함께 검증한다.
3. 새로운 업스트림 커밋에 패치를 격리된 후보 트리에서 순서대로 적용한다. 충돌, 누락, 경로 충돌, 생성 결과 불일치, 의존성 또는 라이선스 변경의 미해결 문제는 차단하고 원인을 보고한다. 기존 dev 이력과 새 upstream 이력을 모두 보존하는 병합 커밋으로 통합하며 dev/main을 강제 갱신하지 않는다.
4. 모든 dev 변경에 Linux 빌드, 정적 검사, 단위·통합·안전 회귀 테스트, 서브모듈 및 필요한 LFS 검증을 수행한다. 차량·기기·모델 관련 변경에 요구되는 bench/실차 검증은 별도로 충족한다. 검증되지 않은 차량 제어 변경은 승격하지 않는다.
5. 검증을 통과한 정확한 dev SHA만 main으로 자동 fast-forward한다. SHA가 이동하거나 테스트가 실패·취소·미실행이면 승격하지 않는다. 동시 실행과 중복 실행을 제어한다. 검증과 승격 사이의 경쟁 변경도 차단한다.
6. main 승격 후 narupilot 전용 자동 배포를 수행한다. 배포 가능한 산출물, 서명, 대상, 버전, 소스 SHA 및 롤백 정책을 먼저 확정·검증한다. 실제 차량 설치·업데이트 배포 경로는 적격성이 확인되기 전 활성화하지 않는다.
7. GitHub Actions는 기존 상속 워크플로의 외부 쓰기 및 권한 위험을 제거한 뒤 narupilot 전용 검증·동기화·배포 작업만 활성화한다. 후보 코드 실행에는 쓰기 자격 증명을 제공하지 않으며, ref 변경과 게시 작업은 최소 권한의 별도 신뢰 경로에서 수행한다. 기본 GITHUB_TOKEN으로 생성한 push가 후속 workflow를 자동 유발하지 않을 수 있으므로 전체 실행 연결을 명시적으로 검증한다.

임시 브랜치는 작업 종료 후 정리한다. 장기 브랜치 간 squash/rebase 및 강제 push는 금지한다. 개발자는 dev를 기준으로 작업하고 main에는 직접 변경하지 않는다.

커밋 기여도는 작성자 이메일이 GitHub 계정에 확인된 주소와 정확히 일치할 때 집계됩니다. 초기 확인에서 로컬 Git 작성자 이름은 `SangUk Lee`였고, 설정 이메일은 연결된 GitHub 프로필 이메일과 일치했습니다. 공개 저장소 신규 커밋은 개인 메일 대신 이 계정의 GitHub noreply 주소(`37734227+dltkddnr04@users.noreply.github.com`)를 사용합니다. 기존 upstream 커밋의 작성자는 바꾸지 않습니다.

## 기준선 검증 기록

- 전체 Git 이력: `upstream/master`부터 19,322개 커밋, 저장소는 shallow가 아닙니다.
- upstream 기준 SHA: `06cb6648da62c769298699260cc43589b15434cd`
- LFS: 282개 포인터 확인. `docs/assets/favicon.svg`(OID `9e019ed5af500e8820d05934d47e0380728e1b30e01a179f786dc4edb1eccbd7`)를 Hugging Face에서 읽어 다운로드하고 SHA-256을 확인했습니다. 전체 객체는 다운로드하지 않았습니다.
- 서브모듈: 7개 고정 커밋 모두 접근 및 gitlink 일치 확인.
- Actions: 워크플로 구조와 위험 쓰기 경로를 조사했고, 첫 push 전에 저장소 Actions 전체 비활성화를 저장했습니다. 최초 커밋의 `push` 이벤트 실행 목록은 비어 있었으며, 전체 검토가 끝날 때까지 비활성 상태를 유지합니다.
- 환경: Python 3.12.16, `uv sync --locked --extra testing --extra tools` 성공.
- 정적 검사: upstream `scripts/lint/lint.sh ruff` 통과. `ty check openpilot`은 macOS에서 제공되지 않는 Linux 전용 `os.sched_*`, `os.getxattr` API 때문에 15개 진단으로 실패.
- 단위 테스트: 격리된 `/private/tmp` 홈·Params 경로에서 `openpilot/common/tests/test_markdown.py` 1개 통과.
- 빌드: `scons -Q`가 msgq·cereal·공통 코드를 포함해 빌드를 진행했으나, tinygrad의 Metal 워프 커널 생성 중 `Cannot allocate a new command queue`로 중단. GPU/Metal 실행 환경이 필요한 기준선 빌드는 완료하지 못했습니다.
- 검증 한계: 단일 단위 테스트와 정적 분석은 전체 회귀 검증을 대신하지 않습니다. Linux CI, 더 넓은 테스트, 전용 기기·차량·실차 검증은 후속 작업입니다.
