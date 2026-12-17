// [31] chrono — 구현

#include "chrono_usage.hpp"

string format_hms(milliseconds length)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

duration<double, milli> average_ms(const vector<microseconds>& samples)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

seconds round_to_seconds(milliseconds value)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

nanoseconds measure(const function<void()>& work)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

bool Cooldown::try_use(Clock::time_point now)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

milliseconds Cooldown::remaining(Clock::time_point now) const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

StepResult advance_fixed_step(nanoseconds accumulated, nanoseconds elapsed, nanoseconds step, int max_steps)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
