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

[검증된 opendbc Dev 릴리스](https://github.com/narupilot/opendbc/releases/tag/narupilot-dev-8fce447bd4d573f5da98effed4dee1c5e05b33b4695e7c46fcaba64b1f7ab5dc)의 `0c7694c5e3bfba33f8d69bc00dedb4ad021185cb`를 고정합니다. 이 버전부터 URL과 gitlink만 관리하며 속도 해독 호출은 speed-source-selection에 귀속됩니다. speed-observation@1.1.0, hyundai-lead-display@1.0.0, maneuver-linked-turn-signals@1.0.0을 포함합니다.

### 안전 영향

라이브러리 소스만 교체하며 본체 Stable 의존성을 변경하지 않습니다. 제거할 때 하위 소비 패치도 함께 복원합니다.

### 검증 결과

기준선 1ed5c233에서 독립 재생한 opendbc 차량 인터페이스, 안전 파일과 기존 송신 코드는 동일합니다. 새 CAN 테스트와 제조사별 회귀 시험을 실행했습니다. 실차 시험은 수행하지 않았습니다.

### 의존성

없음

### 실제 패치 파일

- [`1.0.1.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.1.patch)
- SHA-256 `d2007ba8d5b1d51a0fb712b7449cd480e3a2450226341df79c62f6a09763f753`
- 원본 커밋 `8ea6d681dd0fa63f1ebedaafdf67033c424038db`

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

opendbc 개발 릴리스 `narupilot-dev-8b436fc214786c28e24b62a9c5b436aecbdee56ea53ada8496d4d171a5ecb0b3`로 고정합니다.

### 의존성

없음

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.2.patch)
- SHA-256 `f51b48cca3a93275e48d0010bd9dcdcbdc47d57237d32252678d43c2662c6f74`
- 원본 커밋 `00212e90f0558795fea49795ddca6b8bbc8b2bd0`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

opendbc 개발 릴리스 `narupilot-dev-008127bb0114ee2316589e55f000b5628c4c4a82d469e88359299dfe6a633c02`로 고정합니다.

### 의존성

없음

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.3.patch)
- SHA-256 `d53be31cb9da691aeeadd56d7d41a50a6dbebc4f4245cc39db2905a1647a9c42`
- 원본 커밋 `1ebecc1526d4283a66c6d121bf0c1ec5ffd61524`

<a id="version-1-0-4"></a>
## 버전 1.0.4

### 변경 사항

opendbc gitlink를 `a634095cb6316f802c0e4c37a2e8b5485f5e97bb`으로 갱신합니다.

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

패치 재적용만 확인했습니다. 제품 및 실기기 검증은 미수행입니다.

### 의존성

없음

### 실제 패치 파일

- [`1.0.4.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.4.patch)
- SHA-256 `99dd5f5d21667dd771a9f16f48f2083878f24f905e70dd79d3a03199d405819c`
- 원본 커밋 `376eea65d0240664d66da94f9551c23788ce1f76`

<a id="version-1-0-5"></a>
## 버전 1.0.5

### 변경 사항

opendbc 개발 릴리스 `narupilot-dev-2dfd35b4fba1335f03b8d17aba4312b5ea405382d20892f4ec22befc9f8b04ae`로 고정합니다.

### 의존성

없음

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.5.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.5.patch)
- SHA-256 `55a0a509bacfbfe883e67a2356059e2cbed050532a5e0c5403e777dbbc51f44d`
- 원본 커밋 `63875c10451be4b2a054dbe6a6f31aa54552ecb9`

<a id="version-1-0-6"></a>
## 버전 1.0.6

### 변경 사항

승인 원본 `8d2909868fdd`의 opendbc에 기반한 Dev 릴리스 `narupilot-dev-dd4fdf4ca60ce606bd4f032fed64f25f7fe254c953aef6363e99c4454afd0060`(0e88dcac7372d3ecb0216af8dabff85c915ea47d)로 고정합니다. LFA 중복 필드와 이중 조향 송신 검사를 수정한 라이브러리입니다.

### 의존성

없음

### 안전 영향

허용 주소·버스와 토크 및 운전자 우선 제한을 유지하고 허용된 각 조향 프레임을 독립 검사합니다.

### 검증 결과

opendbc #29의 독립 재생과 DBC·차량·안전 회귀 검사를 통과했습니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.6.patch`](../../narupilot/patches/versions/opendbc-integration/1.0.6.patch)
- SHA-256 `ce22141780abf539985247d359748789428ece328c7498d78d41123ec5149cea`
- 원본 커밋 `8655cfd93c4dedcc0891d9ddb4c14ea0cae59426`
