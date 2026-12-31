<!-- patch-doc
id: hyundai-cruise-engagement
category: product
name: 현대·기아·제네시스 크루즈 시작 속도
summary: 소프트웨어 종방향 제어에서 ＋는 기본 속도 이상으로, −는 현재 속도로 시작합니다. 중앙 버튼은 해제만 합니다.
-->

# hyundai-cruise-engagement — 현대·기아·제네시스 크루즈 시작 속도

## 개발 목적

기본 속도로 시작하는 조작과 현재 속도를 설정하는 조작을 구분합니다.

## 작동 원리

Dev의 Hyundai 인터페이스에서 소프트웨어 종방향 제어를 사용하고 PCM 크루즈를 사용하지 않을 때만 적용합니다. 횡방향 MADS 단독 상태와 가속페달로 종방향 출력만 일시 중단된 상태를 구분합니다. 크루즈 사용 가능 상태와 기존 인게이지 조건이 필요합니다.

버튼을 누를 때의 의도를 기록하고 opendbc가 인정한 동일 버튼의 해제 이벤트만 통과시킵니다. 브레이크, 메인 해제, 취소, 통신 이상, 차단 이벤트 또는 혼합 입력이 관측되면 대기 중인 누름을 폐기합니다. 해제 후 0.5초 안에 활성 전환이 확인되면 한 번 소비합니다. 같은 버튼의 100ms 이내 접점 튐은 추가 속도 조작으로 처리하지 않습니다.

## 변경 범위

card의 버튼 처리, selfdrived의 최초 ＋ 판정, VCruiseHelper의 시작 속도와 회귀 시험입니다. 순정 SCC, 타사, speedd 학습, 물리 속도, Panda 및 차량 통신 정의는 그대로 유지합니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

- ＋는 현재 속도와 InitialCruiseSpeedKph 중 큰 값, −는 현재 속도를 사용합니다. 이전 설정값은 복원하지 않습니다. 기존 시작 하한 40 km/h와 차량별 하한 중 큰 값부터 145 km/h까지 제한하고 반올림합니다.
- 현재 속도는 기존 SET 경로에서 선택한 휠 또는 계기판 속도입니다. 신호 유실 시 기존 유지·복귀 정책을 따릅니다.
- 활성 중 증감, 차간거리, 메인, 핸들 및 취소 기능을 유지합니다. 이전 설정속도는 기존 도우미가 관리하며 크루즈 사용 불가 시 미설정 상태가 됩니다.

### 안전 영향

이전 속도보다 높은 기본값으로 시작할 수 있습니다. 중앙 CANCEL은 Hyundai Panda에서 제어 권한을 해제하고 버튼을 놓아도 재허용하지 않습니다. 중앙 재개는 지원하지 않으며 가상 SET 신호를 생성하지 않습니다.

### 검증 결과

합성 버튼 전이와 기존 크루즈·MADS 회귀 시험을 수행했습니다. 아이오닉 5 기록의 비활성 − 입력 42건을 재생했습니다. 비활성 ＋는 합성 입력으로 검증했습니다. 실기기 및 실차 검증은 not_performed입니다.

### 의존성

`speed-source-selection@1.10.0`

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.0.patch)
- SHA-256 `00253907083123e88d47174675d7105dd31d4a74742cd7b5f9504625c70bbbf6`
- 원본 커밋 `273527adb3fcf5cbe9f600129d384f2490605588`

<a id="version-1-0-1"></a>
## 버전 1.0.1

### 변경 사항

현재 속도를 제공하는 속도 소스 선택 패치의 의존 버전을 갱신합니다. 기존 버튼 처리 코드를 그대로 재생합니다.

### 의존성

`speed-source-selection@1.10.1`

### 안전 영향

소프트웨어 종방향 제어의 인게이지 조건과 중앙 버튼 해제 전용 정책을 유지합니다.

### 검증 결과

검토 초안의 전체 트리는 일치했지만 추가 조합 검증에서 문제가 발견됐습니다. 다른 패치에서 빠진 `dmonitoringd.py`의 실행 비트를 이 패치가 복원하는 불필요한 결합이 발견되어 1.0.2로 대체했습니다. 이 버전은 현재 선택하지 않습니다.

### 실제 패치 파일

- [`1.0.1.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.1.patch)
- SHA-256 `d13e9bb60b761e1588e4c04ac7d0d431ea166439e1446d76bdf34ad38ed53e98`
- 원본 커밋 `e41adab7828b13154f5552808a593947e4d68db8`

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

운전자 위치와 관계없이 크루즈 기능만 적용하도록 구성합니다. 기존 1.0.0과 제품 diff가 바이트 단위로 같습니다.

### 의존성

`speed-source-selection@1.10.1`

### 안전 영향

기존 운전자 감시와 크루즈 동작을 그대로 유지합니다. 서로의 파일 권한에 관여하지 않습니다.

### 검증 결과

기존 Dev 원본 `5a8d2ec8418f53834b002d0b6aff37d6d3c90ea1`에서 두 패치의 선택 여부와 관계없이 운전자 모니터링 실행 권한을 확인했습니다. 전체 제품 트리는 기존 Dev와 같습니다. 실기기 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.2.patch)
- SHA-256 `60ee86ea1d33e80b0dc887cd781acb46764835c326361dc9dee3bc0d7e729190`
- 원본 커밋 `546c9f86db77c95d94ee000b4fb31849de939519`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

제품 변경 없이 `hyundai-cruise-engagement@1.0.2`의 의존 버전을 갱신합니다.

### 의존성

`speed-source-selection@1.10.2`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.3.patch)
- SHA-256 `0113a998f66081714c5eebfd80941817fc01c6b65ba86f393c86916a6d19f937`
- 원본 커밋 `4fbd0e68ed933bac3bf623d5ffb4a78620c76e48`

<a id="version-1-0-4"></a>
## 버전 1.0.4

### 변경 사항

제품 변경 없이 `hyundai-cruise-engagement@1.0.3`의 패치 본문을 유지하고 의존 버전을 갱신합니다.

### 의존성

`speed-source-selection@1.10.3`

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

직전 버전과 동일한 제품 diff를 새 의존성 위에 재생합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.4.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.4.patch)
- SHA-256 `100aee7058dece4193c8f07cbf96fbfb25e2ab0eb7936f9405224f4ec0b35a35`
- 원본 커밋 `79cba01965211d3f76dd89299ee79494a3ce9f66`

<a id="version-1-0-5"></a>
## 버전 1.0.5

### 변경 사항

제품 diff를 그대로 유지하고 `hyundai-cruise-engagement@1.0.4`의 선행 버전만 갱신합니다.

### 의존성

`speed-source-selection@1.10.4`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.5.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.5.patch)
- SHA-256 `5bb9a7ccc39998252cc5498fe3cdf84505c29019cc4321fb0c888c306e959ec4`
- 원본 커밋 `ffcd1ff46894532883604f7cc92393f539792831`

<a id="version-1-0-6"></a>
## 버전 1.0.6

### 변경 사항

제품 diff를 그대로 유지하고 `hyundai-cruise-engagement@1.0.5`의 선행 버전만 갱신합니다.

### 의존성

`speed-source-selection@1.10.5`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.6.patch`](../../narupilot/patches/versions/hyundai-cruise-engagement/1.0.6.patch)
- SHA-256 `a9526c22cc07e9189405395bea5c69938ec211e56077ef4f09cbdf38ce8de1ca`
- 원본 커밋 `486130f72d3e022b32b2618f0db808d746502667`
