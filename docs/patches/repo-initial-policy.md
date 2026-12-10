<!-- patch-doc
id: repo-initial-policy
category: operations
name: 저장소 초기 정책 문서
summary: 독립 narupilot 저장소의 기본 README와 업스트림 정책 문서 seed를 제공합니다.
-->

# repo-initial-policy — 저장소 초기 정책 문서

## 개발 목적

독립 저장소를 시작할 때 원본 upstream과 narupilot의 관계, 초기 README와 운영 정책을 명시합니다.

## 작동 원리

Git-format patch는 초기 `README.md`와 `docs/upstream-policy.md` 문서 seed를 제공합니다. 해당 경로들은 현재 운영 브랜치가 소유하며 후보 생성 시 대상 브랜치 문서로 대체됩니다.

## 변경 범위

`README.md`, `docs/upstream-policy.md` 문서만 변경한 legacy 운영 패치입니다. 제품 동작과 차량 제어 코드는 포함하지 않습니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

첫 저장소 문서와 프로젝트의 초기 독립 업스트림 설명을 추가했습니다.

### 의존성

없음.

### 안전 영향

문서 seed만 변경합니다. 제품 안전 정책이나 차량 제어에는 영향이 없습니다.

### 검증 결과

등록된 git-format patch, 카탈로그 SHA-256 및 적용 순서를 patch-stack 검증기가 확인합니다. 채널 후보에서는 운영 파일 소유 규칙으로 최신 운영 문서가 유지됩니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/repo-initial-policy/1.0.0.patch)
- SHA-256: `ad5ede506926d3cd48b498616d5be50038a1e2e4b9da4a424c8a3db1bfc60320`
- 원본 커밋: `4f5ff6a9958b83cf7608041f835eef3fc69da875`
