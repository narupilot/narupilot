# 관리자 운영·장애 대응

이 문서는 운영자가 실행 상태를 읽고 실패를 처리하는 runbook입니다. 브랜치, 패치, 기준선 및 안전 정책은 [아키텍처 및 업스트림 정책](upstream-policy.md)을 단일 기준으로 삼습니다. 패치 승인 절차는 [패치 개발 안내](patch-development.md)를 봅니다.

## 신뢰 경계와 현재 차단

- staging 수용, 기준선 재빌드와 쓰기 권한을 가진 workflow는 GitHub의 `main-source`에서만 실행합니다. `narupilot-automation` environment의 `NARUPILOT_AUTOMATION_TOKEN`은 신뢰된 main-source job에서 필요한 ref/tag 쓰기에만 사용합니다.
- 예약·수동 staging intake는 같은 workflow 경로를 사용합니다. [채널 선택 정책](upstream-policy.md)에 따라 현재 Dev만 게시합니다. 동결 중에는 별도 Stable 재빌드·승인 작업을 실행하지 않습니다. 수동 실행은 현재 staging SHA 일치만 확인합니다. 임의 source SHA, 패치 집합, 채널·대상 ref 또는 검증 생략 값을 입력할 수 없습니다.
- 실패, 취소, 필수 검증 누락, 입력 경쟁 변경은 게시 실패로 처리합니다. 기존 정상 source ref와 artifact를 유지하고, 보호 규칙 완화나 force push를 사용하지 않습니다.
- 최초 게시와 복구 시 [채널별 차량 검증 기준](upstream-policy.md#채널별-차량-검증-기준)을 확인합니다. Dev 릴리스에는 실험 범위와 미수행 시험을 기록하고, Stable 릴리스에는 대상 차량·변경 버전과 시험 결과의 대응을 확인합니다. provenance는 실기기 검증을 수행하지 않았음을 `device_validation_status: not_performed`로 표시하며, CI 성공을 실기기 시험으로 표현하지 않습니다.

2026-12-09 관측 ID `a90fe6b03d2e654ac6e68837d319191aa6fae22065b71b51d072129e340a8c49`은 staging `1fabc6d385224166e7b0541a147b02f034be1d66`이 이미 승인된 source `7892ef827a7be3f86205ee77cd4599aae2d72d63`보다 뒤인 source `8c35e9a5408346363142cc752cf4e8d3b06020b7`을 가리킨 사실을 기록합니다. 해당 관측은 ledger에 남아 있고 해결 기록은 없습니다. 독립 검토로 [stale publish run #48129928276](https://github.com/sunnypilot/sunnypilot/actions/runs/48129928276/job/147711238417)이 staging을 force-update한 원인은 확인했으나, 조향 변경 [PR #2169](https://github.com/sunnypilot/sunnypilot/pull/2169) 관련 열린 [결함 보고 #2137](https://github.com/sunnypilot/sunnypilot/issues/2137)의 안전 영향은 아직 해소되지 않았습니다.

이 관측은 미해결 상태로 보존합니다. 수동 실행 여부와 대상 기준선의 차단 여부는 [업스트림 정책의 hold 적용 범위](upstream-policy.md#기준선-ledger와-staging-역행-hold)를 따릅니다. 현재 승인 기준선은 보호된 ledger 태그에서 확인합니다.

### 2026-12-15 staging 역행 검토

[승인 빌드 5162](https://github.com/sunnypilot/sunnypilot/actions/runs/49407946989/job/152079880124)는 12월 14일 22:31:39 UTC에 staging `87a65410`을 게시했다. 원본은 `3c60e59e`다. [환경 이력](https://api.github.com/repos/sunnypilot/sunnypilot/actions/runs/49407946989/approvals)은 대기 생략을 기록하며 사유는 공란이다. 먼저 빌드된 세 실행이 각각 720분 대기한 뒤 아래 순서로 staging을 강제 갱신했다. 같은 버전명이어도 원본 계보는 역행했다.

| 12월 15일 UTC | 원장 관측 | 공식 게시 로그 | 원본 | 대기 기록 |
|---|---|---|---|---|
| 07:41:35 | `928bd65e` | [87a6541 → 3815c6f](https://github.com/sunnypilot/sunnypilot/actions/runs/49373993190/job/151959877668) | `6d7afaec` | [5156](https://api.github.com/repos/sunnypilot/sunnypilot/actions/runs/49373993190/approvals) |
| 08:26:45 | `f47ed66d` | [3815c6f → a860f16](https://github.com/sunnypilot/sunnypilot/actions/runs/49381755980/job/151992569280) | `0c960ebc` | [5159](https://api.github.com/repos/sunnypilot/sunnypilot/actions/runs/49381755980/approvals) |
| 10:17:47 | `b035fa66` | [a860f16 → beb9693](https://github.com/sunnypilot/sunnypilot/actions/runs/49405362203/job/152071243967) | `f7fd6241` | [5160](https://api.github.com/repos/sunnypilot/sunnypilot/actions/runs/49405362203/approvals) |

[원본 차이](https://github.com/sunnypilot/sunnypilot/compare/6d7afaec1c9a0dc9de3340483025e48ddcfb38a3...3c60e59e061500e6049ccf6206a33381a1a84e18)는 개발 빌드의 macOS·LFS 처리, CARS 문서와 opendbc 포인터다. 세 스냅샷 모두 [opendbc #597](https://github.com/sunnypilot/opendbc/pull/597) 이전이다. 승인본의 2025–26 Kia K4 비 HDA II CAN-FD 플랫폼, 카메라·레이더 식별, 횡제어 튜닝, 차량 목록·테스트 경로가 빠진다. [5개 파일 비교](https://github.com/sunnypilot/opendbc/compare/0b4012a15bd24fb15fab8100d733699853f41201...bce48b33482ade404091adcf06f5e3d601769bb4)에서 안전 훅 수정은 없었다. 조사 시점 master에 revert는 없었고 [별도 조향 브랜치의 Carnival 보고](https://github.com/sunnypilot/sunnypilot/issues/2181)와 [기존 제한속도 보조 보고](https://github.com/sunnypilot/sunnypilot/issues/2184)를 이 차이에 연결하는 증거는 확인하지 못했다. 실제 차량 검증은 수행하지 않았다.

결정 여부는 관측별로 최신 보호 원장을 확인한다. [#124의 Dev CI](https://github.com/narupilot/narupilot/actions/runs/49521002578)는 성공했으나 [최초 재빌드](https://github.com/narupilot/narupilot/actions/runs/49521325177)는 세 번째 관측에서 차단됐다. 12월 9일 관측은 다른 원본 기준선이므로 별도로 보존한다.

[검토 결정 #127](https://github.com/narupilot/narupilot/pull/127)에서 현재 원본의 세 관측만 `reviewed_not_safety_rollback`으로 승인했다. [원장 스냅샷](https://github.com/narupilot/narupilot/commit/89c6783e24c79b57b1be00292a0e8381dfb1be9e)의 파일 SHA-256은 `36235c598e683dc7c55814dcb6384d48ddd8d8e3a2b70e15fb5bc528b5a6fb52`다. [Dev 게시](https://github.com/narupilot/narupilot/actions/runs/49525483207)는 승인 당시 staging `87a65410`에서 모델을 복원했다. 설치 ref 검증은 실제 차량 시험을 포함하지 않는다.

[후속 복구 탐색](https://github.com/narupilot/narupilot/actions/runs/49527111955)은 승인 당시 staging과 현재 관측을 직접 비교해 실패했다. 공식 staging이 정확히 검토된 역행에 해당할 때는 보호된 PR과 검사, 빌드 출처, 공개 파일, 설치 트리를 읽기 전용으로 대조한다. 모두 일치하면 복구 대상을 생성하지 않는다. 파일 누락·변조, 미해결 관측, 기준선 이동은 차단한다. 새 쓰기가 필요한 경우 기존 승인 staging 일치 검사는 그대로 적용한다.

## 운영 workflow

| Workflow | 목적과 트리거 | 쓰기·검증 경계 |
| --- | --- | --- |
| [narupilot stable patch approval (`main-source`)](https://github.com/narupilot/narupilot/blob/main-source/.github/workflows/narupilot-stable-approval.yml) | stable 변경 파일을 포함한 `main-source` 대상 PR | 권한 없는 읽기 전용 job이 현재 dev-source의 exact version, patch hash, 의존성, 승인 불변성 및 stable 전체 replay를 검사합니다. 승인 PR 병합은 채널 산출물 게시를 뜻하지 않습니다. |
| [narupilot staging intake (`main-source`)](https://github.com/narupilot/narupilot/blob/main-source/.github/workflows/narupilot-staging.yml) | 매시 예약 실행 또는 `main-source` 전용 수동 실행으로 현재 sunnypilot staging을 확인하고 기준선을 수용 | staging 원본 매핑, master 도달 가능성, upstream 역행, ledger/hold와 경쟁 상태를 확인합니다. trusted main-source job만 `upstream` source ref/ledger 태그를 기록하고, dev-source/main-source 소스 후보는 필수 검증이 걸린 PR로 통합합니다. |
| [narupilot accepted-baseline rebuild (`main-source`)](https://github.com/narupilot/narupilot/blob/main-source/.github/workflows/narupilot-rebuild.yml) | 패치 카탈로그·series 변경, `main-source` 수동 실행, 성공한 동일 저장소 `dev-source` push Linux CI 이후 실행 | 새 staging을 수용하지 않고 마지막 승인 baseline을 다시 검증합니다. 대상 기준선에 [hold 적용 범위](upstream-policy.md#기준선-ledger와-staging-역행-hold)를 적용합니다. |
| [narupilot staging mapping dry run (`main-source`)](https://github.com/narupilot/narupilot/blob/main-source/.github/workflows/narupilot-staging-dry-run.yml) | 수동 read-only 출처/계보 확인 | ref, ledger, artifact 및 기기를 변경하지 않습니다. |
| [narupilot channel candidate (`main-source`)](https://github.com/narupilot/narupilot/blob/main-source/.github/workflows/narupilot-channel.yml) | trusted caller가 dev·stable을 각각 호출 | 패치 재생, Linux/ARM64·AGNOS 검증, provenance 생성 및 채널별 artifact 업로드를 권한 없는 job에서 수행합니다. publisher가 게시 전 SHA/ref를 다시 확인합니다. |
| [narupilot dev Linux CI (`dev-source`)](https://github.com/narupilot/narupilot/blob/dev-source/.github/workflows/narupilot-dev-ci.yml) | dev push 및 PR | `contents: read` 권한만 사용하고 PR base가 `dev-source`인지 확인합니다. 제품 코드와 패치 결과를 검사하며 배포 권한이 없습니다. |

## PR 자동 병합

`narupilot trusted PR auto-merge`는 `main-source`에 존재하는 `workflow_run` 컨트롤러입니다. 성공한 `narupilot dev Linux CI`, `narupilot main operations PR validation`, `narupilot stable patch approval CI`만 받으며, 고정 workflow ID와 완료 결과를 확인하고 검증 실행의 head SHA와 현재 열린 동일 저장소 PR의 head가 정확히 일치하는지 다시 조회합니다. dev CI는 dev-source 대상만, main 검증은 허용된 maintainer의 main-source 대상 PR만 native merge-commit auto-merge에 등록합니다. 컨트롤러는 PR 코드를 실행하거나 checkout하지 않으며 ref를 직접 갱신하지 않습니다. GitHub ruleset이 필수 체크와 브랜치 최신성을 확인하고 일반 merge를 수행합니다. workflow_run 실패, 검증 실패, 오래된 head, fork, draft, 대상 브랜치 불일치이면 자동 등록하지 않습니다. `narupilot-publish-*` source PR은 이 controller의 자동 등록 대상에서 제외됩니다. channel publisher가 동일한 필수 checks를 기다리고 마지막 staging/source/target 재검증 후 일반 merge를 실행합니다. ruleset 거부나 경쟁 변경에서는 merge하지 않고 run-scoped artifact만 보존합니다. 동일 SHA에서 여러 체크 완료 이벤트가 겹쳐도 재조회와 GitHub native auto-merge의 멱등 등록으로 처리하며, 이미 `merge` 방식으로 등록된 요청은 그대로 둡니다. auto-merge 권한은 `narupilot-automation` 환경으로 제한된 `NARUPILOT_AUTOMATION_TOKEN`에서만 가져옵니다. dev-source/main-source CI workflow, auto-merge controller, `scripts/narupilot/**`, `tests/narupilot/**` 변경은 PR 자동 등록에서 제외됩니다. 이 신뢰 경로 변경은 별도 검토와 관리자의 native auto-merge 등록이 필요합니다. main-source 대상 stable 편입은 명시적 지시가 PR에 반영된 뒤 필수 검증과 동일 자동 병합 흐름을 따릅니다.

패치 편입·버전 갱신·복원·제거 절차와 승인 PR 자료는 [패치 개발 안내](patch-development.md)를 따릅니다. 승인 PR 병합 후에는 stable 승인 카탈로그와 마지막 게시 제품 트리가 다를 수 있으며, 이 구간은 **게시 대기**입니다. accepted-baseline rebuild에서 stable 후보의 전체 검증과 trusted publisher PR merge가 성공하기 전까지 이전 정상 제품 소스와 산출물을 유지하고, 승인 버전을 게시 완료로 표시하지 않습니다.

staging intake와 accepted-baseline rebuild는 같은 비취소 동시성 lifecycle 잠금을 공유합니다. `workflow_run` 경로는 고정된 workflow ID/event/branch/repository를 확인하고 정확히 현재 `origin/dev-source`인 성공 push만 처리합니다.

## 운영자 터미널에서 워크플로 실행

새 GitHub Actions 실행을 요청할 때는 브라우저를 열기 전에 로컬 GitHub CLI(`gh`)를 우선 사용합니다. 먼저 `gh auth status --hostname github.com`으로 저장된 인증을 확인합니다. 인증이 필요하면 `gh auth login --hostname github.com --web --scopes workflow`로 로그인합니다. macOS에서는 키체인에 저장된 인증을 이후 터미널 세션에서도 재사용합니다.

```bash
gh workflow run narupilot-rebuild.yml --repo narupilot/narupilot --ref main-source
gh run list --repo narupilot/narupilot --workflow narupilot-rebuild.yml --limit 5
```

staging intake를 수동 실행할 때는 공식 staging의 전체 SHA를 확인한 뒤 `gh workflow run narupilot-staging.yml --repo narupilot/narupilot --ref main-source -f expected_staging_sha=<공식-staging-SHA>`의 입력에 그 값을 넣습니다. 로컬 `gh` 인증과 Actions 환경의 `NARUPILOT_AUTOMATION_TOKEN`은 별도로 관리합니다.

## staging 수용 점검

수동 실행 전에 [hold 적용 범위](upstream-policy.md#기준선-ledger와-staging-역행-hold)와 현재 승인 기준선을 확인합니다. 차단된 기준선의 재빌드나 게시를 시도하지 않습니다. 실행 가능한 경우 아래 순서를 지킵니다.

1. GitHub Actions의 staging mapping dry run 결과에서 staging SHA, 버전, source SHA, 공식 master tip 및 `origin/upstream`을 대조합니다.
2. `narupilot-staging.yml`의 최신 run이 `main-source`에서 시작되었고 workflow ref가 trusted main-source를 가리키는지 확인합니다.
3. `accept-staging-source`와 ledger job의 결과를 먼저 읽습니다. staging 역행·분기, ledger snapshot 오류 또는 원장 승인 누락이면 모든 채널 처리는 중단된 상태로 둡니다.
4. 정상적인 신규 staging 수용이 승인된 경우에만 UI에서 workflow **Run workflow**를 선택하고 branch/ref `main-source`을 고릅니다. `expected_staging_sha`에 공식 sunnypilot staging의 현재 전체 SHA를 넣습니다. 예약 실행에는 이 입력이 없습니다.
5. 수동 실행이 예상 SHA 불일치, 경쟁 변경, 출처 검증 실패 또는 hold로 실패하면 입력을 바꾸어 재실행하지 않습니다. 새로 관측한 값을 기록하고 원인을 조사합니다.

예약 실행이 보이지 않으면 workflow 활성 상태, 기본 브랜치 `main-source`, 최신 예약 run 기록과 GitHub Actions 서비스 상태를 확인합니다. 예약을 기다리는 동안 임의 입력으로 우회하지 않습니다.

## 기준선 ledger와 안전 hold

지속 ledger는 `narupilot/staging-ledger/<run>-<attempt>-accepted|regression` 형식의 보호된 annotated tag 계보에 저장됩니다. trusted workflow가 snapshot의 대상 commit, SHA-256, append-only 부모 체인을 검증하고 새 승인 또는 역행 관측만 tag로 추가합니다. 같은 관측 재시도는 중복 기록을 만들지 않습니다.

안전 검토가 필요한 경우:

1. Actions run/job URL, staging/source/accepted SHA, official master SHA, workflow SHA, UTC 시각과 원본 로그를 보존합니다.
2. 검토 자료에 원문 snapshot과 정확한 UTF-8 텍스트 SHA-256을 함께 기록합니다. 관측 사실, 안전상 롤백 가능성, 영향받는 차량·제어 동작 및 후속 결함/revert 여부를 구분합니다.
3. 권한 있는 안전 검토자만 명시적으로 `reviewed_not_safety_rollback` 또는 `keep_hold`를 선택합니다. 미해결 위험은 `keep_hold`로 남깁니다.
4. 승인 결정을 [`narupilot/deployment/staging-baseline.json` on `main-source`](https://github.com/narupilot/narupilot/blob/main-source/narupilot/deployment/staging-baseline.json)의 `regression_resolutions`에 아래 필드로 추가합니다. `evidence_text`는 실제 검토 snapshot이며 `evidence_sha256`은 그 정확한 UTF-8 텍스트의 SHA-256입니다.

   ```json
   {
     "observation_id": "<기존 관측 ID>",
     "reviewed_by": "<검토자 식별자>",
     "evidence_url": "https://<근거 원문>",
     "evidence_text": "<검토한 원문 snapshot>",
     "evidence_sha256": "<evidence_text의 64자리 SHA-256>",
     "disposition": "keep_hold",
     "reviewed_at": "<YYYY-MM-DDTHH:MM:SSZ>"
   }
   ```

   snapshot을 UTF-8 파일로 보관한 뒤 해시를 계산합니다. 이 명령은 파일이나 원장을 바꾸지 않습니다.

   ```sh
   python3 -c 'import hashlib,pathlib,sys;print(hashlib.sha256(pathlib.Path(sys.argv[1]).read_bytes()).hexdigest())' /path/to/review-evidence.txt
   ```

   `reviewed_not_safety_rollback`은 검토자가 이 정확한 관측에 대해 안전상 롤백이 아님을 확인한 뒤에만 사용합니다. 다른 관측에 대한 판단을 복사하거나 게시 순서만으로 해당 값을 추정해 쓰지 않습니다. 변경은 `main-source` PR로 리뷰받고 기존 accepted baseline·관측·해결을 수정하거나 재정렬하지 않습니다.
5. 검토 파일에는 해결 결정을 참조하는 관측 원문을 최신 보호 원장에서 순서대로 포함합니다. 검토 파일 변경이 보호된 `main-source`에 병합되면 자동 재빌드가 결정을 가져옵니다. 검토 전용 변경은 Dev만 요청합니다. 수동 실행은 Stable도 요청하므로 Dev 전용 복구에는 사용하지 않습니다.
6. 새 결정이 있으면 기존 태그를 부모로 하는 원장 스냅샷과 SHA-256을 확인합니다. 원장 저장 실패나 사전 검사 이후의 관측 변경은 게시를 차단합니다. ARM64 모델은 승인 당시 staging 커밋에서 가져오며 현재 공식 ref는 사전 검사에서 관측한 SHA와 대조합니다. 승인 스냅샷을 확보하지 못하면 중단합니다.

관측을 없애거나 `staging-baseline.json`만 직접 바꾸어 원장을 해제하지 않습니다. GitHub tag ruleset이 ledger tag 삭제·갱신을 막는지 유지합니다. 현재 staging hold를 해소할 권한은 본 문서나 자동화 성공이 대신하지 않습니다.

## 채널별 결과 및 artifact 확인

공통 기준선 검증이 성공한 뒤 `dev-channel`과 `stable-channel`은 독립 후보를 만듭니다. 각 채널은 패치 재생과 트리 일치 확인 후 Linux 정적·빌드·단위·통합·안전 회귀와 ARM64/AGNOS 사전 빌드를 병렬 실행합니다. 두 작업 성공 후에만 후보 계보·산출물 provenance/checksum 검사를 거쳐 게시할 수 있습니다. 한 채널의 실패는 다른 채널 결과를 대신하거나 숨기지 않습니다.

각 Actions run에서 다음을 기록합니다.

- workflow run URL, event/ref, workflow SHA 및 실행 결론
- accepted staging/source SHA와 채널 후보 SHA, patchset fingerprint
- 채널별 필수 job의 성공/실패/취소/미실행 상태
- 최종 run-scoped artifact 이름, `provenance.json`, `SHA256SUMS` 및 검증된 SHA-256
- target source ref의 merge commit SHA, candidate 두 번째 부모 및 candidate와의 tree 일치 여부

ARM64 산출물에는 기본 주행·운전자 모니터링과 해상도별 영상 변환 모델 총 6개가 필요합니다. 모델 복원은 공식 staging이 가리키는 소스와 모델 입력·컴파일러·소비 코드가 맞을 때만 허용합니다. 최종 압축 파일을 다시 풀어 모델과 필수 바이너리를 검사하고, 파일 해시와 모델 출처를 provenance에 기록합니다. 새 빌드 계약이 없는 구버전은 게시 재개에 재사용하지 않고 새 후보로 빌드합니다.

실패·취소·미실행 검증이 있으면 해당 채널 publisher가 도달하지 않았는지 확인하고 마지막 정상 산출물을 유지합니다. ARM64 job 내부 임시 archive와 최종 artifact를 혼동하지 않습니다. 최종 artifact의 `SHA256SUMS`를 내려받은 바이트와 대조하고, provenance의 채널·candidate·source·staging·patchset 값을 같은 run과 비교합니다. 불일치 artifact는 설치하지 않고 Actions run과 파일을 보존합니다.

`dev`/`main`은 검증된 채널 산출물에서만 생성·갱신됩니다. publisher는 신뢰된 main-source workflow에서 정확한 채널 artifact와 source merge SHA를 검증한 뒤 일반 non-force push를 사용합니다. 경쟁 push나 보호 규칙 거부 시 실패하며 이전 ref를 유지합니다. 산출물 메타데이터는 `device_validation_status: not_performed`를 기록합니다. comma four에서 실제 설치·업데이트·롤백까지 확인하는 자동/실기기 검증은 현재 없습니다.

이번 cutover 전에 저장소 소유자가 구형 `dev-prebuilt`/`main-prebuilt`를 대상으로 하는 설치 기기가 없음을 확인했습니다. 이에 따라 구형 ref 호환성을 남기지 않고 `dev`/`main`을 새 배포 ref로 사용합니다. 이후 구형 ref를 다시 사용하는 배포가 생기면 기기 보유 여부와 대상 전환을 확인하기 전에는 ref를 제거하지 않습니다. 공식 설치 서비스의 HTTP 응답 및 바이너리 설정 확인은 실제 기기 설치·업데이트·롤백 검증과 구분하며, 이번 작업에서는 실기기 검증을 수행하지 않습니다.

### 2026-12-16 Stable UI 게시 기록

[승인 #146](https://github.com/narupilot/narupilot/pull/146) 이후 [Dev 목록 동기화 #147](https://github.com/narupilot/narupilot/pull/147)로 문서 참조가 이동해 첫 실행이 중단됐습니다. 이때 승인 목록과 게시 전 제품 트리가 달라 복구 검사도 실패했습니다. 두 참조가 확정된 뒤 [승인 기준선 재빌드](https://github.com/narupilot/narupilot/actions/runs/49694003139)로 Linux와 ARM64/AGNOS 검증을 통과하고 [#148](https://github.com/narupilot/narupilot/pull/148)을 일반 병합했습니다.

- 원본 `3c60e59e` → 후보 `a1a85a55` → 소스 병합 `2cdce190` → 설치용 `main`의 `6f877a41`
- [Release 484141943](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-stable-a1a85a5588002f4f264bc52ef393242148cd92ff)의 `prebuilt.tar.gz` SHA-256은 `30776742a333ff4e5aadf2ad83f7ca8aa73124287e2c8e592ffc4ee69968def4`입니다. 실기기 상태는 `not_performed`입니다.

공개 파일 3개의 SHA-256 및 출처 증명과 설치 트리를 대조했습니다. [게시 후 복구 검사](https://github.com/narupilot/narupilot/actions/runs/49696101886)도 추가 게시 없이 성공했습니다.

## 장애 대응

| 실패 | 대응 |
| --- | --- |
| staging 매핑·master 계보 불일치 | 두 채널을 중단하고 metadata, master/staging/upstream SHA를 보존합니다. 소스 SHA를 수동 지정하지 않습니다. |
| staging 역행 또는 분기 | regression observation과 workflow 로그를 확인하고 hold를 유지합니다. 공식 staging이 다시 앞으로 움직였다는 사실만으로 기존 관측의 해결 처리하지 않습니다. |
| ledger tag·해시·부모 오류 | 어떤 tag도 갱신/삭제하지 않습니다. Actions 로그, 원장 파일 SHA, ref/tag 결과를 보존하고 원장 보호 담당자에게 전달합니다. |
| patch hash/dependency/replay 충돌 | source SHA, 충돌 경로, patch ID/version을 패치 담당자에게 전달합니다. 승인본을 수정하지 않으며 dev에서 새 버전으로 검증합니다. |
| Linux 또는 ARM64/AGNOS 실패 | 실패 채널 게시를 유지하고 실패 단계의 정확한 run SHA를 보존합니다. 반대 채널은 독립 결과를 따릅니다. |
| 게시 경쟁 또는 branch protection 거부 | 생성된 source PR의 필수 checks와 publisher의 최신 ref 재검증 결과를 확인합니다. stale 후보는 merge되지 않으며, force push나 보호 규칙 해제 없이 새 후보를 검증합니다. |
| 산출물 체크섬/provenance 불일치 | 해당 artifact를 부적격으로 처리하고 이전 정상본을 보존합니다. 새 artifact를 검증 없이 대체하지 않습니다. |

## 로컬 격리 검증과 운영 실행의 구분

개발자가 안전한 temporary Git fixture 검증을 수행할 때는 [패치 개발 안내](patch-development.md)의 fixture 명령을 사용합니다. `tests/narupilot` 테스트는 격리 저장소와 임시 파일을 사용하며 원격 브랜치, 운영 ledger, GitHub artifact, Actions publisher 또는 실기기를 수정하지 않습니다.

fixture 또는 dry-run의 성공은 staging 수용, 실제 원격 채널 게시 또는 실기기 호환성 검증을 의미하지 않습니다. 배포 ref의 Git 계보·fast-forward·멱등성은 fixture에서 검증하며, 실제 채널 게시만 신뢰된 Actions 실행으로 입증됩니다. 실기기 검증을 수행하지 않은 상태는 artifact provenance에 그대로 기록합니다.


## PR 자동 병합 운영

일반적인 dev 개발 PR은 정확한 PR head의 `Linux build, patch replay and regression tests`가 성공하면 GitHub native auto-merge가 merge commit 방식으로 병합합니다. stable 편입과 main 운영 문서·코드 PR은 main-source ruleset이 요구하는 `Main operations code checks (read only)`와 `Validate immutable stable patch approval`을 모두 통과해야 합니다. stable 카탈로그가 바뀌지 않은 PR에서는 stable 검사가 변경 불필요를 확인하고, 안정 변경 PR에서는 exact dev CI·patch bytes·해시·의존성·replay를 검증합니다. 명시된 stable 편입 지시는 신뢰된 maintainer가 여는 main-source PR로 기록되고, 통과 후 추가 GitHub 승인 조작은 필요하지 않습니다.

신뢰된 자동 등록 workflow는 main-source 기본 브랜치의 `pull_request_target` 정의에서만 PR 메타데이터를 확인합니다. PR 코드나 workflow를 체크아웃하거나 실행하지 않습니다. dev-source는 같은 narupilot 저장소의 PR만 대상으로 하고, main-source는 `TRUSTED_MAIN_PR_AUTHORS`에 있는 maintainer만 대상으로 합니다. `gh pr merge --auto --merge` 요청만 보내며 직접 ref를 변경하지 않습니다. Ruleset에는 bypass actor가 없고 main-source/dev-source 모두 PR·필수 체크·최신 기준선·merge commit만 허용합니다. 외부 fork, draft, 실패·누락 체크, stale candidate, 충돌, 허용되지 않은 main 작성자는 자동 병합되지 않습니다.

운영자는 PR 화면의 `autoMergeRequest`, check run, base/head SHA를 확인합니다. 자동 등록 workflow 실패는 workflow 로그에서 사유를 확인하고, 검증 원인을 해결해 새 commit으로 다시 실행합니다. 체크를 건너뛰거나 보호 규칙·merge method를 바꾸지 않습니다. `GITHUB_TOKEN`이 만든 push가 후속 workflow를 시작할 것으로 가정하지 않으며, 게시 확인은 trusted main 채널 workflow의 결과와 산출물 provenance로 별도 수행합니다.

## CI 준비·캐시 운영

Linux 로그에서 `Select preparation for identical Linux trees`와 검증 증거 판정을 구분합니다. 동일 트리의 dev 준비에서는 LFS·uv ZIP 복원과 재저장, 셸 프로필 수정을 생략합니다. 설치한 가상환경 전체를 정적 분석하므로 고정 의존성은 필요합니다. 초기화 스크립트가 달라지면 기본 준비로 복귀합니다. 준비 경로에 관계없이 원본 실행의 정확한 attempt와 검사 결과를 대조합니다. [검증 정책](upstream-policy.md)을 따릅니다.

LFS, uv, SCons, Linux tinygrad 모델 빌드, AGNOS image cache는 입력 호환성에 따라 선택적으로 복원합니다. Linux dev CI와 channel-dev Linux가 같은 호환 입력을 사용하면 검증된 cache artifact를 교환할 수 있습니다. ARM64는 CPU architecture와 AGNOS image를 키에 묶고 별도 분리합니다. SCons, LFS, uv 및 모델 cache가 없어도 정상 설치·전체 Linux build·테스트 경로는 실행됩니다. Linux model cache는 `dmonitoring_model_tinygrad.pkl`, `driving_tinygrad.pkl` 및 해상도별 4개 tinygrad warp pickle target의 SCons 중간 노드만 담습니다. 모델 cache hit는 해당 SCons target의 빌드 재사용이며 전체 SCons build, model archive 검사 또는 provenance 검증을 건너뛰지 않습니다. `model_build_cache.py`가 Linux/CPU/LLVM, tinygrad commit, 고정 입력 파일, compiler와 실행 환경을 fingerprint할 수 없으면 전용 model cache를 건너뜁니다.

dev CI는 같은 저장소의 성공한 `pull_request` Linux 실행에서 최근 24시간 안에 생성된 `linux-evidence-<run>-<attempt>` JSON을 검증 증거로 재사용할 수 있습니다. PR head/base, 테스트 tree, workflow와 정책 파일, runner image, toolchain·dependency identity, UI render 조건이 현재 대상과 모두 맞고 GitHub API에서 해당 실행·필수 단계의 성공을 확인할 때만 전체 Linux build, 필요한 UI capture, unit/integration 및 safety/vehicle regression 실행을 생략합니다. PR 코드나 evidence JSON은 실행하지 않으며, evidence가 없거나 오래됐거나 일치하지 않으면 전체 검증 경로를 수행합니다. Patch replay/tree 검증, static analysis, 문서·자동화 회귀와 나머지 필수 gate는 계속 실행합니다. 이 증거는 동일 tree의 CI 결과만 설명하며 stable 승인, 게시 적격성 또는 실기기 검증을 대신하지 않습니다.

보호된 dev-source push에서 전체 검사를 실행한 경우에도 검증 증거를 남깁니다. dev 후보는 main-source에서 보존한 검사 도구로 현재 보호 브랜치의 정확한 스냅샷과 후보의 전체 Git tree를 대조합니다. 동일한 검사 명령과 환경을 확인하고, 전체 검사를 수행한 push 또는 그 원본 PR까지 추적합니다. 생략된 검사에서 새 증거를 만들지 않습니다. 이 검증이 성공한 경우에만 Linux 컴파일과 해당 시험 결과를 재사용합니다. Stable은 독립적으로 전체 검사를 수행합니다.

| 입력 | 실행 범위 |
| --- | --- |
| 동일 제품 재실행 | 원장·계보·패치·게시 상태와 보관 산출물을 검증하고 일치하면 종료합니다. 미완료 게시는 검증된 산출물로 복구합니다. |
| 허용된 문서만 변경 | 패치·문서·운영 검사만 수행합니다. 핵심 운영 코드 변경에는 이 예외를 적용하지 않습니다. |
| UI·Python·네이티브 | 변경된 트리는 Linux 전체 검사와 차량 회귀 대상입니다. UI 영향 또는 불명확한 범위는 렌더링을 포함합니다. SCons가 의존성과 명령 단위로 재컴파일합니다. |
| 모델·소비 코드, AGNOS, 새 기준선 | 해당 모델 계약·이미지 해시·기준선을 다시 검증합니다. 기존 검증 증거와 입력이 다르면 전체 검사를 실행합니다. |

ARM64에서는 고정 서브모듈과 uv·SCons·AGNOS 복원을 병렬로 시작합니다. 서브모듈 고정 SHA를 확인한 뒤 토큰 없이 LFS 원본 다운로드와 AGNOS 이미지 준비를 병렬 실행합니다. LFS 다운로드가 실패할 때만 검증된 공유 캐시를 조회하며 최종 객체 검사는 항상 수행합니다. 필수 서브모듈 실패는 빌드를 중단합니다. 캐시는 임시 영역에서 압축 스트림과 내용을 확인한 뒤 반영하며 패키지가 없는 uv 캐시는 저장하지 않습니다. 로그에서 종류별 전송량·복원 시간과 정확한 키 적중을 구분합니다. 기존 후보의 출처가 현재 입력과 달라지면 해당 산출물을 다운로드하지 않습니다.

ARM64 SCons 키에는 아키텍처, AGNOS 원본 이미지 해시, 신뢰된 workflow의 전역 설정과 ARM 작업의 컨테이너 빌드 단계까지의 지문, 빌드 입력 및 소스 트리가 들어갑니다. Linux·게시 작업이나 이후 압축 단계만 바뀌면 컴파일 캐시를 유지합니다. 기존 전체 YAML 해시와 새 키는 호환되지 않습니다. 새 키로 처음 실행할 때는 미적중이 정상입니다. 키 계산 실패 시 해당 SCons 복원·저장만 생략합니다. 복원 로그의 exact는 매니페스트 키 비교 결과이며 실제 컴파일 적중은 SCons의 대상별 복원 기록으로 확인합니다.

패키징은 tar 스트림을 pigz로 병렬 압축하고 미설치 환경에서는 gzip을 사용합니다. 새 전용 디렉터리에 한 번만 풀어 모델 계약과 읽기 전용 AGNOS 시험에 사용합니다. 게시자는 전달받은 아카이브의 SHA-256, 출처, 채널 마커, 런타임 계약 및 최종 Git 트리를 별도로 확인합니다. 압축 방식이 달라도 기존 공개 자산을 다시 생성하지 않습니다.

재빌드 분류·기준선 조회는 커밋 계보 전체와 운영 스크립트·원장 파일만 우선 가져옵니다. 채널 후보와 게시는 별도로 전체 작업 트리를 검증합니다. 두 게시 경로 모두 신뢰된 `publish_source_pr.py`가 Dev PR 생성 전에 `validate-dev-publish`를 한 번 호출합니다. 이 명령은 고정 스냅샷·후보 계보·지문·패치 재생을 검사하고 재생 전후에 원격 dev-source를 확인합니다.

게시 PR은 필수 검사 상태가 바뀌면 5초 간격으로 다시 확인하며 변화가 없으면 최대 10초까지 늘립니다. 대기 중 기준선을 주기적으로 확인하고 병합 직전에 최신성과 정확한 head를 다시 검사합니다. 수용·게시 간 원장 경합을 막기 위해 기존 공유 잠금을 유지합니다. 병합 후에는 누락된 Release 자산 업로드와 배포 Git 트리 준비를 병렬 실행합니다. Release 자산과 출처 확인 및 최신성 재검증이 성공해야 설치 ref를 갱신합니다.

Cache restore/pack은 권한이 제한된 `artifact_cache.py`가 처리합니다. Cache miss, archive 실패, API 제한 또는 artifact upload 실패는 최적화 실패로만 처리하고 일반 setup/build로 계속합니다. PR은 cache read만 할 수 있고, dev cache 직접 쓰기는 보호된 `dev-source` push run으로 제한합니다. Trusted `main-source` workflow_run이 channel-dev cache를 갱신할 때는 run ID·commit·event·repository·branch·workflow 경로·성공 상태를 재조회하고 현재 `origin/dev-source` SHA가 입력 SHA와 같은지 확인합니다. Artifact manifest의 canonical identity, producer run, payload type, 추출 경로, 크기를 확인합니다. Git 작업 트리, venv, credentials, tests result, 최종 candidate와 release artifacts는 cache하지 않습니다. Git LFS push는 `GIT_LFS_SKIP_PUSH=1`로 차단합니다. Publisher와 stable 후보는 dev cache를 사용하지 않습니다.

캐시 payload는 Actions artifact로만 전달하며 압축 artifact 최대 크기는 항목당 2 GiB, 보존 기간은 3일입니다. AGNOS image cache는 매 실행에 고정 compressed/raw SHA-256으로 검증하고 실패하면 공식 URL에서 다시 받습니다. Cache key version 변경은 이전 artifact를 자동 재사용하지 않는 호환성 경계입니다. Cache exact/compatible hit, source run, artifact 크기 및 setup/build 단계 시간은 Actions 로그에서 확인합니다. 동시성 그룹은 최대 100개의 run을 대기시킬 수 있으며, 그 이상은 취소될 수 있으므로 run 목록에서 `cancelled` 결론을 확인합니다. 현재 로컬 YAML·unit 검사는 workflow 실행과 같은 환경의 cache hit, queue 동작, API quota 변화, wall-time 개선을 입증하지 않습니다. 비교 가능한 보호된 runs가 쌓이기 전에는 예상 절감량을 측정 결과로 보고하지 않습니다.

SCons의 dependency/command signature 검사와 모든 안전·회귀·최종 archive/provenance 검증을 유지합니다. Cache hit는 릴리스 적격성이나 제품 검증 증거가 아닙니다. Channel build, PR check 및 publication eligibility는 source SHA와 기존 필수 check를 통해 독립적으로 결정됩니다.

main-source의 channel workflow 변경만 병합하면 개발판 복구 빌드를 새 workflow SHA에서 시작합니다. 안정 패치 관련 변경 또는 기존 명시적 수동 실행이 아니면 안정판 후보는 생성하지 않습니다.

### 최종 ARM64 런타임 검증의 로더 범위

종방향 MPC의 내부 acados 라이브러리는 실제 solver의 `$ORIGIN` 기반 종속성 탐색 범위에서 검사합니다. 지정된 네 개의 내부 라이브러리 외에는 별도 `LD_LIBRARY_PATH`를 사용하지 않습니다. solver와 Cython 진입점의 의존성 해석 및 실제 패키지 `LongitudinalMpc` 초기화·reset에서 네 라이브러리가 모두 배포 트리에서 로딩되는지 검사합니다. 다른 ELF 오류도 전부 모아 보고하며 실패는 게시를 차단합니다. Tinygrad 모델은 실제 GPU가 없는 runner에서 해당 고정 submodule의 test-only QCOM mock 지원으로 deserialize합니다. 제품 모듈은 최종 archive에서만 가져오며 실제 추론·카메라·차량 시험으로 간주하지 않습니다.

## JetLink 모델 호환성 검토

개발 채널에서만 [호환성 목록](../scripts/narupilot/jetlink-compatibility.json)을 사용합니다. 검증기는 신뢰된 워크플로 커밋의 목록을 읽습니다. 후보에 포함된 목록은 승인 근거가 아닙니다. stable의 모델 소비자와 두 채널의 운전자 모니터링 소비자는 원본과 바이트 단위로 같아야 합니다.

1. 공식 staging에 대응하는 소스의 `modeld.py`와 개발 패치 재생 결과를 비교합니다. 원본 내용과 패치가 그대로면 staging SHA만 바뀌어도 같은 행을 적용합니다. 컴파일 입력, 모델, Tinygrad, 런타임 검증은 매번 별도로 수행합니다.
2. JetLink 패치 버전이나 원본 소비자가 바뀌면 새 조합을 검토합니다. 패치 파일과 카탈로그 SHA-256, SDK gitlink와 공식 커밋, 어댑터 및 통합 소비자 SHA-256을 대조합니다. SDK 패키지 해시는 고정 SDK의 배포 대상 파일 경로·실행 비트·바이트를 `model_artifact_restore._jetlink_digest`로 계산하고 최종 archive와 대조합니다. 후보가 제시한 해시만 복사하지 않습니다.
3. 검토한 조합을 한 행으로 추가합니다. 패치와 공식 소비자 해시가 같은 중복 행, 필드별 교차 조합, 미등록 조합은 허용하지 않습니다. 기존 행을 보존합니다. `python3 -m unittest tests.narupilot.test_model_artifact_restore`와 격리 AGNOS 빌드에서 SDK 로딩, API 일치 및 비활성 경로를 확인합니다.
4. [PR 자동 병합](#pr-자동-병합) 절차에 따라 운영 PR의 최종 SHA를 독립 검토합니다. 관리자는 두 필수 검사와 최신 base를 확인한 후 해당 SHA에 대해 GitHub 일반 병합을 등록합니다. 운영 계약 검토로 제품 패치 병합, stable 편입 또는 실기기·외부 추론 검증을 대체하지 않습니다.

[개발 채널 배포 기준](upstream-policy.md)에 따라 최초 게시와 복구는 같은 Release 생성 절차를 사용합니다. dev 후보에 JetLink 어댑터가 포함되면 사전 릴리스의 미검증 항목과 격리 시험 안내를 확인합니다. 게시 성공 후에도 `device_validation_status: not_performed`는 실기기 검증 미수행을 뜻합니다.

## opendbc 개발 채널 업데이트

신뢰된 main-source의 narupilot-opendbc.yml은 매일 또는 수동 실행으로 [차량 인터페이스 Dev 릴리스](https://github.com/narupilot/opendbc/releases)를 확인합니다. 본체 upstream과 공식 gitlink, 릴리스의 고정 태그·배포 트리·소스 계보·아카이브 체크섬을 검사합니다. 현재 선택과 같거나 통합 패치가 없으면 쓰지 않습니다. 수동 실행은 임의 커밋을 받지 않습니다.

변경이 있으면 읽기 전용 작업과 쓰기 직전 작업에서 제안을 각각 생성해 지문을 비교합니다. narupilot-automation 환경은 최종 브랜치와 초안 PR 생성에만 쓰기 토큰을 제공합니다. narupilot-opendbc- 접두사의 초안은 자동 병합에서 제외합니다. 검토자가 차량별 변경과 안전 회귀 및 본체 검증을 확인한 후 dev-source에 일반 병합합니다. Stable 제품·승인 목록에는 반영하지 않습니다. 배포와 검증에 실패하면 기존 설치 커밋을 유지하고 이전 고정 버전의 재생으로 복구합니다.

[의존 패치 갱신](https://github.com/narupilot/narupilot/pull/181)은 opendbc-integration을 먼저 교체합니다. speed-source-selection, hyundai-lead-display, maneuver-linked-turn-signals 중 의존 버전이 바뀌는 항목은 신규 버전으로 등록합니다. `hyundai-cruise-engagement`는 `speed-source-selection` 한 개만 직접 의존하며 그 버전이 바뀌는 경우에 한해 함께 갱신합니다. 기존 기능 diff가 바이트 단위로 일치해야 하며 승인되지 않은 다른 의존 경로나 파일은 거부합니다. 이전 버전과 Stable의 선택은 보존합니다.

본체가 아직 수용하지 않은 소스의 릴리스는 거부합니다. 수용된 upstream이 Dev의 공통 조상보다 앞서면 새 원본에 Dev 패치를 재생합니다. 원본이 바꾼 제품 경로만 재생 결과로 갱신하고 Dev 운영 파일과 상속 워크플로 비활성화를 유지합니다. 새 본체 원본을 두 번째 부모로 기록해 PR 검사와 게시가 같은 원본에서 시작하도록 합니다. 기존 의존 패치의 본문은 변경하지 않습니다. 줄 번호나 객체 ID가 이동한 경우에도 원문을 유지하고 새 메일을 적용해 생성된 트리가 재생 트리와 일치하는지 비교합니다. 등록된 비활성 경로의 원문이 바뀌면 해당 경로와 새 blob을 실행 로그에 남겨 원본 차이를 검토합니다. 활성 파일과 기존 보관본은 교체하지 않습니다. 제품 충돌, 새 워크플로 경로, 비활성 대상의 삭제 또는 형식 이상은 제안을 중단합니다.

opendbc 자체의 원장 확인은 본체와 같은 승인 원본과 gitlink를 사용합니다. 신규 미러와 초안 쓰기는 [별도 저장소 운영 절차](https://github.com/narupilot/opendbc/blob/main-source/docs/operations.md)를 따릅니다. 본체의 환경 자격 증명을 다른 저장소로 복사하지 않습니다.

## 과거 Stable 게시 검증

[복구 수정](https://github.com/narupilot/narupilot/pull/180) 이후 최신 수용 기준선과 이미 게시된 Stable의 기준선이 다르면 이전 후보를 새 게시 대상으로 삼지 않습니다. 현재 원장과 보류를 확인하고 과거 공식 staging, 원본 계보, 승인 병합과 검사, 당시 패치 지문, 공개 자산 및 설치 트리를 대조합니다. 모든 검사가 일치하면 읽기 전용으로 종료합니다. 공개 자산 누락이나 불일치가 있으면 복구 실패로 유지합니다. 이 경로는 신규 Stable 게시나 다운그레이드를 허용하지 않습니다.
