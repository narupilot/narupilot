<!-- patch-doc
id: baseline-validation
category: operations
name: 기준선 검증 정책
summary: 초기 staging 기준선 확인과 검증 근거 보존을 위한 운영 문서 seed입니다.
-->

# baseline-validation — 기준선 검증 정책

## 개발 목적

기준선 선택과 검증 근거가 제품 변경과 섞이지 않도록 초기 운영 규칙을 기록합니다.

## 작동 원리

운영 정책 patch를 series에서 순서대로 재생한 뒤, 현재 운영 문서 소유권과 채널 검증기가 제품 후보를 독립적으로 확인합니다.

## 변경 범위

`docs/upstream-policy.md`의 기준선·검증 설명에 한정된 legacy 운영 문서 patch입니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

기준선 검증과 그 근거를 문서화하고 초기 staging 기준 관리 규칙을 보강했습니다.

### 의존성

`repo-initial-policy@1.0.0`.

### 안전 영향

문서만 변경합니다. 새 기준선을 자동으로 수용하거나 안전 검증을 우회하지 않습니다.

### 검증 결과

카탈로그 해시·순서 및 실제 patch 재생은 patch-stack 검증 대상입니다. 현재 stable 후보의 전체 patch-stack replay와 Linux·ARM64/AGNOS 게이트는 [Actions 실행 #48465822808](https://github.com/narupilot/narupilot/actions/runs/48465822808)에서 성공했습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/baseline-validation/1.0.0.patch)
- SHA-256: `f10bde693ac4f4489c86e3227be92bc8576d384e0be568693d98fdb3178fa1a0`
- 원본 커밋: `321a1d86633d91280edb2dc4313f04b303fb3bfb`
