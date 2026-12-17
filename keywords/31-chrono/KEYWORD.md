# [31] chrono

- 난이도: ★★★☆☆
- 예상 소요 시간: 60분
- 관련 표준 기능: `duration`, `duration_cast`, `time_point`, `steady_clock`, `system_clock`, `ratio`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/chrono_usage.hpp`에 있다.

## 키워드 개요
chrono는 시간을 **단위가 붙은 타입**으로 다룬다. `milliseconds(1500)`과 `seconds(1)`은 타입이 다르고, 더하거나 비교할 때 단위를 자동으로 맞춘다.
정수 하나에 "이건 밀리초" 주석을 다는 방식에서 생기는 단위 실수를 컴파일러가 막아 준다.

## 핵심 개념
- `duration<Rep, Period>`: 값(Rep)과 단위(ratio). `milliseconds`는 `duration<long long, milli>`.
- 정밀도를 잃지 않는 변환은 암시적(초 → 밀리초), 잃는 변환은 `duration_cast` 필요(밀리초 → 초, **0 쪽으로 버림**).
- 실수 Rep(`duration<double, milli>`)이면 어느 방향이든 암시적으로 바뀐다.
- `time_point`는 어떤 시계의 기준점 + duration. 시각 - 시각 = duration, 시각 + duration = 시각.
- `steady_clock`은 거꾸로 가지 않는다 (경과 시간 측정용). `system_clock`은 벽시계라 사용자가·NTP가 바꿀 수 있다.

## 실무에서는
- **쿨다운·버프 지속 시간·타임아웃**: 만료 시각(time_point)을 저장하고 지금과 비교한다 (B1·B2). 현재 시각을 인자로 받으면 테스트에서 시간을 조종할 수 있다.
- **고정 시간 간격 루프**: 물리·서버 틱은 프레임 시간과 상관없이 16ms 같은 고정 간격으로 돌린다. 밀린 시간이 너무 많으면 버려서 "죽음의 나선"을 막는다 (B3).
- **프로파일링**: 함수·패킷 처리 시간 측정, 평균·최대 기록 (A2·A4).
- **로그·UI 표시**: 남은 시간, 플레이 시간 포맷 (A1).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `format_hms` | 시:분:초.밀리초 | duration_cast로 단위별 분해 |
| A | `average_ms` | 평균 | 실수 duration |
| A | `round_to_seconds` | 반올림 | duration_cast의 버림, 음수 |
| A | `measure` | 실행 시간 | steady_clock, 예외 |
| B | `Cooldown` | 쿨다운 | time_point 저장, 올림 |
| B | `advance_fixed_step` | 고정 간격 루프 | duration 나눗셈·나머지 |

## 헷갈리는 포인트
1. **`duration_cast<seconds>(milliseconds(1999))`는?**
   1초다. 반올림이 아니라 0 쪽으로 버린다. 음수도 0 쪽이라 -1999ms → -1s. C++17의 `round`, `ceil`, `floor`가 이것을 채운다.
2. **A1에서 `length.count() / 3600000` 같은 계산의 문제는?**
   동작은 하지만 단위를 손으로 적어 실수하기 쉽다. `auto h = duration_cast<hours>(length); length -= h;` 순서로 큰 단위부터 떼면 숫자를 적을 일이 없다.
3. **B2에서 남은 시간을 duration_cast<milliseconds>로 하면?**
   time_point 차이는 steady_clock의 단위(MSVC는 나노초)다. 9.5ms를 버림하면 9ms, 0.5ms를 버리면 0ms가 되어 "남은 시간 0인데 못 쓴다"가 생긴다. 표시용 남은 시간은 올림한다.
4. **duration끼리 나누면?**
   `d1 / d2`는 단위 없는 정수(Rep)다. `d1 % d2`는 duration이다. B3이 이 둘로 끝난다.
5. **`system_clock`으로 쿨다운을 재면?**
   서버 시계를 조정하면 쿨다운이 갑자기 끝나거나 아주 길어진다. 경과 시간은 항상 steady_clock. 날짜·로그 표시만 system_clock.
6. **`sleep_for(30ms)`가 정확히 30ms인가?**
   최소 30ms이고 OS 스케줄러 때문에 더 길다 (Windows 기본 타이머 해상도는 약 15.6ms). 테스트가 상한을 넉넉히 두는 이유다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A3: duration_cast로 버린 초와 원래 값의 차이(나머지)를 보고, 그 절댓값이 500ms 이상이면 0에서 먼 쪽으로 1초 더한다.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: `_readyAt - now`가 0 이하면 0. 아니면 밀리초로 올림한다 (버림한 값이 원래보다 작으면 1ms 더하기).
</details>
