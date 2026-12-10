<!-- patch-doc
id: operations-status
category: operations
name: 운영 상태 명세
summary: 문서상 자동화 상태를 검증된 구현 및 실행 근거와 일치시킵니다.
-->

# operations-status — 운영 상태 명세

## 개발 목적

오래되거나 과장된 상태 설명을 정정하여 운영 문서가 검증된 구현 상태를 나타내도록 합니다.

## 작동 원리

기존 README와 upstream policy의 상태 문구를 실제 workflow·검증 근거와 비교해 조정하는 문서 seed입니다.

## 변경 범위

`README.md`와 `docs/upstream-policy.md`의 운영 상태 설명만 변경합니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

초기 자동화 상태 표기를 실제 검증 범위에 맞춰 정리했습니다. stable 승인은 배포 완료와 다르며, 문서 패치만으로 외부 배포를 실행하지 않습니다.

### 의존성

`staging-independent-channels@1.1.0`.

### 안전 영향

문서 변경뿐입니다. 안전 게이트와 기기 배포 차단 상태를 바꾸지 않습니다.

### 검증 결과

패치가 catalog hash·series와 일치하는지 검사하고, 채널 후보의 운영 파일 소유권으로 문서가 보존됩니다. 현재 stable 후보 stack 검증은 [Actions 실행 #48465822808](https://github.com/narupilot/narupilot/actions/runs/48465822808)에서 통과했습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/operations-status/1.0.0.patch)
- SHA-256: `8fe3edda31070194e2291f2bda41de67be955604631f534943222af3eb792b64`
- 원본 커밋: `d1e1aefe52f57b0a9b539b65d15eed0aa3d02a99`
