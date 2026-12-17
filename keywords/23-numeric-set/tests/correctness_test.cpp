// [23] numeric-set — 정답 테스트

#include <gtest/gtest.h>

#include "numeric_set.hpp"

// ---- A1. total_gold ----

TEST(TotalGold, LongLongInit)
{
    EXPECT_EQ(total_gold({{"a", 10}, {"b", 25}}), 35);
    EXPECT_EQ(total_gold({}), 0);
    EXPECT_EQ(total_gold({{"a", 2000000000}, {"b", 2000000000}}), 4000000000LL);  // 초기값이 0 (int) 이면 넘친다
}

// ---- A2. inventory_value ----

TEST(InventoryValue, InnerProduct)
{
    EXPECT_EQ(inventory_value({3, 0, 2}, {100, 999, 50}), 400);
    EXPECT_EQ(inventory_value({}, {}), 0);
    EXPECT_EQ(inventory_value({100000}, {100000}), 10000000000LL);
}

// ---- A3. cumulative_exp ----

TEST(CumulativeExp, PartialSum)
{
    EXPECT_EQ(cumulative_exp({5, 10, 0, 3}), (vector<long long>{5, 15, 15, 18}));
    EXPECT_EQ(cumulative_exp({2000000000, 2000000000}), (vector<long long>{2000000000, 4000000000LL}));
    EXPECT_TRUE(cumulative_exp({}).empty());
}

// ---- A4. per_interval ----

TEST(PerInterval, AdjacentDifference)
{
    EXPECT_EQ(per_interval({3, 10, 10, 25}), (vector<int>{3, 7, 0, 15}));
    EXPECT_EQ(per_interval({4}), (vector<int>{4}));
    EXPECT_TRUE(per_interval({}).empty());
}

// ---- A5. slot_ids ----

TEST(SlotIds, Iota)
{
    EXPECT_EQ(slot_ids(100, 4), (vector<int>{100, 101, 102, 103}));
    EXPECT_EQ(slot_ids(-1, 3), (vector<int>{-1, 0, 1}));
    EXPECT_TRUE(slot_ids(5, 0).empty());
}

// ---- A6. join_names ----

TEST(JoinNames, AccumulateStrings)
{
    EXPECT_EQ(join_names({"ann", "bob", "cy"}), "ann, bob, cy");
    EXPECT_EQ(join_names({"solo"}), "solo");
    EXPECT_EQ(join_names({}), "");
}

// ---- B1~B4. 집합 연산 ----

TEST(MutualFriends, Intersection)
{
    EXPECT_EQ(mutual_friends({1, 3, 5, 7}, {2, 3, 4, 7, 9}), (vector<int>{3, 7}));
    EXPECT_TRUE(mutual_friends({1, 2}, {3, 4}).empty());
    EXPECT_TRUE(mutual_friends({}, {1}).empty());
}

TEST(NewlyUnlocked, Difference)
{
    EXPECT_EQ(newly_unlocked({1, 4}, {1, 2, 4, 8}), (vector<int>{2, 8}));
    EXPECT_TRUE(newly_unlocked({1, 2}, {1, 2}).empty());
    EXPECT_EQ(newly_unlocked({}, {3}), (vector<int>{3}));
}

TEST(MeetsRequirements, Includes)
{
    EXPECT_TRUE(meets_requirements({1, 2, 5, 9}, {2, 9}));
    EXPECT_FALSE(meets_requirements({1, 2, 5, 9}, {2, 3}));
    EXPECT_TRUE(meets_requirements({1}, {}));
    EXPECT_FALSE(meets_requirements({}, {1}));
}

TEST(OutOfSync, SymmetricDifference)
{
    EXPECT_EQ(out_of_sync({1, 2, 3, 6}, {2, 3, 4}), (vector<int>{1, 4, 6}));
    EXPECT_TRUE(out_of_sync({5}, {5}).empty());
}
