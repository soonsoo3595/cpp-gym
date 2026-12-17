// [32] random — 정답 테스트

#include <gtest/gtest.h>

#include "random_usage.hpp"

// ---- A1. raw_sequence ----

TEST(RawSequence, MatchesEngine)
{
    const vector<uint32_t> values = raw_sequence(5489u, 3);
    ASSERT_EQ(values.size(), 3u);
    EXPECT_EQ(values[0], 3499211612u);  // mt19937 기본 seed 의 표준 출력값
    EXPECT_EQ(values[1], 581869302u);
    EXPECT_EQ(values[2], 3890346734u);
    EXPECT_EQ(raw_sequence(42, 100), raw_sequence(42, 100));
    EXPECT_NE(raw_sequence(1, 10), raw_sequence(2, 10));
}

TEST(RawSequence, TenThousandth)
{
    // 표준이 정한 값: 기본 seed 로 만든 mt19937 의 10000 번째 출력은 4123659995
    const vector<uint32_t> values = raw_sequence(5489u, 10000);
    ASSERT_EQ(values.size(), 10000u);
    EXPECT_EQ(values.back(), 4123659995u);
}

// ---- A2. roll_dice ----

TEST(RollDice, RangeAndUniformity)
{
    const vector<int> rolls = roll_dice(7, 60000);
    ASSERT_EQ(rolls.size(), 60000u);
    vector<int> counts(7, 0);
    for (int r : rolls)
    {
        ASSERT_GE(r, 1);
        ASSERT_LE(r, 6);
        ++counts[r];
    }
    for (int face = 1; face <= 6; ++face)
    {
        EXPECT_NEAR(counts[face], 10000, 500) << face;
    }
    EXPECT_EQ(roll_dice(9, 50), roll_dice(9, 50));
}

// ---- A3. count_crits ----

TEST(CountCrits, Bernoulli)
{
    EXPECT_EQ(count_crits(1, 0.0, 1000), 0);
    EXPECT_EQ(count_crits(1, 1.0, 1000), 1000);
    EXPECT_NEAR(count_crits(3, 0.25, 40000), 10000, 400);
    EXPECT_EQ(count_crits(5, 0.3, 500), count_crits(5, 0.3, 500));
}

// ---- A4. shuffled ----

TEST(Shuffled, PermutationAndDeterministic)
{
    vector<int> values(100);
    iota(values.begin(), values.end(), 0);
    const vector<int> a = shuffled(values, 11);
    ASSERT_EQ(a.size(), values.size());
    EXPECT_TRUE(is_permutation(a.begin(), a.end(), values.begin()));
    EXPECT_NE(a, values);
    EXPECT_EQ(a, shuffled(values, 11));
    EXPECT_NE(a, shuffled(values, 12));
}

// ---- B1. LootRoller ----

TEST(LootRoller, WeightedAndReproducible)
{
    LootRoller roller(2024, {"common", "rare", "epic"}, {70.0, 25.0, 5.0});
    map<string, int> counts;
    for (int i = 0; i < 20000; ++i)
    {
        ++counts[roller.roll()];
    }
    EXPECT_NEAR(counts["common"], 14000, 400);
    EXPECT_NEAR(counts["rare"], 5000, 350);
    EXPECT_NEAR(counts["epic"], 1000, 150);

    LootRoller a(77, {"x", "y"}, {1.0, 1.0});
    LootRoller b(77, {"x", "y"}, {1.0, 1.0});
    for (int i = 0; i < 100; ++i)
    {
        ASSERT_EQ(a.roll(), b.roll()) << i;
    }
}

TEST(LootRoller, EngineKeepsAdvancing)
{
    // 굴릴 때마다 엔진을 새로 만들면 매번 같은 결과가 나온다
    LootRoller roller(5, {"a", "b", "c", "d"}, {1.0, 1.0, 1.0, 1.0});
    set<string> seen;
    for (int i = 0; i < 50; ++i)
    {
        seen.insert(roller.roll());
    }
    EXPECT_EQ(seen.size(), 4u);
}

TEST(LootRoller, InvalidInput)
{
    EXPECT_THROW(LootRoller(1, {"a", "b"}, {1.0}), invalid_argument);
    EXPECT_THROW(LootRoller(1, {}, {}), invalid_argument);
}

// ---- B2. daily_quests ----

TEST(DailyQuests, DistinctInOriginalOrder)
{
    const vector<string> pool = {"q0", "q1", "q2", "q3", "q4", "q5", "q6", "q7"};
    const vector<string> today = daily_quests(pool, 3, 20261217);
    ASSERT_EQ(today.size(), 3u);
    EXPECT_EQ(set<string>(today.begin(), today.end()).size(), 3u);
    vector<size_t> positions;
    for (const string& q : today)
    {
        positions.push_back(static_cast<size_t>(find(pool.begin(), pool.end(), q) - pool.begin()));
    }
    EXPECT_TRUE(is_sorted(positions.begin(), positions.end()));
    EXPECT_EQ(today, daily_quests(pool, 3, 20261217));
    EXPECT_EQ(daily_quests(pool, 8, 1), pool);
    EXPECT_TRUE(daily_quests(pool, 0, 1).empty());
    EXPECT_THROW(daily_quests(pool, 9, 1), invalid_argument);
}

TEST(DailyQuests, Uniform)
{
    const vector<string> pool = {"a", "b", "c", "d", "e"};
    map<string, int> counts;
    for (uint32_t seed = 0; seed < 10000; ++seed)
    {
        for (const string& q : daily_quests(pool, 2, seed))
        {
            ++counts[q];
        }
    }
    for (const string& q : pool)
    {
        EXPECT_NEAR(counts[q], 4000, 300) << q;
    }
}
