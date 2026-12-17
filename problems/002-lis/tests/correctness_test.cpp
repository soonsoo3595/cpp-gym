// [002] LIS — 정답 테스트

#include <gtest/gtest.h>

#include "lis.hpp"
#include "lis_test_support.hpp"

constexpr size_t kMaxN = 1'000'000;  // PROBLEM.md 입력 조건: N ≤ 10^6

// 기대값 계산용: 모든 부분집합(2^N)을 훑는다. N <= 12 에서만 쓴다
static size_t brute_force_longest(const vector<int>& values, bool strict)
{
    const size_t n = values.size();
    size_t best = 0;
    for (uint32_t mask = 0; mask < (1u << n); ++mask)
    {
        bool ok = true;
        bool has_last = false;
        int last = 0;
        size_t length = 0;
        for (size_t i = 0; i < n && ok; ++i)
        {
            if ((mask >> i) & 1u)
            {
                if (has_last && (strict ? values[i] <= last : values[i] < last))
                {
                    ok = false;
                }
                last = values[i];
                has_last = true;
                ++length;
            }
        }
        if (ok)
        {
            best = max(best, length);
        }
    }
    return best;
}

// 길이를 구하는 세 방법을 한꺼번에 확인한다
static void expect_lis_length(const vector<int>& values, size_t expected)
{
    EXPECT_EQ(lis_length_dp(values), expected) << "방법 1 (dp)";
    EXPECT_EQ(lis_length_binary_search(values), expected) << "방법 2 (binary search)";
    EXPECT_EQ(lis_length_fenwick(values), expected) << "방법 3 (fenwick)";

    const vector<int> sequence = lis_sequence(values);
    EXPECT_EQ(sequence.size(), expected) << "lis_sequence 길이";
    EXPECT_TRUE(is_strictly_increasing(sequence)) << "lis_sequence 는 엄격히 증가해야 한다";
    EXPECT_TRUE(is_subsequence_of(sequence, values)) << "lis_sequence 는 부분 수열이어야 한다";
}

TEST(LisLength, Empty)
{
    expect_lis_length({}, 0);
    EXPECT_EQ(longest_non_decreasing_length({}), 0u);
}

TEST(LisLength, Single)
{
    expect_lis_length({42}, 1);
    EXPECT_EQ(longest_non_decreasing_length({42}), 1u);
}

TEST(LisLength, Examples)
{
    expect_lis_length({10, 9, 2, 5, 3, 7, 101, 18}, 4);
    expect_lis_length({0, 1, 0, 3, 2, 3}, 4);
    expect_lis_length({3, 1, 2, 5, 4}, 3);
    expect_lis_length({1, 2, 3, 4, 5}, 5);
    expect_lis_length({5, 4, 3, 2, 1}, 1);
}

TEST(LisLength, Duplicates)
{
    expect_lis_length({7, 7, 7, 7}, 1);  // 엄격히 증가해야 한다
    expect_lis_length({3, 1, 2, 2, 3}, 3);
    expect_lis_length({1, 1, 2, 2, 3, 3}, 3);
}

TEST(LisLength, ExtremeValues)
{
    const int low = numeric_limits<int>::min();
    const int high = numeric_limits<int>::max();
    expect_lis_length({high, low, 0, high}, 3);
    expect_lis_length({low, high}, 2);
    expect_lis_length({high, high, low, low}, 1);
    EXPECT_EQ(longest_non_decreasing_length({high, low, low, 0, high, high}), 5u);
}

TEST(NonDecreasing, Examples)
{
    EXPECT_EQ(longest_non_decreasing_length({7, 7, 7, 7}), 4u);
    EXPECT_EQ(longest_non_decreasing_length({3, 1, 2, 2, 3}), 4u);
    EXPECT_EQ(longest_non_decreasing_length({5, 4, 3, 2, 1}), 1u);
    EXPECT_EQ(longest_non_decreasing_length({2, 2, 1, 1, 1}), 3u);
    EXPECT_EQ(longest_non_decreasing_length({10, 9, 2, 5, 3, 7, 101, 18}), 4u);
}

TEST(LisSequence, UniqueAnswer)
{
    EXPECT_EQ(lis_sequence({5, 1, 6, 2, 7, 3, 8}), (vector<int>{1, 2, 3, 8}));
    EXPECT_EQ(lis_sequence({4, 3, 2, 1}).size(), 1u);
}

TEST(Random, MatchesBruteForce)
{
    mt19937 random(5);
    for (int round = 0; round < 300; ++round)
    {
        const size_t n = random() % 13;
        vector<int> values(n);
        for (int& value : values)
        {
            value = static_cast<int>(random() % 11) - 5;  // 같은 값이 자주 나오게 좁은 범위
        }
        SCOPED_TRACE("round " + to_string(round));
        expect_lis_length(values, brute_force_longest(values, true));
        ASSERT_EQ(longest_non_decreasing_length(values), brute_force_longest(values, false));
    }
}

TEST(Random, MethodsAgreeOnMediumInputs)
{
    mt19937 random(6);
    for (int round = 0; round < 10; ++round)
    {
        vector<int> values(2000);
        for (int& value : values)
        {
            value = static_cast<int>(random() % 2001) - 1000;
        }
        const size_t expected = lis_length_dp(values);
        SCOPED_TRACE("round " + to_string(round));
        expect_lis_length(values, expected);
    }
}

TEST(Large, StructuredInputs)
{
    const vector<int> blocks = descending_blocks(300, 300);  // LIS = 300
    EXPECT_EQ(lis_length_binary_search(blocks), 300u);
    EXPECT_EQ(lis_length_fenwick(blocks), 300u);
    EXPECT_EQ(lis_sequence(blocks).size(), 300u);
    EXPECT_EQ(longest_non_decreasing_length(blocks), 300u);

    const vector<int> repeated = repeated_ascending(300, 300);  // LIS = 300, 비감소 = 599
    EXPECT_EQ(lis_length_binary_search(repeated), 300u);
    EXPECT_EQ(lis_length_fenwick(repeated), 300u);
    EXPECT_EQ(longest_non_decreasing_length(repeated), 599u);
}

TEST(Large, MaxSizeIncreasing)
{
    vector<int> values(kMaxN);
    iota(values.begin(), values.end(), -500000);
    EXPECT_EQ(lis_length_binary_search(values), kMaxN);
    EXPECT_EQ(longest_non_decreasing_length(values), kMaxN);
}
