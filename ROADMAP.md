# narupilot 개발 로드맵

[GitHub에서 편집하기](https://github.com/narupilot/narupilot/edit/main-source/ROADMAP.md) · [열린 PR](https://github.com/narupilot/narupilot/pulls) · [릴리스](https://github.com/narupilot/narupilot/releases)

할 일은 한 줄씩 추가하고 완료하면 체크한 뒤 관련 PR이나 검증 결과를 연결합니다. 이 목록의 체크는 stable 편입 승인이나 실기기 검증을 의미하지 않습니다. 시험 계획과 릴리스 판단은 [채널별 차량 검증 기준](docs/upstream-policy.md#채널별-차량-검증-기준)을 따릅니다.

## 제품 개발

- [x] [운전석 위치 1.0.3 · Dev 소스 #202](https://github.com/narupilot/narupilot/pull/202)와 [Linux 검증](https://github.com/narupilot/narupilot/actions/runs/50717143428). VIN이 확인된 차량의 손상 기록 수동 복구, 디렉터리 동기화와 매 프레임 변경 감지를 적용했습니다. 정차·비제어 및 차량 식별 조건은 유지합니다.
- [ ] 실기기에서 저장 도중 전원 차단과 재시작 후 기록 내구성 및 감시 루프 처리 시간을 확인합니다.

- [x] [차량별 운전석 위치 1.0.2 · Dev 소스 #199](https://github.com/narupilot/narupilot/pull/199)와 [Linux 검증](https://github.com/narupilot/narupilot/actions/runs/50713111414). VIN별 최초 판정과 정차·비제어 상태의 왼쪽/오른쪽 지정을 지원합니다. `IsRhdDetected`는 현재 차량에 적용된 방향만 반영합니다.
- [ ] 실기기에서 최초 좌우 판정, 재시동, 다른 차량 재연결과 수동 지정 후 감시 좌석을 확인합니다.

- [x] 2026-12-17 [Stable 승인 #168](https://github.com/narupilot/narupilot/pull/168)과 [게시 #170](https://github.com/narupilot/narupilot/pull/170). `vehicle-ui@1.4.1`과 `software-update-ui@1.0.3`을 [일반 릴리스](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-stable-e49441729019940f2d08a452cde7eba93a85c609)와 [설치용 main](https://github.com/narupilot/narupilot/commit/2ea2bff3d34e1598dcf458d82d1dd8067d08e577)에 반영했습니다. [Stable 검증](https://github.com/narupilot/narupilot/actions/runs/49987727352) 및 [Dev 목록 동기화 #169](https://github.com/narupilot/narupilot/pull/169) 완료. 실기기 검증 미수행.
  - MDPS 선택, Steering Delay, JetLink, Mirror는 Dev에 유지합니다. Stable에는 순정 지연 설정이 표시되지만 Dev의 지연 소비 경로 통합과 SunnyLink 추가 쓰기 검증은 포함되지 않습니다.

- [x] 2026-12-16 [Stable 승인 #146](https://github.com/narupilot/narupilot/pull/146) 및 [게시 #148](https://github.com/narupilot/narupilot/pull/148). `0001-branding@1.1.0`, `vehicle-ui@1.3.1`, `software-update-ui@1.0.2`를 [일반 릴리스](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-stable-a1a85a5588002f4f264bc52ef393242148cd92ff)와 [설치용 main](https://github.com/narupilot/narupilot/commit/6f877a41ad64113b9943c077253b92d64f411022)에 반영했습니다. MDPS 선택·JetLink·Mirror는 Dev에 유지했습니다. 실기기 검증은 수행하지 않았습니다.

- [x] [Gen5W 82357fb](https://github.com/narupilot/mirror/commit/82357fb2a6ee5198c0346a8efe0b0f9384a76987) ARMv7 preview.2의 [보호 서명](https://github.com/narupilot/mirror/actions/runs/49514588705), APK·Manager·USB 동일성 및 [API 19 x86 합성 영상 전환·복구](https://github.com/narupilot/mirror/actions/runs/49510291750/attempts/2) 확인
- [x] [Mirror 송신기 1.0.3 Dev 소스 병합](https://github.com/narupilot/narupilot/pull/124) 및 [Linux CI](https://github.com/narupilot/narupilot/actions/runs/49521002578) 통과. [공식 staging 역행 3건 조사](docs/operations.md#2026-12-15-staging-역행-검토)
- [x] [검토 결정 #127](https://github.com/narupilot/narupilot/pull/127)과 [게시 PR #128](https://github.com/narupilot/narupilot/pull/128) 병합. [Mirror 1.0.3 Dev 릴리스](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-dev-139722508770ea3b2982940abb919e57cc0c78c0)와 [설치 ref 86210562](https://github.com/narupilot/narupilot/commit/8621056248a8acf5f659ab0cdb5e196c861f5762) 트리 검증 완료. 실기기 시험은 미수행
- [ ] [Mirror 1.0.4](https://github.com/narupilot/narupilot/pull/131) Dev와 [Gen5W preview.3](https://github.com/narupilot/mirror/pull/3)에서 파일 선택기·시스템 키보드 없이 자동 탐색 → 4자리 PIN → 재생 및 등록 해제 검증
- [ ] 정차 실기기에서 동일 송신기 인증서 고정과 DHCP·재부팅 복구, 미러링 중지 및 기기별 cabin cam 동의 철회 직후 잔상 제거 확인
- [ ] 녹화·추론과 공존하는 피드별 용량, 주 20 FPS·보조 5 FPS·물리 지연 100ms 이하 목표 측정. 에뮬레이터 합성 영상은 실기기 근거에서 제외
- [ ] 순정 경고·후방 화면 우선권 및 운전 중 표시 허용 경로 확인 후 통제된 환경에서 시선 분산과 정지 영상 오인 검증. 설정과 페어링은 정차 시에만 수행
- [ ] [HMG-API 0.1.2 타일](https://github.com/narupilot/mirror/tree/82357fb2a6ee5198c0346a8efe0b0f9384a76987/launcher)의 작성자 서명과 대상 매핑을 검증한 뒤 Gen5W 순정 앱 목록·복귀·제거·후방 카메라 우선순위 확인
- [ ] Gen5W와 comma four의 [정차 인수 증빙](https://github.com/narupilot/mirror/blob/82357fb2a6ee5198c0346a8efe0b0f9384a76987/docs/webrtc-product-parked-acceptance.md) 확보 후 Mirror 공개 사전 릴리스 검토

- [x] [Vehicle·JetLink·Mirror 개발 통합 #109](https://github.com/narupilot/narupilot/pull/109) 및 [Linux·차량 회귀](https://github.com/narupilot/narupilot/actions/runs/49477661987). [설정 35개 대조](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/vehicle-ui.md#vehicle-설정의-상태-조건-대조)와 [536×240 화면 10종](https://github.com/narupilot/narupilot/actions/runs/49476206071) 확인
- [x] [Mirror 송출 계약과 뷰어 통합](https://github.com/narupilot/mirror/pull/1), [API 19 에뮬레이터 표시·재연결](https://github.com/narupilot/mirror/actions/runs/49476165371) 및 [ARM64 송출기](https://github.com/narupilot/mirror/actions/runs/49476038781) 확인
- [ ] JetLink·Chestnut 공통 GPU 표시와 실제 외부 추론 상태 대조. 정차 환경에서 ADB 복구, USB/iOS, SSH·SCP·SFTP, 단절과 로컬 복귀, 동시 연결 우선순위 및 처리 지연 측정
- [ ] [Mirror](https://github.com/narupilot/mirror) 실기기 인증·기기 관리 확인. 정차 환경에서 4피드 동시 송출, 주 영상 20 FPS·보조 각 5 FPS·종단 100 ms 이하, 순정 녹화·운전자 모니터링·JetLink 동시 부하 측정
- [x] [방향지시등 연동 초안 #77](https://github.com/narupilot/narupilot/pull/77)의 차량별 지원 조건과 남은 구현 범위 확인. 요청 상태 머신 1.0.1에서 잘못된 입력 취소 및 재무장 검증, [CI 통과](https://github.com/narupilot/narupilot/actions/runs/49486542497). 차선 변경·차량 송신에는 미연결
- [ ] 차량 제어 연구로 차종별 레버 우선권, 순정 램프 상태, 요청 종료 시 제어권 반환, SPAS 지원과 안전 허용 범위 확인. #77은 독립 검증 전까지 초안 유지
- [ ] [조향각 소스 선택](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/steering-angle-source.md)의 차종별 신호 검증과 실기기 시험 범위 결정

## 차량 인터페이스와 계기 속도

- [x] [opendbc Dev #4](https://github.com/narupilot/opendbc/pull/4)의 고정 커밋을 [본체 #182](https://github.com/narupilot/narupilot/pull/182)에 연결. 제조사별 수신 해석은 opendbc에서, 개인화와 표시 판단은 본체에서 처리
- [x] 고정 PT DBC 279개 플랫폼에서 이름과 주소가 일치하는 후보 151개 확인. CLU15 62개, Honda CAR_SPEED 39개, MQB Kombi_01 25개, 현대 CAN FD BYTE8 24개, Rivian Cluster 1개. 정의 존재만으로 표시를 허용하지 않음
- [x] [공개 CAN 재생과 초기 모델 비교](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/speed-source-selection.md). 8개 플랫폼 29개 장치 구간 중 24개 구간에서 계기 표본 15,833개 관측. 개인화 검증 완료 0건. Sonata, Civic Bosch 및 2022, CR-V 5G, R1 1세대, Golf Mk7에 기존 검증 조건을 적용
- [x] [opendbc 수신 계약 1.2.0](https://github.com/narupilot/opendbc/pull/9)과 [속도 소스 1.2.0](https://github.com/narupilot/narupilot/pull/186)에서 24개 현대·기아·제네시스 CAN FD 플랫폼을 조사하고, 공개 CAN을 확인한 17개에 계기판 선택을 추가했습니다. 기존 7개와 동일한 개인화 적용 조건을 사용합니다. [지원 목록 및 적용 기준](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/speed-source-selection.md#version-1-2-0)
- [x] [속도 소스 1.3.0](https://github.com/narupilot/narupilot/pull/189)에서 계기판 선택 저장과 실제 적용을 분리하고 Mici 주행 화면을 복원했습니다. 아이오닉 5 동일 표본의 정수 일치율은 557/588에서 578/588로 개선됐습니다. 필수 10구간 중 5구간만 검증돼 이 로그에서는 개인화 표시가 적용되지 않았습니다. [평가 범위와 한계](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/speed-source-selection.md#version-1-3-0)
- [x] [속도 소스 1.4.0](https://github.com/narupilot/narupilot/pull/192)에서 10 km/h 구간별 승인과 Mici 부분 적용 상태를 추가했습니다. 아이오닉 5 재생에서 20~60 km/h 네 구간이 승인됐으나 해당 시점에 속도가 범위 밖이어서 실제 표시 적용은 0초입니다. [구간별 근거와 경계 오차](https://github.com/narupilot/narupilot/blob/dev-source/docs/patches/speed-source-selection.md#version-1-4-0)
- [ ] 공개 로그가 없는 7개 플랫폼과 구형 Sorento의 버스·단위, Toyota 독립 원시 신호 조사. 실제 차량별 학습·재시동·단위 전환 및 계기판 영상 대조. 영상 대조는 제조사 공통의 추가 실측 과제입니다.
- [x] [HUD #150](https://github.com/narupilot/narupilot/pull/150)에서 SCC_CONTROL 수신 해석 분리 및 3,001개 프레임 대조. [방향지시등 #77](https://github.com/narupilot/narupilot/pull/77)에서 물리 입력 검증과 요청 상태 머신 결합. 양쪽 모두 오프라인 전용
- [ ] HUD 순정 미검출·횡좌표 및 제어 영향 검증, 차량별 물리 레버 매핑과 운전자 우선권 벤치 시험. 실차 송신 비활성 유지
- [x] [과거 Stable 검증 복구](https://github.com/narupilot/narupilot/pull/180) 및 [opendbc 의존성 자동 제안](https://github.com/narupilot/narupilot/pull/181). Stable 설치와 승인 목록 유지

## CI 및 배포 최적화 · 진행 중

- [x] [PR #90](https://github.com/narupilot/narupilot/pull/90) 검증 증거 회귀 테스트 병합. [후속 실행](https://github.com/narupilot/narupilot/actions/runs/49486901025)에서 동일 제품 재빌드·재게시 없음
- [x] [PR #89 병합 후 CI](https://github.com/narupilot/narupilot/actions/runs/48968348701) 성공 확인
- [x] 동일 트리에서 [검증 기록](https://github.com/narupilot/narupilot/actions/runs/48968442764)을 재사용하고 입력이 달라지면 전체 검증하는지 확인. [#109 병합 후 CI](https://github.com/narupilot/narupilot/actions/runs/49478991171)와 [게시 PR CI](https://github.com/narupilot/narupilot/actions/runs/49482550988)는 원본 검증을 재사용했습니다. [격리된 후보 검사](https://github.com/narupilot/narupilot/actions/runs/49500080678)에서도 #119 원본 증거의 트리·환경·명령·정책이 일치했습니다. 실제 후보 게시 경로는 기준선 보류 중 실행하지 않았습니다.
- [ ] [브랜치 이동으로 중단된 게시 복구](https://github.com/narupilot/narupilot/actions/runs/48968284207)가 중복 게시 없이 끝나는지 확인
- [x] [격리 AGNOS 빌드](https://github.com/narupilot/narupilot/actions/runs/49499320329)에서 캐시 저장 및 새 컨테이너 복원, 컴파일 객체 78개 전부 바이트 일치 검증
- [ ] 보호된 dev 채널의 별도 실행에서 새 ARM64 키의 원격 캐시 저장·복원과 전송 비용 검증

### 300초 목표와 임계 경로

시작은 제품 PR의 보호된 병합 시각, 종료는 해당 산출물과 설치 ref의 검증 완료 시각입니다. 2026-12-15 [#124](https://github.com/narupilot/narupilot/pull/124) 병합 10:40:12 UTC부터 [설치 ref 확인](https://github.com/narupilot/narupilot/actions/runs/49525483207/job/152479712797) 11:14:19 UTC까지 역행 검토 대기를 포함해 2,047초가 걸렸습니다. #127 병합부터는 543초이며 보호 PR 검사 대기는 94.5초였습니다. 재빌드 실행은 544초, 해당 실행의 러너 합계는 607초였습니다. 두 구간 모두 300초 목표를 초과했습니다. 아래 값은 격리 작업별 실측이며 합산한 배포 시간으로 해석하지 않습니다.

| 범위 | 이전 | 변경 후 |
| --- | --- | --- |
| 동일 트리 Linux 검사, 작업 시간 | [Cold 99·128초, Warm 115·131초](https://github.com/narupilot/narupilot/actions/runs/49502541906) | [81·77초](https://github.com/narupilot/narupilot/actions/runs/49505053088). 두 실행 모두 전체 정적 분석·패치 재생·운영 검사와 원본 증거 대조 성공 |
| ARM64 SCons, 별도 러너 간 캐시 전달 | [Cold 57.39·66.69초](https://github.com/narupilot/narupilot/actions/runs/49503007671) | Warm 2.26·2.39초, 각각 78개 적중. 최초 파일 조회 한 건 실패 후 [네 파일 모두 별도 다운로드 검증](https://github.com/narupilot/narupilot/actions/runs/49504836133) |
| 로컬 최초 게시, GitHub API 모의 실행 | 27.17·27.02초 | 20.81·22.37초. 반복 게시 10.87·11.54초에 설치 ref 변경 없음 |

Linux에서는 [캐시 전송만 제거한 경우](https://github.com/narupilot/narupilot/actions/runs/49503143294) 중앙값 119초, [서브모듈 과거 파일 다운로드도 제거한 경우](https://github.com/narupilot/narupilot/actions/runs/49503992023) 84초였습니다. [시스템 패키지 설치가 끝날 때까지 LFS를 기다리게 한 경우](https://github.com/narupilot/narupilot/actions/runs/49504245372) 104초로 늘었습니다. 최종 경로는 고정 서브모듈 준비 직후 LFS를 시작해 79초였습니다. 두 번 모두 Python 의존성 설치가 끝났을 때 LFS 대기는 없었습니다. 정적 분석에서 전체 가상환경을 검사하므로 가상환경 구성은 유지합니다.

[ARM64 서브모듈 필터 시험](https://github.com/narupilot/narupilot/actions/runs/49504647527)은 전체 이력을 유지하면서 서브모듈을 6초와 5초에 준비했습니다. 작업 시간은 Cold 191초, Warm 140초였습니다. [최종 AGNOS 병렬화 시험](https://github.com/narupilot/narupilot/actions/runs/49505672925)은 과거 승인 모델을 고정한 격리 실행입니다. 운영 기준선 수용이나 실제 배포를 의미하지 않습니다.

기존 실배포에서 [보호 PR 검사](https://github.com/narupilot/narupilot/actions/runs/49482550988)는 135초였습니다. 현재 게시자는 PR 생성 전 동일 스냅샷의 반복 재생을 없애고, 보호된 병합 후 Release 업로드와 로컬 설치 트리 준비를 병행합니다. 실제 변경 후 PR 대기와 원격 게시 시간은 다음 적격 제품 배포에서 확인해야 합니다.

### 성능 측정

[개발 CI #116](https://github.com/narupilot/narupilot/pull/116)과 [채널 검증 #117](https://github.com/narupilot/narupilot/pull/117)은 일반 병합됐습니다. 증거의 재사용 한계와 캐시 실패 대응은 [운영 절차](docs/operations.md#ci-준비캐시-운영)를 따릅니다.

[기준 실행](https://github.com/narupilot/narupilot/actions/runs/49480200562)에서 Linux 509초와 ARM64 367초가 병렬로 실행됐습니다. 마지막 게시 작업은 230초였습니다. [#109](https://github.com/narupilot/narupilot/pull/109) 병합부터 dev ref 검증까지 첫 빌드 실패와 운영 수정 대기를 포함해 28분 9초가 걸렸습니다.

2026-12-15 추가 측정입니다. 독립 실행 결과를 합산해 배포 시간으로 환산하지 않습니다.

| 범위 | 비교 | 결과 |
| --- | --- | --- |
| [#119 전체 PR 검사](https://github.com/narupilot/narupilot/actions/runs/49498167017) → [병합 후 검사](https://github.com/narupilot/narupilot/actions/runs/49499337500) | 실행 324 → 219초, 러너 321 → 215초 | 같은 트리의 원본 성공 증거 검증 3초. 복원 91초와 설치 73초가 병합 후 가장 오래 걸렸습니다. |
| [ARM64 SCons](https://github.com/narupilot/narupilot/actions/runs/49499320329) | 63.00 → 2.32초 | 같은 러너에서 컨테이너를 교체하고 캐시만 전달했습니다. 저장 1.22초, 복원 0.61초이며 원격 전송은 제외했습니다. |
| [압축·전송](https://github.com/narupilot/narupilot/actions/runs/49498618880) | 압축 8.88–8.91 → 1.68–2.52초, 검증 추출 5.91–6.17 → 2.94–3.05초 | 4,578개 항목 일치. 220.70 → 227.16 MB. 업로드 4 → 3초, 다운로드 6 → 10초로 각 1회 측정했습니다. |

표는 2026-12-15 GitHub 호스팅 러너에서 같은 커밋으로 한 쌍씩 실행한 작업 시간입니다. 캐시 사용 열은 복원을 시도한 경우입니다. 각 작업의 대기 시간과 실제 게시 시간은 포함하지 않습니다.

| 측정 대상 | 캐시 미사용(초) | 캐시 사용(초) |
| --- | ---: | ---: |
| [Linux 전체 검사 b5218014](https://github.com/narupilot/narupilot/actions/runs/49491232872) | 402 | 316 |
| [UI·Python #101](https://github.com/narupilot/narupilot/actions/runs/49493551325) | 903 | 327 |
| [UI·네이티브 혼합 #109](https://github.com/narupilot/narupilot/actions/runs/49493551325) | 517 | 379 |
| [JetLink 모델 소비 코드 #94](https://github.com/narupilot/narupilot/actions/runs/49493551325) | 667 | 434 |
| [ARM64 기존 dev 후보, LFS 캐시 우선](https://github.com/narupilot/narupilot/actions/runs/49492097962) | 159 | 206 |
| [ARM64 같은 후보, 원본 LFS 우선](https://github.com/narupilot/narupilot/actions/runs/49493160058) | 190 | 198 |

Linux b5218014에서 모델 대상은 15초에서 1초, 일반 빌드는 159초에서 4초로 줄었습니다. 이전 세 제품 입력은 당시 승인 기준선 및 문서 참조로 전체 Linux 검사를 실행했습니다. 세 실행 모두 캐시 4종을 복원했고 복원 작업의 합계는 #101 39초, #109 60초, #94 138초였습니다. #101에서는 화면 캡처 의존성 설치만 206초와 5초가 걸려 전체 차이를 캐시 효과로 볼 수 없습니다.

ARM64에서 캐시 사용 시 서브모듈·캐시·LFS 준비는 51초에서 40초로 줄었습니다. 재측정에서 AGNOS만 적중했습니다. SCons는 새 워크플로 키와 일치하는 항목이 없었으며 uv는 빈 캐시를 거부했습니다. 두 ARM64 측정에는 최종 패키징·게시가 포함되지 않습니다.

- [x] [문서 전용 실행](https://github.com/narupilot/narupilot/actions/runs/49085606435)에서 제품 빌드와 캐시 복원 없이 문서·운영 검사 성공
- [x] 기존 제품 입력별 Linux 검사 및 ARM64 격리 빌드 비교
- [x] 캐시 부재·손상, 채널별 실패 격리, 최신 검사 실패 후 이전 성공 재사용 금지와 게시 복구 회귀 시험
- [ ] 새 기준선과 연속 제품 병합에서 최신 후보가 게시되는지 실제 배포로 확인
- [x] 보호된 제품 PR 병합부터 설치 ref 검증까지 [실행 시간과 러너 사용량](https://github.com/narupilot/narupilot/actions/runs/49525483207) 측정. 5분 목표 미달

2026-12-15 [첫 관측](https://github.com/narupilot/narupilot/actions/runs/49494166313), [두 번째 관측](https://github.com/narupilot/narupilot/actions/runs/49499954252), [세 번째 관측](https://github.com/narupilot/narupilot/actions/runs/49521325177)은 모두 승인 원본 `3c60e59e`에 속합니다. [게시 순서와 차량 영향](docs/operations.md#2026-12-15-staging-역행-검토) 및 [원장 절차](docs/operations.md#기준선-ledger와-안전-hold)를 참조합니다. #124는 역행 보류 중 이미 300초를 초과했습니다. 이후 복구 실행 경과 시간은 제품 병합부터의 지표와 구분합니다.

## 패치 관리

기능 구현은 제품 패치에서 관리하고 자동화·문서·검증 도구는 operational-files.txt로 분리합니다. 초기 이관용 운영 패치 6개는 기존 재생 계보를 보존합니다. 통합 전 Vehicle·조향각 보조 패치는 카탈로그 이력으로 남기고 dev에서 중복 선택하지 않습니다.

## 완료

- [x] 기존 승인 패치로 [Stable 재게시 #114](https://github.com/narupilot/narupilot/pull/114) 후 [양 채널 게시 복구](https://github.com/narupilot/narupilot/actions/runs/49487331553) 성공. 두 설치 브랜치 모두 복구 실행에서 변경되지 않았습니다.

- [x] [Dev 자동 빌드](https://github.com/narupilot/narupilot/actions/runs/49480200562)와 [보호된 후보 병합 #112](https://github.com/narupilot/narupilot/pull/112) 후 [사전 릴리스 482792389](https://github.com/narupilot/narupilot/releases/tag/v2026.003.000-dev-8e3a945f65135071d4fa8719030c396dd9182c1d) 게시. 첨부 파일 세 개의 SHA-256과 [설치용 dev 트리](https://github.com/narupilot/narupilot/tree/002abd4b455f4f10d78ffb7e3b5b82039c496682)를 공개 아카이브와 대조했습니다. 기기 검증 상태는 `not_performed`입니다.

- [x] [기능별 패치 통합 #80](https://github.com/narupilot/narupilot/pull/80)
- [x] [차량 메뉴 정리 #82](https://github.com/narupilot/narupilot/pull/82)
- [x] [조향각 소스 분리 #86](https://github.com/narupilot/narupilot/pull/86)와 [dev 사전 릴리스 게시 #88](https://github.com/narupilot/narupilot/pull/88)
- [x] [Linux 모델 캐시 분리 #84](https://github.com/narupilot/narupilot/pull/84)와 [LFS·uv 병렬 복원 #89](https://github.com/narupilot/narupilot/pull/89)
