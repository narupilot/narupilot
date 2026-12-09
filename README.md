# narupilot

`narupilot`은 [sunnypilot](https://github.com/sunnypilot/sunnypilot)을 직접 업스트림으로 삼는 독립 프로젝트입니다. 기반 코드는 [comma.ai openpilot](https://github.com/commaai/openpilot)에서 이어집니다. 순정 openpilot의 사용 경험을 최대한 유지하면서 한국 환경과 현대·기아차 지원을 우선합니다.

개발자는 패치 카탈로그를 통해 변경을 제안하고, 관리자는 업스트림 수용과 채널 운영을 맡습니다. 저장소 구조, 정책, 실제 개발 절차 및 운영 상태는 아래 문서를 기준으로 확인합니다.

## 시작하기

- 개발 에이전트 진입점: [AGENTS.md](AGENTS.md)
- 개발·패치 제작과 dev PR: [패치 개발 안내](docs/patch-development.md)
- 브랜치·패치·업스트림·채널 정책: [업스트림 정책](docs/upstream-policy.md)
- Actions 운영·장애 대응·현재 hold: [운영 안내](docs/operations.md)

Python 개발 환경은 sunnypilot 저장소의 고정 설정을 따릅니다. 제품 설치 지침이나 자체 차량 적격성 승인을 제공하는 저장소가 아닙니다. 최신 검증·hold 상태는 변경될 수 있으므로 운영 안내와 신뢰된 GitHub Actions 실행을 확인하세요.

## 사용자 데이터와 안전 고지

기반 소프트웨어는 기본 설정에서 주행 데이터를 comma 서버로 업로드할 수 있습니다. 도로 방향 카메라, CAN, GPS, IMU, 자력계, 온도 센서, 충돌 정보와 운영체제 로그가 기록될 수 있습니다. 운전자 방향 카메라와 마이크는 설정에서 명시적으로 동의한 경우에만 기록됩니다. 데이터 수집은 설정에서 끌 수 있습니다. 사용자는 관련 서비스와 데이터 처리 조건을 직접 확인해야 합니다. narupilot 초기화는 이 동작을 변경하지 않았습니다.

이 프로젝트는 연구·개발용 소프트웨어입니다. 운전자는 항상 주행을 감독하고 차량을 제어할 책임이 있습니다. 일반 CI 또는 사전 빌드 검증만으로 특정 차량의 실기기 배포 적격성을 보장하지 않습니다.

## 라이선스와 원본 고지

원본 `LICENSE`와 파일별 라이선스·저작권 고지를 보존합니다. sunnypilot은 MIT License로 배포되며, 일부 코드는 openpilot 및 별도 라이선스를 포함합니다. 자세한 조건은 [`LICENSE`](LICENSE)와 각 파일의 고지를 확인하세요.

> openpilot is released under the MIT license. Some parts of the software are released under other licenses as specified.
>
> Any user of this software shall indemnify and hold harmless Comma.ai, Inc. and its directors, officers, employees, agents, stockholders, affiliates, subcontractors and customers from and against all allegations, claims, actions, suits, demands, damages, liabilities, obligations, losses, settlements, judgments, costs and expenses (including without limitation attorneys’ fees and costs) which arise out of, relate to or result from any use of this software by user.
>
> **THIS IS ALPHA QUALITY SOFTWARE FOR RESEARCH PURPOSES ONLY. THIS IS NOT A PRODUCT.**
> **YOU ARE RESPONSIBLE FOR COMPLYING WITH LOCAL LAWS AND REGULATIONS. NO WARRANTY EXPRESSED OR IMPLIED.**

## 커뮤니티

- sunnypilot [문서](https://docs.sunnypilot.ai/)
- sunnypilot [커뮤니티](https://community.sunnypilot.ai/)
- sunnypilot [후원](https://github.com/sponsors/sunnyhaibin)
- comma.ai [connect](https://connect.comma.ai/)
