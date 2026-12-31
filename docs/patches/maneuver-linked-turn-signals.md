<!-- patch-doc
id: maneuver-linked-turn-signals
category: product
name: 메뉴버 연동 방향지시등 요청 상태 머신
summary: 원터치 요청과 운전자 조향 취소를 독립 모듈에서 검증합니다. 실제 차량 제어는 연결하지 않습니다.
-->

# maneuver-linked-turn-signals — 메뉴버 연동 방향지시등 요청 상태 머신

## 개발 목적

원터치 방향지시등 요청을 메뉴버 생명주기와 연동하고 운전자 조향 개입을 최우선 취소 조건으로 정의합니다.

## 작동 원리

유효하고 적격한 중립 레버 샘플을 먼저 수신한 뒤 물리 입력을 한 번만 등록합니다. 메뉴버 완료, 조향 개입, 반대 레버, 비상등, 완전 레버, 유효성 손실, 해제 또는 시간 초과 시 요청을 같은 업데이트에서 제거합니다. 재입력 없이 재시작하지 않습니다. 모듈의 출력은 요청 상태이며 차량 제어 권한이 아닙니다.

## 변경 범위

- 독립 요청 상태 머신과 해당 모듈을 직접 검증하는 단위 테스트.
- 실제 모델 및 차량 제어 경로, 안전 정책, 순정 통신은 변경하지 않습니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

테스트 전용 모형을 독립 상태 머신으로 분리하고 초기 중립 확인, 취소 및 시간 유효성 회귀 테스트를 추가합니다.

### 의존성

없음.

### 안전 영향

실제 차량 출력은 없습니다. 고정 opendbc의 기존 SPAS 초기화 방식은 요청 단위 제어권 반환을 제공하지 않으며 안전 계층 송신 허용 여부 및 실차 레버 신호 검증이 필요합니다. 기존 안전 정책을 우회하지 않습니다. 오프라인 상태 머신의 Dev 배포는 실제 차량 출력 검증을 뜻하지 않습니다. 릴리스에는 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)을 적용합니다.

### 검증 결과

GitHub 원격 소스 커밋과 패치 등록을 준비했습니다. 전체 패치 재생, Linux CI 및 실기기 시험은 아직 확인하지 않았습니다. 10초는 단위 테스트 입력값이며 실차 보정값이 아닙니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.0.patch)
- SHA-256: `329bed4a3312418dd26f66b457fd01b41d1abfa4391422f65da576c24d89792d`
- 원본 커밋: `4142b54fe9acfbd6ecc4aabe17f5be3538d4df8e`

<a id="version-1-0-1"></a>
## 버전 1.0.1

### 변경 사항

개발 초안의 입력 검사를 강화합니다. Python의 참·거짓 값과 실수가 정수 방향값으로 처리되던 문제를 수정했습니다. 잘못된 입력은 요청을 취소하고 중립을 다시 확인하기 전까지 재시작하지 않습니다.

### 의존성

없음. 업스트림 `3c60e59e` 기준입니다.

### 안전 영향

실제 송신은 비활성 상태입니다. 고정 opendbc `bce48b33482ade404091adcf06f5e3d601769bb4`에서 현대 CAN FD용 SPAS1·2는 안전 계층 송신 허용 목록에 없고 지원 차량이 해당 플래그를 설정하지 않습니다. 다른 차량에서도 어댑터를 검증하지 않았습니다. 실제 레버와 점등 피드백 구분, 운전자 개입 시 즉시 제어권 반환 및 순정 복귀에 대한 차량별 증거가 필요합니다.

### 검증 결과

독립 요청 상태 머신의 정수 입력, 잘못된 입력, 재무장, 운전자 우선 취소와 시간 제한을 단위 시험합니다. 실제 차선 변경 연동과 차량 시험은 미완료입니다.

### 실제 패치 파일

- [`1.0.1.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.1.patch)
- SHA-256: `1289d21a56a2e3f3e03881e06e75f4e64017c6026b1a6e76b56d2c3be985c55b`
- 원본 커밋: `cfe9ac976f9c0cfa70aae4c8c5932a115f9ed5e9`

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

[기존 연구 #77](https://github.com/narupilot/narupilot/pull/77)의 요청 상태 머신에 opendbc maneuver-linked-turn-signals@1.0.0의 물리 레버 계약을 연결한 오프라인 어댑터를 추가했습니다.

### 안전 영향

램프 유지 신호는 터치와 고정 레버를 구별하지 못합니다. 물리 출처가 불명확하거나 오래된 입력, 운전자 개입, 반대 조작 및 비상등은 요청을 취소합니다. 실제 차량별 레버 매핑, 송신, 진단 세션과 안전 허용 목록은 변경하지 않습니다.

### 검증 결과

원본 상태 머신 12건, 입력 계약 4건, 어댑터 4건을 실행했습니다. 차량별 물리 입력과 실제 점등은 미검증입니다.

### 의존성

`opendbc-integration@1.0.1`

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.2.patch)
- SHA-256 `39de6c5e8a08a062542e41da3148c5468734ab2b01e416e33e50d70960aa5367`
- 원본 커밋 `0f71e076098626d2d7c01c2f0e3b01ccd54926c9`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

제품 변경 없이 `maneuver-linked-turn-signals@1.0.2`의 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.2`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.3.patch)
- SHA-256 `17d5ef76a198251cedcf370107af1110945c221215bd9855a2cb67f94f74b93b`
- 원본 커밋 `2ba113f90869fe2aa25a817ac710068b437d1368`

<a id="version-1-0-4"></a>
## 버전 1.0.4

### 변경 사항

제품 변경 없이 `maneuver-linked-turn-signals@1.0.3`의 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.3`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.4.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.4.patch)
- SHA-256 `ba258a44056390746f6a044ca32ce67b67746ad34953e8cfce28729c1c849593`
- 원본 커밋 `9bd9d0cdf006452f0e924d1acc9bb3972daa90c6`

<a id="version-1-0-5"></a>
## 버전 1.0.5

### 변경 사항

의존 버전을 갱신합니다. 제품 변경은 재적용합니다.

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

패치 재적용만 확인했습니다. 제품 및 실기기 검증은 미수행입니다.

### 의존성

`opendbc-integration@1.0.4`

### 실제 패치 파일

- [`1.0.5.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.5.patch)
- SHA-256 `d8bb8bc7a11c8f9c467353f6e9c2bc565bd13886079a2923a4cf5780527e47f3`
- 원본 커밋 `4246f3d8a902d8c17090840221896aa7bee9ba2c`

<a id="version-1-0-6"></a>
## 버전 1.0.6

### 변경 사항

제품 변경 없이 `maneuver-linked-turn-signals@1.0.5`의 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.5`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.6.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.6.patch)
- SHA-256 `818a4c02fa92e8416e76984c4edb7bac3d217282cf904d0a0c84895bf70be408`
- 원본 커밋 `024546887f5d092676d72466f9af388b894768e2`

<a id="version-1-0-7"></a>
## 버전 1.0.7

### 변경 사항

제품 변경 없이 `maneuver-linked-turn-signals@1.0.6`의 패치 본문을 유지하고 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.6`

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

직전 버전과 동일한 제품 diff를 새 의존성 위에 재생합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.7.patch`](../../narupilot/patches/versions/maneuver-linked-turn-signals/1.0.7.patch)
- SHA-256 `e89e0a0f3fe1ac8ea0a823dc23de86e2eda75dc311bb44c3992105df3f54b160`
- 원본 커밋 `ae797c908aa4b2b85b105310a27c7af82b501b8c`
