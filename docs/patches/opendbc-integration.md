<!-- patch-doc
id: opendbc-integration
category: product
name: 차량 인터페이스 연동
summary: 검증된 차량 인터페이스 커밋을 고정하고 속도 관측 프레임 해독을 위임합니다.
-->

# opendbc-integration — 차량 인터페이스 연동

## 개발 목적

차량 통신 해독은 [narupilot/opendbc](https://github.com/narupilot/opendbc)에서, 학습과 표시 정책은 본체에서 관리합니다.

## 작동 원리

Dev 제품은 opendbc의 dev 릴리스 커밋을 gitlink로 고정합니다. 빌드 도중 최신 브랜치를 따라가지 않습니다. 새 의존성은 기존 패치의 새 버전, 전체 재생, 보호 PR 검토를 거칩니다. Stable은 별도의 편입 승인 전까지 기존 원본 경로를 유지합니다.

## 변경 범위

.gitmodules, opendbc_repo 및 speedd의 decode 구현 위치만 변경합니다. 제거하면 종전의 gitlink와 내장 해독 함수가 함께 복원됩니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

[Dev 릴리스](https://github.com/narupilot/opendbc/releases/tag/narupilot-dev-a480cb288eb981dc600f7975078d294269f15c4fd0b142aa62117e757aef6244)의 `7ff1242aa352266ff7e718d82d080cc05472dac1`에 고정합니다. 직접 원본 `1ed5c2331c72d832ad39affeb09ad2eb684f75f6`에 speed-observation@1.0.0만 적용합니다.

### 의존성

`speed-source-selection@1.0.0`

### 안전 영향

읽기 전용 관측 경로입니다. 차량 상태·제어·펌웨어·안전 코드 및 기존 신호의 표시 적용 제한은 유지합니다. 미검증 신호를 활성화하지 않습니다.

### 검증 결과

기존 함수와 신규 함수의 구문 트리 및 30,000개 합성 입력을 비교했습니다. 공개 CAN 438,283프레임에서 유효한 휠 6,000건과 계기 후보 3,004건이 일치했습니다. 송신·실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.0.patch)
- SHA-256 `25366460f08ef5bdf4171424ca6f8db15507c3d6e9bf14d5df31a86beaf01a40`
- 원본 커밋 `23d829bcb0cbe00261c3cfa5f20c03bb032ef6b5`

<a id="version-1-0-1"></a>
## 버전 1.0.1

### 변경 사항

opendbc 개발 릴리스 `narupilot-dev-8fce447bd4d573f5da98effed4dee1c5e05b33b4695e7c46fcaba64b1f7ab5dc`로 고정합니다.

### 의존성

`speed-source-selection@1.0.0`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.1.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.1.patch)
- SHA-256 `aa864a37d9ac0704b02f795dafa421a9c1609bf76c68c4933f91024eb35df1fd`
- 원본 커밋 `dbf473c5f48204953bb797a698fad90733081dba`
