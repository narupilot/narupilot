# 패치별 상세 명세

버전별 시험·활성화 기록은 해당 버전의 상태입니다. 현재 릴리스 조건은 `docs/upstream-policy.md`의 ‘채널별 차량 검증 기준’을 따릅니다.

아래 문서는 패치의 목적과 변경 이력을 설명합니다. 패치 ID와 각 버전은 `narupilot/patches/catalog.json`에, 채널별 적용 버전과 순서는 `dev.series`·`stable.series`에 고정합니다. README 목록은 이 기준 정보를 자동 검증해 제공합니다.

카탈로그의 `approval.status`는 안정 승인 상태입니다. 그 값이나 `stable.series` 선택만으로 공개 릴리스 게시를 뜻하지 않습니다. 실제 게시 여부와 산출물은 [GitHub Releases](https://github.com/narupilot/narupilot/releases)에서 확인합니다.

## 제품 패치

기능을 찾을 때는 아래 분류를 사용합니다. 적용 순서는 각 채널의 시리즈, 현재 선택과 과거 이력의 구분은 저장소 첫 화면의 자동 생성 표를 확인합니다. 이 색인에는 이 브랜치 카탈로그의 명세만 싣습니다.

개발 전용 기능은 [Dev 명세 색인](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/README.md)에서 확인합니다.

### 화면과 소프트웨어 업데이트

- [0001-branding — narupilot UI 워드마크](0001-branding.md)
- [vehicle-ui — Vehicle 설정 메뉴](vehicle-ui.md)
- [software-update-ui — 업데이트 적용 상태](software-update-ui.md)

### 제품 공통 기반

- [runtime-channel-contract — 명시적 런타임 채널 및 업데이트 대상](runtime-channel-contract.md)

## 내부 인프라·운영 정책 패치

초기 이관 때 고정한 문서의 이력입니다. 현재 운영 절차는 `docs/operations.md`에서 확인합니다.

- [repo-initial-policy — 저장소 초기 정책 문서](repo-initial-policy.md)
- [baseline-validation — 기준선 검증 정책](baseline-validation.md)
- [actions-safety-audit — Actions 권한 및 안전 점검](actions-safety-audit.md)
- [branch-remote-scope — 브랜치·원격 쓰기 경계](branch-remote-scope.md)
- [patch-based-integration — 패치 기반 업스트림 통합](patch-based-integration.md)
- [staging-independent-channels — staging 기반 독립 채널](staging-independent-channels.md)
- [operations-status — 운영 상태 명세](operations-status.md)

두 채널의 실제 참조를 지정하는 목록 생성·검증 명령은 `docs/patch-development.md`의 ‘패치 상세 명세와 README 목록’을 따릅니다.
