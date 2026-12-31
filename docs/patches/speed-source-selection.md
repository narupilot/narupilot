<!-- patch-doc
id: speed-source-selection
category: product
name: 속도 소스 선택
summary: 차량별 계기판 속도를 추정하고 지원하는 아이오닉 5의 Dev 소프트웨어 크루즈에서도 선택 속도를 사용합니다.
-->

# speed-source-selection — 속도 소스 선택

## 개발 목적

차량마다 다른 순정 계기판의 표시 규칙을 고분해능 휠 속도로 재현합니다. 차량마다 계수가 다른 것은 학습할 대상입니다. 플랫폼의 평균 정확도는 개별 차량의 적용 자격을 결정하지 않습니다.

## 작동 원리

속도 소스 선택과 무관하게 확인된 CAN 레이아웃에서 관측합니다. 계기판을 선택하면 유효 표본부터 임시 보정을 사용하고 현재 속도 구간에서 별도 검증을 통과하면 개인화로 전환합니다. 지원 차량의 휠 선택은 vEgo를 사용합니다. 서비스 장애 시 기존 HUD 처리로 돌아갑니다. 변경은 정차 및 제어 해제 등 기존 설정 조건을 따릅니다.

## 변경 범위

speedd 관측 프로세스, speedStateSP, SpeedSource, HUD 세 경로, Dev 크루즈 속도 비교, Mici와 한국어 번역, 데이터 추출·평가 및 시험입니다. 1.8.0부터 1.10.0까지 이 패치에 포함했던 공통 식별 모듈은 1.10.1부터 `vehicle-identity`가 제공합니다. 이전 구조로 복원할 때는 두 공급자가 같은 파일을 추가하지 않도록 `driver-side`와 함께 시리즈 조합을 검증합니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

플랫폼별 복수 초기 모델, 차량 자체 학습, 다음 주행에서의 적용 심사, 비정상 입력 차단 및 독립 캐시를 추가합니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`

### 안전 영향

읽기 전용 CAN 입력입니다. vEgoRaw, vEgo, vEgoCluster, 크루즈 설정과 실차 제어 입력을 쓰지 않습니다. 지연은 학습 정렬에만 사용합니다. F 역변환은 시험에서만 설정·조정·재개, 제한, 개입, 정차·재출발, 추종과 모델 변경을 다룹니다. 순정 SCC는 차량의 설정 속도를 유지하며 소프트웨어 종제어도 기존 환산을 유지합니다. 실제 목표 속도 변경은 별도 검증과 승인이 필요합니다.

### 검증 결과

합성 시차·잡음·히스테리시스·분포 변화, 3회 주행, 복원과 교차 차량 캐시, CRC와 카운터, 저속·역주행·슬립 조건, UI 인터록과 모의 크루즈 시험을 포함합니다. 실기기와 계기판 영상 동기 비교, 실제 폐루프 및 성능 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.0.0.patch)
- SHA-256 `12a74d88e3c89575015ec6a47009bb1e976fc618d2a65dbde49c52796a26879b`
- 원본 커밋 `e1c84a3fab83a13ddbbf8ff395bb0d5d6dc70eb7`

## 개인화 전환과 적용 제한

[torqued의 초기화와 복원](https://github.com/narupilot/narupilot/blob/d5494141ed1ff5da7fde6aec0e29f086084097e5/openpilot/selfdrive/locationd/torqued.py)은 조향 토크 8구간의 표본을 각각 1,500개로 제한합니다. 일반 로그의 구간별 최소치는 100/300/500/500/500/500/300/100개이고 총 4,000개 조건과 2,000개 추정 표본을 구분합니다. 계산 가능하면 추정치를 보고하되 유효해야 필터를 갱신합니다. 차량·튜닝 종류·마찰·횡가속 계수·버전이 맞아야 캐시를 복원하고 유효한 과거 필터값과 학습 표본을 구별합니다. 필터 감쇠는 50에서 250까지 증가합니다. qlog와 확장 설정의 조건은 별도입니다.

[speedd 학습기](https://github.com/narupilot/narupilot/blob/d5494141ed1ff5da7fde6aec0e29f086084097e5/openpilot/selfdrive/locationd/speed_data/learner.py)는 이 구분을 속도 관측에 적용합니다.

1. **초기 추정** — 첫 유효 창에서 60개 이상, 폭 8 km/h 이상의 겹치는 관측으로 양자화 반 폭 밖의 평균 오차가 0.3 미만이고 차순위보다 0.15 초과 우수한 모델을 선택합니다. 동률·미지원 구간은 자체 학습합니다. 초기 모델 가중치는 5로 한 창 최대 10보다 작고, 단독 표시 권한은 없습니다.
2. **학습** — 3~150 km/h 내 300개 관측 창에서 동적 표본으로 0~600 ms를 10 ms 간격으로 탐색합니다. 최대 12개 추정의 표준편차가 60 ms를 넘으면 중지합니다. 10 km/h 구간에서 가감속별 양자화 경계의 중심을 평균하고 누적 가중치에 따라 갱신 폭을 줄입니다. 기울기가 양수인 연속 세 매듭 이상만 허용합니다. 결측 구간을 건너뛰거나 외삽하지 않습니다.
3. **독립 검증** — 두 주행을 거친 후보와 지연을 고정하고 다음 주행에서 학습 갱신 전에 평가합니다. 최소 3회 주행, 지연 추정 4개, 검증 300개, 모든 매듭별 학습 가중치 20과 검증 표본 20개가 필요합니다. 최근 변화량이 약 0.053 km/h 이하이고 동결 후보와 차이가 0.25 km/h 이하, 지연 변화 60 ms 이하일 때만 통과합니다. 진행률과 전체 구간 충족률은 별도 지표입니다.
4. **적용** — 일치율 95% 이상, 평균 절대 오차 0.05 km/h 이하, 최대 한 표시 단위 이내를 모두 요구합니다. 원시값과 현재 환산값 차이가 1.5 표시 단위를 초과하거나 신호가 끊기면 사용하지 않습니다. 큰 오차 누적 또는 최근 100개 오차 합계 40단위 초과 시 재학습합니다. 학습 중인 새 후보는 검증을 통과한 동결 모델을 바로 대체하지 않습니다.
5. **복원** — 차량과 VIN의 해시, 단위, 스키마, 체크섬을 검사하고 손상 시 백업을 시도합니다. VIN을 확인하지 못하면 영속화·적용하지 않습니다. 300초 간격과 종료 시 임시 파일을 교체합니다. 시동 후 새 검증 없이 적용하지 않습니다. 호환되지 않는 스키마는 새로 학습하며 초기화 시 관측기를 정지한 뒤 해당 차량의 /data/speedd 내 json 및 bak 쌍만 분리 보관합니다.

아이오닉 5에서 255~285 ms 부근에 관측이 집중되지만 30 및 325 ms도 관측됐고 Accord는 405~490 ms였습니다. 지연 안정성과 차량별 탐색이 필요한 이유입니다. 가장 큰 아이오닉 5 군집의 다음 주행 일치율은 93.2%였습니다. 기존 차량 가설의 96.61%와 함께 고려해 95%를 잠정 하한으로 정했습니다. 1 km/h 단위 오차가 5%인 경우가 평균 0.05 km/h에 해당하고 0.25는 반올림 경계 반 폭의 절반입니다. 구간별 최솟값과 변화량은 짧은 단일 구간 또는 정속 표본만으로 통과하지 않게 설정한 보수적 설계값입니다. 통계적으로 최적이거나 실차에서 입증된 임곗값으로 간주하지 않습니다.

## 공개 데이터 결과

[commaCarSegments](https://huggingface.co/datasets/commaai/commaCarSegments)의 원시 CAN을 사용했습니다. 아이오닉 5 인덱스 3,594구간과 기기 116개 중 24개 기기를 표집했습니다. 전체 53개 기기 146구간에서 휠 861,147건과 계기 후보 426,377건을 분석했습니다. 기기 수는 독립 차량 수의 대리 지표이며 차량 식별을 보증하지 않습니다. 3개 이상 주행이 있는 기기는 17개였습니다.

### 기기를 하나씩 제외한 검증

행별 수치는 정수 일치율(%), 평균 절대 오차 및 최대 오차(km/h)입니다. 각 기기를 동일 가중하며 지연도 다른 기기에서 추정합니다. 실시간 비율은 당근 구현을 참고한 근사 비교로 같은 시각의 관측에 접근합니다. 265 ms 가설은 0~100 km/h 별도 표본입니다.

|플랫폼|방법|기기|표본|일치율|MAE|최대|
|---|---|---:|---:|---:|---:|---:|
|HONDA_ACCORD|wheel|4|1355|43.64|1.0144|4.828|
|HONDA_ACCORD|offset|4|1355|59.53|0.6782|3.2187|
|HONDA_ACCORD|ratio|4|1355|53.72|0.7714|3.2187|
|HONDA_ACCORD|linear|4|1355|55.81|0.7349|3.2187|
|HONDA_ACCORD|piecewise|4|1355|55.42|0.7409|3.2187|
|HONDA_ACCORD|monotone|4|1355|55.42|0.7409|3.2187|
|HONDA_ACCORD|causal_kf_ratio|4|1355|91.31|0.19|4.828|
|HYUNDAI_IONIQ_5|wheel|23|57460|66.36|0.7356|4.0|
|HYUNDAI_IONIQ_5|offset|23|57460|71.81|0.6544|4.0|
|HYUNDAI_IONIQ_5|ratio|23|57460|73.10|0.6378|4.0|
|HYUNDAI_IONIQ_5|linear|23|57460|37.76|0.9269|4.0|
|HYUNDAI_IONIQ_5|piecewise|23|57460|73.73|0.6326|4.0|
|HYUNDAI_IONIQ_5|monotone|23|57460|73.73|0.6326|4.0|
|HYUNDAI_IONIQ_5|causal_kf_ratio|23|57460|90.43|0.1164|4.0|
|HYUNDAI_IONIQ_5|provisional_ioniq5_265ms|23|60504|17.70|2.1115|4.0|
|HYUNDAI_IONIQ_6|wheel|7|14951|19.42|1.1735|4.0|
|HYUNDAI_IONIQ_6|offset|7|14951|61.61|0.5314|3.0|
|HYUNDAI_IONIQ_6|ratio|7|14951|72.24|0.4154|3.0|
|HYUNDAI_IONIQ_6|linear|7|14951|63.48|0.5042|3.0|
|HYUNDAI_IONIQ_6|piecewise|7|14951|78.84|0.3609|3.0|
|HYUNDAI_IONIQ_6|monotone|7|14951|78.84|0.3609|3.0|
|HYUNDAI_IONIQ_6|causal_kf_ratio|7|14951|91.90|0.0867|3.0|
|KIA_EV6|wheel|11|26101|2.37|1.4943|2.0|
|KIA_EV6|offset|11|26101|82.40|0.1807|2.0|
|KIA_EV6|ratio|11|26101|38.01|0.7129|2.0|
|KIA_EV6|linear|11|26101|81.76|0.1824|1.0|
|KIA_EV6|piecewise|11|26101|93.22|0.0678|1.0|
|KIA_EV6|monotone|11|26101|93.22|0.0678|1.0|
|KIA_EV6|causal_kf_ratio|11|26101|91.22|0.1056|4.0|

GV60은 제외 검증의 공통 범위가 부족했습니다. 상세 매듭·속도대·지연·대체 군집 비교는 [초기 모델 자료](https://github.com/narupilot/narupilot/blob/d5494141ed1ff5da7fde6aec0e29f086084097e5/openpilot/selfdrive/locationd/speed_data/priors.json)에 기록했습니다. 아이오닉 5 두 군집의 중앙 가산값은 0.136과 2.927 km/h이며 각각 18대와 5개 기기입니다. 두 군집에 단위 플래그가 혼재하며 공통 ECU 버전도 있습니다. 연식이나 지역에 임의로 할당하지 않습니다. 아이오닉 6, EV6, GV60의 중앙 가산값은 0.948, 1.484, 1.488 km/h였습니다. GV60 초기 모델의 두 기기 다음 주행 일치율은 1.17%에 불과합니다. 관측 적합도 확인 없이는 신뢰할 수 없습니다. Accord는 자체 관측으로 시작합니다.

고정 비율은 EV6에서 약했고 실시간 비율은 즉시 관측을 사용합니다. 단조 구간 보간은 양의 기울기와 역변환을 검사할 수 있고 지연된 계기 관측 없이 현재 속도에서 평가할 수 있습니다. 모든 차량에서 정확도가 가장 높았다는 뜻은 아닙니다.

### 같은 기기의 다른 주행

초기 추정에 사용된 기기를 포함한 재생입니다. 기존 후보 범위 내 60개 후속 구간 110,482개 표본의 구간별 평균 일치율은 90.15%, MAE 0.0998 km/h, 최대 3 km/h였습니다. 후보를 보유한 구간은 130개, 동결 후보 심사를 시작한 구간은 34개, 종료 시 수치 기준을 충족한 구간은 아이오닉 5 한 개였습니다. 별도 신호 의미 검증을 통과하지 않아 실제 표시 가능 사례는 0개입니다. 축약 데이터는 실차 기어 및 모든 유효성 조건을 포함하지 않습니다. 호스트에서 약 8,772초 분량의 관측 루프 CPU 0.334초, 분석 프로세스 최대 RSS 35.0 MiB였습니다. 장치의 전체 프로세스 비용과 다릅니다.

해당 아이오닉 5의 다섯 번째 주행에서는 동결 검증 표본 586개, 매듭 5~55 km/h, 지연 추정 260~270 ms, 일치율 95.22%, MAE 0.0478 km/h, 최대 오차 1 km/h였습니다. 표시 함수는 신호 의미 미확인으로 값을 반환하지 않았습니다. 후속 주행의 유효 범위 내 110,482개 표본을 정방향·역방향으로 변환한 수치 오차는 1e-9 km/h 미만이었습니다. 이는 크루즈 제어의 실차 검증과 별개입니다. 같은 호스트 프로세스의 메시지 300개 송수신 지연은 중앙값 0.0063 ms, p99 0.0216 ms였습니다.

|후속 주행 구간|표본|구간 평균 일치율|MAE (km/h)|
|---|---:|---:|---:|
|40 km/h 미만|45,225|87.72%|0.1245|
|40~80 미만|58,602|92.62%|0.0738|
|80 이상|6,655|93.74%|0.0626|
|정속 (절대 가속도 0.2 m/s² 미만)|43,930|91.93%|0.0807|
|가속|34,469|89.89%|0.1013|
|감속|32,083|87.51%|0.1277|

### 재현

원본과 기기 식별자는 Git에 넣지 않습니다. 저장소 밖에 database.json과 기기 번호별 파생 배열을 두고 원본은 추출 뒤 폐기합니다. [추출기](https://github.com/narupilot/narupilot/blob/d5494141ed1ff5da7fde6aec0e29f086084097e5/openpilot/selfdrive/locationd/speed_data/fetch.py)의 인덱스 해시 및 스키마 인자와 [Honda 추출기](https://github.com/narupilot/narupilot/blob/d5494141ed1ff5da7fde6aec0e29f086084097e5/openpilot/selfdrive/locationd/speed_data/other.py)의 사용 예를 따릅니다. 첫 두 주행과 Honda는 DATA, 아이오닉 5 추가 주행은 EXTRA에 둡니다. 합성 픽스처는 시험에서 고정 시드로 생성합니다.

```sh
python -m openpilot.selfdrive.locationd.speed_data.priors "$DATA" "$OUTPUT"
python -m openpilot.selfdrive.locationd.speed_data.evaluate "$DATA"
python -m openpilot.selfdrive.locationd.speed_data.replay "$DATA" "$EXTRA"
python -m pytest openpilot/selfdrive/locationd/test/test_speed*.py openpilot/selfdrive/ui/mici/tests/test_mici_speed_source.py
```

## 속도 신호 조사

## 개발 기준 45c6f41

- [차량 인터페이스](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/interfaces.py#L280-L300)는 계기 속도가 처음부터 0이면 vEgo를 대입하고, 이후 히스테리시스와 저속 0 처리를 적용한다. 순항 speedCluster가 0이면 speed로 대체한다. [동일 파일 341–343](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/interfaces.py#L341-L343)의 vEgoRaw는 네 휠 속도 평균 × 단위 변환 × wheelSpeedFactor, vEgo/aEgo는 속도 필터 출력이다. 차량별 직접 파싱 예외가 있다. vEgo는 실측 절대 진실을 보장하지 않는다.
- [화면 속도](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/ui/sunnypilot/onroad/speed_renderer.py#L25-L31)는 vEgoCluster가 한 번이라도 0이 아니면 이를 우선하고, true_v_ego_ui 설정이면 vEgo를 쓴다. 표시 단위 변환 후 [38행](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/ui/sunnypilot/onroad/speed_renderer.py#L37-L44)에서 반올림한다. [기본 HUD](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/ui/onroad/hud_renderer.py#L75-L88)는 계기 우선이다.
- [torqued](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/locationd/torqued.py#L182-L212)는 vEgo를 시간 보간해 횡가속도 = vEgo × yaw_rate − sin(roll) × g 계산 및 학습 속도 조건에 쓴다. [횡제어](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/controls/lib/latcontrol_torque.py#L70-L77)는 곡률 × vEgo² 사용. 속도 교체는 표시를 넘어 제어와 학습에 영향이 있다.
- [cruise.py](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/car/cruise.py#L45-L69)는 자체 순항이면 두 설정 속도를 같게 하고 PCM이면 cruiseState.speed와 speedCluster를 각각 km/h로 변환한다. [card.py](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/car/card.py#L219-L227)가 vCruise/vCruiseCluster를 발행한다. [controlsd](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/controls/controlsd.py#L226-L232)는 후자를 HUD 설정 속도로 변환한다. [SP 종방향 계획](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/sunnypilot/selfdrive/controls/lib/longitudinal_planner.py#L59-L82)은 vCruiseCluster도 속도 제한 보조에 사용한다.

## 비교

- 직접 업스트림 [sunnypilot a5e55a4 torqued](https://github.com/sunnypilot/sunnypilot/blob/a5e55a425449d09d4f977f56d9a513b75b7e183c/openpilot/selfdrive/locationd/torqued.py#L182-L212)와 [HUD](https://github.com/sunnypilot/sunnypilot/blob/a5e55a425449d09d4f977f56d9a513b75b7e183c/openpilot/selfdrive/ui/onroad/hud_renderer.py#L75-L88)는 같은 vEgo 학습 / 계기 우선 표시 구조다. [commaai/openpilot 7b463c9 torqued](https://github.com/commaai/openpilot/blob/7b463c9ba4eef682ba179e5ac24da4110d65d573/openpilot/selfdrive/locationd/torqued.py#L174-L204)와 [HUD](https://github.com/commaai/openpilot/blob/7b463c9ba4eef682ba179e5ac24da4110d65d573/openpilot/selfdrive/ui/onroad/hud_renderer.py#L75-L88)도 동일한 핵심 신호를 사용한다. commaai는 직접 업스트림이 아니다.
- [carrot-wip a9b907f 현대](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/hyundai/carstate.py#L1033-L1040)는 vEgoRaw를 휠 평균에서 구하고 vEgo를 필터링한다([866–867](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/hyundai/carstate.py#L866-L867)). CLU11 속도에 소수 보정을 더하고 단위를 변환한 vEgoCluster를 별도 필터링한다. 정확히 vCluRatio = vEgo / vEgoClu이며 vEgoClu는 필터링된 vEgoCluster이다. 둘 다 3 m/s 초과일 때만 이 비율을 쓰고 그 외 1.0이다. [1235–1239](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/hyundai/carstate.py#L1235-L1239)는 vEgo > 3 및 0.5 < 비율 < 1.2일 때 구간 비율을 저장한다. 이 비율은 GPS 실측 보정의 증거가 아니다. [순항](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/openpilot/selfdrive/car/cruise.py#L65-L74)은 별도 경로다.
- Dev의 opendbc gitlink는 1ed5c23이며 문서의 과거 7892ef8 기준 c9f9841과 구별한다. [현대](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/hyundai/carstate.py#L98-L117)는 휠 파싱과 CLU15 계기 속도를 구분한다. [토요타](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/toyota/carstate.py#L83-L89)는 vEgo × 1.015를 계기로 설정한다. [폭스바겐](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/volkswagen/carstate.py#L120-L125)은 Kombi 계기 신호, [혼다](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/honda/carstate.py#L80-L87)는 변속기/휠 혼합을 사용하며 [147행](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/honda/carstate.py#L140-L147)에 계기 신호 경로가 있다. 차량별 지원 여부와 CAN 신호 검증이 필요하다.

이 절은 소스 대조 결과입니다.

## carrot 필터 계수와 비현대 표본

[carrot 인터페이스 515–524](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/interfaces.py#L515-L524), [544–549](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/interfaces.py#L544-L549), [KF 구현](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/common/simple_kalman.py#L4-L43)을 적용하면 dt=0.01 s, Q=[[0,0],[0,100]], R=0.3, 100회 반복의 K=[0.17406039,1.6592564]이다. 첫 계수는 약 0.17406이지만 단순 지수평활 계수로만 해석하면 안 된다. 상태 갱신은 x0'= (1−K0)x0 + dt*x1 + K0*z, x1'=−K1*x0 + x1 + K1*z이다. 측정 차이가 2 m/s 초과면 상태를 [z,0]으로 재설정한다. 갱신은 호출 주기 기준이며 로그 재표본화가 같은 결과를 보장하지 않는다.

Honda Accord 5개 독립 장치의 [WHEEL_SPEEDS와 CAR_SPEED DBC](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/honda/_honda_common.dbc#L76-L80) 기반 원시 CAN을 익명 추출했다. 464의 네 휠 ×0.01 km/h 평균과 777의 ROUGH_CAR_SPEED_2 및 IMPERIAL_UNIT으로 [혼다 해석](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/honda/carstate.py#L144-L148)에 따라 km/h로 환산했다. 각 파일에는 tw/wheel/tc/cluster만 저장하며 시간 단위는 초다. 별도 GPS 참값은 없다.

## 신호 의미와 표시 적용 자격

## 현대·기아 CAN FD

- [직접 업스트림 sunnypilot의 고정 DBC](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L411-L439)와 [comma opendbc 고정 DBC](https://github.com/commaai/opendbc/blob/66b4002800e30b0ca28f91f73e7dd872da147c76/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L411-L435)는 0x1AA의 64|8 리틀엔디언 바이트를 BYTE8로 둔다. 바이트 위치와 정수값이 정의되어 있으며 현재 차량 속도라는 의미나 단위는 확정하지 않는다.
- [carrot a9b907f DBC](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L619-L640)는 같은 위치를 CLU_SPEED라 이름 붙인다. [carstate](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/hyundai/carstate.py#L3758-L3762)는 km/h로 해석하고 필터링해 vEgo/vEgoClu 비율을 만든다. 주석에는 mph 표시 차량에서도 kph로 보인다는 관찰이 있다. [huheas](https://github.com/huheas/carrotpilot/blob/43a030a5fe76c44697431bd75b20e82792ec611e/opendbc_repo/opendbc/car/hyundai/carstate.py#L528-L532), [IQPilot](https://github.com/IQLvbs/iqpilot/blob/e105d77d2fcc354e847926da576c27ddb7f9261b/artifacts/package_runtime/iqdbc/car/hyundai/carstate.py#L795-L799)에도 같은 해석이 존재한다. 공통 계보에서 복제된 코드이므로 독립 실차 검증으로 세지 않는다.
- [Palisade 소유자 관찰](https://community.sunnypilot.ai/t/2026-palisade-hybrid-lx3-lateral-works-longitudinal-blocked-by-no-decode-buttons/5649)은 0x1AA byte6/8이 SET 속도를 따른다고 보고한다. 다른 차종 또는 ECU에서 동일 의미라는 증거는 없다. 차종·상태에 따른 반례를 우선 검증해야 한다.
- [SCC_CONTROL 0x1A0의 VSetDis](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L374-L391)는 설정 속도다. [0x1FA의 ISLW_SpdCluMainDis](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L552-L565)는 이름만으로 현재 속도로 볼 수 없다. [DBC 주석과 값 정의](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L878-L889)는 속도제한/표지 정보를 설명한다. CCNC [0x161/162](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L230-L300)는 표시 상태와 제한속도 관련 필드다. 조사한 12개 로그에는 0xA0, 0x1AA, 0x1A0, 0x1FA가 있었고 0x161/162는 없었다. 0x1A0 설정 속도와 0x1FA 속도제한은 독립 실차 계기 현재속도의 정답으로 사용할 수 없다.
- 동일 CAN 로그의 휠 속도와 BYTE8 상관은 신호 후보의 근거다. 독립 순정 계기 표시, 동기화 영상 또는 별도 GPS 측정이 없어 BYTE8이 실제 계기 현재속도인지, 계기 보정값인지 확정할 수 없다. GPS도 순정 계기 표시 자체를 증명하지 않는다. 정확한 단위, 정지·저속·가감속, 순항 설정 변경, 비활성 상태, 지역·차량별 반례를 분리해야 한다.

## 적용 자격

공개 commaCarSegments에서 플랫폼 4종 각 3개 장치를 선택해 carParams를 확인했다. 12개 모두 플랫폼·flags·carFw 목록을 포함했고 ECU 주소/버전 조합의 해시는 12개 모두 달랐다. 차종별 세대는 플랫폼 이름이 일부 구분하나 모든 모델 연식과 트림을 확정하지 않는다. 일부 플래그는 같은 차종에 공통이고 일부 EV6는 서로 달랐다. 펌웨어 목록 차이는 ECU 질의 범위 차이에서도 생길 수 있다. 지역을 직접 나타내는 필드는 이 표본에서 확인하지 못했으며 지역·연식을 추측해 허용 목록을 만들 근거가 없다.
- [UI 상태](https://github.com/narupilot/narupilot/blob/45c6f413387f417b27ceccea6b9abca0378dd9e7/openpilot/selfdrive/ui/ui_state.py#L273-L275)는 CarParamsPersistent를 읽는다. [CarParams 스키마](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/car.capnp#L464-L474)와 [CarFw](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/car.capnp#L667-L679)는 플랫폼·플래그·ECU 버전 정보를 제공한다. 검증된 조합을 별도로 확보하면 UI 허용 여부를 판정하는 것은 기술적으로 가능하다. 플랫폼만으로 지역·펌웨어별 의미를 보증할 수 없다. 미확인 조합과 신호 누락·오래된 값은 기존 표시로 복귀해야 한다. 제어용 vEgo나 안전 검증은 변경하지 않는다.

## Honda 단위와 비트 검증

- [Accord가 선택한 DBC](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/honda/values.py#L184-L192)는 Civic hatchback 생성 DBC이며 [공통 정의를 포함](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/honda/honda_civic_hatchback_ex_2017_can.dbc)한다. [휠](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/honda/_honda_common.dbc#L76-L80)은 Motorola 15비트 ×0.01 km/h이다. [CAR_SPEED](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/honda/_honda_common.dbc#L118-L126)의 ROUGH_CAR_SPEED_2 표기 단위는 mph이지만 [실제 차량 인터페이스](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/honda/carstate.py#L140-L148)는 IMPERIAL_UNIT에 따라 mph 또는 km/h로 해석한다. 따라서 표본 추출도 해당 비트를 적용한다.
- 임의 1,000개 8바이트 입력에 대해 opendbc의 DBC Signal.get_raw_value와 추출기의 Motorola 구현을 네 휠·ROUGH_CAR_SPEED_2·IMPERIAL_UNIT에서 비교해 6,000건 일치했다. 이는 비트 해독 검증이다. 원시 휠 평균과 계기를 비교한 것이며 [Honda vEgo](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/car/honda/carstate.py#L80-L87)의 저속 변속기 혼합과 KF까지 재현하지 않았다. 별도 차량의 표시 허용 근거로 바로 전용할 수 없다.
- 같은 Honda 표본 중 3개 원본 로그의 CAR_SPEED 1,800프레임은 모두 IMPERIAL_UNIT=1이었다. ROUGH_CAR_SPEED_2를 mph에서 km/h로 환산한 값과 0.01 km/h 정밀도의 CAR_SPEED 간 평균 절대 차이는 각각 1.20, 0.75, 0.90 km/h였다. 단순 km/h 해석은 각각 14.09, 14.69, 17.86 km/h였다. 이 실측은 해당 미국식 단위 표본에 한정되며 계기 표시를 별도 촬영한 검증은 아니다.

<a id="version-1-1-0"></a>
## 버전 1.1.0

### 변경 사항

신호 해석은 opendbc speed-observation@1.1.0이 담당합니다. 기본 휠 표시와 개인화 적용 심사를 유지합니다. 구형 Sonata는 CLU11 단위를 확인하고 CLU15가 mph 계기에도 km/h로 들어오는 변환을 따릅니다. 5 Hz 수신을 고려해 계기만 230 ms로 제한하고 휠 80 ms, 단위 150 ms 검사를 유지합니다. Civic Bosch·2022와 CR-V 5G는 PT 버스와 Honda 체크섬·계기 카운터를 사용합니다. Golf Mk7은 0.32 km/h의 10비트 코드를 rawCode에 보존하며 8비트 rawByte는 0입니다. 공개 데이터의 RIVIAN_R1_GEN1은 고정 opendbc의 RIVIAN_R1에 대응합니다. GEN2 플래그가 있거나 플래그를 읽을 수 없으면 제외합니다. Rivian R1 Gen1은 개별 휠 대신 PT 0의 ESP 차량속도와 ADAS 1의 Cluster 신호만 사용합니다. 다른 버스로 자동 대체하지 않습니다.

### 안전 영향

선택 가능 여부와 적용 여부는 별개입니다. 독립 주행 검증·속도 구간 충족·신선도·단위 조건에 실패하면 휠 표시로 돌아갑니다. 단위가 변경되면 현재 학습기에 새 단위를 섞지 않습니다. 기존 차량 제어, 운전자 감시 및 크루즈 입력을 쓰지 않습니다. Sorento의 관측 버스와 단위, Toyota의 독립 원본은 미확인입니다. 현대 CAN FD의 CLU_SPEED는 BYTE8 원시값을 읽기 전용으로 제공하며 현재속도라는 별도 증거가 없어 표시 자격을 변경하지 않습니다.

### 검증 결과

[commaCarSegments](https://huggingface.co/datasets/commaai/commaCarSegments) database.json에서 플랫폼별 최대 4개 장치의 한 구간씩 8개 플랫폼 29개를 추출했습니다. 장치 수는 독립 VIN 수가 아닙니다. 신호 후보가 있는 25개 구간을 해독하고, 실제 Observer 입력은 호환 레이아웃 24개 구간에 적용합니다. carState를 포함한 주행 조건을 입증하지 않으며 단일 구간으로 개인화 검증된 차량은 없습니다.

| 플랫폼 | 분석 장치 | 검증 구간 보정 전 → 후보 MAE (km/h) | 초기화 |
|---|---:|---:|---|
| Sonata | 4 | 1.285 → 1.381 | 자체 학습 |
| Civic Bosch | 4 | 1.409 → 1.195 | mph 관측 후보 |
| Civic 2022 | 4 | 1.318 → 1.259 | 학습 및 검증 범위 비중첩, 자체 학습 |
| CR-V 5G | 4 | 2.045 → 2.834 | 자체 학습 |
| R1 Gen1 | 4 | 1.538 → 0.715 | mph 관측 후보 |
| Golf Mk7 | 4 | 0.431 → 2.420 | 자체 학습 |
| Sorento | 1 | 미산출 | 미지원 |
| RAV4 TSS2 | 4 | 미산출 | 순정 1.015 배율 유지 |

각 장치의 속도차 중앙값을 동일 가중치로 집계해 마지막 사용 가능 구간에서 평가했습니다. 표의 오차는 원시 수신값과 시간 정렬 전 휠 또는 ESP 속도의 비교이며 독립 영상 오차가 아닙니다. 전체 검증 구간에 고정 가산값을 대입한 탐색 결과로, 실제 적용에는 두 범위가 겹치는 구간에서만 초기 모델을 제공합니다. Civic Bosch −0.753 km/h, Rivian +2.179 km/h 모두 차량에서 다시 식별해야 합니다. 신호 의미, 개인화 수렴과 실제 차량 호환성을 서로 구별합니다.

재현은 저장소 루트에서 다음과 같이 실행합니다. 공개 로그와 장치 식별자는 저장소에 넣지 않습니다.

```bash
python3 -m openpilot.selfdrive.locationd.speed_data.validation.verify_inputs --database /path/to/database.json --output /tmp/inputs.json
python3 -m openpilot.selfdrive.locationd.speed_data.validation.replay_observer --database /path/to/database.json --output /tmp/replay.json
```

- [직접 업스트림 sunnypilot의 고정 DBC](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L411-L439)와 [comma opendbc 고정 DBC](https://github.com/commaai/opendbc/blob/66b4002800e30b0ca28f91f73e7dd872da147c76/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L411-L435)는 0x1AA의 64|8 리틀엔디언 바이트를 BYTE8로 둔다. 바이트 위치와 정수값이 정의되어 있으며 현재 차량 속도라는 의미나 단위는 확정하지 않는다.
- [carrot a9b907f DBC](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L619-L640)는 같은 위치를 CLU_SPEED라 이름 붙인다. [carstate](https://github.com/ajouatom/openpilot/blob/a9b907f0f542b99c7f913e28121e81fda30e38cd/opendbc_repo/opendbc/car/hyundai/carstate.py#L3758-L3762)는 km/h로 해석하고 필터링해 vEgo/vEgoClu 비율을 만든다. 주석에는 mph 표시 차량에서도 kph로 보인다는 관찰이 있다. [huheas](https://github.com/huheas/carrotpilot/blob/43a030a5fe76c44697431bd75b20e82792ec611e/opendbc_repo/opendbc/car/hyundai/carstate.py#L528-L532), [IQPilot](https://github.com/IQLvbs/iqpilot/blob/e105d77d2fcc354e847926da576c27ddb7f9261b/artifacts/package_runtime/iqdbc/car/hyundai/carstate.py#L795-L799)에도 같은 해석이 존재한다. 공통 계보에서 복제된 코드이므로 독립 실차 검증으로 세지 않는다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.1`

### 실제 패치 파일

- [`1.1.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.1.0.patch)
- SHA-256 `f2fb5c63d6b66960321f820cac134df0a8235957e483c2ff2d3e9fc783f9934f`
- 원본 커밋 `13fe46b866f26a95be0934d541299aca7ddf0b2d`

<a id="version-1-2-0"></a>
## 버전 1.2.0

### 변경 사항

Dev에서 현대·기아·제네시스 CAN FD의 CLU_SPEED를 계기판 표시 입력으로 채택합니다. 이전 버전의 관측 전용 설명은 해당 버전에만 적용됩니다. 출처와 무관하게 플랫폼 호환성 및 실제 수신 상태와 개인화 검증을 구분합니다. 이전 절의 공개 구현 비교, 공개 CAN 원본 및 기존 주행 자료를 근거로 사용하며 계기판 영상과 동일하다는 뜻은 아닙니다.

- Vehicle → Cruise → Speed Source의 기본값은 Wheel Sensors입니다. Instrument Cluster 선택은 희망 설정입니다. 제어 활성 중 변경은 차단합니다. 차종과 플래그, 안전 구성, PT DBC를 대조하고 고정 opendbc의 CanBus로 E-CAN을 결정합니다. ALT_BUTTONS만으로 지원 여부를 추론하지 않습니다.
- 0xA0 휠 4개와 0x1AA BYTE8을 검증합니다. CLU_SPEED는 km/h 단위의 정수 코드로 읽고 DISTANCE_UNIT 비트로 배율을 전환하지 않습니다. 사용자 표시 단위 변환은 HUD에서 한 번만 합니다. 메시지 부재, CRC·카운터·신선도 이상, 미검증 속도 구간 및 불일치 시 개인화 값을 적용하지 않습니다.
- 식별 가능한 차량에서만 차량별 캐시를 저장하고 적용합니다. 유효 VIN이 없더라도 설정 선택은 가능하며 다른 차량의 학습값을 가져오지 않습니다. 기존 차종별 초기 모델과 복수 군집, 미등록 차종 자체 학습, 후보와 이전 모델 분리 및 재시작 후 독립 검증을 유지합니다.
- Mici에서 계산만 하던 현재 속도를 지원 차량의 왼쪽 위에 기존 글꼴로 표시합니다. 경고·내비게이션·일시적인 설정 속도와 주행 성향 표시를 가리지 않으며 속도 숨김 설정을 따릅니다. 서비스가 유효한 동안 미승인 상태는 휠, 서비스 장애 시 기존 속도 경로를 사용합니다.

### 안전 영향

표시 전용입니다. vEgoRaw, vEgo, vEgoCluster, 크루즈 목표, 송신 프레임, 차량 제어와 안전 제한을 바꾸지 않습니다. 실제 계기판 영상과의 대조, 실차 설치 및 폐루프 시험은 수행하지 않았습니다.

### 검증 결과

[commaCarSegments](https://huggingface.co/datasets/commaai/commaCarSegments)에서 아래 플랫폼별 최대 3개 장치의 공개 구간 46개를 조사했습니다. 표는 장치별 0~600 ms 지연 탐색 후 휠 속도 대비 절대 오차 평균의 중앙값입니다. 개인화 적용 후 표시 오차가 아닙니다. km/h 해석과 mph 해석을 비교해 단위 가설과 동시 수신을 확인했습니다. 보정 편차는 개별 차량의 학습 대상입니다. 공개 자료가 없는 7개는 후보 목록에 넣지 않았습니다. 기존 7개 플랫폼의 표시 자격은 유지합니다.

|플랫폼|표본 장치|km/h 해석 MAE|mph 해석 MAE|설정|
|---|---:|---:|---:|---|
|GENESIS_G80_2ND_GEN_FL|0|—|—|자료 없음|
|GENESIS_GV60_EV_1ST_GEN|3|0.531|31.012|선택 가능|
|GENESIS_GV70_1ST_GEN|3|1.112|58.023|선택 가능|
|GENESIS_GV70_ELECTRIFIED_1ST_GEN|1|0.867|27.407|선택 가능|
|GENESIS_GV80|3|0.884|14.854|선택 가능|
|HYUNDAI_IONIQ_5|3|0.271|31.682|선택 가능|
|HYUNDAI_IONIQ_6|3|0.703|26.332|선택 가능|
|HYUNDAI_KONA_2ND_GEN|0|—|—|자료 없음|
|HYUNDAI_KONA_EV_2ND_GEN|1|3.885|52.186|선택 가능|
|HYUNDAI_SANTA_CRUZ_1ST_GEN|3|2.116|57.084|선택 가능|
|HYUNDAI_SONATA_2024|0|—|—|자료 없음|
|HYUNDAI_STARIA_4TH_GEN|2|2.275|32.869|선택 가능|
|HYUNDAI_TUCSON_4TH_GEN|3|1.168|23.268|선택 가능|
|KIA_CARNIVAL_4TH_GEN|3|0.712|33.257|선택 가능|
|KIA_EV6|3|1.365|25.301|선택 가능|
|KIA_K4_2025|0|—|—|자료 없음|
|KIA_K5_2025|0|—|—|자료 없음|
|KIA_K8_HEV_1ST_GEN|0|—|—|자료 없음|
|KIA_NIRO_EV_2ND_GEN|3|0.664|19.158|선택 가능|
|KIA_NIRO_HEV_2ND_GEN|3|1.686|44.938|선택 가능|
|KIA_SORENTO_2024|0|—|—|자료 없음|
|KIA_SORENTO_4TH_GEN|3|0.639|30.647|선택 가능|
|KIA_SORENTO_HEV_4TH_GEN|3|1.427|49.061|선택 가능|
|KIA_SPORTAGE_5TH_GEN|3|3.644|35.431|선택 가능|

기존 7개 플랫폼, 3회 합성 주행의 초기화·후보·적용·중단·복원, 잘못된 버스 및 카운터, 무효 코드, 신호 유실, 제어 활성 중 조작 제한과 Mici 우선 표시 회귀를 검사했습니다. 아이오닉 5 로컬 기록은 VIN 대체값으로 인해 실차 캐시를 증명할 수 없습니다. 동일 차량으로 가정한 별도 재생에서도 독립 검증 588개 중 557개 일치, 평균 절대 오차 0.05272 km/h로 기존 기준을 충족하지 못했습니다. 사용자 주행 원본과 식별자는 포함하지 않습니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.2`

### 실제 패치 파일

- [`1.2.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.2.0.patch)
- SHA-256 `5ca70d5b79034bd337fe0c6f6efd1eaf96920a216e939e194298cbfc8fa5eeca`
- 원본 커밋 `00ff7092fd240f3302ec396bf06672605cd57088`

<a id="version-1-3-0"></a>
## 버전 1.3.0

### 변경 사항

한국어 글꼴은 기존 Noto Sans CJK KR 2.004 부분집합의 405개 코드에 누락된 ‘또센태판휠’을 추가합니다. [같은 버전의 원본](https://github.com/notofonts/noto-cjk/blob/f8d157532fbfaeda587e826d4cd5b21a49186f7c/Sans/OTF/Korean/NotoSansCJKkr-Regular.otf) SHA-256은 `6bcb2a0703aa137e874fc2dffa85f6c21ba9a67fa329e81b8c801663af7e992a`입니다. fontTools subset으로 만든 글꼴과 OFL을 패치에 포함하고 기존 LFS 자산은 유지합니다.

개인화 학습에서 속도에 따라 달라지는 계기판 보정량과 정수 반올림 경계를 함께 추정합니다. 기존 후보의 10 km/h 구간별 보정량 차이가 한 코드 이상이고 유효 지연 추정이 세 번 이상 쌓였을 때만 구간 안에 5 km/h 보간점을 추가합니다. 기존 지연 안정성 검사는 그대로 적용합니다. 차종과 주행 번호에 따른 분기는 없습니다.

- 기존 유효 표본과 가감속 방향별 가중 방식을 유지하며 방향별 총량은 동일하게 맞춥니다. 소수 표본을 과대평가하지 않도록 적은 쪽 개수와 창당 30개를 상한으로 합니다.
- 반올림 반폭 중 안쪽 90%는 작은 가중치로 다룹니다. 경계 밖은 오차를 더 강하게 반영하되 큰 이상치의 영향은 제한합니다. 관측이 있는 이웃 점끼리 곡률을 제한하고 누적 근거에 따라 직전 곡선을 보존합니다. 각 창에서 여덟 번 반복하며 단조성 위반 시 표시하지 않습니다.
- 가로축은 휠 속도, 세로축은 계기판 환산 속도입니다. 8비트 범위인 0~255 km/h 내에서 소수점 해상도를 유지합니다. 학습은 기존과 같이 3 km/h부터입니다. 255 km/h 끝점은 실제 도달한 표본이 있어야 생성합니다. 1 km/h 단위 원시 코드 255는 계속 무효입니다. Honda는 DBC 휠 상한 250 km/h를 따릅니다. 다른 단위의 CAN 원시 비트 폭을 줄이지 않습니다.
- 검증은 이전 주행에서 동결한 곡선만 사용합니다. 모든 기존 10 km/h 구간의 학습량 및 검증량, 전체 일치율 95%, MAE 0.05 km/h 이하, 최대 한 코드, 진행률과 변화량 요건을 유지합니다. 보간점이 검증량을 늘리지 않습니다. 구버전 저장값을 읽고, 재시작 직후에는 재검증합니다. 구버전으로 되돌릴 때 구버전이 읽지 못하는 세밀한 곡선은 이전 백업 또는 초기 학습으로 복구합니다.

### 속도 소스 선택과 적용

Vehicle → Cruise → Speed Source에서 지원 차량의 계기판 옵션을 학습 완료 전에 선택할 수 있습니다. 기존 SpeedSource 값 0은 휠, 1은 계기판입니다. 제어가 활성화된 동안 선택을 바꿀 수 없습니다. 차량 구성으로 지원 여부를 확인하며 현재 상태 메시지가 없으면 확인 불가를 표시합니다.

- 두 선택 모두 백그라운드에서 학습합니다. 기존 BigMultiToggle의 계기판 이름에 학습 중, 준비됨 또는 확인 불가를 표시합니다. 상태가 바뀌어도 저장값은 바뀌지 않습니다.
- 기존 안내에서 선택과 실제 적용을 구분합니다. 준비됨은 현 시점의 신호와 차량별 모델을 사용할 수 있다는 뜻입니다. 계기판 선택 시 별도 조작 없이 적용하고 신호 장애, 차량 식별 실패, 미승인 모델, 범위 밖에서는 환산하지 않습니다. 현재 등록된 초기 추정값은 표시용으로 승인된 기본값이 없습니다.
- 1.2.0의 Mici 주행 화면 추가 속도 표시를 철회했습니다. 제목 크기, 속도 단위, MAX 및 주행 성향 표시와 내비게이션 동작은 1.2.0 직전 Mici HUD 파일로 복원했습니다. 기존 속도 소비자만 검증된 값을 읽습니다.

### 안전 영향

표시 전용입니다. Wheel Sensors 기본값, 실제 차량 식별, 신호 유효성, 학습 후보와 표시 승인 모델의 분리, 신호 이상 시 복귀를 유지합니다. 휠 속도와 물리 속도, 제어, 크루즈 설정, 안전 정책은 변경하지 않습니다. 미학습 구간을 외삽하지 않습니다.

### 검증 결과

- 아이오닉 5 로그 188개 중 일부 손상 5개는 읽을 수 있는 범위만 사용했습니다. 7개 그룹을 동일 차량으로 가정한 임시 캐시 재생입니다. 종전 557/588에서 578/588로 개선됐습니다. 평균 절대 오차는 0.05272에서 0.01701 km/h로 감소했습니다. 이 중 15~25 km/h 미만의 불일치가 26건에서 4건으로 줄었습니다.
- 첫 두 그룹 이후 동결한 곡선을 3~7번째 그룹의 5~95 km/h 원시 CAN 82,289개에 270 ms로 정렬한 별도 진단에서는 86.48%에서 95.41%로 개선됐습니다. 같은 로그로 설계 후보를 비교했으므로 독립 차량 성능을 뜻하지 않습니다.
- 기존 오프라인 표를 현재 588개에 재적용하면 265 ms에서 98.30%입니다. 종전 167,187개 표본의 정확한 인덱스와 학습 분할은 확인되지 않았습니다. 기존 수치와 직접 비교할 수 없습니다.
- 공개 CAN 24개 플랫폼 중 12개에서 공통 평가 영역을 얻었습니다. 짧은 기록에서는 세밀한 곡선의 사용 근거가 부족해 기존과 동일했습니다. 공개 아이오닉 5 별도 주행 17개 장치 그룹의 10,062개 표본에서 장치별 동일 가중 일치율은 양쪽 모두 91.04%입니다. 나머지 12개 플랫폼은 비교 표본이 없습니다.
- 기존 사용자 로그의 VIN은 대체값입니다. 임시 캐시에서도 필수 10구간 중 5구간만 검증되어 표시 자격을 얻지 못했습니다. 재시작, 장애 복귀와 상한은 합성 시험으로 검증했습니다. 실차 및 고속 계기판 영상 검증은 미수행입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.3`

### 실제 패치 파일

- [`1.3.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.3.0.patch)
- SHA-256 `cb1c246bdad8c0be74bd08d70a213fc63f48404442a8d0c4cd64af45cba75732`
- 원본 커밋 `1865b8bb0dc9c1c205c0b1e7077f1f96da48af04`

<a id="version-1-4-0"></a>
## 버전 1.4.0

### 변경 사항

Dev 표시 전용입니다. 선택과 관계없이 학습합니다. Mici의 기존 속도 선택기는 승인 구간이 없으면 학습 중, 일부면 부분 적용, 현재 학습 대상 전체면 준비됨을 표시합니다. 현재 속도의 실제 적용 여부는 기존 선택·적용 표시에서 확인합니다. 새 주행 화면 요소는 없습니다.

- 주행 단위로 이전 주행에서 고정한 곡선과 지연을 사용합니다. 현 주행을 포함한 3회 이상 학습, 지연 4회 이상, 표준편차와 검증 지연 차이 각각 60 ms 이하, 독립 검증 300개 이상을 공통 조건으로 유지합니다.
- 연속 학습점 3개 이상인 각 곡선을 별도로 유지합니다. 10 km/h 구간별 학습 가중치 20 이상, 검증 20개 이상, 정수 일치 95% 이상, MAE 0.05 km/h 이하, 최대 1코드 이하를 모두 요구합니다. 각 구간 양단과 중앙에서 직전 후보 대비 수렴도 1/(1+최대 변화) ≥ 0.95, 고정본 대비 최대 편차 0.25 km/h 이하를 확인합니다. 편향 감시와 격리도 구간별입니다.
- 승인 구간을 이어 붙인 후 바깥 경계까지 남은 거리의 90% 이내로 보정량을 제한합니다. 0.5 km/h 간격의 최종 절점을 단조성 검사한 뒤 선형 보간합니다. 범위 밖은 휠 속도입니다. 255 km/h는 영역의 끝으로 위쪽에 인접 구간이 없습니다. 검증 대상은 시간 정렬한 고정 모델이며 실시간 1.5코드 신호 대조도 이 모델을 사용합니다. 경계에서 휠 속도로 연결되는 표시값과 구분합니다.
- 활성화 시 직전 표시와의 차이를 제한합니다. 같은 구간의 정확도·수렴 자격 상실 시 모델 적용을 끄고 직전 표시 잔차만 0으로 줄입니다. 신호 이상·차량 식별 실패·중단 시 즉시 기존 속도로 복귀합니다. 중단 후에는 새 학습 창으로 재판정합니다. 물리 속도, 제어, 크루즈, 운전자 모니터링은 그대로입니다.
- 캐시 v4에 구간별 검증 통계와 최근 판정, 곡선을 저장합니다. v3의 학습점과 후보는 읽되 두 형식 모두 재시동 전 자격과 검증 수를 현 주행의 승인 근거로 사용하지 않습니다.

### 안전 영향

표시용 데이터만 변경합니다. 승인 실패 시 기존 휠 속도를 사용하며 물리 연산 및 차량 제어 경로에 값을 전달하지 않습니다.

### 검증 결과

아이오닉 5 로그 7개 그룹을 동일 차량으로 가정한 임시 캐시 재생입니다. 6번째 그룹의 단조 시각 1347.494초에 최초로 아래 네 구간이 승인됐습니다. 1.3.0은 승인되지 않았습니다.

| km/h | 학습 가중치 | 일치/검증 | MAE km/h | 최대 km/h | 판정 |
|---|---:|---:|---:|---:|---|
| 10–20 | 35 | 43/47 | 0.08511 | 1 | 일치율·MAE 미달 |
| 20–30 | 75 | 202/206 | 0.01942 | 1 | 승인 |
| 30–40 | 100 | 40/41 | 0.02439 | 1 | 승인 |
| 40–50 | 85 | 183/183 | 0 | 0 | 승인 |
| 50–60 | 45 | 110/111 | 0.00901 | 1 | 승인 |

나머지 학습 구간은 검증 표본이 없습니다. 승인 후 1.182초 동안 휠 속도는 9.39~9.85 km/h였고 이후 관측이 중단됐습니다. 두 버전 모두 표시 적용 시간과 거리 비율은 0%입니다. 각 주행 중간에 재시작한 경우 6번째 그룹에서 294개로 공통 기준 미달입니다.

24개 공개 플랫폼 재생 오류는 없었고 아이오닉 5 별도 주행 17그룹 10,062개 표본에서 두 버전의 후보 일치율은 각각 91.04%입니다. 공개 자료에서도 실제 적용 표본은 없었습니다. 합성 가감속 시험에서 경계 통과 시 역전은 없었고, 별도 270 ms 지연 합성 파형의 세 번째 주행에서 경계 합성값과 동시 원시 계기 코드 차이는 최대 4 km/h였습니다. 이는 정렬된 모델 검증 오차가 아닙니다. 실차·영상 대조는 미수행입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.3`

### 실제 패치 파일

- [`1.4.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.4.0.patch)
- SHA-256 `2585caea5885ad01f767300422d6796712f8ead20922e06c6c1f041aef3e1333`
- 원본 커밋 `97f8fa533fd915af63ca96c398917355f58b9f17`

<a id="version-1-4-1"></a>
## 버전 1.4.1

### 변경 사항

1.3.0의 Mici 속도 소스 선택기를 점검하고 1.4.0의 부분 적용 표시까지 포함했습니다. 모든 상태, 제목, 선택·적용 이름과 도움말에 기존 `tr()` 체계를 사용합니다. 언어를 바꾸면 열린 선택기의 제목도 갱신하고 길게 누르는 시점에 도움말을 번역합니다. 다른 메뉴의 도움말 기본 문구는 유지합니다. 선택·적용 안내 카드에 긴 추가 문구가 들어갈 때만 기존 크기에서 글자를 줄여 전체 문장을 표시합니다.

- `potools.extract_strings`가 문자열 인덱싱으로 놓치던 계기판 이름을 문자열 리터럴로 추출합니다. 기존 번역은 유지하고 속도 소스 도움말의 첫 카드에 ‘밀어서 세부 내용 보기’를 추가했습니다.
- 영어는 원래 Mici 글꼴을 사용합니다. 한국어는 `font_fallback()` → `gui_app.fallback_font()` → `NotoSansCJKkr-Speed.otf`로 이어집니다. 원래 405개 문자 부분집합에 없던 ‘또센태판휠’은 1.3.0에서 보완했습니다. 기존 410개 문자 글꼴이 이번 문구의 공백·문장부호 포함 61개 고유 문자를 모두 지원해 글꼴 파일은 변경하지 않았습니다.

### 안전 영향

속도 소스의 숫자 설정값 및 제어 중 변경 제한을 보존합니다. 기존 학습·표시 승인과 물리 속도, 차량 제어 및 주행 화면은 변경하지 않습니다.

### 검증 결과

한국어·영어 전환, 임시 Params 재개방, 실제 번역기 재생성, 제목·도움말과 15개 문구의 추출 및 번역을 검사합니다. Linux 헤드리스 회귀 시험은 536×240 Mici에서 두 언어로 휠 센서, 학습 중, 부분 적용, 준비됨, 확인 불가, 선택·적용, 제어 중 변경 제한 및 미지원 안내를 검사합니다. 실기기 검증은 미수행입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.3`

### 실제 패치 파일

- [`1.4.1.patch`](../../narupilot/patches/versions/speed-source-selection/1.4.1.patch)
- SHA-256 `1c64a7b326890a98c5e9cf71dbe96b3611e88618c7453a85bfd0fc12d136eb17`
- 원본 커밋 `b27547e2dadb04efa22becb629687e9bf0fddcc0`

<a id="version-1-5-0"></a>
## 버전 1.5.0

### 변경 사항

검토 중인 개발 스냅샷입니다. 공개 CAN 색인과 추출 체크포인트, 기기별 분리 평가 및 기본 모델 생성 도구를 추가합니다. 기존 신호 형식을 공유하는 8개 플랫폼을 추가하고 기본 모델 식별, 개인화 구간과의 합성 및 Mici 기본 모델 상태 표시를 구현합니다. 원본 로그와 기기별 중간 자료는 저장소에 포함하지 않습니다.

### 안전 영향

표시용 모델만 다룹니다. 이 스냅샷의 기본 모델 승인 목록은 비어 있습니다. 학습 초기 추정값은 표시를 허가하지 않습니다. 물리 속도, 주행 제어와 안전 정책을 변경하지 않습니다.

### 검증 결과

원본 188,883개 중 102,178개를 읽은 시점에 중단했습니다. 빈 원본 1개와 미처리 86,704개를 구분합니다. 추가 8개 플랫폼의 신호 형식 대조를 수행했습니다. 독립 기기 최종 평가, 전체 통합 검증과 배포는 완료하지 않았습니다. 실기기 검증은 미수행입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.3`

### 실제 패치 파일

- [`1.5.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.5.0.patch)
- SHA-256 `522b1affd9a389518f24917d19f7f759db000eac818db4c24b55e47feba8bce6`
- 원본 커밋 `8a9ae3b45389f28be5b2f712d786df03c1e183f2`

<a id="version-1-5-1"></a>
## 버전 1.5.1

### 변경 사항

1.5.0의 표시 경로에 이번 주행에서만 사용하는 임시 보정을 추가합니다. 계기판을 선택하면 승인된 개인화 구간, 식별·검증한 기본 모델, 임시 보정, 원래 휠 표시 순으로 사용합니다. 개인화 오차·수렴·분포 변화로 거절한 구간에는 임시 보정을 적용하지 않습니다. 기본 모델 승인 목록은 비어 있습니다.

- 유효한 관측 48개 이상에서 최근 최대 100개를 사용합니다. 0~600ms 지연을 20ms 간격으로 탐색하고 양자화 구간을 고려한 잔차 중앙값을 구합니다. 마지막 8개는 적합에서 분리합니다. 지연과 가속이 구분되지 않거나 관측 범위를 벗어나면 추정을 중단합니다.
- 적용 시 현재 휠 속도에 보정량을 더해 관측 코드의 반올림 구간으로 제한한 뒤 기존 변화율·방향 제한을 적용합니다. 통계적 철회 시 유효한 관측이 뒷받침하는 잔여 보정만 완만하게 제거합니다. 신호 손실 시 즉시 원래 속도로 복귀합니다. 임시 적용은 speedStateSP.temporary로 구분하고 개인화 승인이나 검증 표본으로 계산하지 않습니다.
- opendbc의 VIN 조회 실패값은 0으로 채운 17자리입니다. 테스트 로그 익명화 도구는 끝 여섯 자리를 X로 바꿉니다. 양쪽 모두 저장 키로 거부합니다. torqued의 차종·튜닝·버전과 paramsd·lagd의 차종 비교는 알고리즘 호환성 검사입니다. 같은 사양의 다른 차량을 구분할 수 없어 차종, 펌웨어 목록이나 기록 기기를 VIN 대용으로 쓰지 않습니다.
- 식별되면 기존 VIN·플랫폼·단위별 파일과 펌웨어 검사를 유지합니다. Linux에서 부팅 식별자와 시동 단조 시각을 묶어 프로세스 재시작 중복과 재부팅 시각 충돌을 구분합니다. 기존 파일 교체 후 디렉터리도 동기화합니다. 300초 간격 및 종료 저장을 유지하고 SIGTERM도 종료 저장을 거칩니다. 갑작스러운 전원 차단 시 마지막 저장 이후 자료는 손실될 수 있습니다.

### 안전 영향

표시 전용입니다. 유효한 차량 식별이 없으면 임시 추정은 메모리에서 폐기합니다. 장기 승인 기준, 주행 UI 구성, 차량 제어 입력과 안전 정책을 변경하지 않습니다.

### 검증 결과

기록된 발행 시각에 직전 CAN과 carState를 읽고 계기판 선택을 가정해 주행마다 프로세스를 다시 시작했습니다. deviceState와 스케줄링 시점은 근사했습니다. 시작 30초 내 VIN 조회 패턴은 19건 모두에서 확인했으며 정상 응답 패턴은 발견하지 못했습니다. 익명화 도구 적용 여부나 차량의 물리적 원인은 확정할 수 없습니다.

speedStateSP가 있는 15건 434,100개 중 4,280개인 한 건을 빼면 기존 집계와 일치합니다. 해당 건을 중복으로 판단하지 않았습니다. 아래는 모든 방식의 공통 관측에서 동일 시각 CAN 코드와 반올림한 표시값을 비교한 결과입니다. 비율 비교는 계기판 신호 자체를 사용하는 당근 방식의 근사치입니다.

| 범위 | 공통 표본 | 휠 MAE | 비율 MAE | 수정본 MAE | 임시 적용 시간 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 전체 15건 | 325,199 | 2.766 | 0.107 | 0.664 | 12,141초 |
| 기존 수량 대응 14건 | 321,813 | 2.768 | 0.107 | 0.661 | 12,036초 |

단위는 km/h입니다. 14건 중 첫 기록은 32틱으로 적용되지 않았고 다음 기록의 첫 임시 적용은 756.7초입니다. 실제 로그의 장기 누적은 전후 모두 최대 1회, 검증 0개, 개인화 0초입니다. 별도 고정 시험 VIN 대조군에서는 동일 입력과 제품 저장 경로로 11회가 누적됐습니다. 실제 차량의 영속화 성공을 뜻하지 않습니다. 계기판 영상·실기기 검증은 not_performed입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.3`

### 실제 패치 파일

- [`1.5.1.patch`](../../narupilot/patches/versions/speed-source-selection/1.5.1.patch)
- SHA-256 `d2190d9a365e1b3cc88d76677ced627c4b16fd8e2c7848bf1c9e0ce3b4a3b8f7`
- 원본 커밋 `ef1ca64c1b5d9d3cb55cd10809298b1e53a3ed55`

<a id="version-1-5-2"></a>
## 버전 1.5.2

### 변경 사항

1.5.1의 주석 철자를 수정하고 검증된 opendbc Dev 버전으로 고정합니다. 학습과 표시 동작은 동일합니다.

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

패치 재적용만 확인했습니다. 제품 및 실기기 검증은 미수행입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`

### 실제 패치 파일

- [`1.5.2.patch`](../../narupilot/patches/versions/speed-source-selection/1.5.2.patch)
- SHA-256 `1797a61cccbd6aca97249dc8cf7e7ca4a58fec069dadd91c92c6604a07f55bd7`
- 원본 커밋 `e299cce679055a401fcd90c0c38036b4d4c186f7`

<a id="version-1-6-0"></a>
## 버전 1.6.0

### 변경 사항

차량별 프리셋과 생성기를 제거합니다. profiles.json은 속도 신호 식별용입니다. 단위, 버스, 카운터와 신선도 검사를 유지합니다. 운행 조건이 정상일 때 최근 100표본에서 0~600ms의 지연을 20ms씩 탐색합니다. 중앙값 보정과 히스테리시스를 사용하며 추정 실패 시 정상값을 최대 3초 유지하고 초기 또는 만료 후에는 최근 최대 5개 표본을 사용합니다. 관측 코드 ±0.49 단위 내로 제한한 뒤 변화율을 제한합니다. 신호 자체가 무효이면 유지하지 않습니다.

10km/h별로 직전 800ms의 휠 이력 41점과 구간별 절편·기울기, 이전 계기판 코드를 사용합니다. 양자화 구간 손실을 반복 근사하며 휠 전용 해 80%와 이전 코드 포함 해 20%를 결합합니다. 후보를 고정한 뒤 후속 관측으로 평가하고 별도 통계에는 학습을 계속합니다. 과거 관측 범위 밖에서 개인화를 적용하지 않습니다. 모델 간 보정량 변화를 제한하며 경계에서 0으로 끌어내리지 않습니다.

최소 256개 학습과 2표시단위 폭을 확보한 뒤 후속 256개에 정수 일치 95% 이상, MAE 0.05km/h 이하, 최대 1km/h 이하를 요구합니다. 정속 위주 로그에서 직전값 유지도 약 95%를 맞추므로 전환 12건 이상과 전환 일치 60% 이상, 현재 추정과 고정 후보 사이의 주기적 편차 0.25단위 이하, 임시 보정 대비 누적 오차 비증가도 요구합니다. 256개는 20Hz에서 약 13초이며 단순 경과 시간으로 승인하지 않습니다. 이 조건은 보수적 개발 기준이며 최적값을 입증하지 않았습니다. 최근 최대 80개에서 20개 이상일 때 평균 코드 오차 0.1 초과 또는 단건 1.5km/h 초과 시 승인을 회수합니다.

유효 VIN 해시를 우선하고 없으면 플랫폼과 단위별 ECU 주소·버전 해시를 비교합니다. 겹치는 두 개 이상이 일치하고 충돌이 없는 유일한 미귀속 기록을 복원합니다. 식별 근거 부족 시 플랫폼·단위별 후보로 격리하며 VIN으로 승계하지 않습니다. 동일한 ECU 조합은 차량 고유 식별자가 아닙니다. VIN이 나중에 있으면 유일한 ECU 기록을 한 VIN에만 귀속하고 재검증합니다. 기존 단일 지연 계수는 구조가 달라 가져오지 않습니다. 스키마 1의 요약 통계와 해시를 약 5분마다 및 종료 시 원자적으로 저장합니다. 예기치 않은 종료 시 마지막 체크포인트 이후의 표본은 유실될 수 있습니다. 재시동 직후에는 승인 상태를 복원하지 않습니다.

### 안전 영향

표시 전용입니다. 물리 속도, 제어·크루즈·안전 로직, 진단 요청과 주행 화면은 변경하지 않습니다. 19개 로그의 VIN 요청 380건에 대응하는 양성 응답을 찾지 못했습니다. ECU 미응답과 기록 단계의 누락을 구별하려면 별도 실측이 필요합니다.

### 검증 결과

아이오닉 5 상태 기록 15건을 프로세스별 재생해 VIN 없이 13회 누적했습니다. 동일 유효 시각 325,206개에서 기존 표시와 신규 표시의 CAN 정수 일치율은 각각 68.40%, 93.74%였습니다. 임시 보정은 현재 코드도 활용하므로 순수 예측과 구별합니다. 31개 플랫폼의 공개 데이터 501세그먼트는 신호 단위 재생입니다. 영어·한국어 Mici 536×240 및 로컬 회귀를 확인했습니다. 영상 대조와 실기기 검증은 not_performed입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`

### 실제 패치 파일

- [`1.6.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.6.0.patch)
- SHA-256 `3f2fafc27395f3801e82b5b52bb4797954a026ba665ea4e935c6cc6b1b902568`
- 원본 커밋 `9c4f28de149a8b2b09bcd470e5476ef7191fbb5f`

<a id="version-1-7-0"></a>
## 버전 1.7.0

### 변경 사항

41점·800ms 입력과 10km/h 구간을 유지합니다. 첫 검증에서 전환 표본 부족으로 653회 탈락했습니다. 256개마다 정속 증거를 버리던 동작을 바꿔 가중치와 범위를 고정한 상태로 최대 4096개까지 비교합니다. 전환 12건 이상, 일치율 95% 이상, MAE 0.05km/h 이하, 최대 1km/h 이하, 전환 정확도 60% 이상, 수렴 편차 0.25표시단위 이하와 임시 방식 대비 누적 코드 오차 비증가 조건은 유지합니다. 전환을 놓친 프레임의 관측 간격 합도 전환 표본 간격 합의 40% 이하여야 합니다. 실제 패널 지연은 별도로 실측해야 합니다.

학습 통계와 독립적으로 승인 계수·관측 범위·검증 증거·승격 및 철회 횟수를 밴드 레코드 v2에 저장합니다. 1.6.0 통계는 그대로 읽고 승인은 새로 검증합니다. 재시동 시 기존 승인을 그대로 검사한 뒤 현 주행의 별도 표본 최소 64개와 전환 4건으로 다시 검사합니다. 최초 표본의 1/4 및 전환의 1/3을 추가로 요구하고 오차율·비교·수렴 한도는 동일합니다. VIN이나 ECU 일치만으로 적용하지 않습니다. 복원 대기 중 임시 보정을 사용합니다. 승인 중에도 후보를 계속 학습하고 현재 출력보다 누적 코드 오차가 낮거나 동률에 검증 범위가 넓어진 경우 교체합니다. 단건 1.5km/h 초과, 최소 20개·최근 최대 80개 평균 0.1코드 초과 또는 80개 누적 오차가 5코드 이상이며 임시보다 4코드 이상 많으면 철회합니다.

10km/h 미만은 표시 오프셋의 시간 기준 변화 한도를 초당 2에서 6km/h로 조정합니다. 20Hz 기준 0.1에서 0.3km/h로 바뀌며 휠 변화에 따른 제한과 역전 방지는 유지합니다. 3~5km/h 일치율은 기존 87.56%, 시간 한도 변경 전 83.06%, 변경 후 89.16%였습니다. 기존 표시 허용 조건에서 3km/h 미만은 이동 구간과 분리합니다. 휠 0.5km/h 이하 또는 계기판 코드 0일 때 잔류 보정을 지우고 0을 출력합니다. 나머지는 ±0.49표시단위 이내로 투영하며 신호가 불확실하면 기존 표시로 복귀합니다.

### 로그 판독

speedStateSP 기존 필드를 유지하고 @21~44를 추가합니다. displayModel은 0 휠·1 임시·2 개인화, modelChange는 전환 시 이전×3+현재입니다. speedBand는 10km/h 단위이며 255는 미상입니다. approvedBands와 pendingBands의 각 비트는 구간 번호입니다. Kph 접미사 값은 km/h이며 음수는 미관측입니다. displayKph는 서비스 계산 결과이며 UI의 기기별 최종 유효성 검사는 별도입니다.

decisionMask는 후보 판정이고 rejectionMask는 최근 거절 또는 철회 기록입니다. 낮은 비트부터 표본, 전환 수, 일치율, 평균 오차, 최대 오차, 전환 정확도, 수렴, 임시 대비 열세, 시간 가중 전환 지연, 이력 부족, 범위 이탈, 신호·관측 조건, 재검증, 철회, 학습 준비, 비교값 부재입니다. 승인 출력 여부는 validated와 active를 함께 확인합니다. identityScope는 0 미상·1 VIN·2 ECU·3 플랫폼 격리, restoreStatus는 0 신규·1 복원·2 백업·3 귀속 대기·4 무효, saveStatus는 0 미저장·1 성공·2 실패입니다.

### 안전 영향

기존 VIN 조회의 재시도·응답·형식·캐시 상태를 식별정보 없이 기록합니다. 차량 조회, 물리 속도, 제어, 운전자 감시, 주행 UI와 Stable은 변경하지 않습니다.

### 검증 결과

아이오닉 5 기록 15개 325,206개 시점의 시간순 재생에서 개인화 적용 시간 비율 47.55% → 60.75%, 정수 일치율 93.74% → 95.79%, MAE 0.072 → 0.047km/h였습니다. 100~110km/h에서는 2.29%만 개인화됐습니다. 기존 기록을 개발에 활용한 CAN 후보 신호 기준이며 실차 영상 검증은 not_performed입니다. 별도 공개 신호 501세그먼트에서 승인 출력 41,417개가 관측됐습니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`

### 실제 패치 파일

- [`1.7.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.7.0.patch)
- SHA-256 `8a1ba91cfc2c8bf4a50725ec3d855b2e6e1b885240fa559614a9f54571871567`
- 원본 커밋 `da8d070954c7958f4b6742c98b7bd62b17beabd8`

<a id="version-1-8-0"></a>
## 버전 1.8.0

### 변경 사항

공통 narupilot_identity에 VIN 키와 ECU 증거 비교를 이관했습니다. 기존 플랫폼·VIN 캐시명과 41점 학습, 임시 보정, 승인 증거 재검증은 유지합니다.

계기판 선택은 여전히 표시 범위입니다. 소프트웨어 종방향 크루즈 역환산 후보는 차량 적격 목록이 비어 있어 제품에서 동작하지 않습니다. 순정 SCC는 제조사가 설정속도를 처리합니다. 소프트웨어 경로는 card의 vCruise를 m/s로 변환하고, 승인된 경우에만 ClusterCruise로 요청 상한을 정한 뒤 기존 강제 감속·커브·제한속도·선행차 및 모델 제약을 적용하도록 연결했습니다. vCruiseCluster와 HUD 설정값, 물리 속도 피드백을 바꾸지 않습니다.

### 안전 영향

후보는 아이오닉 5 비PCM 소프트웨어 종방향에서만 시험했습니다. 계기판 관측과 표시값이 일관되고 정속에 가까운 설정속도 주변에서 80개 신호의 앞 절반으로 국소 가산량을 추정하고 후반으로 확인합니다. 시간 지연 모델의 역함수를 제어기에 넣지 않습니다. 상한은 최대 5km/h, 초당 최대 0.36km/h만 낮추고, 신호 상실 때는 제어 해제까지 이미 적용한 감소량을 유지합니다. 1.8.0에서는 실제 목표 환산을 활성화하지 않았습니다.

### 검증 결과

시간순 CAN 캐시 325,206개 시점에서 1.7.0과 표시·적용 상태가 같았습니다. 합성 폐루프 시험은 정속, 설정 변경, 개입, 선행차, 제한속도 및 신호 장애를 다룹니다. 실제 제어 상태를 담은 원본이 없어 사용자 차량의 설정속도 오차는 확인하지 못했습니다. 실차 검증은 not_performed입니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`

### 실제 패치 파일

- [`1.8.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.8.0.patch)
- SHA-256 `6699a1d5824d3b5c38e30399ce9389e91b479b0934230da975e2494b5b961375`
- 원본 커밋 `1e05bc312dfd4f269aa4498e2bff497ae55ff2da`

<a id="version-1-8-1"></a>
## 버전 1.8.1

### 변경 사항

speedd의 임시 보정과 41점 개인화 학습, 적용 판정 및 저장 형식은 그대로입니다. 공통 ECU 구성 비교 함수를 driver-side와 공유합니다.

오프라인 크루즈 환산은 정속에서 현재 speedd가 출력한 displayKph와 같은 메시지의 wheelKph 차이를 사용합니다. 원시 계기판 값은 정합성 확인에만 사용합니다. 표시 지연을 vEgo에 반영하지 않습니다. 비활성 종방향 제어, 운전자 개입, 서로 모순되는 표시 상태와 역행 시각의 표본을 거부하고 표시 모델이 변경되면 검증 창을 새로 엽니다. 신호 유실로 감산이 풀리지 않도록 기존 상한을 유지합니다.

1.8.1의 실제 계획기 환산은 적격 차량 목록이 비어 있어 비활성입니다. 이 구현 상태와 [채널별 차량 검증 기준](../upstream-policy.md#채널별-차량-검증-기준)은 별개입니다. 순정 SCC와 소프트웨어 종방향 모두 기존 동작을 유지합니다. 속도 소스 선택은 표시 기능에 적용됩니다.

### 안전 영향

기존 제어 및 운전자 감시 제한을 유지합니다. 실기기와 실차 검증은 `not_performed`입니다.

### 검증 결과

단위별 버튼·취소·재개, 정지·재출발, 신호 유실과 표시 전환, 실제 종방향 MPC 및 LongControl에 후보 상한을 외부 입력으로 전달하는 합성 폐루프 시험을 수행했습니다. 합성 결과는 실제 활성화 근거로 충분하지 않습니다. 기존 표시 경로는 같은 325,206개 표본에서 이전 버전과 일치했습니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`

### 실제 패치 파일

- [`1.8.1.patch`](../../narupilot/patches/versions/speed-source-selection/1.8.1.patch)
- SHA-256 `936b3f4ce7348814b11e6ab5875bbf694deb4f4f1fcca499138277f8720b627f`
- 원본 커밋 `698ba58356e64fa3c872561285dbabf1105151ba`

<a id="version-1-8-2"></a>
## 버전 1.8.2

### 변경 사항

Dev 설치 마커가 있고 아이오닉 5에서 소프트웨어 종방향 제어가 활성화되고 PCM 크루즈를 사용하지 않을 때만 계획기가 speedStateSP를 구독합니다. 기존 속도 소스에서 계기판을 선택하면 임시 또는 개인화 출력과 휠 속도의 차이로 운전자 설정 상한을 낮춥니다. 휠 선택과 순정 SCC에서는 환산하지 않습니다.

설정 30~130 km/h, 정속, 유효한 신호와 제어 권한을 확인한 뒤 연속 80개 표본을 두 구간으로 대조합니다. 최대 5 km/h를 초당 0.36 km/h 이내로 차감합니다. 운전자 개입이나 신호 유실, 모델 교체 시 검증 창을 비우고 이미 적용한 감산은 제어 해제까지 유지합니다. 설정속도를 바꿔도 같은 제어 세션에서 감산량이 줄지 않아 실제 계기판이 설정값보다 낮아질 수 있습니다. 별도 가산, 물리 속도 변경, 표시 지연의 피드백은 없습니다.

### 안전 영향

Dev 실험용입니다. 기존 제어 제한과 운전자 감시를 유지합니다. 차량별 벤치·실차 시험은 미수행이며 실기기 검증은 `not_performed`입니다. 차량 시험은 일반 도로와 분리된 통제 환경에서만 진행합니다.

### 검증 결과

실제 Observer에 합성 CAN을 넣어 계획기, MPC 및 LongControl을 통과시킨 85 km/h 정속 폐루프에서 마지막 10초 평균 표시 절대 오차가 휠 선택 3.00에서 계기판 선택 0.00 km/h로 줄었습니다. 신호 장애, 승인 철회, 휠 선택 동등성 등 19건을 통과했습니다. 실제 계기판 영상이나 차량 응답 검증 결과가 아닙니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`, `runtime-channel-contract@1.0.1`

### 실제 패치 파일

- [`1.8.2.patch`](../../narupilot/patches/versions/speed-source-selection/1.8.2.patch)
- SHA-256 `1b6b6746455c8d5612a43a77433aaf5b44d26a00dc909930e8f00a0988af8379`
- 원본 커밋 `35f7b63e44f9bdeb848fad83336417a3c91d46ec`

<a id="version-1-9-0"></a>
## 버전 1.9.0

### 변경 사항

기존 41점 표시 모델과 임시 보정, 학습·저장 형식을 그대로 유지합니다. 표시용 지연을 목표에 적용하지 않습니다. speedd가 설정속도별 정적 역함수를 계산하고 계획기는 한 번만 차감합니다.

- 이전 흐름은 speedd 표시값 → 크루즈 자체 80개 표본 수집과 편차 추정 → 제어 해제까지 감산량 증가만 허용이었습니다.
- 새 흐름은 CAN → speedd의 지연 보정·개인화 → 설정속도별 정적 환산 정보 → 계획기의 독립 유효성 검사와 변화율 제한 → 기존 제한·추종 중재 → LongControl입니다.
- 정속에서 41개 휠 편차가 모두 0이므로 대역 중심 c에서 휠 속도 w의 평형 계기값은 `w + (a + b(w−c)/5)/(1−p)`입니다. a, b, p는 승인된 절편, 국소 기울기 계수, 직전 코드 계수입니다. 양자화로 인한 평형 오차 상한은 `q|p|/(2(1−|p|))`입니다. |p| ≤ 1/3, 정적 기울기 0.8~1.2, 기존 독립 검증과 재시동 후 재검증, 목표에 대응하는 유일한 학습 범위를 요구합니다. 범위 밖으로 외삽하지 않습니다.
- 임시 환산은 기존 TripCorrection의 지연 정렬 결과와 80개 정속 관측의 일관성을 사용합니다. 제어 개시 전에도 축적합니다. 최근 30초 이내, 해당 지점의 환산 속도와 5 km/h 이내인 국소 관계만 후보로 사용합니다. 표시·관측과 추정값이 맞지 않으면 추가 감산하지 않습니다.
- SpeedStateSP의 기존 필드는 유지하고 @45~56에 계약 버전 1, 유효성, 모델 종류·변경 번호, 관측 시각, 해당 설정속도, 감산량과 검증 범위, 표본 수, 최근 정속 재확인 및 모델 변경 여부를 추가합니다. 예전 메시지는 무효입니다. 승인된 개인화 모델만 저장하며 주행 중 임시 지점은 저장하지 않습니다.

아이오닉 5 Dev 설치 마커, 소프트웨어 종방향 제어, 비 PCM, 계기판 선택 및 기존 정속 조건이 필요합니다. 30~130 km/h 설정에서 최대 5 km/h를 차감합니다. 감산은 초당 최대 0.36 km/h 늘어납니다. 표시가 실제로 설정에 미달하고 현재 정속 관측이 재확인된 경우에만 초당 최대 0.09 km/h 줄어듭니다. 새 모델의 첫 메시지나 신호 유실, 제어 해제 상태의 불일치만으로 상한을 풀지 않습니다. 조건 미충족 시 이전 감산이 남아 표시가 설정에 미달할 수 있습니다. 휠 선택 및 순정 SCC 경로는 그대로입니다.

### 안전 영향

Dev 실험용입니다. 차량별 벤치·실기기·실차 검증은 `not_performed`입니다. 차량 시험은 일반 도로와 분리된 통제 환경에서 진행합니다.

### 검증 결과

동일 기준선에서 패치 재생과 macOS 빌드, 실제 Observer·MPC·LongControl 합성 폐루프, 저장 모델 재검증, 모순된 제어 상태와 신호 장애 회귀를 확인했습니다. 표시 지연 항 제거, 대역별 역산과 범위 이탈 거부를 시험했습니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`, `runtime-channel-contract@1.0.1`

### 실제 패치 파일

- [`1.9.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.9.0.patch)
- SHA-256 `f3635beb99e241ce0b4bb88f150e27268bf430e3e0133b77bd2c59c1a81e88c6`
- 원본 커밋 `8644d89135b793e0eecc7d51cf0e85cea22be6ce`

<a id="version-1-9-1"></a>
## 버전 1.9.1

### 변경 사항

개인화 역환산의 검증된 출력 범위와 설정 허용 구간(30~130 km/h)의 교집합만 전송합니다. 학습 하한이 낮을 때 정상적인 30 km/h 설정까지 거부되던 문제를 해결합니다. 크루즈의 독립 검사와 제어 한계는 유지합니다.

### 안전 영향

Dev 실험용입니다. 차량별 벤치·실기기·실차 검증은 `not_performed`입니다. 차량 시험은 일반 도로와 분리된 통제 환경에서 진행합니다.

### 검증 결과

30·130 km/h에서 개인화 정보 소비 및 29·131 km/h 거부를 시험했습니다. 정속 로그 재생과 합성 폐루프 결과는 차량 검증을 대체하지 않습니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`, `runtime-channel-contract@1.0.1`

### 실제 패치 파일

- [`1.9.1.patch`](../../narupilot/patches/versions/speed-source-selection/1.9.1.patch)
- SHA-256 `4814aad71677a28a2fe82bb6e0139db7022f7cd3624e66bd222516496b922d41`
- 원본 커밋 `d634e990cf1d680279e15b08b2d9e47d2735c5d1`

<a id="version-1-9-2"></a>
## 버전 1.9.2

### 변경 사항

크루즈용 속도별 30초 저장표와 잔차 중앙값 재심사를 제거합니다. speedd의 41점 개인화 모델이 설정속도에 대응하는 유일한 유효 역함수를 제공하면 이를 우선합니다. 범위를 벗어나거나 현행 임시 추정과 충돌하면 기존 TripCorrection의 지연 정렬 결과를 가까운 속도에서만 사용합니다. 현재 표시값의 순간 차이나 초기 5점 대체값을 목표로 쓰지 않습니다.

기존 관측 버퍼에서 최소 80개 신호와 최근 1초 이내의 적합 결과를 확인합니다. 크루즈 시작이나 설정 변경 때문에 재수집하지 않습니다. 감산량을 줄일 때는 개입이나 신호 공백 이후 연속된 정속 근거가 다시 필요합니다. 독립 수신 검사, 변화율 제한, 물리 속도, 제어 권한, 저장 형식과 표시 알고리즘은 유지합니다.

### 안전 영향

Dev 실험용입니다. 차량별 벤치·실기기·실차 검증은 `not_performed`입니다. 차량 시험은 일반 도로와 분리된 통제 환경에서 진행합니다.

### 검증 결과

80 km/h 경계의 임시 관계 사용, 개인화 전환, 원거리 설정, 오래된 추정, 가속 중 지연, 페달 개입과 신호 공백 후 감산 유지 시험을 통과했습니다. CAN 기록 재생과 합성 시험은 실차 검증과 구분합니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`, `runtime-channel-contract@1.0.1`

### 실제 패치 파일

- [`1.9.2.patch`](../../narupilot/patches/versions/speed-source-selection/1.9.2.patch)
- SHA-256 `1144c045159eae04c333b75f7eb68d8d8c69faa8c4c23377d1718076c2222502`
- 원본 커밋 `34b2cee6f24191b97906f70b55a8b3f7ef01d502`

<a id="version-1-10-0"></a>
## 버전 1.10.0

### 변경 사항

크루즈용 정적 역환산, 감산 목표와 변화율 관리, 별도 검증 창을 제거합니다. 기존 메시지 번호는 과거 로그 호환을 위해 예약합니다. 아이오닉 5 Dev의 비 PCM 소프트웨어 종방향 제어에서 계기판 선택 시 설정속도 30–130 km/h의 크루즈 오차 계산에 speedd의 임시 또는 개인화 clusterSpeed(m/s)를 직접 사용합니다. card가 같은 관측값을 최초 SET, 페달 개입 중 SET 하한, carStateSP.cruiseClusterSpeed를 통한 계획기 비교에 제공합니다. RES와 증감·반올림 규칙, 물리 속도, 운전자 개입, MPC와 저크 제한은 유지합니다. 더 낮은 외부 제한은 물리 속도로 따로 비교해 더 작은 가속 요구를 따릅니다.

최초 유효 표본 이전에는 기존 비교를 사용합니다. 신호 유실 중에는 현재 vEgo에 마지막 유효 차이만 더하고 복구 시 관측 출력으로 돌아갑니다. 차이를 디스크에 저장하지 않으며 card는 차량 세션 종료나 차량 변경·휠 선택 때 폐기합니다. 계획기는 제어 해제 시 자체 통신 장애 대비값을 비웁니다. 장기 유실과 가감속 중에는 표시 지연이나 이전 차이 때문에 실제 표시와 오차가 남을 수 있습니다.

### 안전 영향

Dev 실험용입니다. 차량별 벤치·실기기·실차 검증은 `not_performed`입니다. 차량 시험은 일반 도로와 분리된 통제 환경에서 진행합니다.

### 검증 결과

휠 80과 계기판 83 km/h의 SET, 페달 개입 중 SET 하한, RES, 임시·개인화 전환, 원래 설정값 보존, 유실 중 물리 속도 추종, 복구, 순정 SCC, 제한속도 및 선행차 우선권을 소프트웨어에서 회귀 시험했습니다.

### 의존성

`vehicle-ui@1.4.1`, `steering-angle-source@1.3.12`, `opendbc-integration@1.0.4`, `runtime-channel-contract@1.0.1`

### 실제 패치 파일

- [`1.10.0.patch`](../../narupilot/patches/versions/speed-source-selection/1.10.0.patch)
- SHA-256 `96fe020213ef1ad122cfc97bcf7aa73555c2954ea948187848611dffbd268cf6`
- 원본 커밋 `85e169c7d502f5f791983e54ba928999791383b8`

<a id="version-1-10-1"></a>
## 버전 1.10.1

### 변경 사항

공통 식별 코드를 `vehicle-identity`로, 공유하는 화면 문맥을 `vehicle-ui`로 옮깁니다. 운전자 위치를 함께 선택하지 않아도 속도 기능을 재생할 수 있습니다.

### 의존성

`vehicle-ui@1.4.2`, `steering-angle-source@1.3.13`, `opendbc-integration@1.0.4`, `runtime-channel-contract@1.0.2`, `vehicle-identity@1.0.0`

### 안전 영향

속도 학습·적용과 크루즈 비교 경로를 유지합니다. 물리 속도, 순정 SCC 및 제어 제한을 바꾸지 않습니다.

### 검증 결과

기존 Dev 원본 `5a8d2ec8418f53834b002d0b6aff37d6d3c90ea1`에서 선언한 선행 패치와의 독립 재생, 이 패치와 후속 의존 패치 제거 후 재생, 전체 제품 트리 동일성 검사를 통과했습니다. 실기기 시험은 수행하지 않았습니다.

### 실제 패치 파일

- [`1.10.1.patch`](../../narupilot/patches/versions/speed-source-selection/1.10.1.patch)
- SHA-256 `6ccc818e4c0543655658bdb74ec03b086c13c240aaf5373ce79c0be06e1f093f`
- 원본 커밋 `e65ba76e58d09cc817618105e4994cda4415be89`

<a id="version-1-10-2"></a>
## 버전 1.10.2

### 변경 사항

제품 변경 없이 `speed-source-selection@1.10.1`의 의존 버전을 갱신합니다.

### 의존성

`vehicle-ui@1.4.2`, `steering-angle-source@1.3.13`, `opendbc-integration@1.0.5`, `runtime-channel-contract@1.0.2`, `vehicle-identity@1.0.0`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.10.2.patch`](../../narupilot/patches/versions/speed-source-selection/1.10.2.patch)
- SHA-256 `56e7ac9bdd19c4f6d43a3f9766e5ed906cb02b6010e190ce3498ed23187e628a`
- 원본 커밋 `0cbfcca219b6b340586753543a8df986ff0950da`

<a id="version-1-10-3"></a>
## 버전 1.10.3

### 변경 사항

제품 변경 없이 `speed-source-selection@1.10.2`의 패치 본문을 유지하고 의존 버전을 갱신합니다.

### 의존성

`vehicle-ui@1.4.2`, `steering-angle-source@1.3.14`, `opendbc-integration@1.0.6`, `runtime-channel-contract@1.0.3`, `vehicle-identity@1.0.0`

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

직전 버전과 동일한 제품 diff를 새 의존성 위에 재생합니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.10.3.patch`](../../narupilot/patches/versions/speed-source-selection/1.10.3.patch)
- SHA-256 `fe62c337981da50f5696bcebcb5eddfcb377de273cb4d24cc270948146db467d`
- 원본 커밋 `0cc8b3d6fdf1e5afcadd22f6380535bf8e76fecc`

<a id="version-1-10-4"></a>
## 버전 1.10.4

### 변경 사항

제품 diff를 그대로 유지하고 `speed-source-selection@1.10.3`의 선행 버전만 갱신합니다.

### 의존성

`vehicle-ui@1.4.3`, `steering-angle-source@1.3.15`, `opendbc-integration@1.0.6`, `runtime-channel-contract@1.0.3`, `vehicle-identity@1.0.0`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.10.4.patch`](../../narupilot/patches/versions/speed-source-selection/1.10.4.patch)
- SHA-256 `4c67f2caf17b765d8b2dd2d4b697b6e5c15e1d1ad2ab9de8ad3d47e4889f9ea4`
- 원본 커밋 `90ed1b5daae2afc983a1ac8ca141993ffde58e61`

<a id="version-1-10-5"></a>
## 버전 1.10.5

### 변경 사항

제품 diff를 그대로 유지하고 `speed-source-selection@1.10.4`의 선행 버전만 갱신합니다.

### 의존성

`vehicle-ui@1.4.4`, `steering-angle-source@1.3.16`, `opendbc-integration@1.0.6`, `runtime-channel-contract@1.0.3`, `vehicle-identity@1.0.0`

### 안전 영향

제어·운전자 감시·설정 권한에 변경이 없습니다.

### 검증 결과

직전 패치 본문이 바이트 단위로 동일합니다. 전체 패치 재생과 통합 검사 결과는 [본체 Dev PR](https://github.com/narupilot/narupilot/pull/243)에 기록합니다. 실기기 시험은 미수행입니다.

### 실제 패치 파일

- [`1.10.5.patch`](../../narupilot/patches/versions/speed-source-selection/1.10.5.patch)
- SHA-256 `12d83c1ae6fe0be5076ac4b177090d5bec57d639df89f10039cf7e4a3624f735`
- 원본 커밋 `bc80edfb90223b217175849426f9135c5e3e513b`
