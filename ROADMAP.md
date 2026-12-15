# narupilot 개발 로드맵

[GitHub에서 편집하기](https://github.com/narupilot/narupilot/edit/main-source/ROADMAP.md) · [열린 PR](https://github.com/narupilot/narupilot/pulls) · [릴리스](https://github.com/narupilot/narupilot/releases)

할 일은 한 줄씩 추가하고 완료하면 체크한 뒤 관련 PR이나 검증 결과를 연결합니다. 이 목록의 체크는 stable 편입 승인이나 실기기 검증을 의미하지 않습니다.

## 제품 개발

- [x] Gen5W ARMv7 수신기 0.2.0-preview.2의 [보호된 정차 시험 서명](https://github.com/narupilot/mirror/actions/runs/49485371285) 및 APK·Manager·USB 패키지 대조
- [ ] Gen5W와 comma four의 [정차 인수 증빙](https://github.com/narupilot/mirror/blob/f7494baaec51545e38187ccac63a64d18bc34d85/docs/webrtc-product-parked-acceptance.md) 확보 후 Mirror 공개 사전 릴리스 검토

- [x] [Vehicle·JetLink·Mirror 개발 통합 #109](https://github.com/narupilot/narupilot/pull/109) 및 [Linux·차량 회귀](https://github.com/narupilot/narupilot/actions/runs/49477661987). [설정 35개 대조](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/vehicle-ui.md#vehicle-설정의-상태-조건-대조)와 [536×240 화면 10종](https://github.com/narupilot/narupilot/actions/runs/49476206071) 확인
- [x] [Mirror 송출 계약과 뷰어 통합](https://github.com/narupilot/mirror/pull/1), [API 19 에뮬레이터 표시·재연결](https://github.com/narupilot/mirror/actions/runs/49476165371) 및 [ARM64 송출기](https://github.com/narupilot/mirror/actions/runs/49476038781) 확인
- [ ] JetLink·Chestnut 공통 GPU 표시와 실제 외부 추론 상태 대조. 정차 환경에서 ADB 복구, USB/iOS, SSH·SCP·SFTP, 단절과 로컬 복귀, 동시 연결 우선순위 및 처리 지연 측정
- [ ] [Mirror](https://github.com/narupilot/mirror) 실기기 인증·기기 관리 확인. 정차 환경에서 4피드 동시 송출, 주 영상 20 FPS·보조 각 5 FPS·종단 100 ms 이하, 순정 녹화·운전자 모니터링·JetLink 동시 부하 측정
- [x] [방향지시등 연동 초안 #77](https://github.com/narupilot/narupilot/pull/77)의 차량별 지원 조건과 남은 구현 범위 확인. 요청 상태 머신 1.0.1에서 잘못된 입력 취소 및 재무장 검증, [CI 통과](https://github.com/narupilot/narupilot/actions/runs/49486542497). 차선 변경·차량 송신에는 미연결
- [ ] 차량 제어 연구로 차종별 레버 우선권, 순정 램프 상태, 요청 종료 시 제어권 반환, SPAS 지원과 안전 허용 범위 확인. #77은 독립 검증 전까지 초안 유지
- [ ] [조향각 소스 선택](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-source.md)의 차종별 신호 검증과 실기기 시험 범위 결정

## CI 및 배포 최적화 · 진행 중

- [x] [PR #90](https://github.com/narupilot/narupilot/pull/90) 검증 증거 회귀 테스트 병합. [후속 실행](https://github.com/narupilot/narupilot/actions/runs/49486901025)에서 동일 제품 재빌드·재게시 없음
- [x] [PR #89 병합 후 CI](https://github.com/narupilot/narupilot/actions/runs/48968348701) 성공 확인
- [x] 동일 트리에서 [검증 기록](https://github.com/narupilot/narupilot/actions/runs/48968442764)을 재사용하고 입력이 달라지면 전체 검증하는지 확인. [#109 병합 후 CI](https://github.com/narupilot/narupilot/actions/runs/49478991171)와 [게시 PR CI](https://github.com/narupilot/narupilot/actions/runs/49482550988)는 원본 검증을 재사용했습니다. 후보 Linux 경로의 신규 계약은 별도 검증 대상입니다.
- [ ] [브랜치 이동으로 중단된 게시 복구](https://github.com/narupilot/narupilot/actions/runs/48968284207)가 중복 게시 없이 끝나는지 확인
- [ ] [ARM64 캐시 키 수정](https://github.com/narupilot/narupilot/pull/87) 이후 실제 빌드에서 저장과 복원 검증

### 성능 측정

[기준 실행](https://github.com/narupilot/narupilot/actions/runs/49480200562)에서 Linux 509초와 ARM64 367초가 병렬 실행됐고 게시 PR 검사·병합을 포함한 최종 게시 작업은 230초였습니다. [#109](https://github.com/narupilot/narupilot/pull/109) 병합부터 dev ref 검증까지는 첫 빌드 실패와 운영 수정 대기를 포함해 28분 9초가 걸렸습니다. [동일 커밋 캐시 대조 실행](https://github.com/narupilot/narupilot/actions/runs/49491232872)은 설치용 게시를 수행하지 않습니다. 같은 `b5218014`의 전체 Linux 검사에서 캐시 미사용 402초, 캐시 사용 316초가 걸렸습니다. 모델 대상은 15초와 1초, 일반 빌드는 159초와 4초였습니다. [ARM64 대조 실행](https://github.com/narupilot/narupilot/actions/runs/49492097962)은 기존 dev 후보를 사용했습니다. ARM64 캐시 미사용은 159초, LFS·AGNOS 적중은 206초였습니다. LFS 직접 확보와 복구 분리, uv 임시 디렉터리 권한 정정 후 [같은 후보를 다시 측정](https://github.com/narupilot/narupilot/actions/runs/49493160058)한 결과는 190초와 198초입니다. 캐시 사용 시 서브모듈·캐시·LFS 준비가 51초에서 40초로 줄었습니다. AGNOS만 적중했고 SCons는 새 워크플로 키에 맞는 항목이 없었으며 uv는 빈 캐시를 거부했습니다. 이 측정에는 최종 게시 PR과 배포가 포함되지 않습니다. [이전 제품 입력별 비교](https://github.com/narupilot/narupilot/actions/runs/49493551325)는 당시 승인 기준선과 당시 문서 참조를 사용합니다.

- [x] [개발 CI](https://github.com/narupilot/narupilot/pull/116)와 [운영 절차](docs/operations.md)에서 검증 증거와 캐시의 적용 범위 구분

- [ ] 동일 입력, 문서, UI·Python, 네이티브 코드, 모델 변경별 빌드 범위 비교
- [ ] 신규 기준선, 연속 병합, 빌드 중 브랜치 이동 시 최신 후보만 게시되는지 검증
- [ ] 캐시 부재·손상, 채널별 독립 빌드, 게시 중 실패와 복구 시험
- [ ] PR 제출부터 설치용 배포까지 대기·컴파일·전송 시간과 러너 사용량 비교
- [ ] 필수 검사를 유지하면서 병합 후 배포까지 5분 목표 달성 여부 측정

## 패치 관리

기능 구현은 제품 패치에서 관리하고 자동화·문서·검증 도구는 operational-files.txt로 분리합니다. 초기 이관용 운영 패치 6개는 기존 재생 계보를 보존합니다. 통합 전 Vehicle·조향각 보조 패치는 카탈로그 이력으로 남기고 dev에서 중복 선택하지 않습니다.

## 완료

- [x] 기존 승인 패치로 [Stable 재게시 #114](https://github.com/narupilot/narupilot/pull/114) 후 [양 채널 게시 복구](https://github.com/narupilot/narupilot/actions/runs/49487331553) 성공. 두 설치 브랜치 모두 복구 실행에서 변경되지 않았습니다.

- [x] [Dev 자동 빌드](https://github.com/narupilot/narupilot/actions/runs/49480200562)와 [보호된 후보 병합 #112](https://github.com/narupilot/narupilot/pull/112) 후 [사전 릴리스 482792389](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-dev-8e3a945f65135071d4fa8719030c396dd9182c1d) 게시. 첨부 파일 세 개의 SHA-256과 [설치용 dev 트리](https://github.com/narupilot/narupilot/tree/002abd4b455f4f10d78ffb7e3b5b82039c496682)를 공개 아카이브와 대조했습니다. 기기 검증 상태는 `not_performed`입니다.

- [x] [기능별 패치 통합 #80](https://github.com/narupilot/narupilot/pull/80)
- [x] [차량 메뉴 정리 #82](https://github.com/narupilot/narupilot/pull/82)
- [x] [조향각 소스 분리 #86](https://github.com/narupilot/narupilot/pull/86)와 [dev 사전 릴리스 게시 #88](https://github.com/narupilot/narupilot/pull/88)
- [x] [Linux 모델 캐시 분리 #84](https://github.com/narupilot/narupilot/pull/84)와 [LFS·uv 병렬 복원 #89](https://github.com/narupilot/narupilot/pull/89)
