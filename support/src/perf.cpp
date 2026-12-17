#include "cppgym/perf.hpp"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <utility>

std::string cppgym_current_test_name()
{
    const ::testing::TestInfo* info = ::testing::UnitTest::GetInstance()->current_test_info();
    if (info == nullptr)
    {
        return "unknown";
    }
    return std::string(info->test_suite_name()) + "." + info->name();
}

void cppgym_print_perf_line(const std::string& name, double measured_ms, double limit_ms,
                            const char* result)
{
    std::printf("[PERF] %s measured=%.3fms limit=%.3fms result=%s\n", name.c_str(), measured_ms,
                limit_ms, result);
    std::fflush(stdout);
}

CppgymPerfWatchdog::CppgymPerfWatchdog(std::string name, double limit_ms, double abort_after_ms)
    : name_(std::move(name)),
      limit_ms_(limit_ms),
      abort_after_ms_(abort_after_ms),
      thread_([this] { run(); })
{
}

CppgymPerfWatchdog::~CppgymPerfWatchdog()
{
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        done_ = true;
    }
    cv_.notify_one();
    thread_.join();
}

void CppgymPerfWatchdog::run()
{
    std::unique_lock<std::mutex> lock(mutex_);
    const auto timeout = std::chrono::duration<double, std::milli>(abort_after_ms_);
    if (cv_.wait_for(lock, timeout, [this] { return done_; }))
    {
        return;
    }
    cppgym_print_perf_line(name_, abort_after_ms_, limit_ms_, "ABORTED");
    // MSVC 2019는 printf 형식 문자열 안의 한글에 C4819 경고를 내므로 iostream을 쓴다.
    std::cout << "[cppgym] " << name_ << ": 실행이 " << static_cast<long long>(abort_after_ms_)
              << " ms를 넘어 중단했습니다 (제한 " << static_cast<long long>(limit_ms_)
              << " ms). 요구 시간 복잡도를 만족하는지 확인하세요." << std::endl;
    std::_Exit(1);
}
