<!-- patch-doc
id: branch-remote-scope
category: operations
name: 브랜치·원격 쓰기 경계
summary: narupilot origin과 sunnypilot fetch-only upstream의 역할을 명시합니다.
-->

# branch-remote-scope — 브랜치·원격 쓰기 경계

## 개발 목적

독립 저장소의 브랜치 역할, fetch-only upstream 및 허용된 쓰기 경계를 문서화합니다.

## 작동 원리

origin의 장기 브랜치와 sunnypilot source remote를 분리하고, 보호된 ref 변경은 정해진 PR·검증 경로를 따르도록 정책을 설명합니다.

## 변경 범위

`docs/upstream-policy.md`의 브랜치 및 원격 정책 문서만 변경한 legacy 운영 패치입니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

원격 저장소와 브랜치별 역할, 의도하지 않은 원격 쓰기 방지 설명을 추가했습니다.

### 의존성

`actions-safety-audit@1.0.0`.

### 안전 영향

문서만 변경합니다. 강제 push 또는 상류 쓰기를 허용하지 않습니다.

### 검증 결과

현재 후보 재생은 catalog/series hash와 보호 브랜치 계보를 검사합니다. 전체 stable 후보 replay·Linux·ARM64/AGNOS 검증은 [Actions 실행 #48465822808](https://github.com/narupilot/narupilot/actions/runs/48465822808)에서 통과했습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/branch-remote-scope/1.0.0.patch)
- SHA-256: `6dffc6f87c0870c29ea4b7336613863b420b582bede60e1bb76916852cff697e`
- 원본 커밋: `8e6c401b310ec6ffad9435412c97f1c04deb6104`
