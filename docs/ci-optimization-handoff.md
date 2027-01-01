# CI 최적화 재개 메모

2026-12-12 사용자 지시로 최적화 작업을 보류했다. 이 메모는 로컬 인계용이며 운영 정책을 변경하지 않는다. 자동 실행은 별도로 취소하거나 비활성화하지 않았다. 아래는 중단 직전 확인한 상태다.

## 반영한 작업

- 운영 [#84](https://github.com/narupilot/narupilot/pull/84), [#87](https://github.com/narupilot/narupilot/pull/87)과 개발 [#85](https://github.com/narupilot/narupilot/pull/85), [#89](https://github.com/narupilot/narupilot/pull/89)를 일반 병합했다. 마지막 확인 시 main-source는 72adaa2b10, dev-source는 aba67141b6이었다.
- 보호된 실행의 LFS·uv·SCons 캐시 공유, Linux 모델 캐시 분리, LFS와 uv 병렬 복원, 변경 범위 분류, 검증 증거 대조, 재빌드 이벤트 필터를 반영했다. 필수 조건을 입증하지 못하면 전체 검증으로 복귀한다.
- [조향각 1.3.1 dev 릴리스](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-dev-124a01ad2e290ad8ef248119c890fc334b2d67d6)는 게시됐다. dev 배포 e7e146d566, 공개 archive SHA-256 9d89ed6ade48c9c6d120c918197dbce3aa666dcdd6653868257682026f97d93a. 3,678개 파일과 배포 출처를 대조했다. stable 선택은 유지했고 실기기 시험은 수행하지 않았다.

## 나중에 이어서 할 일

1. 먼저 원격 브랜치, 실행, 열린 PR을 다시 확인한다. [#90](https://github.com/narupilot/narupilot/pull/90)은 마지막 확인 시 미병합이었다. 개발 CI 단계와 증거 계약을 대조하는 시험과 조향각 명세 검증 이력을 담고 있다. [PR 실행](https://github.com/narupilot/narupilot/actions/runs/48968442764)이 통과했고 linux-evidence-48968442764-1 생성까지 확인했다. 병합 후 동일 트리 증거 재사용은 미검증이다. 기존 작업 브랜치 codex/dev-ci-evidence-contract와 별도 작업자의 #77을 보존한다.
2. [#89 병합 후 실행](https://github.com/narupilot/narupilot/actions/runs/48968348701) 결과와 후속 자동화를 확인한다. [복구 실행](https://github.com/narupilot/narupilot/actions/runs/48968284207)은 탐색 뒤 dev-source가 이동해 게시를 차단했다. 최신 상태에서 복구가 수렴하는지 확인하고 기존 최신성·지문 검사를 유지한다.
3. ARM64 워크플로 키의 40자 Git 객체 ID와 64자 SHA-256 불일치는 #87에서 수정했다. 다음 실제 빌드의 저장과 복원은 미검증이다. 모델 캐시 적중만으로 제품 적격성을 판단하지 않는다.
4. [기존 실행](https://github.com/narupilot/narupilot/actions/runs/48913131109) 1,031초와 [조향각 실행](https://github.com/narupilot/narupilot/actions/runs/48966001488) 985초는 입력과 러너가 다르고 후자는 기록 생성 수정 전이다. 개선 폭으로 해석하지 않는다. 요청된 12개 시나리오와 PR 제출부터 배포까지의 비교, 5분 목표 검증이 남았다.
5. 임시 사본은 /private/tmp/naru-ci-dev-review, /private/tmp/naru-ci-opt, /private/tmp/naru-vehicle-polish에 있고 측정 자료는 /private/tmp/naru-ci-evidence에 있다. 임시 디렉터리는 사라질 수 있으므로 원격 기록을 기준으로 재확인한다. 기존 사용자 checkout의 수정분은 초기화하거나 덮어쓰지 않는다.
