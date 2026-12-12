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

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

정확한 대상 커밋과 브랜치가 finalized에 있을 때만 설치 대기로 표시합니다. merged에만 존재하는 미완성 업데이트를 다운로드 완료로 취급하지 않습니다. 설치 가능 상태를 먼저 표시합니다.

### 의존성

`runtime-channel-contract@1.0.1`.

### 안전 영향

기존 부팅 검증·일관성 플래그·업데이트 대상 제한·백업 동작을 유지합니다. 재부팅 요청은 시동이 꺼진 비주행·비활성 상태에만 허용합니다.

### 검증 결과

원격 원본 커밋과 변경 파일, diff 행 수 및 패치 SHA-256을 확인했습니다. 전체 패치 재생, Linux CI 및 실기기 검증은 아직 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/software-update-ui/1.0.0.patch)
- SHA-256: `ed0853484b790d77b856033f1bf2373bc7a4550783b0c48dc8caf49b1f75ae8b`
- 원본 커밋: `0b07b8a358fe49edc15ec4b825147ac41c4a04cf`
