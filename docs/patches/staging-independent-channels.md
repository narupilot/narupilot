<!-- patch-doc
id: staging-independent-channels
category: operations
name: staging 기반 독립 채널
summary: 공식 staging 기준으로 dev와 stable을 독립 검증·게시하는 정책을 정의합니다.
-->

# staging-independent-channels — staging 기반 독립 채널

## 개발 목적

공식 sunnypilot staging 배포에 연결된 기준선만 수용하고, dev와 stable의 후보·검증·게시를 독립적으로 운영합니다.

## 작동 원리

staging 배포 메타데이터의 master source SHA를 확인하고 ledger에 출처를 연결합니다. 공통 기준선 검증 뒤 각 채널의 patch series를 따로 재생·검증하며 실패는 해당 채널에서 차단합니다.

## 변경 범위

`AGENTS.md`, `README.md`, `docs/upstream-policy.md`의 staging 및 채널 정책 seed입니다. 실제 자동화 코드는 이후 별도 운영 파일에서 관리합니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

staging 수용과 dev/stable 채널별 독립 검증·게시 방향을 최초 문서화했습니다.

### 의존성

`patch-based-integration@1.0.0`.

### 안전 영향

문서 변경만 포함합니다. staging 역행·안전 hold는 차단되며, 두 채널 사이에 개발 패치를 전파하지 않습니다.

### 검증 결과

v1.0.0은 v1.1.0으로 대체되어 현재 채널 series에서 선택되지 않습니다. 등록 해시와 patch 형식은 도구에서 검증하며, 이전 버전의 개별 CI 실행 출처는 catalog에 기록되어 있지 않습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/staging-independent-channels/1.0.0.patch)
- SHA-256: `570a88aece3dcddf0013332d5467102781cc97ec1a52d69153baa69797bcfffe`
- 원본 커밋: `1a9966bdd3cf0ccf4fe383a4c0d1e6fac99caed0`

<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

초기 자동화 상태를 정정해 최신 staging 기반 운영 계약과 설명을 명시했습니다.

### 의존성

`patch-based-integration@1.0.0`.

### 안전 영향

문서만 변경하며 안전 정책을 완화하지 않습니다. 당시 staging 역행 hold와 실기기 적격성 차단은 변경하지 않았습니다. 현재 게시 기준은 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)을 따릅니다.

### 검증 결과

catalog 승인 기록은 문서 정책 변경으로 제한됨을 적고 있습니다. 선택된 stable stack의 patch replay 및 Linux·ARM64/AGNOS 검증은 [Actions 실행 #48465822808](https://github.com/narupilot/narupilot/actions/runs/48465822808)에서 통과했습니다.

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/staging-independent-channels/1.1.0.patch)
- SHA-256: `eb87c0ba356569086f325cea6ade0cc40843b871154290b5ca909e62cdcdab0a`
- 원본 커밋: `408297f517`
