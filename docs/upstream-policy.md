# 아키텍처 및 업스트림 정책

이 문서는 narupilot의 아키텍처와 저장소 운영 정책에 대한 단일 진실 공급원입니다. 개발 방법은 [패치 개발 안내](patch-development.md), 실행·장애 대응은 [운영 안내](operations.md)를 따릅니다. 다른 문서는 여기 정의한 정책을 다시 정의하지 않습니다.

## 저장소와 기준선

- Origin은 `https://github.com/narupilot/narupilot.git`, 직접 업스트림은 `https://github.com/sunnypilot/sunnypilot.git`입니다. 공식 GitHub Fork로 바꾸지 않습니다.
- 새 기준선은 sunnypilot의 `staging` 신규 배포로만 감지합니다. staging은 컴파일된 배포 결과이므로 소스 트리로 패치하지 않습니다. 배포 메타데이터의 `master` commit SHA가 공식 sunnypilot master 이력에 속하는지 검증한 뒤 원본 소스를 기준선으로 사용합니다. master HEAD를 staging과 무관하게 자동 수용하지 않습니다.
- 원본 SHA, staging SHA, 버전, master 검증 출처와 Actions 실행 출처를 연결해 기록합니다. staging이 승인 기준선보다 역행하거나 분기하면 수용을 차단하고 관측을 남깁니다.

코드는 `openpilot/`, `selfdrive/`, `system/`, `common/`, `cereal/` 등 순정 openpilot 계층과 sunnypilot 확장으로 구성됩니다. 차량 인터페이스, 메시지 큐, 추정 라이브러리, teleoperation, tinygrad 및 모델 데이터는 고정된 Git submodule을 사용합니다. 당시 승인된 `upstream` SHA `7892ef827a7be3f86205ee77cd4599aae2d72d63`에서 확인한 gitlink는 다음과 같습니다.

| 경로 | 원격 저장소 | 고정 커밋 |
| --- | --- | --- |
| `panda` | `https://github.com/sunnyhaibin/panda.git` | `bb6cef0d604324b515f60f48cf1aba281b3f4e9d` |
| `opendbc_repo` | `https://github.com/sunnypilot/opendbc.git` | `c9f9841e508f38872f9d3ca309c0eb3680f74c3e` |
| `msgq_repo` | `https://github.com/sunnypilot/msgq.git` | `5ae2281f6f2af3b3540eacd37c3365db88638b8d` |
| `rednose_repo` | `https://github.com/commaai/rednose.git` | `b0113ffe5e0cd161275c9216351c75ded5230cdc` |
| `teleoprtc_repo` | `https://github.com/commaai/teleoprtc` | `f19ceb4553d1d9ccd46cc86f47483564814423ec` |
| `tinygrad_repo` | `https://github.com/sunnypilot/tinygrad.git` | `611a8f6b5e8af1618595b84c70d1c79f8e9d9ae8` |
| `openpilot/sunnypilot/neural_network_data` | `https://github.com/sunnypilot/neural-network-data.git` | `03cac2d30e111e0689c0429cb8c1fe6cb5a905af` |

이 표는 소스의 gitlink SHA를 설명하며, fresh checkout에서 `git submodule update --init --recursive`와 접근성 확인을 반복합니다. 모델/이미지 LFS는 포인터만 clone하고 필요한 항목을 명시해 읽습니다.

## 영구 브랜치와 설치 주소

소스 계보와 comma 설치용 배포 ref는 별개입니다. 영구 브랜치는 아래 다섯 개이며, `dev`와 `main`은 소스 브랜치가 아닙니다.

| 브랜치 | 역할 |
| --- | --- |
| `upstream` | 마지막으로 수용한 staging에 대응하는 sunnypilot 원본 소스만 추적 |
| `dev-source` | 개발 패치 버전을 적용한 개발 제품 소스. 개발 PR의 대상 |
| `main-source` | 안정 제품 소스 및 신뢰된 운영 자동화의 기준. GitHub 기본 브랜치 |
| `dev` | comma four 개발 채널 설치 주소 `narupilot/dev`에 대응하는 검증된 배포 산출물 |
| `main` | comma four 안정 채널 설치 주소 `narupilot/main`에 대응하는 검증된 배포 산출물 |

`origin`은 narupilot이고 `upstream` 원격은 sunnypilot입니다. sunnypilot 원격은 fetch 전용입니다. 개발 PR은 `dev-source`를, stable 승인 및 운영 PR은 `main-source`를 대상으로 합니다. `dev-source` 전체를 `main-source`에 병합하거나 fast-forward하지 않습니다. 검증된 안정 채널 갱신은 같은 기준선에 승인된 `stable.series`를 적용해 별도로 생성합니다. staging/rebuild publisher는 검증된 후보 SHA를 `narupilot-publish-<channel>-<candidate SHA>` 임시 소스 브랜치에만 올리고 `dev-source` 또는 `main-source` 대상 PR을 엽니다. 보호된 소스 ref에는 직접 push하지 않습니다. 게시자는 검증 후 배포 ref `dev` 또는 `main`을 갱신합니다.

개발·안정 채널의 릴리스 조건은 [채널별 차량 검증 기준](#채널별-차량-검증-기준)을 따릅니다. JetLink 기본값은 Off이며 stable 편입은 실기기와 실제 외부 추론 검증 이후 별도 명시적 승인을 받아야 합니다.

기존 실행 기록, 원장, provenance 및 workflow run에는 이전 이름(`dev`, `main`, `dev-prebuilt`, `main-prebuilt`)이 기록되어 있을 수 있습니다. 이들은 기록 당시 역할을 가리키는 역사적 스냅샷으로 보존하며 새 이름으로 고쳐 쓰지 않습니다. 검증기는 기록 시점의 workflow/ref 문맥을 보존한 채 다음 호환 매핑으로 의미를 판별합니다: 과거 소스 `dev` → 현재 `dev-source`, 과거 소스 `main` → 현재 `main-source`, 과거 배포 `dev-prebuilt` → 현재 `dev`, 과거 배포 `main-prebuilt` → 현재 `main`. 과거 bare `dev`/`main` 레코드는 필드가 소스인지 배포 ref인지 확인하지 못하면 추측해 변환하지 않고 검증을 실패시킵니다. 이름 변경만으로 빌드·재게시를 유발하지 않습니다.

장기 소스 브랜치의 이력, 커밋 SHA와 작성자 정보를 보존합니다. 강제 push, squash/rebase로 장기 브랜치 계보를 재작성하거나 기여도 집계 목적으로 작성자를 바꾸지 않습니다.

`narupilot-automation-write-boundary`의 직접 ref update 제한은 자동 source mirror 기록이 필요한 `upstream`에만 적용합니다. `main-source`와 `dev-source`는 각각의 활성 ruleset으로 직접 push와 강제 갱신을 차단하고, PR·정확한 필수 체크·최신 기준선·merge commit만 허용합니다. 배포 브랜치 `dev`와 `main`은 별도의 서버 측 규칙으로 force update와 삭제, 비인가 쓰기를 막되 신뢰된 게시자의 검증된 fast-forward 갱신을 허용합니다. 각 규칙은 승인된 자동 게시에 필요한 최소 권한만 부여합니다.

### PR 필수 검증과 병합

`main-source`는 GitHub 기본 브랜치이자 안정 소스 및 신뢰 경로이고 `dev-source`는 개발 통합 브랜치입니다. 두 소스 브랜치는 PR을 통해서만 변경하며, PR head는 병합 직전 최신 대상과 동기화되고 필수 검사를 통과해야 합니다. dev-source는 `Linux build, patch replay and regression tests`를, main-source는 `Main operations code checks (read only)`와 `Validate immutable stable patch approval`을 요구합니다. main-source 운영 문서 변경에도 같은 검증을 수행하며, stable 검사는 stable 카탈로그 변경이 없을 때만 변경 없음으로 성공 처리합니다. 자동 생성된 channel source PR은 generic auto-merge controller가 합치지 않습니다. trusted publisher가 정확한 PR head의 필수 checks를 기다리고 staging/source/target parent를 다시 검증한 뒤 PR 일반 merge API를 요청합니다. GitHub merge commit은 검증된 candidate commit을 두 번째 부모로 보존하고 candidate와 동일한 제품 tree를 가져야 합니다.

신뢰된 자동화는 기본 브랜치 `main-source`의 `workflow_run` 컨트롤러가 성공한 narupilot PR 검증 실행만 받아 동일 저장소의 현재 head SHA·대상 브랜치·작성자·고정 workflow ID를 다시 확인한 뒤 native auto-merge를 `merge` 방식으로 등록합니다. `pull_request_target`은 공개 저장소 정책에 막혀 있으므로 사용하지 않습니다. 컨트롤러는 PR 코드를 checkout·실행하지 않고 직접 브랜치 ref를 쓰지 않으며, PR metadata 쓰기에는 `narupilot-automation` 환경의 `NARUPILOT_AUTOMATION_TOKEN`만 사용합니다. GitHub가 필수 체크, 최신성 및 기존 ruleset을 모두 만족해야 실제 merge commit을 만듭니다. dev PR은 dev Linux CI가, main PR은 운영 코드 및 stable 승인 검증이 자동 등록을 촉발합니다. main 등록은 신뢰된 maintainer 작성 PR로 제한하며, 명시적 stable 편입 지시가 해당 PR에 기록되어야 합니다. trusted workflow 또는 그 검증 도구를 변경하는 PR은 자동 등록하지 않고 별도 독립 검토가 필요합니다. 보호 규칙 bypass, squash/rebase, 강제 갱신은 허용하지 않습니다. Stable 편입은 명시 지시가 main 대상 stable PR로 기록되고, stable 검증이 통과한 뒤 자동 병합됩니다. 승인된 catalog 상태와 채널 게시 완료는 구분됩니다.

### CI 준비, 캐시와 동시 실행

Linux 전체 빌드의 기본 준비 경로는 자동 submodule/LFS checkout을 끄고 LFS·uv 캐시를 병렬 복원한 뒤 `GIT_LFS_SKIP_PUSH=1 ./tools/op.sh setup`을 실행합니다. 동일 트리의 dev 병합·게시 PR·후보에 한해 검토한 초기화 스크립트 버전이 일치하면 대용량 준비 캐시를 전송하지 않습니다. 서브모듈의 커밋 계보를 유지하고 필요한 파일만 받는 동안 시스템 패키지를 준비합니다. 서브모듈 준비가 끝나면 즉시 LFS pull을 시작합니다. 시스템 패키지와 서브모듈이 모두 준비되면 고정 Python 의존성을 설치하고 LFS 완료를 확인한 뒤 `./tools/op.sh check`를 수행합니다. 양쪽 모두 실제 서브모듈 SHA, LFS 객체 fsck, 가상환경의 전체 의존성, 정적 분석과 회귀 검사를 유지합니다. 증거가 없거나 다르면 전체 컴파일과 모든 해당 시험을 수행합니다. Stable과 ARM64에는 동일 트리 준비 경로를 사용하지 않습니다.

캐시는 검증 대상 트리나 release 산출물이 아니라 재생성 가능한 입력·중간물입니다. LFS 객체, uv 다운로드, SCons 중간 결과, Linux tinygrad pickle 빌드 전용 SCons 노드와 ARM64 고정 AGNOS 시스템 이미지를 타입별로 구분합니다. 캐시 호환 키는 객체 해시, Python 의존성/아키텍처, 빌드 도구·모델 입력, AGNOS raw SHA 및 필요한 workflow identity에 연결합니다. PR에서 캐시를 복원할 수는 있지만 캐시를 쓸 수 없으며, stable 채널도 dev 캐시를 소비하지 않습니다. cache restore/pack 오류는 최적화 miss로 처리하고 정상 setup/build로 계속하지만, 실제 빌드·안전 회귀·archive/provenance 검증 실패는 계속 차단합니다. 캐시 적중은 검증 성공을 의미하지 않고 기본 Linux 검증을 대체하지 않습니다.

개발 캐시는 dev-source의 성공한 동일 저장소 push run만 직접 저장할 수 있습니다. trusted `main-source` workflow_run은 입력값만으로 dev 캐시를 갱신하지 않습니다. 이벤트의 원본 run ID/SHA·event·branch·repository·workflow 경로·성공 결론을 재조회하고, 현재 `origin/dev-source`가 그 정확한 SHA인지 확인해야 합니다. Artifact manifest의 형식과 identity, 출처 run, 크기 및 추출 경로도 검증합니다. Git 작업 트리, 설치된 virtualenv, 인증 token, 테스트 결과, 후보 또는 배포 artifact는 캐시에 포함하지 않습니다. Git LFS는 `GIT_LFS_SKIP_PUSH=1`로 pull만 허용하며 sunnypilot/Hugging Face LFS와 git 원격으로 쓰지 않습니다.

`validation_reuse.py`는 CI 검증을 생략하는 근거를 별도 inert JSON artifact로 기록합니다. dev CI는 이전 `pull_request` run이 성공했고 같은 저장소·workflow ID/path·PR head·base·테스트 tree·validation policy 파일·workflow blob·runner image·toolchain·dependency·UI render 조건이며 생성 후 24시간 이내일 때만 evidence를 재사용합니다. GitHub의 run/job/artifact API가 성공과 출처를 판별하고 evidence는 사실 비교에만 쓰며 PR 코드나 evidence 내용으로 명령을 실행하지 않습니다. 정확한 merge tree, PR 연결, 동일 source head 및 모든 요구 단계의 성공을 확인하지 못하면 `reuse=false`로 닫히고 전체 검증이 실행됩니다. 재사용 시에도 patch replay/트리 검증, static analysis, 문서·자동화 회귀 및 cache-independent gate는 계속 수행합니다. 재사용되는 근거는 동일한 tree의 과거 전체 Linux build, headless UI capture가 요구된 경우 그 capture, unit/integration 및 safety/vehicle regression 성공에 한정됩니다. 이 경로는 안정 승인, 게시 또는 실기기 검증 증거가 아닙니다.

dev 후보는 보호된 dev-source 최신 스냅샷의 전체 검사 push 또는 해당 병합의 원본 PR 검증 기록만 허용합니다. 게시 병합을 따라갈 때는 전체 트리가 동일한 한 단계만 허용합니다. 후보·스냅샷·검사 대상의 Git 트리, 필수 명령과 실행 환경, 보호된 공통 검사 도구가 일치해야 합니다. 검사를 재사용한 실행은 새 증거가 될 수 없습니다. stable 후보에는 이 경로를 적용하지 않습니다.

Staging intake와 accepted-baseline rebuild는 비취소 `queue: max` lifecycle lock으로 직렬 처리합니다. `workflow_run`은 동일 저장소 `dev-source`의 성공한 push에만 입력을 허용하고, 관련 없는 완료 이벤트는 공유 lifecycle lock과 구별되는 run 전용 group으로 분리합니다. source publisher의 대기열도 실행을 취소하지 않습니다. PR 상태는 5초부터 최대 10초 간격으로 확인하며, 한 번 읽은 PR metadata를 같은 poll의 check/merge 판정에 재사용합니다. 다음 대기는 전체 deadline을 넘지 않도록 제한합니다. merge 직전의 현재 source/target 상태 재검증과 GitHub 필수 check는 유지합니다.

캐시와 API 절감은 성능 최적화이며 안전·제품 검증 게이트가 아닙니다. 복원·저장 크기, cache hit/exact 여부, setup/build 단계 시간 및 PR poll/run 시간은 workflow 로그에서 비교합니다. 이 변경을 처음 실행하는 시점에는 Actions 기준선 대비 절감량을 측정했다고 간주하지 않습니다. 같은 입력에서 성공한 원격 실행이 충분히 쌓인 뒤에만 실제 hit rate와 wall time을 보고합니다. 로컬 YAML/unit 검사는 GitHub queue 동작, cache artifact 교환, API quota 변화 또는 wall-time 개선을 증명하지 않습니다. 캐시 identity를 확인할 수 없거나 근거가 부족하면 cache를 사용하지 않고 기존 pull/build 경로를 실행합니다.

## 패치 카탈로그와 안정 승인

자체 변경은 `narupilot/patches/catalog.json`의 불변 버전과 순서가 고정된 `dev.series`, `stable.series`로 관리합니다. 각 패치 버전은 고유 ID, semver, git-format-patch 파일, 파일 SHA-256, 원본 커밋, 먼저 적용될 의존 패치 및 승인 상태를 가집니다.

- 패치 ID는 변경 종류나 PR 단위가 아니라 독립 기능 단위로 정합니다. 하나의 기능에 대한 개선, 버그 수정, 설정 추가, 원격 연동은 같은 ID의 새 버전으로 관리합니다. 별도 ID는 기존 기능과 독립적으로 선택·제거·승인할 수 있고 자체 목적과 생명주기를 갖는 기능을 추가할 때만 만듭니다. 기존 ID를 찾을 때는 패치 제목이나 변경 파일보다 기능 명세와 사용 목적을 기준으로 확인합니다.
- 한 채널은 패치 ID당 정확히 한 버전만 선택하며 의존성은 앞선 순서에 있어야 합니다.
- `dev.series`는 검토 중인 개발 버전을 포함할 수 있습니다. `stable.series`는 명시적으로 승인된 버전만 포함합니다.
- 승인된 패치 파일·해시·승인 기록은 불변입니다. 변경·충돌 해결에는 새 버전을 만듭니다. stable은 승인된 이전 버전을 계속 선택할 수 있습니다.
- stable 패치의 의존성도 stable에서 승인되어 선택되어야 합니다. 미승인 개발 변경이 stable에 유입되어서는 안 됩니다.
- stable 편입은 `main-source` 대상 승인 PR에서 수행합니다. 승인 검증은 dev-source에서 검증된 정확한 patch 바이트, SHA-256 및 의존성을 확인하고, 새 버전 승인·이전 승인 버전 복원·stable 선택 해제를 구분합니다. 승인 완료는 채널 게시 완료를 뜻하지 않습니다.
- `stable.series`가 현재 `main-source` 제품 트리에 게시된 patchset보다 앞서면 상태는 **게시 대기**입니다. 이 동안 `main-source`는 직전 정상 게시 제품 소스와 산출물을 보존합니다. 안정 후보의 전체 검증 및 trusted publisher PR merge가 성공해 `main-source`의 merge commit tree가 후보 tree와 일치할 때만 게시 대기가 해소됩니다. branch ref SHA는 PR merge commit을 가리키고, 정확한 candidate SHA는 그 merge commit의 두 번째 부모로 보존됩니다. 승인 카탈로그와 게시된 제품 트리의 일시적 차이는 허용되며, 이를 제품 트리 불일치나 게시 성공으로 잘못 표시하지 않습니다.
- 패치 재생 후 실제 채널 제품 트리는 선택된 정확한 패치 시리즈의 결과와 일치해야 합니다. 운영 설정 파일 및 억제된 상속 workflow는 제품 패치와 별도로 관리합니다.

## 문서 및 운영 파일 소유권

| 경로 | 소유 체계 | 변경 방법 |
| --- | --- | --- |
| `AGENTS.md`, `README.md`, `docs/upstream-policy.md`, `docs/patch-development.md`, `docs/operations.md`, `docs/patches/**` | narupilot 운영 파일 및 패치 명세 | `narupilot/patches/operational-files.txt`에 정확한 경로 또는 문서 디렉터리 패턴으로 등록하고 dev-source/main-source에 같은 내용을 유지합니다. 제품 patch는 이 경로를 새로 변경할 수 없습니다. |
| `scripts/narupilot/**`, `.github/workflows/narupilot-*.yml`, `tests/narupilot/**` | narupilot 자동화·검증 | 명시된 운영 경로로 관리하며, 제품 패치 재생과 채널 후보 생성에서 보존 여부를 회귀 테스트합니다. |

각 경로는 한 관리 체계에서만 소유합니다. 기존 불변 패치에 남아 있는 문서 seed는 정확한 패치 ID·버전·파일 SHA로 고정한 마이그레이션 예외로만 재생할 수 있습니다. 후보 생성은 선택한 dev-source/main-source 운영 소스 브랜치의 문서를 제품 트리 위에 덮어씁니다. 새 패치는 이 경로들을 건드릴 수 없고, 기존 승인 패치 파일과 해시는 변경하지 않습니다.

## 통합과 채널 배포

새 staging 기준선을 받을 때 upstream과 선택된 채널의 후보를 검증합니다. 보호된 staging 워크플로의 `intake_channels`는 현재 `dev`입니다. 예약·수동 수용 모두 같은 원장과 검증 절차를 거치며 Stable 후보 생성과 게시를 중단합니다. Stable 수용 재개는 별도 승인과 운영 PR로 `both`를 명시해야 합니다. 실행자가 채널을 선택하거나 검사를 생략할 수 없습니다. dev-source 후보는 해당 staging 기준에서 최신 검증된 `dev.series`와 그 정확한 카탈로그·패치 바이트를 사용합니다. main-source 변경이나 자체 재빌드가 dev-source의 패치 선택을 이전 상태로 되돌리거나 dev-source 전용 패치를 잃게 해서는 안 됩니다. stable 후보는 `main-source`의 `stable.series`와 승인된 버전만 사용하며 dev-source 전용 변경을 가져오지 않습니다. 두 채널은 각자의 패치 집합, 제품 후보, Linux CI, ARM64/AGNOS 빌드, 회귀 검사, 산출물 provenance와 체크섬을 독립적으로 검증합니다.

- 공통 staging 메타데이터·원본 계보·원장 검증이 실패하면 두 채널을 막습니다.
- 공통 검증 후 한 채널의 패치·빌드·테스트 실패가 다른 채널의 독립 성공을 막지 않습니다.
- 검증에 통과한 정확한 후보 SHA, 부모 계보, upstream SHA, patchset fingerprint와 산출물만 해당 채널 PR에 사용합니다. 필수 PR checks 성공 뒤 target/source/staging 상태를 재검증하고 일반 merge를 요청합니다. 게시 확인은 target ref의 GitHub merge SHA, candidate가 두 번째 부모인지, merge tree와 candidate tree가 같은지로 합니다.
- 패치 안정 승인과 해당 패치 집합의 새 채널 후보 게시를 별도 상태로 기록합니다. 게시 게이트가 통과하기 전에는 승인만으로 source ref나 배포 artifact를 갱신하지 않습니다.
- 실패, 취소, 누락된 필수 검증, 충돌 또는 경쟁 변경에서는 해당 채널의 기존 정상 ref와 산출물을 유지합니다. force push나 보호 규칙 완화로 복구하지 않습니다.
- 후보 코드 실행은 쓰기 토큰 없이 격리하고, 신뢰된 `main-source` workflow의 최소 권한 게시 단계만 source ref나 불변 ledger 태그를 갱신합니다. 상속 workflow는 별도 검토 없이 활성화하지 않습니다.

## 기준선 ledger와 staging 역행 hold

`narupilot/deployment/staging-baseline.json`은 부트스트랩 자료이며, 승인 기준선과 역행 관측의 지속 상태는 `narupilot/staging-ledger/*` 불변 annotated tag 계보에 저장합니다. 원장은 승인 기준선, 회귀 관측, 검토 결정을 append-only 순서로 보존합니다. 태그 대상 커밋, 원장 SHA-256, 부모 계보 및 출처를 검증하고 태그 규칙으로 삭제·갱신을 차단합니다.

회귀 관측마다 다음 중 하나의 명시적인 검토 결정이 필요합니다.

- `reviewed_not_safety_rollback`: 근거 원문 스냅샷과 SHA-256을 포함한 검토가 안전상 롤백이 아님을 확인한 경우에만 사용합니다. 미해결 hold를 해소합니다.
- `keep_hold`: 원인이 미해결이거나 안전 우려가 남으면 사용합니다. 해당 관측의 hold를 유지합니다.

- **intake**는 현재 공식 staging의 출처와 source 계보를 최신 승인 기준선 및 upstream 미러와 대조합니다. 역행하거나 분기하면 수용을 차단하고 관측을 남깁니다. 같은 source의 유효한 새 staging이나 계보가 검증된 후속 source는 기존 검사를 통과하면 수용할 수 있습니다. 이후 기준선 수용은 기존 관측이나 hold를 해소하지 않습니다.
- **accepted-baseline rebuild**는 새 upstream을 수용하지 않습니다. 마지막 승인 기준선의 source SHA가 미해결 관측의 `accepted_source_sha`와 일치하면 해당 기준선의 재빌드 및 후속 게시를 차단합니다. 관측 당시 source와 다른 승인 기준선은 이 관측만으로 차단되지 않으며, 현재 공식 staging과 원장에 대한 기존 검사를 통과해야 합니다. 공식 staging이 현재 승인 기준선보다 앞섰다면 검증된 intake가 먼저 필요합니다. 현재 공식 staging에서 역행 또는 분기가 확인되면 해당 관측에 대한 명시적인 안전 검토 없이 재빌드할 수 없습니다.
- 이 적용 범위는 예약·수동 실행에 공통입니다. 수동 실행은 검증 조건이나 입력 제한을 바꾸지 않습니다.

<a id="채널별-차량-검증-기준"></a>
## 채널별 차량 검증 기준

**주행·안전 동작 변경에 필요한 차량별 벤치 시험과 실차 시험의 통과는 Stable(`main`) 릴리스에만 필수입니다.**

- **Dev(`dev-source` → `dev`)**는 실험 기능을 설치해 검증하는 개발 채널입니다. 차량별 벤치·실차 시험을 아직 수행하지 않았다는 이유만으로 개발 PR 병합, Dev 사전 릴리스 또는 설치 브랜치 갱신을 막지 않습니다. 보호된 병합과 필수 자동 검증을 통과하면 기존 절차로 게시합니다. 실험 범위와 미검증 항목을 릴리스에 명시하고 차량 시험은 일반 도로와 분리된 통제 환경에서만 진행합니다.
- **Stable(`main-source` → `main`)**은 해당 변경과 지원 차량에 필요한 벤치·실차 시험이 모두 통과했는지 확인한 뒤 릴리스합니다. 검증 범위와 결과를 안정 승인 검토에 연결합니다. Dev 게시, 자동 검사 성공 또는 카탈로그 승인만으로 이 조건을 충족할 수 없습니다. 근거가 없거나 해당 변경에 적용할 수 없으면 직전 정상 배포를 유지합니다.
- **두 채널 공통**으로 출처·계보, staging 역행 및 안전 hold, 패치 재생, 호환성, 필수 CI·빌드, 차량·안전 회귀, 산출물 무결성, 보호된 게시 절차를 그대로 적용합니다. 확인된 안전 결함이나 실패한 필수 검사는 Dev에서도 무시할 수 없습니다. 릴리스 여부와 개별 기능의 런타임 활성화 여부는 구분합니다.

## 실기기 검증과 배포 상태

source SHA나 patchset이 바뀔 때마다 관리자의 실기기 증빙과 수동 승인을 요구하는 정책은 폐지했습니다. 최초 게시와 게시 복구에는 동일한 [채널별 차량 검증 기준](#채널별-차량-검증-기준)을 적용합니다. 소스 브랜치와 배포 산출물 ref는 분리하며, 게시 ref는 검증된 소스 merge commit을 부모로 보존하고 force push 없이 fast-forward로만 갱신합니다.

실제 comma four 실기기 검증은 수행되지 않았습니다. provenance에는 `device_validation_status: "not_performed"`를 기록하며, 해당 빌드가 실기기에서 검증되었다고 표시하지 않습니다. 기존 CI는 출처·패치 호환성·Linux/ARM64/AGNOS 빌드·산출물 무결성 및 배포 ref 생성/갱신 절차만 검증합니다. 현 코드에는 comma four 설치·업데이트·롤백을 실기기 또는 완전한 장치 시뮬레이터에서 끝까지 검증하는 시험이 없습니다. `prebuilt_ref.py`의 안전한 archive 추출, provenance 기록, SHA-256 확인 및 비강제 fast-forward 게시 검증은 이 한계를 대체하지 않습니다.

안전 회귀 검증은 계속 필수입니다. CI 통과를 특정 차량의 실기기 호환성 증거로 간주하지 않으며, 실제 주행 또는 장치 설치는 별도 지시 없이 수행하지 않습니다.

## 외부 쓰기 제한

기존 sunnypilot Git/LFS 저장소와 외부 서비스에는 쓰지 않습니다. Git LFS 포인터/객체는 필요할 때 읽기만 허용하고 Hugging Face 업로드·동기화를 수행하지 않습니다. origin Git에는 기존 원본 LFS 포인터와 저작권·라이선스 고지를 보존합니다.

## 안전 불변조건

제품이나 패치 변경은 기존 안전 정책, 운전자 모니터링, 차량 제어 제한 또는 검증을 약화하거나 우회해서는 안 됩니다. [채널별 차량 검증 기준](#채널별-차량-검증-기준)에 따라 해당 채널에 필수인 검사가 실패하거나 결과가 확인되지 않으면 게시를 차단합니다.
