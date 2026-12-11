<!-- patch-doc
id: steering-angle-sunnylink
category: product
name: SunnyLink 조향각 소스 설정
summary: SunnyLink Steering에서 조향각 소스 선호값을 읽고 offroad 상태에서 변경합니다.
-->

# steering-angle-sunnylink — SunnyLink 조향각 소스 설정

## 개발 목적

기기와 SunnyLink에서 동일한 조향각 소스 선호값에 접근합니다.

## 작동 원리

Steering 원격 설정 페이지의 YAML과 대응 JSON에 기존 영구 파라미터를 등록합니다. 기존 getParams 경로로 읽고 saveParams에서 offroad 상태, 비활성 상태 및 허용값을 확인해 저장합니다. 실제 조향 제어에는 연결하지 않습니다.

## 변경 범위

- SunnyLink Steering 설정 YAML 및 JSON.
- SunnyLink RPC 원격 저장 검증 및 회귀 테스트.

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
