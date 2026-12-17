<!-- patch-doc
id: software-update-ui
category: product
name: 업데이트 적용 상태
summary: 다운로드 완료와 설치 완료를 구별하고 설치 대기 시 기본 버튼에서 재부팅을 요청합니다.
-->

# software-update-ui — 업데이트 적용 상태

## 개발 목적

설치 대기 상태를 최신 설치 상태로 표시하는 문제를 해결합니다.

## 작동 원리

실행 중인 커밋, 원격 대상, 일관성 확인을 완료한 finalized 커밋을 비교하여 다운로드와 설치 가능 플래그를 분리합니다. Mici 소프트웨어 화면의 기본 버튼은 설치 준비가 끝났으면 Install now를 표시하고 재부팅을 요청합니다.

## 변경 범위

업데이트 관리자, Mici Software 화면 및 상태 회귀 테스트.

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

확인 중에만 갱신 아이콘이 회전합니다. 다운로드에는 아래쪽 화살표, 설치에는 재부팅 아이콘을 사용합니다. 상태별 아이콘을 적용하고 회귀 시험의 모의 파라미터에 문자열·불리언·정수 타입을 명시했습니다. 1.0.1은 정적 분석에서 실패해 배포 대상으로 선택하지 않았습니다.

### 의존성

`runtime-channel-contract@1.0.1`.

### 안전 영향

버튼 표시 외 업데이트 처리와 설치 제한은 유지합니다. 1.0.1과 실행 코드는 동일합니다.

### 검증 결과

단위 시험 5개, 기존 업데이트 플래그 시험, Ruff 및 테스트 파일의 ty 검사를 통과했습니다. [Linux Mici 렌더링](https://github.com/narupilot/narupilot/actions/runs/49204109054)에서 536×240 화면 13장을 확인했습니다. 확인 중에만 회전하며 다운로드 중 두 프레임은 동일합니다. 실기기 설치나 재부팅은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/software-update-ui/1.0.2.patch)
- SHA-256: `8280b2b49e526becb804b1c66cfc4512ad86febbefd7f4ccbbd5857ad6bb5f2c`
- 원본 커밋: `73704daa5c4e8f8445200cab914ded2dcd1bedae`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

Software에 고급 설정 DisableUpdates를 복원합니다. 오프로드 및 비제어 상태를 확인창을 열 때와 저장 직전에 재확인하고 변경 시 재부팅합니다. 설치·다운로드 동작은 유지합니다.

### 의존성

`runtime-channel-contract@1.0.1`

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/software-update-ui/1.0.3.patch)
- SHA-256: `7f0bfa2107f603c41b0540e798a20f62a03470432f0077210a52f0278c213211`
- 원본 커밋: `5a914410f0eaaecd61df8e2c04ad4b6c568a96b8`
