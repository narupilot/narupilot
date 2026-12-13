# narupilot 개발 로드맵

[GitHub에서 편집하기](https://github.com/narupilot/narupilot/edit/main-source/ROADMAP.md) · [열린 PR](https://github.com/narupilot/narupilot/pulls) · [릴리스](https://github.com/narupilot/narupilot/releases)

할 일은 한 줄씩 추가하고 완료하면 체크한 뒤 관련 PR이나 검증 결과를 연결합니다. 이 목록의 체크는 stable 편입 승인이나 실기기 검증을 의미하지 않습니다.

## 제품 개발

- [ ] [방향지시등 연동 초안 #77](https://github.com/narupilot/narupilot/pull/77)의 차량별 지원 조건과 남은 구현 범위 확인
- [ ] [조향각 소스 선택](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-source.md)의 차종별 신호 검증과 실기기 시험 범위 결정

## CI 및 배포 최적화 · 보류

- [ ] [PR #90](https://github.com/narupilot/narupilot/pull/90)의 병합 상태와 필수 검사 확인
- [ ] [PR #89 병합 후 CI](https://github.com/narupilot/narupilot/actions/runs/48968348701)와 후속 자동화 결과 확인
- [ ] 동일 트리에서 [검증 기록](https://github.com/narupilot/narupilot/actions/runs/48968442764)을 재사용하고 입력이 달라지면 전체 검증하는지 확인
- [ ] [브랜치 이동으로 중단된 게시 복구](https://github.com/narupilot/narupilot/actions/runs/48968284207)가 중복 게시 없이 끝나는지 확인
- [ ] [ARM64 캐시 키 수정](https://github.com/narupilot/narupilot/pull/87) 이후 실제 빌드에서 저장과 복원 검증

### 성능 측정

- [ ] 동일 입력, 문서, UI·Python, 네이티브 코드, 모델 변경별 빌드 범위 비교
- [ ] 신규 기준선, 연속 병합, 빌드 중 브랜치 이동 시 최신 후보만 게시되는지 검증
- [ ] 캐시 부재·손상, 채널별 독립 빌드, 게시 중 실패와 복구 시험
- [ ] PR 제출부터 설치용 배포까지 대기·컴파일·전송 시간과 러너 사용량 비교
- [ ] 필수 검사를 유지하면서 병합 후 배포까지 5분 목표 달성 여부 측정

## 완료

- [x] [기능별 패치 통합 #80](https://github.com/narupilot/narupilot/pull/80)
- [x] [차량 메뉴 정리 #82](https://github.com/narupilot/narupilot/pull/82)
- [x] [조향각 소스 분리 #86](https://github.com/narupilot/narupilot/pull/86)와 [dev 사전 릴리스 게시 #88](https://github.com/narupilot/narupilot/pull/88)
- [x] [Linux 모델 캐시 분리 #84](https://github.com/narupilot/narupilot/pull/84)와 [LFS·uv 병렬 복원 #89](https://github.com/narupilot/narupilot/pull/89)
