// [000] 정수 배열의 합 — 성능 테스트 (Release 빌드에서 실행)
// PROBLEM.md의 최대 데이터 크기와 시간 제한을 그대로 사용한다.
// O(N) 풀이는 수 ms 안에 끝나고, O(N^2) 풀이는 제한을 크게 넘는다.

#include <gtest/gtest.h>

#include "array_sum.hpp"
#include "cppgym/perf.hpp"

constexpr size_t kMaxN = 10'000'000;             // PROBLEM.md 입력 조건: N ≤ 10^7
constexpr chrono::milliseconds kTimeLimit{100};  // PROBLEM.md 시간 제한: 호출당 100 ms

// 0, 1, ..., 999 에서 500을 뺀 값을 반복한다. 1000개마다 합이 -500이다.
static vector<int> make_input()
{
    vector<int> values(kMaxN);
    for (size_t i = 0; i < values.size(); ++i)
    {
        values[i] = static_cast<int>(i % 1000) - 500;
    }
    return values;
}

constexpr long long kExpectedTotal = -500LL * static_cast<long long>(kMaxN / 1000);

TEST(Performance, Sum)
{
    const vector<int> values = make_input();

    long long result = 0;
    expect_within_time_limit(kTimeLimit, [&] { result = sum(values); });
    EXPECT_EQ(result, kExpectedTotal);
}

TEST(Performance, RangeSum)
{
    const vector<int> values = make_input();

    long long result = 0;
    expect_within_time_limit(kTimeLimit, [&] { result = range_sum(values, 0, values.size()); });
    EXPECT_EQ(result, kExpectedTotal);
}
