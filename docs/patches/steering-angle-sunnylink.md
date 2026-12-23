<!-- patch-doc
id: steering-angle-sunnylink
category: product
name: SunnyLink 조향각 소스 설정
summary: [이전 분리 패치] SunnyLink 현대 계열 Vehicle 설정에서 조향각 소스를 변경합니다. steering-angle-source@1.2.0에 통합되었습니다.
-->

# steering-angle-sunnylink — SunnyLink 조향각 소스 설정 (이전 분리 패치)

이 패치 ID와 버전 기록은 이력을 위해 보존합니다. 기능은 `steering-angle-source@1.2.0`에 통합되며 신규 시리즈에서 별도 적용하지 않습니다.

## 개발 목적

현대 계열 지원 차량의 조향각 선택을 장치와 SunnyLink 양쪽에서 변경합니다.

## 작동 원리

SunnyLink Vehicle의 Hyundai/Kia/Genesis 설정에 공통 파라미터를 노출합니다. 확인된 CarParams에 기반한 지원 조건, offroad·비활성 상태 및 허용값을 검증하여 다음 주행의 선호값을 저장합니다.

## 변경 범위

- Vehicle 설정 YAML 및 대응 JSON, capability, 원격 저장 검증 및 회귀 테스트.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

SAS/MDPS 선택 항목을 원격 설정에 추가하고 onroad·상태 불명·engaged·잘못된 값의 저장을 거부합니다. 원격 설정 RPC에서 IsOffroad 및 IsEngaged 상태 직접 변경을 차단합니다.

### 의존성

`steering-angle-source@1.0.0`.

### 안전 영향

선호값만 저장합니다. 실제 센서·조향 제어 입력 및 안전 정책은 변경하지 않습니다. 원격 offroad 상태는 장치 관리 상태이며 시동 상태와 동일하다고 보장하지 않습니다.

### 검증 결과

원격 제품 커밋과 YAML/JSON 대응 구조를 검토했습니다. 회귀 테스트를 추가했으나 실행하지 못했습니다. 원본 YAML 컴파일러, 전체 patch replay, Linux CI 및 실제 SunnyLink 웹 연결은 검증 전입니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/steering-angle-sunnylink/1.0.0.patch)
- SHA-256: `239001e3c7a92102ebffb78050997060258092e9c1f690ec5c2a87f08acd2d20`
- 원본 커밋: `52e7961cb8637b9a20783242b8c6857c4c84132d`

<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

현대 계열 Vehicle 설정으로 이동하고 확인된 지원 차량 조건에 따라 표시 및 원격 저장을 제한합니다. 장치와 동일한 파라미터를 사용하고 내부 주행 상태의 원격 수정은 차단합니다.

### 의존성

`steering-angle-source@1.1.0`.

### 안전 영향

다음 주행의 실제 조향 피드백 선택을 변경하므로 지원 차량, offroad 및 비활성 상태를 확인합니다. offroad는 물리 시동 OFF와 동일하다고 보장되지 않습니다. 벤치·실차 시험의 적용 시점은 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)을 따릅니다.

### 검증 결과

원격 제품 커밋 및 YAML/JSON 변경을 확인했습니다. 회귀 테스트는 추가했으나 실행하지 않았습니다. 전체 git am 재생, Linux CI 및 SunnyLink 실연동은 미검증입니다.

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/steering-angle-sunnylink/1.1.0.patch)
- SHA-256: `0582266889f04e484386033fba129ad6911b2d37dd7ccf724f4cf8b55c2dc012`
- 원본 커밋: `e4ffdee4c60eb37d5cb078e48bc3e7535ebd424f`

<a id="version-1-1-1"></a>
## 버전 1.1.1

### 변경 사항

원격 설정 테스트의 반복 변수 바인딩 오류를 수정합니다. 센서 선택 및 제어 안전 동작은 1.1.0과 동일합니다.

### 의존성

`steering-angle-source@1.1.1`.

### 안전 영향

1.1.0의 안전 제한 및 차량별 검증 필요 조건을 유지합니다. 실차 폐루프 및 센서 신호 검증은 미실시입니다.

### 검증 결과

2026-12-12 기준 head `30d6f55314d754a58be3b8301aa8425e13172d4d`의 [Linux CI 실행 48828151991](https://github.com/narupilot/narupilot/actions/runs/48828151991)에서 패치 재생, 정적 분석, Linux 빌드, UI 렌더링, 단위·통합 테스트 및 차량·안전 회귀 테스트 단계가 성공했습니다. 문서 필수 제목 검사에서 실패하여 전체 실행은 실패로 기록되었습니다. 이 문서 수정 후 최종 CI 재검증이 필요합니다. 실기기 검증은 미완료입니다.

### 실제 패치 파일

- [`1.1.1.patch`](../../narupilot/patches/versions/steering-angle-sunnylink/1.1.1.patch)
- SHA-256: `345f8bdfee03898b7dc50c1d0c69ccededa680eca305c00a815e925089a512fa`
- 원본 커밋: `e81f2f47e234081d545edddc6f7a0193892923fd`
