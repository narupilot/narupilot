<!-- patch-doc
id: jetlink
category: product
name: Jetlink 외부 연산기
summary: USB로 연결한 연산기에 주행 모델 추론을 맡기고 연결 장애 시 로컬 모델로 복귀합니다.
-->

# jetlink — 외부 주행 모델 연동

## 개발 목적

comma four에서 외부 연산기를 선택적으로 사용합니다. 기본값은 꺼짐입니다. dev 실험 패치이며 stable 승인과 실기기 검증은 받지 않았습니다.

## 작동 원리

[공식 Jetlink v0.11.0](https://github.com/zoompilot/jetlink/tree/2a7b0bac4e38672a962ccd1644d4932ef8b732ee)의 [포팅 계약](https://github.com/zoompilot/jetlink/blob/v0.11.0/docs/porting.md)에 따라 별도 서브모듈의 API 4를 사용합니다. 소스 checkout에서는 `git submodule update --init jetlink_repo`로 준비합니다. 외부 호스트에는 호환되는 공식 서버가 필요합니다.

비주행 상태에서 sunnypilot Mici 설정의 `models → JetLink`를 열고 off, USB 또는 iOS를 선택합니다. comma 전원은 하네스나 전용 전원 포트에서 공급해야 합니다. 시험용 Wi-Fi는 지원하지 않습니다. 모델 메뉴의 big models에서 선택한 항목과 캐시는 순정 Chestnut 슬롯과 분리합니다. 선택만으로 다운로드나 활성화가 완료되지 않습니다. 연결 단계는 설정과 주행 화면에 표시합니다.

## 변경 범위

관리자·USB 소유 프로세스, 종료 처리, 모델 매니저, Mici 화면, 두 modeld 경로, 전환 알림, 파라미터, 패키징 및 회귀 시험입니다. 외부 SDK는 복사해 유지하지 않고 gitlink로 고정합니다. 호스트 앱과 개발용 테스트는 설치 트리에 포함하지 않습니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

로컬 모델을 먼저 준비하고 실제 Chestnut이 장착되면 해당 장치를 우선합니다. modeld_v2는 두 카메라 입력 이름과 20 Hz, 8개 desire 입력 계약이 맞는 경우에만 연결합니다. 배포에는 신뢰된 모델 소비 코드 및 SDK 검증 변경 [#93](https://github.com/narupilot/narupilot/pull/93)이 선행되어야 합니다.

### 의존성

`vehicle-ui@1.2.0`, `steering-angle-source@1.3.1` 적용 후 사용합니다. Jetlink 서브모듈 커밋은 `2a7b0bac4e38672a962ccd1644d4932ef8b732ee`입니다.

### 안전 영향

제어 상태가 오래되거나 유효하지 않은 경우 및 MADS 일시정지를 포함한 제어 중에는 외부 모델로 전환하지 않습니다. 전환 직후 재진입 제한과 연결 손실 알림을 사용합니다. 기존 통신·위치 추정 오류, 차량 제한과 운전자 모니터링을 억제하지 않습니다. SDK는 외부 오류 시 로컬 모델로 되돌리고, 지연 판정 시 다음 프레임에서 복귀합니다. 실제 차량의 전환 지연과 안전성은 미검증입니다.

### 검증 결과

공식 어댑터·연결 지점 검사, 모의 추론을 이용한 연결 끊김·시간 초과·지연·프레임 누락, UI 상태 및 모델 매니저 회귀 시험을 수행했습니다. 공개 로그 분석과 모의 동시 실행은 실기기 시험을 대체하지 않습니다. 실제 영상 추론, 전체 메시지 리플레이, 차량과 Mirror 동시 부하, HIL, 설치 및 주행은 확인되지 않았습니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/jetlink/1.0.0.patch)
- SHA-256: `d4ccbe16fd4427436ca7371518bab0f9d72dcdcd0aa7ed1a258ecd914fbcb7aa`
- 원본 커밋: `84aeca92be2f08d492a451e902c79dd024bf0a00`

<a id="version-1-0-1"></a>
## 버전 1.0.1

### 변경 사항

기본 Mici와 sunnypilot 모드의 공통 설정·HUD에서 Jetlink를 제공합니다. Jetlink USB 연결을 Chestnut으로 잘못 판단하지 않도록 하고, 모델 상태와 폴백 경로 및 테스트 대역의 타입 오류를 수정했습니다.

### 의존성

`vehicle-ui@1.2.0`, `steering-angle-source@1.3.1`과 동일한 공식 Jetlink v0.11.0 고정본을 사용합니다.

### 안전 영향

제어 중 전환 금지와 로컬 복귀 조건은 동일합니다. 모델 선택과 다운로드 성공을 구분하며, 운전자 모니터링과 차량 제어 제한을 변경하지 않습니다.

### 검증 결과

로컬 Ruff 및 변경 파일 타입 검사를 통과했습니다. 공개 로그 구간의 carState, carControl, selfdriveState를 격리한 메시지 버스로 재생했습니다. selfdriveStateSP가 없어 17,814번 모두 전환을 차단했습니다. MADS 비활성 상태를 합성한 시험과 구분합니다. 실기기 및 주행은 미검증입니다.

### 실제 패치 파일

- [`1.0.1.patch`](../../narupilot/patches/versions/jetlink/1.0.1.patch)
- SHA-256: `c32d712accf5d8d2adbaaabec3b5e64b5c3172c022eceaa421f58325357530c1`
- 원본 커밋: `8cb36f4c0b0cc5e89aebe09108190ade6940e64b`

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

새 staging 원본과 호환되는 조향각 패치 버전을 의존성으로 고정했습니다. Jetlink 연동 코드는 1.0.1과 동일합니다.

### 의존성

`vehicle-ui@1.2.0`, `steering-angle-source@1.3.2`.

### 안전 영향

MADS와 순정 제어 중 외부 전환 금지, 장애 시 로컬 복귀, 운전자 모니터링을 유지합니다.

### 검증 결과

승인 원본 `b12d757`과 후속 staging 대응 원본 `8058a22`에 대한 격리 재생을 확인했습니다. 후속 기준선의 운영 수용과 실기기 시험은 별도입니다.

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/jetlink/1.0.2.patch)
- SHA-256: `c16be30d23508b3c0ee8a97548ba1a4832f77699dcef4605af686b511b6fc761`
- 원본 커밋: `0868cf46105c681fda3366801e09131f0cb468ba`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

최상위 JetLink 항목을 기존 `models`로 이동했습니다. `connection`은 순정 BigMultiToggle, `status`와 `details`는 InfoLayoutMici로 표시합니다. 꺼진 연결을 켜면 순정 BigDialog로 USB-C 전원 경고를 표시합니다. 모델 선택은 `models → select model`에서만 합니다.

### 의존성

`vehicle-ui@1.2.0`, `steering-angle-source@1.3.2`. JetLink SDK v0.11.0과 기존 API 계약을 유지합니다.

### 안전 영향

설정 UI만 변경했습니다. 기본값 Off, 주행 중 변경 제한, 외부 추론과 로컬 복귀, 운전자 모니터링은 변경하지 않았습니다.

### 검증 결과

연결 모드와 상태 표시 단위 시험 3건이 통과했습니다. 실기기와 실제 외부 추론, 주행은 미검증입니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/jetlink/1.0.3.patch)
- SHA-256: `7e217c3d0c3c3dd7a9d0ffd0573512648ce492bdd35283657a872779afba6655`
- 원본 커밋: `953451c92b5ad0f23c7e3e8eaac1a123f27c8b1d`

<a id="version-1-0-4"></a>
## 버전 1.0.4

### 변경 사항

AGNOS에서 관리자가 ADB 설정을 영속 저장한 뒤 ADB를 끄고 g1 해제를 최대 10초 기다립니다. USB와 iOS 전환 사이에는 최초 설정을 유지합니다. JetLink 사용 중 Mici의 ADB 토글은 비활성화됩니다. 종료 후 소유자 잠금을 확보하면 남은 JetLink UDC만 해제하고 원래 ADB 설정을 복구합니다. 관리자 재시작 시 미완료 복구 기록을 먼저 처리합니다. 소유 프로세스가 죽으면 복구 후 재시작하며 초기화 실패가 확정되면 같은 모드로 반복 점유하지 않습니다. 이 경우 연결을 Off로 바꾼 뒤 다시 선택합니다.

iOS 모드는 공식 CDC-NCM을 유지합니다. SSH를 기존 메뉴에서 활성화하고 키를 등록한 경우 USB Ethernet에서 기기 주소 `192.168.60.1`로 SSH·SCP·SFTP를 사용할 수 있습니다. SSH 설정이나 인증을 자동 변경하지 않습니다. 네트워크 연결만으로 외부 추론을 선택하지 않습니다.

### 의존성

`vehicle-ui@1.2.1`, `steering-angle-source@1.3.3`.

### 안전 영향

SDK v0.11.0과 API 4를 유지합니다. 기본값 Off, 프로토콜 연결·추론 준비·제어 상태 검사, 로컬 복귀와 운전자 모니터링은 변경하지 않습니다. 90초 초기화 점검 시 주행 중 바인딩된 USB 장치는 중단하지 않습니다.

### 검증 결과

ADB 양쪽 초기값, 소유자 잠금, 실패·종료 복구, NCM 및 기존 추론 전환·복귀를 모의 시험했습니다. 공식 SDK 시험 413개가 통과했습니다. 수동 ADB 해제 후 SuperSpeed, iPad Ready와 MacBook SSH는 사용자 확인 결과입니다. 이 버전의 자동 전환, 실기기 파일 전송·추론 및 주행은 미검증입니다. 실차 안전 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.4.patch`](../../narupilot/patches/versions/jetlink/1.0.4.patch)
- SHA-256: `4b7d46485f818503b7fedcd3a0105cf62f6b0257e9cecf15299b3d8b9b2f30d3`
- 원본 커밋: `09cce1d1fe965b702884abeb6e398030b5886677`

<a id="version-1-0-5"></a>
## 버전 1.0.5

### 변경 사항

선행 패치의 정확한 버전 고정만 갱신했습니다. 직전 버전과 제품 코드는 동일합니다.

### 의존성

`vehicle-ui@1.2.2`, `steering-angle-source@1.3.4`.

### 안전 영향

SDK v0.11.0과 API 4를 유지합니다. 기본값 Off, 프로토콜 연결·추론 준비·제어 상태 검사, 로컬 복귀와 운전자 모니터링은 변경하지 않습니다. 90초 초기화 점검 시 주행 중 바인딩된 USB 장치는 중단하지 않습니다.

### 검증 결과

ADB 양쪽 초기값, 소유자 잠금, 실패·종료 복구, NCM 및 기존 추론 전환·복귀를 모의 시험했습니다. 공식 SDK 시험 413개가 통과했습니다. 수동 ADB 해제 후 SuperSpeed, iPad Ready와 MacBook SSH는 사용자 확인 결과입니다. 이 버전의 자동 전환, 실기기 파일 전송·추론 및 주행은 미검증입니다. 실차 안전 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.0.5.patch`](../../narupilot/patches/versions/jetlink/1.0.5.patch)
- SHA-256: `69000b8a30f2f38d8c07c3e556483bcc0b411e64d6efb99619bd2dc9801ee115`
- 원본 커밋: `6f39fd57b42db0e54384e1de0f73d976087fa4c7`

<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

하단 JetLink 문자 대신 Chestnut의 GPU 아이콘을 재사용합니다. 실제 Chestnut을 우선하고 SDK 상태와 현재 세션의 유효한 외부 모델 스트림을 함께 확인합니다.

### 의존성

`vehicle-ui@1.3.0`, `steering-angle-source@1.3.5`

### 안전 영향

기본값 Off, USB 소유권, 추론 전환·복구, 로컬 모델 폴백과 운전자 모니터링은 그대로입니다.

### 검증 결과

연결·준비·추론·스트림 중단 상태를 모의 시험했습니다. 실제 외부 추론 지연과 Chestnut 동시 구동은 측정하지 않았습니다. 실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/jetlink/1.1.0.patch)
- SHA-256: `3f1f619f88697a6705f4c04ada77a4d671cfa783b9339d06e66d54a4ac6219e7`
- 원본 커밋: `121b3bd906af3999bd7c5346ed086c3e954d34c0`

<a id="version-1-1-1"></a>
## 버전 1.1.1

### 변경 사항

새 선행 패치에 의존성을 고정했습니다. HUD와 추론 코드는 동일합니다.

### 의존성

`vehicle-ui@1.3.1`, `steering-angle-source@1.3.6`

### 안전 영향

기본값 Off, USB 소유권, 추론 전환·복구, 로컬 모델 폴백과 운전자 모니터링은 그대로입니다.

### 검증 결과

연결·준비·추론·스트림 중단 상태를 모의 시험했습니다. 실제 외부 추론 지연과 Chestnut 동시 구동은 측정하지 않았습니다. 실차 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.1.1.patch`](../../narupilot/patches/versions/jetlink/1.1.1.patch)
- SHA-256: `ed9ebc9eaec30ff993186173ee9d39c0e545f7d8b902b4a2238f7245ecec4875`
- 원본 커밋: `8e6d09b1b346b0a0e603714a8ed570daaa78e561`

<a id="version-1-1-2"></a>
## 버전 1.1.2

### 변경 사항

고정 의존성을 새 조향 입력 버전에 맞췄습니다. 이전 버전과 diff 본문은 바이트 단위로 동일합니다.

### 의존성

`vehicle-ui@1.3.1`, `steering-angle-source@1.3.7`

### 안전 영향

기능 및 안전 로직 변경은 없습니다.

### 검증 결과

이전 버전의 패치 본문과 대조했습니다. 실기기 검증은 수행하지 않았습니다. Dev 배포에는 별도의 신뢰된 JetLink 호환성 계약 등록이 필요합니다.

### 실제 패치 파일

- [`1.1.2.patch`](../../narupilot/patches/versions/jetlink/1.1.2.patch)
- SHA-256: `b1d5daae756393cbbb1aa84b4a8c33be7a83e635c90d68c3b6bcb9a4b1ebbc9d`
- 원본 커밋: `26cc60ecc523eef38a0a270ce756a6bd7d04f7da`

<a id="version-1-1-3"></a>
## 버전 1.1.3

### 변경 사항

상류 HUD의 SHADOW_ALPHA 추가와 호환되도록 hud_renderer.py 패치의 문맥만 두 줄로 좁혔습니다. 추가·삭제 코드는 유지합니다.

### 의존성

`vehicle-ui@1.3.1`, `steering-angle-source@1.3.7`

### 안전 영향

기존 기능과 차량 제어 정책은 유지합니다. 새 상류 모델 소비자는 별도 계약으로 검증합니다.

### 검증 결과

3c60e59 기준 제품 코드가 기존과 동일하며 273a337에서도 전체 Dev 패치를 순서대로 적용했습니다. 실기기 미검증입니다.

### 실제 패치 파일

- [`1.1.3.patch`](../../narupilot/patches/versions/jetlink/1.1.3.patch)
- SHA-256: `a0f1b580f639bd17bc3c9858f27aaa528c38b9430b25346cf29c2ba71bcd20eb`
- 원본 커밋: `1b5634e71a16192dda9d46f1185d5d2baf5c0e11`

<a id="version-1-1-4"></a>
## 버전 1.1.4

### 변경 사항

조향각 소스 변경에 맞춰 고정 의존성을 갱신했습니다. 이전 버전과 패치 diff 본문이 동일합니다.

### 의존성

`vehicle-ui@1.3.1`, `steering-angle-source@1.3.8`

### 안전 영향

기능과 안전 정책 변경이 없습니다.

### 검증 결과

두 기준 트리의 패치 본문과 고정 의존성을 대조했습니다. 실기기 시험은 수행하지 않았습니다. 배포 전 신뢰된 운영 브랜치에서 새 버전의 호환성 계약을 별도로 검토해야 합니다.

### 실제 패치 파일

- [`1.1.4.patch`](../../narupilot/patches/versions/jetlink/1.1.4.patch)
- SHA-256: `e965f88301bb57f273d453211bd29ff6f0bc67837ad23536cc89ba66074ab3f5`
- 원본 커밋: `aa4c936f11f7a7d9453420012c6665884763d93d`

<a id="version-1-1-5"></a>
## 버전 1.1.5

### 변경 사항

고정된 조향 소스 의존성을 갱신했습니다. 기능 패치 본문은 이전 버전과 동일합니다.

### 의존성

`vehicle-ui@1.3.1`, `steering-angle-source@1.3.9`

### 안전 영향

제어 알고리즘 및 안전 정책 변경 없음.

### 검증 결과

이전 버전과 diff 본문 바이트 일치. 실차 시험 미수행.

### 실제 패치 파일

- [`1.1.5.patch`](../../narupilot/patches/versions/jetlink/1.1.5.patch)
- SHA-256: `393756e08c249a72b354b768acfdfaa3bd24ed7817634a928548391fdfcd12e1`
- 원본 커밋: `017c3cac81d0bdfb7325c6f3352f9fb8a25e4d9b`

<a id="version-1-1-6"></a>
## 버전 1.1.6

### 변경 사항

고정된 조향 소스 의존성을 갱신했습니다. 기능 패치 본문은 이전 버전과 동일합니다.

### 의존성

`vehicle-ui@1.3.1`, `steering-angle-source@1.3.10`

### 안전 영향

제어 알고리즘 및 안전 정책 변경 없음.

### 검증 결과

이전 버전과 diff 본문 바이트 일치. 실차 시험 미수행.

### 실제 패치 파일

- [`1.1.6.patch`](../../narupilot/patches/versions/jetlink/1.1.6.patch)
- SHA-256: `7ae4282542b4e445c7ba370e0b43f331219f74ba6469f5a44c28d6e99bd8a2a9`
- 원본 커밋: `1a7afd34a6a30e06c86b775e9de4bdfafc4c44a2`

<a id="version-1-1-7"></a>
## 버전 1.1.7

### 변경 사항

SunnyLink에 JetlinkLink 연결 설정을 추가합니다. 0은 끄기(기본), 1은 USB, 2는 iOS입니다. SDK와 AGNOS 가용성, 오프로드, 비제어 및 허용된 정수값을 확인합니다. USB 전원 경고를 표시합니다. iOS에서만 직결 휴대폰 충전(JetlinkChargePhone, 기본 꺼짐)을 설정할 수 있습니다. 케이블을 다시 연결해야 하며 기종에 따라 연결이 끊어질 수 있습니다. 모델 선택은 기존 관리자가 담당합니다. 외부 추론·ADB 소유권 처리는 그대로 유지합니다.

### 의존성

`vehicle-ui@1.4.0`, `steering-angle-source@1.3.11`

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.1.7.patch`](../../narupilot/patches/versions/jetlink/1.1.7.patch)
- SHA-256: `83c5c4475c002bf2f9e1b8978a40aad5bad9ffc7b7f8c62c0d451ae1749516bd`
- 원본 커밋: `84cf0cf25ed869f68578cd480805cd994f3bea7b`

<a id="version-1-1-8"></a>
## 버전 1.1.8

### 변경 사항

Vehicle UI 1.4.1에 맞춰 의존 버전을 고정합니다. 이전 버전의 기능 패치 본문은 동일합니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`

### 안전 영향

기존 주행 제어·학습 알고리즘, 안전 제한 및 운전자 모니터링을 변경하지 않습니다.

### 검증 결과

패치 스택 재생과 설정 회귀 시험을 수행했습니다. 실제 SunnyLink 서버 및 차량·기기 검증은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.1.8.patch`](../../narupilot/patches/versions/jetlink/1.1.8.patch)
- SHA-256: `65ad24139b08258293be096f8587380fda0da8b1a7e575fce5e6333fd51fabb0`
- 원본 커밋: `e7b6d6e505c5322c5268cf4da324740052f96250`

<a id="version-1-1-9"></a>
## 버전 1.1.9

### 변경 사항

Vehicle·조향각 의존 버전을 갱신합니다. `params_keys.h`에 패치를 적용할 때 주변 운전석 키의 유무에 의존하지 않도록 합니다. 실제 추가·삭제한 줄과 SDK 커밋은 같습니다.

### 의존성

`vehicle-ui@1.4.2`, `steering-angle-source@1.3.13`

### 안전 영향

외부 추론 전환, USB 소유권, 로컬 복귀와 호환성 검사는 그대로 유지합니다. 새 패치 해시는 별도의 운영 계약 검토 대상입니다.

### 검증 결과

기존 Dev 원본 `5a8d2ec8418f53834b002d0b6aff37d6d3c90ea1`에서 선언한 선행 패치와의 독립 재생, 이 패치와 후속 의존 패치 제거 후 재생, 전체 제품 트리 동일성 검사를 통과했습니다. 실기기 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.1.9.patch`](../../narupilot/patches/versions/jetlink/1.1.9.patch)
- SHA-256 `7034250e0993773d86413915ab9715fb6c89746b0024e03871b49a43d8967c74`
- 원본 커밋 `93fca52690abbb3f1201b6c726cd1c3413e4400b`

<a id="version-1-1-11"></a>
## 버전 1.1.11

### 변경 사항

로컬 전용 설정 보호와 기존 JetLink 공개 키 제한을 함께 적용합니다. 패치 문맥에서 운전자 위치 설정 의존성을 제거했습니다. 기존 SDK, 어댑터 및 통합 모델 소비자 바이트는 유지합니다. 1.1.10은 독립 재생에 실패한 미배포 검토본입니다.

### 의존성

`vehicle-ui@1.4.2`, `steering-angle-source@1.3.14`

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

승인 원본과 기존 Dev의 변경 경로를 대조합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.1.11.patch`](../../narupilot/patches/versions/jetlink/1.1.11.patch)
- SHA-256 `7ed3c734954eb9063ca41fa2ef30b203c5d9e1296c503df9e8717d75eed27e19`
- 원본 커밋 `1e1ee9cda9528e7a49ef408fd931a918c0391b18`

<a id="version-1-1-12"></a>
## 버전 1.1.12

### 변경 사항

제품 diff를 그대로 유지하고 `jetlink@1.1.11`의 선행 버전만 갱신합니다.

### 의존성

`vehicle-ui@1.4.3`, `steering-angle-source@1.3.15`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.1.12.patch`](../../narupilot/patches/versions/jetlink/1.1.12.patch)
- SHA-256 `597b96d3bf0f089362bb9de125001fb2de55d61b8989ca3f7a1f1f708992568b`
- 원본 커밋 `0c4a6cba163071bcf220ec9d1f3bac04cf2d3771`

<a id="version-1-1-13"></a>
## 버전 1.1.13

### 변경 사항

제품 diff를 그대로 유지하고 `jetlink@1.1.12`의 선행 버전만 갱신합니다.

### 의존성

`vehicle-ui@1.4.4`, `steering-angle-source@1.3.16`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.1.13.patch`](../../narupilot/patches/versions/jetlink/1.1.13.patch)
- SHA-256 `2bac18acfa372baa91b184afcab56582b5987c223fa5b57ce73b83575d1cb4a0`
- 원본 커밋 `fac72b3c619e29cdf92042c0976dfc92988386ef`
