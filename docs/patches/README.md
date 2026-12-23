# 패치별 상세 명세

버전별 시험·활성화 기록은 해당 버전의 상태입니다. 현재 릴리스 조건은 `docs/upstream-policy.md`의 ‘채널별 차량 검증 기준’을 따릅니다.

아래 문서는 패치의 목적과 변경 이력을 설명합니다. 패치 ID와 각 버전은 `narupilot/patches/catalog.json`에, 채널별 적용 버전과 순서는 `dev.series`·`stable.series`에 고정합니다. README 목록은 이 기준 정보를 자동 검증해 제공합니다.

카탈로그의 `approval.status`는 안정 승인 상태입니다. 그 값이나 `stable.series` 선택만으로 공개 릴리스 게시를 뜻하지 않습니다. 실제 게시 여부와 산출물은 [GitHub Releases](https://github.com/narupilot/narupilot/releases)에서 확인합니다.

## 제품 패치

- [hyundai-cruise-engagement — 현대·기아·제네시스 크루즈 시작 속도](hyundai-cruise-engagement.md)

- [driver-side — 차량별 운전석 위치](driver-side.md)

- [maneuver-linked-turn-signals — 메뉴버 연동 방향지시등 요청 상태 머신](maneuver-linked-turn-signals.md)
- [hyundai-lead-display — 현대·기아 선행차 표시](hyundai-lead-display.md)
- [opendbc-integration — 차량 인터페이스 연동](opendbc-integration.md)
- [speed-source-selection — 속도 소스 선택](speed-source-selection.md)
- [steering-delay — 조향 지연 선택](steering-delay.md)
- [mirror — 인증된 로컬 영상 송출](mirror.md)
- [jetlink — 외부 주행 모델 연동](jetlink.md)
- [0001-branding — narupilot UI 워드마크](0001-branding.md)
- [runtime-channel-contract — 명시적 런타임 채널 및 업데이트 대상](runtime-channel-contract.md)
- [vehicle-ui — Vehicle 설정 메뉴](vehicle-ui.md)
- [steering-angle-source — 조향각 소스 선택 설정](steering-angle-source.md)
- [steering-angle-sunnylink — SunnyLink 조향각 소스 설정](steering-angle-sunnylink.md)
- [vehicle-settings-completion — Mici Vehicle 설정 보완](vehicle-settings-completion.md)
- [software-update-ui — 업데이트 적용 상태](software-update-ui.md)
- [steering-angle-engagement — 횡방향 제어 세션별 조향각 선택](steering-angle-engagement.md)

## 내부 인프라·운영 정책 패치

- [repo-initial-policy — 저장소 초기 정책 문서](repo-initial-policy.md)
- [baseline-validation — 기준선 검증 정책](baseline-validation.md)
- [actions-safety-audit — Actions 권한 및 안전 점검](actions-safety-audit.md)
- [branch-remote-scope — 브랜치·원격 쓰기 경계](branch-remote-scope.md)
- [patch-based-integration — 패치 기반 업스트림 통합](patch-based-integration.md)
- [staging-independent-channels — staging 기반 독립 채널](staging-independent-channels.md)
- [operations-status — 운영 상태 명세](operations-status.md)

목록·버전·링크 검증: `.venv/bin/python scripts/narupilot/patch_docs.py validate`.
