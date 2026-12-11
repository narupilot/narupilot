# NaruPilot 실험: 별도 Mirror 송출기 연결

이 브랜치는 정식 `dev-source` / `dev` / stable 패치 목록에 들어가지 않는다.
UI 캡처와 MICI 설정은 **빌드 준비 시점에** 고정된 Mirror 커밋의 소스를 가져와
로컬 Python 모듈로 import한다. 부팅 중 GitHub 접속, 자동 다운로드, 임의 경로 추가는 없다.

NaruPilot 쪽에는 렌더러와 설정 화면의 연결만 둔다. WebRTC, 인코더, 설정 상태와
서비스 수명은 별도의 Mirror Sender가 계속 소유한다. 이번 실험은 두 UI 파일과
고정된 다섯 개 연결 모듈만 포함한다. 송출기 설치·서비스 등록·자동 시작·기기 실행,
카메라나 녹화 프로세스 변경, 권한 변경은 수행하지 않는다.

**로컬 소스 검토용.** 기기가 아닌 깨끗한 NaruPilot 스크래치 체크아웃에서 실행한다.
Mirror 쪽 작업 트리는 사용하지 않으며, 정확한 커밋의 Git 객체만 읽는다.
NaruPilot 렌더러·설정 소스가 검토한 두 Git blob과 다르거나 기존 연결 파일이 있으면
오류로 중단한다. 공식 빌드 및 배포 워크플로는 변경하지 않는다.

```sh
python3 experiments/mirror-sender/render_patch.py \
  --target /path/to/narupilot-scratch --mirror /path/to/mirror \
  > /tmp/narupilot-mirror-experiment.patch
git -C /path/to/narupilot-scratch apply --check /tmp/narupilot-mirror-experiment.patch
```

다음 검증은 기존 수동 승인 경계를 유지한 채 나루파일럿용 Sender 패키지와
정확한 대상 계약을 연결하는 것이다. 이 패치의 생성·적용 성공은 설치 또는
실기기 송출 성공을 의미하지 않는다.
