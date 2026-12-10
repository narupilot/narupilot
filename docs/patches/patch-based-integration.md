<!-- patch-doc
id: patch-based-integration
category: operations
name: 패치 기반 업스트림 통합
summary: 자체 변경을 불변 patch series로 재생하고 upstream 소스와 분리합니다.
-->

# patch-based-integration — 패치 기반 업스트림 통합

## 개발 목적

자체 변경을 upstream 파일 직접 편집 대신 버전 고정 패치로 재현하고 검토할 수 있도록 초기 통합 정책을 마련합니다.

## 작동 원리

catalog에 patch 파일과 SHA-256을 기록하고 각 채널의 series 순서대로 재생한 제품 트리를 검증합니다. 패치 갱신은 기존 버전 덮어쓰기가 아니라 새 불변 버전으로 수행합니다.

## 변경 범위

`AGENTS.md`, `README.md`, `docs/upstream-policy.md`의 통합 정책 seed 문서만 포함한 legacy 운영 패치입니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

자체 패치 기반 통합, 버전 고정, upstream 변경 처리 원칙을 문서화했습니다.

### 의존성

`branch-remote-scope@1.0.0`.

### 안전 영향

문서 변경만 포함하며 제품 제어 동작을 바꾸지 않습니다. patch 충돌은 실패 폐쇄로 처리합니다.

### 검증 결과

patch-stack는 series, hash, dependency 및 재생 결과를 검사합니다. 안정 채널에서 선택된 stack은 [Actions 실행 #48465822808](https://github.com/narupilot/narupilot/actions/runs/48465822808)에서 replay와 필수 빌드를 통과했습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/patch-based-integration/1.0.0.patch)
- SHA-256: `7964a79ce3aba5e238b00224655a7b232393d485df1750a29c287a75cb955d92`
- 원본 커밋: `d022fd4a25f459c80ac9d118766aa13e4272f522`
