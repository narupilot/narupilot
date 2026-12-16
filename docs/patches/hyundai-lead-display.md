<!-- patch-doc
id: hyundai-lead-display
category: product
name: 현대·기아 선행차 표시
summary: 기록된 CAN FD와 선행차 관측으로 예측·적응형 필터를 비교합니다. 차량 송신은 비활성입니다.
-->

# hyundai-lead-display — 현대·기아 선행차 표시

## 개발 목적

초기형 아이오닉 5 NE HDA2의 계기판·HUD에 선행차가 계단식으로 움직이거나 옆으로 어긋나는 원인을 분리합니다. 이 버전은 **오프라인 표시 후보**입니다. 차량 송신, 자동 시작, 실차 배포와 Stable 편입은 하지 않습니다.

## 작동 원리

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
