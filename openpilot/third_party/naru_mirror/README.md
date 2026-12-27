# NaruPilot Mirror 송신기 소스

[NaruPilot Mirror의 5e82f95](https://github.com/narupilot/mirror/tree/5e82f95e1eee663c58284423256a875ae694c4d5)에서
`comma/`의 로컬 미디어 형식과 `zoompilot/`의 캡처·인코딩·제어 구성 요소를 가져왔습니다.
NaruPilot 패키지 경로, manager가 관리하는 Wi-Fi 세션, 운전자 영상 동의 세대 및 네 개 영상의 인코딩 한도를 적용했습니다.
Go 송신기와 V4L2 도우미는 같은 원본에서 가져와 `openpilot/narupilot/mirror_sender/`에서 빌드합니다.

[Mirror 07d937f](https://github.com/narupilot/mirror/tree/07d937f4b51f21a46a3117bee8051fd371fde8fd)의 캡처·인코딩·전송 최적화와 브라우저 재생 복구를 반영했습니다.
NaruPilot의 카메라 동의 확인, 세션 잠금과 채널별 송출 주기는 유지합니다.
