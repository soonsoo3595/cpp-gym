// [39] array-deque — 성능 테스트 (Release 빌드에서 실행)
// N = 10^6, k = 5000. 구간마다 최댓값을 다시 찾는 O(Nk) 풀이는 비교가 약 5×10^9 번이라 제한을 크게
// 넘는다.

#include <gtest/gtest.h>

#include "array_deque.hpp"
#include "cppgym/perf.hpp"

constexpr size_t kMaxN = 1000000;
constexpr size_t kWindow = 5000;
constexpr chrono::milliseconds kTimeLimit{100};

// 몇 군데만 직접 계산해 확인한다
void expect_some_windows(const vector<int>& values, const vector<int>& result)
{
    ASSERT_EQ(result.size(), values.size() - kWindow + 1);
    for (size_t start : {size_t{0}, size_t{1}, size_t{12345}, size_t{500000}, result.size() - 1})
    {
        const int expected = *max_element(values.begin() + start, values.begin() + start + kWindow);
        EXPECT_EQ(result[start], expected) << "start = " << start;
    }
}

TEST(SlidingWindowMaxPerf, RandomValues)
{
    mt19937 engine(2024);
    uniform_int_distribution<int> value(-1000000000, 1000000000);
    vector<int> values(kMaxN);
    for (int& v : values)
    {
        v = value(engine);
    }

    vector<int> result;
    expect_within_time_limit(kTimeLimit, [&] { result = sliding_window_max(values, kWindow); });
    expect_some_windows(values, result);
}

TEST(SlidingWindowMaxPerf, Descending)
{
    // 내림차순이면 덱에 원소가 k 개까지 쌓인다
    vector<int> values(kMaxN);
    for (size_t i = 0; i < kMaxN; ++i)
    {
        values[i] = static_cast<int>(kMaxN - i);
    }

    vector<int> result;
    expect_within_time_limit(kTimeLimit, [&] { result = sliding_window_max(values, kWindow); });
    expect_some_windows(values, result);
}
