<!-- patch-doc
id: vehicle-settings-completion
category: product
name: Mici Vehicle 설정 보완
summary: [이전 분리 패치] SunnyPilot Steering·Cruise의 누락 항목과 하위 설정을 Mici에 추가합니다. vehicle-ui@1.1.0에 통합되었습니다.
-->

# vehicle-settings-completion — Mici Vehicle 설정 보완 (이전 분리 패치)

이 패치 ID와 버전 기록은 이력을 위해 보존합니다. 기능은 `vehicle-ui@1.1.0`에 통합되며 신규 시리즈에서 별도 적용하지 않습니다.

## 개발 목적

comma four의 Vehicle 메뉴에서 기존 SunnyPilot Steering·Cruise 설정에 접근하도록 합니다.

## 작동 원리

원본 파라미터 이름·값·범위와 차량별 활성화 조건을 보존하는 Mici 버튼 및 선택 하위 메뉴를 구성합니다. 조향각 선택은 현대 계열 또는 미식별 상태에 표시하며 차량 미지원·미식별·시동 상태에서는 비활성화합니다.

## 변경 범위

Mici Vehicle 메뉴, MADS·차선 변경·토크 튜닝·방향지시등·NNLC·크루즈·제한속도 설정.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

기존 Steering·Cruise의 하위 설정을 추가합니다. 조향각 메뉴가 숨겨지던 경우 지원 상태를 표시합니다.

### 의존성

`steering-angle-source@1.1.1`.

### 안전 영향

조향 피드백 및 Panda 안전 로직은 변경하지 않습니다. 원본의 차량별 제한을 보존하고 설정 변경은 시동이 꺼진 비주행·비활성 상태로 제한합니다. 기존 장치의 숨김 원인은 CarParams 조회 결과가 없어 미확정입니다.

### 검증 결과

원격 원본 커밋과 변경 파일, diff 행 수 및 패치 SHA-256을 확인했습니다. 전체 패치 재생, Linux CI 및 실기기 검증은 아직 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/vehicle-settings-completion/1.0.0.patch)
- SHA-256: `be196ed79f24ce50a31c35db4cf59398dae02af4997bb3ce337e52dcd8f46ada`
- 원본 커밋: `faf8cb1ebe521792b8714caf1a5ac9d23f0ac6fe`
