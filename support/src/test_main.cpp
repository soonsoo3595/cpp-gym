// 모든 문제의 테스트 실행 파일이 공유하는 main 함수.
//   - 등록된 테스트가 없으면 실패로 처리한다 (빈 테스트 파일이 "통과"로 보이지 않도록).
//   - 테스트 하나가 제한 시간(기본 60초)을 넘으면 테스트 이름을 출력하고 중단한다.
//     (무한 루프, 교착 상태, 요구 복잡도보다 훨씬 느린 풀이를 빨리 알려 주기 위함)
//     환경 변수 CPPGYM_TEST_TIMEOUT=<초> 로 바꿀 수 있고 0이면 끈다. 디버거가 붙어 있으면 끈다.
//   - Debug 빌드에서는 테스트마다 메모리 누수를 검사한다.

#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>

#include <gtest/gtest.h>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#if defined(CPPGYM_LEAK_CHECK)
#include "leak_check.hpp"
#endif

namespace
{
constexpr long long kDefaultTestTimeoutSec = 60;

// ---------------------------------------------------------------------------
// 테스트별 시간 제한
// ---------------------------------------------------------------------------
std::string read_env(const char* name)
{
    // MSVC는 std::getenv에 C4996(안전하지 않은 함수) 경고를 내므로 Win32 API를 쓴다.
    char buffer[64] = {};
    const DWORD length = GetEnvironmentVariableA(name, buffer, sizeof(buffer));
    return (length > 0 && length < sizeof(buffer)) ? std::string(buffer, length) : std::string();
}

long long test_timeout_seconds()
{
    if (IsDebuggerPresent() != 0)
    {
        return 0;
    }
    const std::string value = read_env("CPPGYM_TEST_TIMEOUT");
    if (value.empty())
    {
        return kDefaultTestTimeoutSec;
    }
    return std::strtoll(value.c_str(), nullptr, 10);
}

// 테스트가 시작될 때 마감 시각을 정하고, 끝나기 전에 마감이 지나면 프로세스를 끝낸다.
class TestWatchdog
{
public:
    explicit TestWatchdog(long long timeout_sec) : timeout_(timeout_sec), thread_([this] { run(); })
    {
    }

    ~TestWatchdog()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        cv_.notify_all();
        thread_.join();
    }

    TestWatchdog(const TestWatchdog&) = delete;
    TestWatchdog& operator=(const TestWatchdog&) = delete;

    void arm(const ::testing::TestInfo* info)
    {
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            current_ = info;
            deadline_ = Clock::now() + timeout_;
        }
        cv_.notify_all();
    }

    void disarm()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            current_ = nullptr;
        }
        cv_.notify_all();
    }

private:
    using Clock = std::chrono::steady_clock;

    void run()
    {
        std::unique_lock<std::mutex> lock(mutex_);
        while (!stop_)
        {
            if (current_ == nullptr)
            {
                cv_.wait(lock);
                continue;
            }
            cv_.wait_until(lock, deadline_);
            if (!stop_ && current_ != nullptr && Clock::now() >= deadline_)
            {
                report_timeout_and_exit();
            }
        }
    }

    [[noreturn]] void report_timeout_and_exit() const
    {
        std::printf("[TIMEOUT] %s.%s seconds=%lld\n", current_->test_suite_name(), current_->name(),
                    static_cast<long long>(timeout_.count()));
        // MSVC 2019는 printf 형식 문자열 안의 한글에 C4819 경고를 내므로 iostream을 쓴다.
        std::cout
            << "[cppgym] " << current_->test_suite_name() << '.' << current_->name()
            << ": 테스트가 " << timeout_.count() << "초 안에 끝나지 않아 중단했습니다.\n"
            << "          무한 루프, 교착 상태, 또는 요구 복잡도보다 느린 풀이인지 확인하세요."
            << std::endl;
        std::_Exit(1);
    }

    std::chrono::seconds timeout_;
    std::mutex mutex_;
    std::condition_variable cv_;
    const ::testing::TestInfo* current_ = nullptr;
    Clock::time_point deadline_{};
    bool stop_ = false;
    std::thread thread_;  // 다른 멤버가 모두 초기화된 뒤 시작해야 하므로 마지막에 둔다
};

class TestTimeoutListener final : public ::testing::EmptyTestEventListener
{
public:
    explicit TestTimeoutListener(TestWatchdog& watchdog) : watchdog_(watchdog) {}

    void OnTestStart(const ::testing::TestInfo& info) override { watchdog_.arm(&info); }
    void OnTestEnd(const ::testing::TestInfo& /*info*/) override { watchdog_.disarm(); }

private:
    TestWatchdog& watchdog_;
};

// ---------------------------------------------------------------------------
// 메모리 누수 검사 (Debug 빌드)
// ---------------------------------------------------------------------------
#if defined(CPPGYM_LEAK_CHECK)
// 테스트 시작과 끝의 살아 있는 할당 개수를 비교한다.
// 실패한 테스트는 gtest가 실패 기록에 메모리를 쓰므로 검사하지 않는다.
class LeakCheckListener final : public ::testing::EmptyTestEventListener
{
public:
    void OnTestStart(const ::testing::TestInfo& /*info*/) override
    {
        start_ = cppgym_live_allocations();
    }

    void OnTestEnd(const ::testing::TestInfo& info) override
    {
        const long long leaked = cppgym_live_allocations() - start_;
        if (leaked <= 0 || !info.result()->Passed())
        {
            return;
        }
        std::printf("[LEAK] %s.%s blocks=%lld\n", info.test_suite_name(), info.name(), leaked);
        std::fflush(stdout);
        ADD_FAILURE() << "메모리 누수 감지: 테스트가 끝났는데 해제되지 않은 동적 할당이 " << leaked
                      << "개 남아 있습니다.\n"
                      << "  new/delete(또는 new[]/delete[]) 짝과 소유권(RAII)을 확인하세요.\n"
                      << "  (함수 안 static 객체를 처음 만든 경우에도 이렇게 보일 수 있습니다)";
    }

private:
    long long start_ = 0;
};

// 표준 라이브러리가 처음 쓰일 때 한 번만 하는 할당(로캘 등)을 미리 끝내 둔다.
void warm_up_lazy_allocations()
{
    std::ostringstream out;
    out << 1 << ' ' << 1.5 << ' ' << "warm-up";
    const std::string text = out.str() + std::to_string(42);
    (void)text;
}
#endif

// ---------------------------------------------------------------------------
// Windows 콘솔 출력
// ---------------------------------------------------------------------------
// 콘솔에 직접 출력할 때만 코드 페이지를 UTF-8로 바꾸고, 끝나면 원래대로 돌려놓는다.
// (출력이 파이프로 연결된 경우에는 바이트가 그대로 UTF-8로 전달되므로 건드리지 않는다)
class ScopedUtf8Console
{
public:
    ScopedUtf8Console()
    {
        if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) == FILE_TYPE_CHAR)
        {
            previous_ = GetConsoleOutputCP();
            SetConsoleOutputCP(CP_UTF8);
        }
    }
    ~ScopedUtf8Console()
    {
        if (previous_ != 0)
        {
            SetConsoleOutputCP(previous_);
        }
    }
    ScopedUtf8Console(const ScopedUtf8Console&) = delete;
    ScopedUtf8Console& operator=(const ScopedUtf8Console&) = delete;

private:
    UINT previous_ = 0;
};

}  // namespace

int main(int argc, char** argv)
{
    const ScopedUtf8Console utf8_console;

    ::testing::InitGoogleTest(&argc, argv);
    ::testing::UnitTest& unit_test = *::testing::UnitTest::GetInstance();

    if (unit_test.total_test_count() == 0)
    {
        // MSVC 2019는 printf 형식 문자열 안의 한글에 C4819 경고를 내므로 fputs를 쓴다.
        std::fputs("[cppgym] 등록된 테스트가 없습니다. tests/ 에 테스트를 작성하세요.\n", stderr);
        return 1;
    }

    // Append한 리스너는 gtest가 소유한다. 시간 제한 리스너만 끝난 뒤 되찾아 감시 스레드와 함께
    // 정리한다.
    const long long timeout_sec = test_timeout_seconds();
    std::unique_ptr<TestWatchdog> watchdog;
    TestTimeoutListener* timeout_listener = nullptr;
    if (timeout_sec > 0)
    {
        watchdog = std::make_unique<TestWatchdog>(timeout_sec);
        timeout_listener = new TestTimeoutListener(*watchdog);
        unit_test.listeners().Append(timeout_listener);
    }

#if defined(CPPGYM_LEAK_CHECK)
    // 누수 검사 리스너는 마지막에 붙여야 테스트 본문에 가장 가깝게 할당 수를 잰다.
    warm_up_lazy_allocations();
    unit_test.listeners().Append(new LeakCheckListener);
#endif

    const int result = RUN_ALL_TESTS();
    if (timeout_listener != nullptr)
    {
        delete unit_test.listeners().Release(timeout_listener);
    }
    return result;
}
