#pragma once

// 성능 테스트 도우미 (tests/performance_test.cpp 에서 사용)
//
//   const std::chrono::milliseconds kTimeLimit(100);  // PROBLEM.md 시간 제한
//
//   long long result = 0;
//   expect_within_time_limit(kTimeLimit, [&] { result = sum(data); });
//   EXPECT_EQ(result, expected);  // 결과를 검증해야 최적화로 호출이 사라지지 않는다
//
// 측정 결과는 "[PERF] <테스트> measured=<ms>ms limit=<ms>ms result=<PASS|FAIL|ABORTED>"
// 형식으로 출력되며, scripts/submit 이 이 줄을 읽어 요약표와 REVIEW.md에 기록한다.
//
// 레포 규칙에 따라 사용자 정의 namespace를 쓰지 않는다. 내부용 이름에는 cppgym_ 접두사를 붙인다.

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <limits>
#include <mutex>
#include <string>
#include <thread>
#include <utility>

#include <gtest/gtest.h>

struct TimeLimitOptions
{
    // 제한 시간을 넘으면 다시 측정하는 최대 횟수 (일시적인 지연 대비). 가장 빠른 값을 쓴다.
    // 측정 대상이 상태를 바꾸는 작업이라 여러 번 실행하면 안 되면 1로 둔다.
    int max_attempts = 3;
    // 한 번의 실행이 제한 시간의 이 배수(최소 제한 + 1초)를 넘으면 프로세스를 즉시 끝낸다.
    // 느린 풀이(예: O(N^2))를 끝까지 기다리지 않기 위함이다.
    double abort_factor = 10.0;
};

// ---- 내부 구현 (직접 쓰지 않는다) ----
std::string cppgym_current_test_name();
void cppgym_print_perf_line(const std::string& name, double measured_ms, double limit_ms,
                            const char* result);

// 측정 중인 코드가 너무 오래 걸리면 결과를 출력하고 프로세스를 끝내는 감시 스레드
class CppgymPerfWatchdog
{
public:
    CppgymPerfWatchdog(std::string name, double limit_ms, double abort_after_ms);
    ~CppgymPerfWatchdog();

    CppgymPerfWatchdog(const CppgymPerfWatchdog&) = delete;
    CppgymPerfWatchdog& operator=(const CppgymPerfWatchdog&) = delete;

private:
    void run();

    std::string name_;
    double limit_ms_;
    double abort_after_ms_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool done_ = false;
    std::thread thread_;  // 다른 멤버가 모두 초기화된 뒤 시작해야 하므로 마지막에 둔다
};

// fn()의 실행 시간을 측정해 limit 안에 끝나는지 검사한다(EXPECT). 측정값(ms)을 반환한다.
template <typename Fn>
double expect_within_time_limit(std::chrono::milliseconds limit, Fn&& fn,
                                const TimeLimitOptions& options = TimeLimitOptions())
{
    typedef std::chrono::steady_clock Clock;
    typedef std::chrono::duration<double, std::milli> Millis;

    const std::string name = cppgym_current_test_name();
    const double limit_ms = Millis(limit).count();
    const double abort_after_ms = (std::max)(limit_ms * options.abort_factor, limit_ms + 1000.0);
    const int attempts = (std::max)(1, options.max_attempts);

    double best_ms = std::numeric_limits<double>::infinity();
    for (int attempt = 0; attempt < attempts; ++attempt)
    {
        double elapsed_ms = 0.0;
        {
            CppgymPerfWatchdog watchdog(name, limit_ms, abort_after_ms);
            const Clock::time_point start = Clock::now();
            fn();
            elapsed_ms = Millis(Clock::now() - start).count();
        }
        best_ms = (std::min)(best_ms, elapsed_ms);
        // 통과했거나 제한의 2배를 넘을 만큼 명백히 느리면 다시 재지 않는다.
        if (elapsed_ms <= limit_ms || elapsed_ms > limit_ms * 2.0)
        {
            break;
        }
    }

    const bool passed = best_ms <= limit_ms;
    cppgym_print_perf_line(name, best_ms, limit_ms, passed ? "PASS" : "FAIL");
    EXPECT_LE(best_ms, limit_ms) << "제한 시간 초과: " << best_ms << " ms (제한 " << limit_ms
                                 << " ms). 요구 시간 복잡도와 상수 비용을 확인하세요.";
    return best_ms;
}

// 한 번만 재야 하는 경우의 편의 함수 (TimeLimitOptions의 max_attempts = 1)
template <typename Fn>
double expect_within_time_limit_once(std::chrono::milliseconds limit, Fn&& fn)
{
    TimeLimitOptions options;
    options.max_attempts = 1;
    return expect_within_time_limit(limit, std::forward<Fn>(fn), options);
}
