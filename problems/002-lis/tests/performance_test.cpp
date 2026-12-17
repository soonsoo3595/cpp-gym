// [002] LIS — 성능 테스트 (Release 빌드에서 실행)
// PROBLEM.md의 최대 데이터 크기와 시간 제한을 그대로 사용한다.
// 기대값을 알 수 있도록 구조가 정해진 입력을 쓴다 (lis_test_support.hpp).
// O(N log N) 방법을 O(N²)로 풀면 N = 10^6에서 제한을 크게 넘는다.

#include <gtest/gtest.h>

#include "cppgym/perf.hpp"
#include "lis.hpp"
#include "lis_test_support.hpp"

constexpr size_t kMaxN = 1'000'000;  // PROBLEM.md 입력 조건: N ≤ 10^6
constexpr size_t kMaxDpN = 10'000;   // PROBLEM.md 입력 조건: lis_length_dp 는 N ≤ 10^4
constexpr chrono::milliseconds kFastLimit{500};   // binary_search, non_decreasing
constexpr chrono::milliseconds kSlowLimit{1000};  // fenwick, lis_sequence
constexpr chrono::milliseconds kDpLimit{500};     // dp

TEST(Performance, DpQuadratic)
{
    const vector<int> values = descending_blocks(100, 100);  // N = 10^4, LIS = 100
    ASSERT_EQ(values.size(), kMaxDpN);
    size_t result = 0;
    expect_within_time_limit(kDpLimit, [&] { result = lis_length_dp(values); });
    EXPECT_EQ(result, 100u);
}

TEST(Performance, BinarySearchBlocks)
{
    const vector<int> values = descending_blocks(1000, 1000);  // LIS = 1000
    ASSERT_EQ(values.size(), kMaxN);
    size_t result = 0;
    expect_within_time_limit(kFastLimit, [&] { result = lis_length_binary_search(values); });
    EXPECT_EQ(result, 1000u);
}

TEST(Performance, BinarySearchIncreasing)
{
    vector<int> values(kMaxN);
    iota(values.begin(), values.end(), -400000);  // LIS = N (끝값 배열이 끝까지 자란다)
    size_t result = 0;
    expect_within_time_limit(kFastLimit, [&] { result = lis_length_binary_search(values); });
    EXPECT_EQ(result, kMaxN);
}

TEST(Performance, FenwickBlocks)
{
    const vector<int> values =
        descending_blocks(1000, 1000);  // LIS = 1000, 값은 서로 다르고 범위가 넓다
    size_t result = 0;
    expect_within_time_limit(kSlowLimit, [&] { result = lis_length_fenwick(values); });
    EXPECT_EQ(result, 1000u);
}

TEST(Performance, FenwickRepeated)
{
    const vector<int> values = repeated_ascending(1000, 1000);  // LIS = 1000, 값 종류 1000개
    size_t result = 0;
    expect_within_time_limit(kSlowLimit, [&] { result = lis_length_fenwick(values); });
    EXPECT_EQ(result, 1000u);
}

TEST(Performance, SequenceIncreasing)
{
    vector<int> values(kMaxN);
    iota(values.begin(), values.end(), 0);  // LIS 는 수열 전체 하나뿐
    vector<int> result;
    expect_within_time_limit(kSlowLimit, [&] { result = lis_sequence(values); });
    EXPECT_TRUE(result == values);
}

TEST(Performance, SequenceBlocks)
{
    const vector<int> values = descending_blocks(1000, 1000);
    vector<int> result;
    expect_within_time_limit(kSlowLimit, [&] { result = lis_sequence(values); });
    EXPECT_EQ(result.size(), 1000u);
    EXPECT_TRUE(is_strictly_increasing(result));
    EXPECT_TRUE(is_subsequence_of(result, values));
}

TEST(Performance, NonDecreasingRepeated)
{
    const vector<int> values = repeated_ascending(1000, 1000);  // 비감소 = 1999
    size_t result = 0;
    expect_within_time_limit(kFastLimit, [&] { result = longest_non_decreasing_length(values); });
    EXPECT_EQ(result, 1999u);
}

TEST(Performance, NonDecreasingAllEqual)
{
    const vector<int> values(kMaxN, 7);  // 비감소 = N
    size_t result = 0;
    expect_within_time_limit(kFastLimit, [&] { result = longest_non_decreasing_length(values); });
    EXPECT_EQ(result, kMaxN);
}
