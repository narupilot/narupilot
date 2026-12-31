<!-- patch-doc
id: 0001-branding
category: product
name: narupilot UI 워드마크
summary: 기본·sunnypilot 홈, 화면 보호기, 소프트웨어 삭제 메뉴와 Mici 초기 교육의 제품명을 narupilot으로 통일합니다.
-->

# 0001-branding — narupilot UI 워드마크

Comma Four에서 사용자가 직접 보는 제품명을 `narupilot`으로 표시하는 제품 패치입니다. sunnypilot 기반 버전, 내부 식별자, 주행 화면 및 차량 동작은 변경하지 않습니다.

## 개발 목적

기본 홈, sunnypilot 모드 홈, 화면 보호기, 소프트웨어 삭제 메뉴의 이름을 `narupilot`으로 맞춥니다. 순정 openpilot과 같은 Inter Bold 디스플레이 서체를 홈 워드마크에 사용합니다.

## 작동 원리

기존 Mici 홈 레이아웃의 `UnifiedLabel` 문구와 글꼴 설정, 화면 보호기 위젯의 문구와 글꼴, 소프트웨어 삭제 메뉴의 사용자 표시 문구만 바꿉니다. 새 브랜드 상수·추상화·이미지 자산·제품 버전 체계는 추가하지 않습니다.

## 변경 범위

| 파일 | 변경 |
| --- | --- |
| `openpilot/selfdrive/ui/mici/layouts/home.py` | 기본 홈 워드마크. 96px `FontWeight.DISPLAY` 유지 |
| `openpilot/selfdrive/ui/sunnypilot/mici/layouts/home.py` | sunnypilot 홈 워드마크를 96px `FontWeight.DISPLAY`로 표시 |
| `openpilot/system/ui/sunnypilot/widgets/screen_saver.py` | 제품명과 서체만 변경. 크기·이동·닫기 동작 유지 |
| `openpilot/selfdrive/ui/mici/layouts/settings/software.py` | 삭제 메뉴의 표시명을 변경하고 동작은 유지 |

버전 1.0.0에서는 부팅 로고, 온보딩, 이용약관, sunnylink, 내부 식별자, 주행 화면, 차량 제어 및 안전 정책을 변경하지 않았습니다. 1.1.0은 Mici 온보딩의 제품 표시명과 삭제 설명만 확장하며, 기존 서비스명·약관 링크·동의 조건 및 안전 동작은 보존합니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

- 기본 홈과 sunnypilot 모드 홈 워드마크를 `narupilot`으로 표시합니다. 두 화면은 96px `FontWeight.DISPLAY`를 사용합니다.
- 화면 보호기 이름과 서체를 바꾸되 Comma Four Mici 50px, 기타 화면 200px 크기, 이동 및 닫기 동작을 유지합니다.
- 소프트웨어 삭제 메뉴의 표시 제품명을 바꿉니다.
- 안정 승인 기록은 카탈로그에 보존되어 있습니다. 승인과 실제 채널 릴리스 게시 상태는 별개입니다.

### 의존성

없음.

### 안전 영향

정적 UI 문자열과 글꼴만 바꿉니다. 차량 제어, 운전자 모니터링, 안전 제한, 센서 입력, 파라미터 및 주행 화면은 수정하지 않습니다. 이 패치의 UI 검증은 실기기 시험을 대신하지 않습니다. 게시에는 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)을 적용합니다.

### 검증 결과

- 카탈로그 SHA-256과 실제 patch 바이트가 일치합니다.
- PR #3의 Linux 렌더링 검증은 실제 `MiciHomeLayout`, `MiciHomeLayoutSP`, 화면 보호기 인스턴스를 확인하고, 화면 보호기의 이동과 경계 내 유지 여부를 검사했습니다. manifest와 스크린샷은 [Actions 실행 #48253936720](https://github.com/narupilot/narupilot/actions/runs/48253936720)에 연결됩니다.
- 이후 dev/stable 채널 검증은 후보별 replay 및 Linux·ARM64/AGNOS 실행에서 확인합니다. 렌더링·CI 성공은 실기기 승인과 다릅니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/0001-branding/1.0.0.patch)
- SHA-256: `a5dc1711bda7a5b9067e2dbd7ba5a855884f410c3d97249879c4817cfa279b9c`
- 원본 커밋: `7892ef827a7be3f86205ee77cd4599aae2d72d63`

<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

- 1.0.0의 홈, 화면 보호기 및 삭제 메뉴 브랜딩을 모두 유지합니다.
- Mici 초기 교육의 환영, 주의사항, 활성화, 차선 변경, 속도 제어 및 운전자 모니터링 안내에 narupilot 제품명을 적용합니다.
- 소프트웨어 삭제 설명의 제품명을 narupilot으로 표시합니다. sunnypilot 이용약관의 실제 출처, SunnyLink 및 comma 데이터 제공처 표기는 유지합니다.

### 의존성

없음. 1.0.0을 대체하는 완전한 패치입니다.

### 안전 영향

표시 문자열만 추가 변경합니다. 운전자 모니터링 진행 조건, 이용약관 동의 조건, 데이터 수집 설정, 차량 제어 및 안전 제한을 변경하지 않습니다.

### 검증 결과

원격 원본 커밋과 변경 경로 및 diff를 확인했습니다. Linux 패치 재생, 렌더링 및 회귀 검증은 해당 dev-source PR에서 수행하며 실제 기기 설치·초기 교육·재부팅·주행은 별도로 확인해야 합니다.

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/0001-branding/1.1.0.patch)
- SHA-256: `357b0c095b83adc4bba7fd710e42b7d91552d096a3883292631c53727119f8ce`
- 원본 커밋: `f3af9cb94ec6a2423d987bedfc969197ed5b8bc1`

<a id="version-1-1-1"></a>
## 버전 1.1.1

### 변경 사항

새 Bluetooth 상태 아이콘과 기존 Mici 제품명이 함께 유지되도록 홈 화면 패치의 문맥을 갱신합니다.

### 의존성

없음

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

승인 원본과 기존 Dev의 변경 경로를 대조합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.1.1.patch`](../../narupilot/patches/versions/0001-branding/1.1.1.patch)
- SHA-256 `19b5199ba41ee12060b27a610b7532700e7c8b88c763ef07dd415494db85eddb`
- 원본 커밋 `21f2f0b9853c3745c0d8c03f443603a9e09255bc`
