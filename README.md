# narupilot

`narupilot`은 [sunnypilot](https://github.com/sunnypilot/sunnypilot)을 직접 업스트림으로 삼아 한국 시장과 현대·기아차에 초점을 두고 개발하는 독립 프로젝트입니다. 기반 코드는 [comma.ai openpilot](https://github.com/commaai/openpilot)에서 이어집니다.

초기 기준선은 sunnypilot `master`의 `06cb6648da62c769298699260cc43589b15434cd`입니다(2026-12-08 확인). 이 저장소는 GitHub 공식 Fork가 아니라 별도 공개 저장소이며, 해당 커밋의 전체 Git 계보와 기존 파일·라이선스 고지를 유지합니다. 프로젝트 초기화에서는 제품 기능, 안전 정책, 주행 모델 및 차량 제어를 변경하지 않았습니다.

## 프로젝트 방향

- 순정 openpilot의 사용자 경험을 최대한 유지합니다.
- 한국의 도로·사용 환경과 현대·기아차 지원을 우선 검토합니다.
- 업스트림 변경을 작은 단위로 통합하고 회귀 여부를 검증합니다.
- 기존 안전 정책과 차량 제어는 근거와 검증 없이 바꾸지 않습니다.
- 자체 작성 README와 기술 문서는 한국어를 기본으로 합니다.

## 브랜치

- `upstream`: sunnypilot의 신규 staging 배포에 대응하는 원본 소스 커밋을 자동 추적
- `dev`: 승인된 패치와 개발 중인 패치를 적용하는 개발 채널
- `main`: 승인된 정확한 패치 버전만 적용하는 안정 채널 및 GitHub 기본 브랜치

신규 staging 배포의 원본 master SHA를 확인하고, dev와 stable의 고정 패치 집합을 독립적으로 재생·검증하도록 설계합니다. 자체 변경은 버전, SHA-256, 의존성, 승인 상태가 기록된 `narupilot/patches/catalog.json`과 `dev.series`·`stable.series`에서 선택합니다. 재생 검증 도구는 구현되어 단위 테스트와 초기 기준선 검증을 통과했습니다.

상속된 sunnypilot 워크플로 20개는 내용을 그대로 보존해 `.github/workflows/inherited-disabled/`에 보관하고, 검토 경로와 보관본 SHA-256을 `narupilot/patches/suppressed-upstream-workflows.json`에 기록합니다. GitHub Actions는 아직 저장소 전체에서 비활성화되어 있습니다. narupilot 전용 자동화는 구현·검토 중이며, 원격 자동 실행과 게시를 완료한 상태가 아닙니다. ARM64/AGNOS 빌드, 모델 게시 및 실제 기기 설치·업데이트 경로는 활성화하지 않았고 차량 적격성도 검증되지 않았습니다.

동기화, 채널별 검증, LFS 및 자동화 운영 계약은 [`docs/upstream-policy.md`](docs/upstream-policy.md)를 참고하세요.

## 설치와 개발

차량 장착, 지원 차량, 설치 방법은 sunnypilot의 [사용자 문서](https://docs.sunnypilot.ai/)와 [커뮤니티 포럼](https://community.sunnypilot.ai/)을 확인하세요. 이 저장소는 안전이 검증된 제품이나 독립적인 차량 설치 지침을 제공하지 않습니다.

개발 기준선은 sunnypilot의 Python 3.12 및 `uv` 환경을 따릅니다. 이력 복제에는 LFS 자동 다운로드를 사용하지 않았습니다. LFS 포인터는 현재 Hugging Face `sunnypilot/sunnypilot-lfs`를 참조하며, 저장소를 빌드하거나 관련 자산을 사용할 때 해당 서비스에 읽기 접근이 필요할 수 있습니다. LFS 업로드는 수행하지 마세요.

## 사용자 데이터

기반 소프트웨어는 기본 설정에서 주행 데이터를 comma 서버로 업로드할 수 있습니다. 도로 방향 카메라, CAN, GPS, IMU, 자력계, 온도 센서, 충돌 정보와 운영체제 로그가 기록될 수 있습니다. 운전자 방향 카메라와 마이크는 설정에서 명시적으로 동의한 경우에만 기록됩니다. 데이터 수집은 설정에서 끌 수 있습니다. 사용자는 관련 서비스와 데이터 처리 조건을 직접 확인해야 합니다. narupilot 초기화는 이 동작을 변경하지 않았습니다.

## 라이선스와 고지

원본 `LICENSE` 파일 및 모든 커밋의 저작권·라이선스 고지를 그대로 보존합니다. sunnypilot은 MIT License로 배포되며, 이 저장소에는 comma.ai의 openpilot에서 파생된 코드도 포함되어 있습니다. 자세한 조건은 [`LICENSE`](LICENSE)와 각 파일의 고지를 확인하세요.

원본 openpilot 고지와 면책 문구를 보존하기 위해 아래에 원문을 함께 둡니다.

> openpilot is released under the MIT license. Some parts of the software are released under other licenses as specified.
>
> Any user of this software shall indemnify and hold harmless Comma.ai, Inc. and its directors, officers, employees, agents, stockholders, affiliates, subcontractors and customers from and against all allegations, claims, actions, suits, demands, damages, liabilities, obligations, losses, settlements, judgments, costs and expenses (including without limitation attorneys’ fees and costs) which arise out of, relate to or result from any use of this software by user.
>
> **THIS IS ALPHA QUALITY SOFTWARE FOR RESEARCH PURPOSES ONLY. THIS IS NOT A PRODUCT.
> YOU ARE RESPONSIBLE FOR COMPLYING WITH LOCAL LAWS AND REGULATIONS.
> NO WARRANTY EXPRESSED OR IMPLIED.**

이는 연구용 알파 소프트웨어이며 제품이 아닙니다. 현지 법규 준수 책임은 사용자에게 있고, 명시적·묵시적 보증은 제공되지 않습니다. 주행 보조 기능에 의존하지 말고 항상 운전자가 주행을 감독해야 합니다.

## upstream 커뮤니티

- sunnypilot [문서](https://docs.sunnypilot.ai/)
- sunnypilot [커뮤니티](https://community.sunnypilot.ai/)
- sunnypilot [후원](https://github.com/sponsors/sunnyhaibin)
- comma.ai [connect](https://connect.comma.ai/)
