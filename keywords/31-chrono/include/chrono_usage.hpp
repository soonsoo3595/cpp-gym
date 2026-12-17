#pragma once

// [31] chrono — 과제 (src/chrono_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 시간은 chrono 의 duration / time_point 로 다룬다. 중간에 정수 "밀리초" 변수로 바꿔 계산하지 않는다 (출력용 count() 는 허용)
// - 경과 시간 측정은 steady_clock
// - 성능 요구 없음

using namespace chrono;
using Clock = steady_clock;

// ---- A. 동작 익히기 ----

// A1. 길이를 "HH:MM:SS.mmm" 으로. 시는 2자리 이상(넘치면 그대로 길게), 나머지는 고정 자릿수
// - 예: 3723004ms → "01:02:03.004", 100 시간 → "100:00:00.000". 전제: length >= 0
string format_hms(milliseconds length);

// A2. 샘플들의 평균을 실수 밀리초로 ({1000us, 2000us, 4000us} → 2.333...ms). 비었으면 0
duration<double, milli> average_ms(const vector<microseconds>& samples);

// A3. 가장 가까운 초로 반올림. 정확히 0.5 초면 0 에서 먼 쪽 (1500ms → 2s, -1500ms → -2s, 1499ms → 1s)
seconds round_to_seconds(milliseconds value);

// A4. work 를 한 번 실행하는 데 걸린 시간 (steady_clock). work 의 예외는 그대로 나간다
nanoseconds measure(const function<void()>& work);

// ---- B. 응용: 쿨다운과 고정 시간 간격 게임 루프 ----

// 스킬 쿨다운. 시각은 밖에서 넣는다 (테스트에서 시간을 조종할 수 있게)
class Cooldown
{
public:
    explicit Cooldown(milliseconds length) : _length(length)
    {
    }

    // B1. 쓸 수 있으면 지금부터 쿨다운을 시작하고 true. 아직 쿨다운 중이면 false
    // - 한 번도 쓰지 않았으면 쓸 수 있다. 정확히 length 가 지난 시각에는 쓸 수 있다
    bool try_use(Clock::time_point now);

    // B2. 다시 쓸 수 있을 때까지 남은 시간. 쓸 수 있으면 0 (음수가 아니다)
    milliseconds remaining(Clock::time_point now) const;

private:
    milliseconds _length;
    bool _used = false;
    Clock::time_point _readyAt;
};

struct StepResult
{
    int steps;              // 이번 프레임에 돌릴 고정 업데이트 횟수
    nanoseconds leftover;   // 다음 프레임으로 넘길 남은 시간
};

// B3. 고정 시간 간격 루프: 쌓인 시간 accumulated + 이번 프레임 시간 elapsed 를 step 단위로 나눈다
// - steps = (accumulated + elapsed) / step, leftover = 나머지
// - steps 가 max_steps 보다 크면 max_steps 만 돌리고 leftover 는 0 (밀린 시간은 버린다)
// - 전제: step > 0, max_steps >= 1, 시간은 0 이상
StepResult advance_fixed_step(nanoseconds accumulated, nanoseconds elapsed, nanoseconds step, int max_steps);
