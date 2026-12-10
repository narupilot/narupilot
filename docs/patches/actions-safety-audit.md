<!-- patch-doc
id: actions-safety-audit
category: operations
name: Actions 권한 및 안전 점검
summary: 상속된 GitHub Actions의 외부 쓰기와 배포 경로를 검토하는 운영 문서 seed입니다.
-->

# actions-safety-audit — Actions 권한 및 안전 점검

## 개발 목적

상속된 workflow가 sunnypilot 외부 저장소, Hugging Face 또는 배포 경로에 의도치 않은 쓰기를 하지 않도록 검토 기준을 기록합니다.

## 작동 원리

workflow 트리거, 권한, 비밀 변수, 외부 서비스와 게시 대상을 점검하고, narupilot 전용 신뢰 경로만 별도 검증 뒤 실행하도록 정책을 문서화합니다.

## 변경 범위

`docs/upstream-policy.md`의 Actions 안전 검토 기록만 포함한 legacy 운영 패치입니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

GitHub Actions와 외부 쓰기 경로를 점검하는 초기 운영 설명을 추가했습니다.

### 의존성

`baseline-validation@1.0.0`.

### 안전 영향

문서 변경만 포함합니다. secret이나 외부 쓰기 권한을 부여하지 않으며, 안전 게이트를 약화하지 않습니다.

### 검증 결과

현재 채널 workflow 검증은 승인된 실행에서 patch replay와 Linux·ARM64/AGNOS 검사를 수행합니다. 안정 후보의 해당 게이트는 [Actions 실행 #48465822808](https://github.com/narupilot/narupilot/actions/runs/48465822808)에 기록되어 있습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/actions-safety-audit/1.0.0.patch)
- SHA-256: `d7b54bc3c6f841181f12c02be814831f2f75e4437d53fdfff3dca7e3581aa684`
- 원본 커밋: `d4f88f13eb346f3dccbf368c2b324ac2e987c094`
