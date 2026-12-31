<!-- patch-doc
id: hyundai-lead-display
category: product
name: 현대·기아 선행차 표시
summary: 기록된 CAN FD와 선행차 관측으로 예측·적응형 필터를 비교합니다. 차량 송신은 비활성입니다.
-->

# hyundai-lead-display — 현대·기아 선행차 표시

## 개발 목적

이미 작동하는 초기형 아이오닉 5 NE HDA2의 순정 선행차 바에 더 정확하고 안정적인 위치를 제공하기 위한 검증입니다. 이 버전은 **오프라인 표시 후보**입니다. 차량 송신, 자동 시작, 실차 배포와 Stable 편입은 하지 않습니다.

## 작동 원리

현재 1.0.1은 차량 기준 yRel을 경로 기준으로 변환한 뒤 필터링합니다. 아래 1.0.0 링크는 최초 구현이며 현재 버전의 비교 조건은 [1.0.1](#version-1-0-1)에서 설명합니다.

[처리기](https://github.com/narupilot/narupilot/blob/8764b42f45e212eb09856cb0ee0fd7e2b3938df0/openpilot/selfdrive/car/hyundai_lead_display.py)는 유효한 radarState.leadOne의 차체 기준 거리와 좌측 양수 yRel, 상대속도를 한 표본으로 받습니다. 매 관측 시 이전 거리에서 이전 상대속도 × 경과시간만큼 예측하고 새 거리의 잔차를 저역통과 보정합니다. 표시 시점까지 최신 상대속도로 한 번 더 외삽합니다. 횡방향은 오른쪽 양수로 변환합니다. 두 축 모두 히스테리시스 없이 이득 1−exp(−dt/τ)를 사용합니다. τ는 0.025 + 0.155 / (1 + (잔차/기준폭)²)초이며 기준폭은 종 0.35m, 횡 0.035m입니다. 마지막에만 0.1m 단위로 반올림합니다.

검출 상실·비정상 값·역순 입력·표현 범위 초과 시 표시를 비웁니다. 150ms를 넘긴 관측은 표시하지 않습니다. 새 트랙, 단절, 거리 예측 잔차 2m 이상, 속도 변화 4m/s 이상 또는 횡변화 0.8m 이상이면 두 축을 함께 초기화합니다. 미검출 코드는 필터에 넣지 않습니다. 익명 트랙 간 미세한 대상 교체는 이 기준만으로 구분할 수 없습니다.

## 변경 범위

표시 처리기, [로컬 재생 도구](https://github.com/narupilot/narupilot/blob/8764b42f45e212eb09856cb0ee0fd7e2b3938df0/openpilot/tools/replay/hyundai_lead_display.py), [시험](https://github.com/narupilot/narupilot/blob/8764b42f45e212eb09856cb0ee0fd7e2b3938df0/openpilot/selfdrive/car/tests/test_hyundai_lead_display.py)만 추가합니다. DBC, 제어기, 운전자 모니터링, 안전 훅, 차량 송신 코드는 그대로입니다.

<a id="version-1-0-0"></a>
## 버전 1.0.0

### 변경 사항

승인 원본 3c60e59e와 [고정 opendbc](https://github.com/sunnypilot/opendbc/blob/bce48b33482ade404091adcf06f5e3d601769bb4/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L374)를 [당근파일럿 DBC](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L590), [구현](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/car/hyundai/hyundaicanfd.py#L479), [시험](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/car/hyundai/tests/test_scc_lead.py)과 비교했습니다. 아래 비트 번호는 32바이트 0x1A0의 LSB 0 기준입니다.

| 비트 | 현재 정의 | 비교 가설과 관측 |
|---|---|---|
| 24–34 | ACC_ObjDist 0.1m | 동일. 기존 송신 직전 int 절삭을 후보에서 제거 |
| 35–46 | 35–43 속도 ×0.1−16.4, 44–45 SET_ME_3, 46 ObjValid | 12비트 ×0.1−170. 0m/s 원시값 1700은 하위 164와 상위 3으로 기존과 일치. 4094는 기존 해석에서 34.6m/s와 ObjValid=1이므로 별도 유효 비트임을 입증하지 못함 |
| 47–55 | 48–55 SET_ME_TMP_64=0x64 | 9비트 부호형 ×0.1−20 가설. 47번 비트가 0이면 0x64가 원시값 200으로 횡 0m. 음수 부호와 비영점 범위는 순정 관측 부족 |
| 108–110 | SCC_ObjSta 0 없음, 1 제어 불가, 2 종제어 가능 | HUD_LEAD_INFO와 같은 비트. 색상 전용이라는 근거 부족으로 원본 유지 |

수신 1,254건 중 바이트 3–6은 FE F7 7F 64가 967건(204.6m, 239.4m/s, 횡 0의 미검출 후보), 나머지 287건은 2.9 또는 7.1~7.3m와 상대속도 0입니다. 모두 상태 0, 횡 0입니다. 상태만으로 검출을 추정하지 않습니다. [정차 표시 기록](https://github.com/ajouatom/openpilot/commit/3ea67b586b3154757a61355f4114f6812da892cb)과 [ccNC 대상 선택 기록](https://github.com/ajouatom/openpilot/commit/5899b073ba52dc9bda9a798b0da85028459dad42)은 외부 사례입니다. 두 대상 중 가까운 차를 고르는 방식이나 색상 문턱을 이식하지 않았습니다.

### 의존성

없음. 저장소의 고정 cereal·opendbc와 zstandard를 사용합니다.

### 안전 영향

- HDA2 기록은 HYUNDAI_IONIQ_5, flags 134227969, openpilot 종제어 사용입니다. 연식·트림은 로그만으로 확정하지 못했습니다. 송신과 수신을 분리하고 버스 129·193은 제외했습니다.
- 카메라 SCC에서는 [레이더 입력](https://github.com/sunnypilot/opendbc/blob/bce48b33482ade404091adcf06f5e3d601769bb4/opendbc/sunnypilot/car/hyundai/radar_interface_ext.py)이 0x1A0의 거리 204.6m 미만과 기존 속도 해석을 사용합니다. 취소 메시지도 보존 필드가 다릅니다. ccNC에는 0x161·0x162 별도 경로가 있습니다. 공통 DBC 변경이나 차량 간 일괄 적용을 금지합니다.
- MPC는 두 대상을 비교하고 최종 계획은 cruise·e2e도 선택합니다. 재생 시 lead1 선택과 동일 트랙이 확인되지 않은 2,576프레임은 숨겼습니다. lead0 표시는 12,148건입니다. 나머지 계획은 제어 대상 일치를 증명하지 않습니다. 표시 후보가 없지만 기존 상태가 1·2인 815건, 후보가 있지만 상태가 0인 72,238건이 있습니다. 유령 표시 부재나 ECU 영향 없음은 미확인입니다.
- 실험은 메모리의 3–6번 바이트만 비교하며 체크섬을 재생성하거나 전송하지 않습니다. 가속 요구, 정지, 모드, 카운터와 상태 비트가 같아도 차량 내부 제어 해석은 별도 검증해야 합니다.

### 검증 결과

로컬에서 아래 명령을 실행합니다. 카메라 SCC는 기록에서 실제 버스를 확인해 별도 입력합니다. 원본 로그는 업로드하지 않습니다.

```sh
python -m unittest openpilot.selfdrive.car.tests.test_hyundai_lead_display
python -m openpilot.tools.replay.hyundai_lead_display --bus 1 /path/to/segments/*/rlog.zst
```

46구간 중 끝이 잘린 4구간은 전체 제외했습니다. 42구간 송신 121,853건이 모두 정수 m였고 동일 개수의 마스크·복호화 검사를 통과했습니다. 78,181건에서 인접 거리 관측의 시간 보간 대비 평균 절대오차는 기존 송신 0.5879m, 적응형 0.1802m입니다. 차량 기준 횡관측 대비 79,547건은 0.3368→0.0299m입니다. 경로 y를 차감하는 방식과 차량 기준의 차이는 24,273건에서 평균 0.9504m입니다. 순정 곡선 표시 근거가 없어 차량 기준만 비교 후보로 사용했습니다.

| 방식 | 종/횡 평균 절대오차 m | 종/횡 진동 m | 종/횡 등가 지연 ms |
|---|---|---|---|
| 무필터 | 0.1845 / 0.0337 | 0.3040 / 0.0205 | −0.2 / −0.1 |
| 고정 150ms | 0.1305 / 0.0406 | 0.0673 / 0.0054 | 57.9 / 109.9 |
| 적응형 | 0.1183 / 0.0321 | 0.1114 / 0.0062 | 28.3 / 26.7 |

세 방식 모두 같은 관측 시각과 양자화를 사용했습니다. 연속 9표본 창 31,220개의 중앙 5표본 평균을 비교 기준으로 삼았습니다. 양끝 3표본 평균 차이가 종 0.1m·횡 0.03m 미만일 때 중앙 2차 차분 절댓값 평균을 진동으로 계산했습니다(9,617 / 21,639건). 변화량이 종 0.4m·횡 0.12m 이상이고 중앙이 변화 중간에 있는 구간의 방향성 오차를 국소 속도로 나눠 지연을 추정했습니다(6,827 / 3,071건). 음수는 앞섬입니다. 미래 표본은 평가에만 사용합니다. 고정 방식의 진동이 가장 작지만 오차와 지연을 함께 고려해 적응형을 선택했습니다. 횡 기준폭 0.035~0.18m 중 0.035m가 두 구간군 모두 오차와 지연이 가장 작았습니다.

입력 나이 p95는 47.0ms, 거리 급변 373건 중 다음 후보를 관측한 367건의 반응 p95는 19.7ms입니다. 급변은 실제 차량 전환의 대리 지표입니다. 화면 지연이나 독립 측량 오차를 측정한 수치가 아닙니다.

기존 CAN 패커의 두 인스턴스로 640개 조건을 대조해 표시 처리기 실행 전후 256비트 전체가 같음을 확인했습니다. 변경된 비트를 실제로 전송한 시험은 아닙니다. 로컬 신규 시험 12건, 고정 opendbc의 sunnypilot 현대차 시험 21건 및 현대차 기본 시험 11건 통과, 기본 시험 2건 건너뜀. 합성 버스·취소 경로·ccNC 0x162 시험은 실제 타 차종 수신 시험을 대체하지 않습니다.

#### 벤치와 HUD 영상 인수 절차

1. NE HDA2, 카메라 SCC, ccNC, 다른 현대·기아를 분리하고 ECU 버전, 버스, 종제어 여부를 기록합니다. 차량 구동계에서 격리한 순정 클러스터와 HUD에서 순정 녹화 재생을 먼저 확인합니다.
2. 공통 시간 기준으로 CAN, 독립 거리·횡위치 측정, 계기판·HUD 영상 프레임을 정렬합니다. 직선·좌우 곡선·정지·인접 차선·끼어들기·상실·재인식 장면별로 대상 ID와 실제 픽셀 중심, 최초 표시·소거 시각을 주석 처리합니다.
3. 같은 장면에서 차체 기준과 경로 기준을 비교합니다. 오표시·잔류 건수, 좌우 부호, 위치 오차, 진동, 전환·소거 지연과 누락을 각각 기록합니다. 무대상·경계값·상태 0/1/2·오래된 데이터도 포함합니다.
4. 제어 입력 재해석과 ECU 반응, 유효성·상태 충돌이 해소되기 전에는 송신 연결과 배포를 보류합니다. 벤치·HUD 영상·실차 시험은 미수행입니다.

### 실제 패치 파일

- [1.0.0.patch](../../narupilot/patches/versions/hyundai-lead-display/1.0.0.patch)
- SHA-256 `6cd09db9eff4e0164ab1deb2c798dfbd32156830ffe5970ad574ff66720f5662`
- 원본 커밋 `aece4f66fc502f3e57376e9ea8a6e97f8914d50b`

<a id="version-1-0-1"></a>
## 버전 1.0.1

### 변경 사항

초기형 아이오닉 5 NE HDA2에서 기존 순정 선행차 바가 표시된다는 사용자 관찰을 출발점으로 삼습니다. 목표는 그 바의 위치 정확도와 연속성입니다. 이 관찰만으로 횡방향 신호 해석이나 차량 내부 사용처는 판정하지 않습니다.

#### 경로와 통신 계약

- [고정 opendbc 송신기](https://github.com/sunnypilot/opendbc/blob/bce48b33482ade404091adcf06f5e3d601769bb4/opendbc/car/hyundai/hyundaicanfd.py#L128)는 거리 정수부, 상대속도, 반전된 ObjValid, 활성·오버라이드에 따른 SCC_ObjSta를 동적으로 보냅니다. ccNC에는 별도의 0x161·0x162도 있습니다.
- [carrot-wip 분기](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/car/hyundai/carcontroller.py#L711)는 두 경우 모두 같은 416번 32바이트 SCC_CONTROL을 사용합니다. CAMERA_SCC는 순정 인계 대기 때 송신하지 않을 수 있고, [scc2](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/car/hyundai/hyundaicanfd.py#L495)는 수신 필드 복사 후 카운터를 빼고 거리·상대속도·횡위치·상태를 수정합니다. 정차 처리 등이 상태를 추가 변경할 수 있습니다. [일반 경로](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/car/hyundai/hyundaicanfd.py#L583)는 새 딕셔너리에 거리 1과 횡 물리값 0x64를 넣으며 동일한 동적 처리를 호출하지 않습니다.
- [당근파일럿 필터](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/car/hyundai/hyundaicanfd.py#L434)는 가까운 유효 대상을 고르고 우측 양수 −yRel − pathY(dRel)에 0.4초 필터를 적용합니다. 이 버전은 좌표계만 유력 가설로 적용합니다. leadOne과 leadTwo의 역할을 바꾸지 않습니다. 모델 경로 누락·외삽·비단조·비유한·오래된 입력은 차체 좌표로 섞지 않고 후보에서 제외합니다. radar 여부·트랙 전환, 큰 위치·속도 점프, 관측 단절 시 초기화합니다. 두 축의 기존 적응형 저역통과와 속도 예측을 유지합니다.
- [나루파일럿 패커](https://github.com/sunnypilot/opendbc/blob/bce48b33482ade404091adcf06f5e3d601769bb4/opendbc/can/packer.py)와 당근파일럿의 [Python](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/can/packer.py)·[네이티브](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/can/_can_native.pyx)는 floor((물리값−offset)/factor + 0.5) 후 비트 폭에 맞춰 기록합니다. 선언 범위로 포화하지 않습니다. 당근 쪽은 최초 카운터에 rx_counter+1을 쓸 수 있으며 나루 쪽은 분할 카운터까지 처리합니다. 416번은 단일 카운터와 동일한 CRC16입니다.
- 고정 패커로 양쪽 DBC를 각각 로드해 보이는 대상의 −16.4~34.7m/s 512단계에서 나머지 값을 맞춘 전체 프레임 일치와 부호형 횡위치 512단계 복호화를 확인했습니다. 당근 네이티브 모듈 자체는 코드 대조만 했습니다. 기존 9비트에 상위 3을 붙이면 1536이 더해져 오프셋 차이 153.6m/s가 상쇄됩니다. ObjValid=1은 추가 2048에 해당합니다. 따라서 이 등가는 일부 값에서만 성립합니다.
- 기존 원시 바이트 0x64와 비트 47=0은 횡 원시값 200(0m)입니다. 반면 당근 일반 경로의 물리값 100은 변환 후 1200이 되어 9비트에서 176(−2.4m)으로 잘립니다. 12비트 속도 표현 범위는 −170~239.5m/s, 부호형 횡은 −45.6~5.5m입니다. DBC에 적힌 범위와 다릅니다. 204.6m·239.4m/s 미검출 후보는 정상 위치로 필터링하지 않습니다.

#### 전체 256비트 대조

[나루 기준 DBC](https://github.com/sunnypilot/opendbc/blob/bce48b33482ade404091adcf06f5e3d601769bb4/opendbc/dbc/generator/hyundai/hyundai_canfd.dbc#L374)와 [당근 생성 DBC](https://github.com/ajouatom/openpilot/blob/b6abb96322397a9bb700471d68a5be33341706be/opendbc_repo/opendbc/dbc/hyundai_canfd_generated.dbc#L500)를 LSB 0 물리 비트 순으로 분해했습니다. 1은 Intel, 0은 Motorola, +는 부호 없음, −는 부호 있음입니다. 괄호는 배율·오프셋, 대괄호는 원문 선언 범위입니다. 같은 이름으로 이어진 행은 한 신호입니다. 미정의 비트는 각각 9개와 33개이며 나루 쪽 110번은 두 필드가 겹칩니다.

| 비트 | 나루 | 당근 |
|---|---|---|
| 0–15 | CHECKSUM 1+ (1,0) [0…65535] | 동일 |
| 16–23 | COUNTER 1+ (1,0) [0…255] | 동일 |
| 24–34 | ACC_ObjDist 1+ (0.1,0) [0…204.7] | 동일 |
| 35–43 | ACC_ObjRelSpd 1+ (0.1,-16.4) [-16.4…34.7] | ACC_ObjRelSpd 1+ (0.1,-170) [-16.4…34.7] |
| 44–45 | SET_ME_3 0+ (1,0) [0…3] | ACC_ObjRelSpd 1+ (0.1,-170) [-16.4…34.7] |
| 46 | ObjValid 0+ (1,0) [0…3] | ACC_ObjRelSpd 1+ (0.1,-170) [-16.4…34.7] |
| 47 | — | ACC_ObjLatPos 1- (0.1,-20) [0…511] |
| 48–55 | SET_ME_TMP_64 0+ (1,0) [0…63] | ACC_ObjLatPos 1- (0.1,-20) [0…511] |
| 56–63 | ZEROS_7 0+ (1,0) [0…255] | 동일 |
| 64–65 | NEW_SIGNAL_1 1+ (1,0) [0…3] | SysFailState 1+ (1,0) [0…3] |
| 66 | MainMode_ACC 1+ (1,0) [0…1] | 동일 |
| 67 | — | 동일 |
| 68–70 | ACCMode 1+ (1,0) [0…7] | 동일 |
| 71 | ZEROS_9 1+ (1,0) [0…15] | — |
| 72–73 | ZEROS_9 1+ (1,0) [0…15] | TakeOverReq 0+ (1,0) [0…3] |
| 74–75 | ZEROS_9 1+ (1,0) [0…15] | InfoDisplay 1+ (1,0) [0…7] |
| 76 | CRUISE_STANDSTILL 1+ (1,0) [0…1] | InfoDisplay 1+ (1,0) [0…7] |
| 77–78 | ZEROS_5 1+ (1,0) [0…2047] | DriverAlert 1+ (1,0) [0…3] |
| 79 | ZEROS_5 1+ (1,0) [0…2047] | — |
| 80–87 | ZEROS_5 1+ (1,0) [0…2047] | ObjDistLevel 1+ (1,0) [0…255] |
| 88–90 | DISTANCE_SETTING 1+ (1,0) [0…3] | DISTANCE_SETTING 1+ (1,0) [0…15] |
| 91 | ZEROS_8 0+ (1,0) [0…31] | DISTANCE_SETTING 1+ (1,0) [0…15] |
| 92–95 | ZEROS_8 0+ (1,0) [0…31] | — |
| 96–103 | VSetDis 0+ (1,0) [0…255] | 동일 |
| 104 | NEW_SIGNAL_6 0+ (1,0) [0…1] | NSCCOper 1+ (1,0) [0…3] |
| 105 | SET_ME_2 1+ (1,0) [0…7] | NSCCOper 1+ (1,0) [0…3] |
| 106–107 | SET_ME_2 1+ (1,0) [0…7] | NSCCOnOff 1+ (1,0) [0…3] |
| 108–109 | SCC_ObjSta 1+ (1,0) [0…7] | HUD_LEAD_INFO 1+ (1,0) [0…7] |
| 110 | SCC_ObjSta 1+ (1,0) [0…7], ZEROS_10 0+ (1,0) [0…3] | HUD_LEAD_INFO 1+ (1,0) [0…7] |
| 111 | ZEROS_10 0+ (1,0) [0…3] | — |
| 112–114 | ZEROS_6 0+ (1,0) [0…65535] | DriveMode 1+ (1,0) [0…7] |
| 115–127 | ZEROS_6 0+ (1,0) [0…65535] | — |
| 128–138 | aReqValue 1+ (0.01,-10.23) [-10.23…10.24] | 동일 |
| 139 | — | 동일 |
| 140–150 | aReqRaw 1+ (0.01,-10.23) [-10.23…10.24] | 동일 |
| 151 | — | 동일 |
| 152–158 | JerkUpperLimit 0+ (0.1,0) [0…0] | 동일 |
| 159 | — | 동일 |
| 160–166 | JerkLowerLimit 0+ (0.1,0) [0…12.7] | 동일 |
| 167 | — | 동일 |
| 168–169 | NEW_SIGNAL_2 1+ (1,0) [0…3] | AccelLimitBandUpper 0+ (0.02,0) [0…63] |
| 170–173 | NEW_SIGNAL_8 1+ (1,0) [0…15] | AccelLimitBandUpper 0+ (0.02,0) [0…63] |
| 174–175 | — | 동일 |
| 176–178 | OBJ_STATUS 1+ (1,0) [0…7] | AccelLimitBandLower 0+ (0.02,0) [0…63] |
| 179 | — | AccelLimitBandLower 0+ (0.02,0) [0…63] |
| 180–181 | ZEROS_4 0+ (1,0) [0…63] | AccelLimitBandLower 0+ (0.02,0) [0…63] |
| 182–183 | ZEROS_4 0+ (1,0) [0…63] | — |
| 184 | StopReq 0+ (1,0) [0…1] | StopReq 0+ (1,0) [0…3] |
| 185 | ZEROS_3 0+ (1,0) [0…127] | StopReq 0+ (1,0) [0…3] |
| 186–187 | ZEROS_3 0+ (1,0) [0…127] | — |
| 188–189 | ZEROS_3 0+ (1,0) [0…127] | CRUSE_INFO_SET_2 0+ (1,0) [0…3] |
| 190–191 | ZEROS_3 0+ (1,0) [0…127] | — |
| 192–202 | NEW_SIGNAL_15 1+ (0.1,0) [0…204.7] | TARGET_DISTANCE 1+ (0.1,0) [0…204.7] |
| 203–207 | ZEROS_2 0+ (1,0) [0…63] | 동일 |
| 208–255 | ZEROS 0+ (1,0) [0…281474976710655] | 동일 |

### 의존성

없음. 양쪽 DBC를 병합하거나 당근파일럿 코드를 런타임에 불러오지 않습니다.

### 안전 영향

측정은 기록 프레임의 복사본에서 수행합니다. 거리 24–34와 횡위치 47–55만 대체하고 기존 CRC 함수를 적용한 뒤 별도 crc_hqx 검산과 256비트 XOR 대조를 합니다. 카운터·속도·유효성·상태·가속·정지·알림·미정의 비트를 모두 보존합니다. 108–110은 두 정의에서 같은 위치지만 제어 가능 상태와 색상의 동등성은 미확인입니다. StopReq의 폭도 다르므로 타 DBC 전체 재패킹은 배제합니다. ECU가 좌표를 제어 입력으로 쓸 가능성은 남습니다.

### 검증 결과

기존 재생 명령으로 42구간을 다시 분석했습니다. 121,853개 TX 중 신선한 경로·leadOne, 계획 lead0, 상태 1/2, 기존 ObjValid=0, 기존 거리와 차이 2m 미만, 기존 속도 표현 범위 등을 만족한 **751건만** 후보로 비교했습니다. 제외한 건은 성공 표본으로 세지 않았습니다.

- 739건 변경, 12건 동일. 거리 717건, 횡 581건, 비트 47은 523건, CRC 739건 변경. 범위 밖 비트 변경 0건입니다. 활성 후보 중 750건의 보간 거리 평균 절대오차는 0.5052→0.0741m, 751건의 경로 기준 횡오차는 0.0887→0.0256m입니다. 같은 입력에서 만든 대리 지표이며 물리적 정답은 아닙니다.
- 별도 진단으로 문맥 선별 전 후보 24,560건에서 이전 32비트 일괄 치환을 가정하면 886건에서 44–46 중 하나 이상이 바뀝니다. 이를 실제 허용하지 않습니다. 경로가 없어 제외한 검출 관측은 22,896건입니다. 상태가 1·2여도 후보를 쓰지 않은 TX가 7,373건입니다. 한정된 주행 조건의 수치를 전체 주행으로 일반화하지 않습니다.
- 연속 9표본 창 7,761개의 종/횡 오차는 무필터 0.2013/0.0402m, 고정 0.1881/0.0410m, 적응형 0.1433/0.0356m입니다. 적응형 진동은 0.1658/0.0209m, 등가 지연은 25.4/26.0ms입니다. 이전 버전과 표본 선정이 다릅니다. 연속 트랙 전환 표본 부족으로 화면 전환 시간을 판정하지 않습니다.
- 로컬 시험 15건에 단일 비트 변조 256종, 고정 패커의 동적 HDA2 512조건, 카메라 취소·ccNC 분리 시험을 포함했습니다. 이전 비활성 상태 640쌍 비교는 변경 프레임의 근거에서 제외합니다.

#### 남은 승인 조건과 격리 벤치

순정 표시의 존재는 사용자 관찰로 확인됐습니다. 다음 시험은 미수행이며 각각 결과를 남길 때까지 Draft와 배포 보류를 유지합니다.

1. 실차 버스와 물리적으로 분리한 계기판·HUD 벤치에서 15.36m 고정 대상을 중앙·좌우로 이동시킵니다. 차체 우측 0.5m와 경로 우측 0.5m를 동시에 주면 경로 기준은 중앙, 차체 기준은 우측입니다. 좌우 반전, 직선·곡선, 0.1m 홀짝 변화로 비트 47의 의미를 가릅니다.
2. 거리 램프, 정차, 급격한 끼어들기, 트랙 교체, 인식 상실, 지연과 재획득을 동기 영상으로 대조합니다. 표시 지연·잔상·좌우 부호·상태 0/1/2·소거를 기록합니다. 실제 제어 네트워크에는 합성 메시지를 보내지 않습니다.
3. 해당 NE HDA2의 순정 동적 수신 및 카메라 SCC·ccNC 별도 로그에서 제어 대상과 위치 해석, 수신 ECU의 반응과 제어 입력 불변을 검증합니다. 차량별 증거 없이 적용 범위를 넓히지 않습니다. 신호·안전 독립 검토 후에만 송신 연결과 배포를 재평가합니다.

### 실제 패치 파일

- [1.0.1.patch](../../narupilot/patches/versions/hyundai-lead-display/1.0.1.patch)
- SHA-256 `2397e880f3d4b11c8916221fa7ba84b73ebf12d31c2002d4e8805a6a075382ce`
- 원본 커밋 `a244f4bdd4cddf6d98f4b25cc6b70b3e3c15b655`

<a id="version-1-0-2"></a>
## 버전 1.0.2

### 변경 사항

[기존 연구 #150](https://github.com/narupilot/narupilot/pull/150)의 32바이트 SCC_CONTROL 해석을 opendbc hyundai-lead-display@1.0.0에서 가져옵니다. 기존 표시를 위한 예측과 양축 필터, 대상 전환 및 비교 도구는 본체에 남습니다.

### 안전 영향

오프라인 분석 전용이며 송신기와 주행 경로에 연결하지 않습니다. 순정 비트의 물리 의미, 차량 제어 영향 및 HUD 영상 검증은 남아 있습니다.

### 검증 결과

공개 수신 CAN 438,283개 중 SCC 3,001개와 처리기 합성 입력 120,000개에서 이전 결과와 일치했습니다. sendcan이 없어 실제 송신 비교와 원래 42구간 재생으로 간주하지 않습니다.

### 의존성

`opendbc-integration@1.0.1`

### 실제 패치 파일

- [`1.0.2.patch`](../../narupilot/patches/versions/hyundai-lead-display/1.0.2.patch)
- SHA-256 `30bf1d72b38b83d611548f853f3d8d548633b98b5b51e6276ac6b990cef61032`
- 원본 커밋 `6e6155e7c469e241f43cd4e4cdabb2931d461b4d`

<a id="version-1-0-3"></a>
## 버전 1.0.3

### 변경 사항

제품 변경 없이 `hyundai-lead-display@1.0.2`의 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.2`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.3.patch`](../../narupilot/patches/versions/hyundai-lead-display/1.0.3.patch)
- SHA-256 `f6cf6c97b8469e71e88cb0cae6cb90e23db7e6dcc3933327be45d7b97b5ef7e9`
- 원본 커밋 `ed19e9d1b418779cf2909a6b9adca1a17c89cc25`

<a id="version-1-0-4"></a>
## 버전 1.0.4

### 변경 사항

제품 변경 없이 `hyundai-lead-display@1.0.3`의 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.3`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.4.patch`](../../narupilot/patches/versions/hyundai-lead-display/1.0.4.patch)
- SHA-256 `1bebda694f10161a1781c7aaf3d475cd04dae68597ba1b7f319894b336b479f6`
- 원본 커밋 `44515ad06890ac5bd8c6a436dff31a6bf408aee4`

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

- [`1.0.5.patch`](../../narupilot/patches/versions/hyundai-lead-display/1.0.5.patch)
- SHA-256 `3f5b8f795f9b806bc22931bc2d5760aaf3ba33645862bc2cace944697ab4bf80`
- 원본 커밋 `390c9665770e9ef14993e1e8b9f03f564f389f56`

<a id="version-1-0-6"></a>
## 버전 1.0.6

### 변경 사항

제품 변경 없이 `hyundai-lead-display@1.0.5`의 의존 버전을 갱신합니다.

### 의존성

`opendbc-integration@1.0.5`

### 안전 영향

별도 안전 검토와 실기기 검증이 필요합니다.

### 검증 결과

제품 및 실기기 검증은 미수행입니다.

### 실제 패치 파일

- [`1.0.6.patch`](../../narupilot/patches/versions/hyundai-lead-display/1.0.6.patch)
- SHA-256 `1befeec8ecaf012c8d8b9e1351ca1dd6aea3e33e5c2acc95150f1eb44968dd26`
- 원본 커밋 `0b19f91e423f02458020bf93ef974e0874360588`

<a id="version-1-0-7"></a>
## 버전 1.0.7

### 변경 사항

새 opendbc의 ccNC 0x162 시험 호출에 인터셉터·선행차 데이터·가림 슬롯 인자를 전달합니다. 일반 ccNC의 기존 거리와 횡좌표, 인터셉터의 부호 있는 횡좌표와 가림 슬롯 처리를 함께 확인합니다. 표시 연구 코드와 차량 송신 경로에는 변경이 없습니다.

### 의존성

`opendbc-integration@1.0.6`

### 안전 영향

기존 제어·운전자 감시 정책 및 설정 권한 제한을 유지합니다.

### 검증 결과

일반 및 인터셉터 ccNC 프레임의 회귀 시험을 통과했습니다. 전체 재생 및 통합 검사 결과는 해당 Dev PR에 기록합니다. 실기기·실차 시험은 미수행입니다.

### 실제 패치 파일

- [`1.0.7.patch`](../../narupilot/patches/versions/hyundai-lead-display/1.0.7.patch)
- SHA-256 `ac3599a014053f5b7471823cedadf8aecab3ead2766dafd1455cbf14ee7648ef`
- 원본 커밋 `d6f7ce4d37a055e8eeffefeda6c24794a5e91c64`
