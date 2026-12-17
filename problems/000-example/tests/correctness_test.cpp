// [000] 정수 배열의 합 — 정답 테스트
// 경계값, 빈 입력, 최대 크기, 예외 상황을 검사한다.

#include <gtest/gtest.h>

#include "array_sum.hpp"

constexpr size_t kMaxN = 10'000'000;      // PROBLEM.md 입력 조건: N ≤ 10^7
constexpr int kMaxValue = 1'000'000'000;  // PROBLEM.md 입력 조건: |v| ≤ 10^9

// ---- sum ----

TEST(Sum, EmptyReturnsZero)
{
    const vector<int> values;
    EXPECT_EQ(sum(values), 0);
}

TEST(Sum, SingleElement)
{
    const vector<int> values{42};
    EXPECT_EQ(sum(values), 42);
}

TEST(Sum, SmallExample)
{
    const vector<int> values{1, 2, 3};
    EXPECT_EQ(sum(values), 6);
}

TEST(Sum, MixedSigns)
{
    const vector<int> values{5, -3, 0, -7, 10};
    EXPECT_EQ(sum(values), 5);
}

TEST(Sum, ResultExceedsIntRange)
{
    // int로 누적하면 오버플로가 나는 입력
    const vector<int> values(10, kMaxValue);
    EXPECT_EQ(sum(values), 10LL * kMaxValue);
    EXPECT_GT(sum(values), numeric_limits<int>::max());
}

TEST(Sum, NegativeResultBelowIntRange)
{
    const vector<int> values(10, -kMaxValue);
    EXPECT_EQ(sum(values), -10LL * kMaxValue);
}

TEST(Sum, MaxSizeWithExtremeValues)
{
    const vector<int> values(kMaxN, kMaxValue);
    EXPECT_EQ(sum(values), static_cast<long long>(kMaxN) * kMaxValue);
}

TEST(Sum, MaxSizeAlternatingCancelsOut)
{
    vector<int> values(kMaxN);
    for (size_t i = 0; i < values.size(); ++i)
    {
        values[i] = (i % 2 == 0) ? kMaxValue : -kMaxValue;
    }
    EXPECT_EQ(sum(values), 0);
}

// ---- range_sum ----

TEST(RangeSum, MiddleRange)
{
    const vector<int> values{1, 2, 3, 4};
    EXPECT_EQ(range_sum(values, 1, 3), 5);  // 2 + 3
}

TEST(RangeSum, FullRangeEqualsSum)
{
    const vector<int> values{4, -1, 8, 2, -6};
    EXPECT_EQ(range_sum(values, 0, values.size()), sum(values));
}

TEST(RangeSum, SingleElementRange)
{
    const vector<int> values{7, 8, 9};
    EXPECT_EQ(range_sum(values, 2, 3), 9);
}

TEST(RangeSum, EmptyRangeReturnsZero)
{
    const vector<int> values{1, 2, 3};
    EXPECT_EQ(range_sum(values, 0, 0), 0);
    EXPECT_EQ(range_sum(values, 2, 2), 0);
    EXPECT_EQ(range_sum(values, 3, 3), 0);  // first == last == size 도 유효
}

TEST(RangeSum, EmptyArray)
{
    const vector<int> values;
    EXPECT_EQ(range_sum(values, 0, 0), 0);
    EXPECT_THROW(range_sum(values, 0, 1), out_of_range);
}

TEST(RangeSum, ThrowsWhenFirstGreaterThanLast)
{
    const vector<int> values{1, 2, 3};
    EXPECT_THROW(range_sum(values, 2, 1), out_of_range);
}

TEST(RangeSum, ThrowsWhenLastExceedsSize)
{
    const vector<int> values{1, 2, 3};
    EXPECT_THROW(range_sum(values, 0, 4), out_of_range);
    EXPECT_THROW(range_sum(values, 4, 4), out_of_range);
    EXPECT_THROW(range_sum(values, 0, numeric_limits<size_t>::max()), out_of_range);
}

TEST(RangeSum, MaxSizeLastHalf)
{
    const vector<int> values(kMaxN, kMaxValue);
    EXPECT_EQ(range_sum(values, kMaxN / 2, kMaxN), static_cast<long long>(kMaxN / 2) * kMaxValue);
}
