<!-- patch-doc
id: 0001-branding
category: product
name: narupilot UI 워드마크
summary: 기본·sunnypilot 홈, 화면 보호기와 소프트웨어 삭제 메뉴의 표시명을 narupilot으로 통일합니다.
-->

# 0001-branding — narupilot UI 워드마크

Comma Four에서 사용자가 직접 보는 일부 제품명을 `narupilot`으로 표시하는 제품 패치입니다. sunnypilot 기반 버전, 내부 식별자, 주행 화면 및 차량 동작은 변경하지 않습니다.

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

부팅 로고, 온보딩, 이용약관, sunnylink, 내부 식별자, 주행 화면, 차량 제어 및 안전 정책은 범위에 포함하지 않습니다.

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

정적 UI 문자열과 글꼴만 바꿉니다. 차량 제어, 운전자 모니터링, 안전 제한, 센서 입력, 파라미터 및 주행 화면은 수정하지 않습니다. 이 패치는 실기기 적격성을 부여하지 않으며 설치·배포 게이트는 별도 증거가 있을 때까지 차단됩니다.

### 검증 결과

- 카탈로그 SHA-256과 실제 patch 바이트가 일치합니다.
- PR #3의 Linux 렌더링 검증은 실제 `MiciHomeLayout`, `MiciHomeLayoutSP`, 화면 보호기 인스턴스를 확인하고, 화면 보호기의 이동과 경계 내 유지 여부를 검사했습니다. manifest와 스크린샷은 [Actions 실행 #48253936720](https://github.com/narupilot/narupilot/actions/runs/48253936720)에 연결됩니다.
- 이후 dev/stable 채널 검증은 후보별 replay 및 Linux·ARM64/AGNOS 실행에서 확인합니다. 렌더링·CI 성공은 실기기 승인과 다릅니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/0001-branding/1.0.0.patch)
- SHA-256: `a5dc1711bda7a5b9067e2dbd7ba5a855884f410c3d97249879c4817cfa279b9c`
- 원본 커밋: `7892ef827a7be3f86205ee77cd4599aae2d72d63`
