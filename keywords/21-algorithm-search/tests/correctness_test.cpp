// [21] algorithm-search — 정답 테스트

#include <gtest/gtest.h>

#include "algorithm_search.hpp"

static const vector<Player> kParty = {
    {1, 80, true},
    {2, 20, false},
    {3, 0, true},
    {4, 15, true},
};

// ---- A1. first_low_hp ----

TEST(FirstLowHp, PointsIntoVector)
{
    EXPECT_EQ(first_low_hp(kParty, 20), &kParty[1]);
    EXPECT_EQ(first_low_hp(kParty, 0), &kParty[2]);
    EXPECT_EQ(first_low_hp(kParty, -1), nullptr);
    EXPECT_EQ(first_low_hp({}, 100), nullptr);
}

// ---- A2. check_party ----

TEST(CheckParty, AllAnyNone)
{
    const PartyCheck mixed = check_party(kParty);
    EXPECT_FALSE(mixed.allReady);
    EXPECT_TRUE(mixed.anyDead);
    EXPECT_FALSE(mixed.noneReady);

    const PartyCheck ready = check_party({{1, 10, true}, {2, 5, true}});
    EXPECT_TRUE(ready.allReady);
    EXPECT_FALSE(ready.anyDead);
    EXPECT_FALSE(ready.noneReady);

    const PartyCheck empty = check_party({});
    EXPECT_TRUE(empty.allReady);
    EXPECT_FALSE(empty.anyDead);
    EXPECT_TRUE(empty.noneReady);
}

// ---- A3. count_level ----

TEST(CountLevel, EqualRange)
{
    const vector<int> levels = {1, 3, 3, 3, 5, 8, 8};
    EXPECT_EQ(count_level(levels, 3), 3u);
    EXPECT_EQ(count_level(levels, 8), 2u);
    EXPECT_EQ(count_level(levels, 4), 0u);
    EXPECT_EQ(count_level(levels, 0), 0u);
    EXPECT_EQ(count_level({}, 1), 0u);
}

TEST(CountLevel, LargeInput)
{
    vector<int> levels;
    for (int level = 0; level < 1000; ++level)
    {
        levels.insert(levels.end(), 1000, level);
    }
    for (int i = 0; i < 1000; ++i)
    {
        ASSERT_EQ(count_level(levels, i % 1000), 1000u);
    }
}

// ---- A4. first_repeated_packet ----

TEST(FirstRepeatedPacket, AdjacentOnly)
{
    EXPECT_EQ(first_repeated_packet({1, 2, 3, 3, 4, 4}), 2);
    EXPECT_EQ(first_repeated_packet({1, 2, 1, 2}), -1);
    EXPECT_EQ(first_repeated_packet({7, 7}), 0);
    EXPECT_EQ(first_repeated_packet({}), -1);
}

// ---- A5. level_spread ----

TEST(LevelSpread, MinMax)
{
    EXPECT_EQ(level_spread({30, 5, 70, 5, 70}), make_pair(5, 70));
    EXPECT_EQ(level_spread({9}), make_pair(9, 9));
    EXPECT_THROW(level_spread({}), invalid_argument);
}

// ---- B1. level_for_exp ----

TEST(LevelForExp, Boundaries)
{
    const vector<long long> required = {100, 300, 600};
    EXPECT_EQ(level_for_exp(required, 0), 1);
    EXPECT_EQ(level_for_exp(required, 99), 1);
    EXPECT_EQ(level_for_exp(required, 100), 2);
    EXPECT_EQ(level_for_exp(required, 299), 2);
    EXPECT_EQ(level_for_exp(required, 300), 3);
    EXPECT_EQ(level_for_exp(required, 600), 4);
    EXPECT_EQ(level_for_exp(required, 1000000), 4);
    EXPECT_EQ(level_for_exp({}, 50), 1);
}

// ---- B2. pick_drop ----

TEST(PickDrop, CumulativeWeights)
{
    const vector<DropEntry> table = {{"common", 6}, {"rare", 3}, {"epic", 1}};
    EXPECT_EQ(pick_drop(table, 0), "common");
    EXPECT_EQ(pick_drop(table, 5), "common");
    EXPECT_EQ(pick_drop(table, 6), "rare");
    EXPECT_EQ(pick_drop(table, 8), "rare");
    EXPECT_EQ(pick_drop(table, 9), "epic");

    map<string, int> counts;
    for (int roll = 0; roll < 10; ++roll)
    {
        ++counts[pick_drop(table, roll)];
    }
    EXPECT_EQ(counts["common"], 6);
    EXPECT_EQ(counts["rare"], 3);
    EXPECT_EQ(counts["epic"], 1);
}

// ---- B3. find_combo ----

TEST(FindCombo, Subsequence)
{
    EXPECT_EQ(find_combo("LLRUDDRA", "DDR"), 4);
    EXPECT_EQ(find_combo("ABAB", "AB"), 0);
    EXPECT_EQ(find_combo("ABAB", "BB"), -1);
    EXPECT_EQ(find_combo("AB", "ABC"), -1);
    EXPECT_EQ(find_combo("AB", ""), -1);
}
