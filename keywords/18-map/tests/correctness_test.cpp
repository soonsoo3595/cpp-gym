// [18] map — 정답 테스트

#include <gtest/gtest.h>

#include "map_usage.hpp"

// ---- A1. guild_totals ----

TEST(GuildTotals, SortedByName)
{
    EXPECT_EQ(guild_totals({{"b", 3}, {"a", 1}, {"b", 2}}), "a=1,b=5");
    EXPECT_EQ(guild_totals({{"zeta", -1}}), "zeta=-1");
    EXPECT_EQ(guild_totals({}), "");
}

// ---- A2. count_in_range ----

TEST(CountInRange, Inclusive)
{
    const set<int> values = {1, 3, 5, 7, 9};
    EXPECT_EQ(count_in_range(values, 3, 7), 3u);
    EXPECT_EQ(count_in_range(values, 4, 4), 0u);
    EXPECT_EQ(count_in_range(values, -100, 100), 5u);
    EXPECT_EQ(count_in_range(values, 9, 9), 1u);
    EXPECT_EQ(count_in_range({}, 0, 10), 0u);
}

// ---- A3. closest_value ----

TEST(ClosestValue, NearestWithTieToSmaller)
{
    const set<int> values = {10, 20, 30};
    EXPECT_EQ(closest_value(values, 22), 20);
    EXPECT_EQ(closest_value(values, 26), 30);
    EXPECT_EQ(closest_value(values, 25), 20);
    EXPECT_EQ(closest_value(values, -5), 10);
    EXPECT_EQ(closest_value(values, 100), 30);
    EXPECT_EQ(closest_value(values, 20), 20);
    EXPECT_THROW(closest_value({}, 1), out_of_range);
}

// ---- B. RaidCalendar ----

TEST(RaidCalendar, RejectsOverlaps)
{
    RaidCalendar calendar;
    EXPECT_TRUE(calendar.book(10, 20));
    EXPECT_FALSE(calendar.book(15, 25));
    EXPECT_FALSE(calendar.book(5, 11));
    EXPECT_FALSE(calendar.book(12, 18));
    EXPECT_FALSE(calendar.book(0, 100));
    EXPECT_TRUE(calendar.book(20, 30));  // 끝과 시작이 같다
    EXPECT_TRUE(calendar.book(5, 10));
    EXPECT_FALSE(calendar.book(29, 31));
}

TEST(RaidCalendar, BookingAt)
{
    RaidCalendar calendar;
    calendar.book(10, 20);
    calendar.book(30, 40);
    EXPECT_EQ(calendar.booking_at(10), 10);
    EXPECT_EQ(calendar.booking_at(19), 10);
    EXPECT_EQ(calendar.booking_at(20), -1);
    EXPECT_EQ(calendar.booking_at(35), 30);
    EXPECT_EQ(calendar.booking_at(5), -1);
    EXPECT_EQ(calendar.booking_at(100), -1);
}

TEST(RaidCalendar, ManyBookings)
{
    RaidCalendar calendar;
    for (int i = 0; i < 10000; ++i)
    {
        ASSERT_TRUE(calendar.book(i * 10, i * 10 + 5)) << i;
    }
    EXPECT_FALSE(calendar.book(4, 6));
    EXPECT_TRUE(calendar.book(5, 10));
    EXPECT_EQ(calendar.booking_at(99993), 99990);
    EXPECT_EQ(calendar.booking_at(99997), -1);
}

// ---- C. MyBinarySearchTree ----

TEST(MyBinarySearchTree, InsertFind)
{
    MyBinarySearchTree<int, string> tree;
    EXPECT_TRUE(tree.insert_or_assign(5, "five"));
    EXPECT_TRUE(tree.insert_or_assign(2, "two"));
    EXPECT_TRUE(tree.insert_or_assign(8, "eight"));
    EXPECT_FALSE(tree.insert_or_assign(2, "TWO"));
    EXPECT_EQ(tree.size(), 3u);

    ASSERT_NE(tree.find(2), nullptr);
    EXPECT_EQ(*tree.find(2), "TWO");
    EXPECT_EQ(tree.find(3), nullptr);
    EXPECT_EQ(tree.keys(), (vector<int>{2, 5, 8}));
}

static MyBinarySearchTree<int, int> make_tree()
{
    //        50
    //      /    \  
    //    30      70
    //   /  \    /  \  
    //  20  40  60  80
    //            \  
    //            65
    MyBinarySearchTree<int, int> tree;
    for (int key : {50, 30, 70, 20, 40, 60, 80, 65})
    {
        tree.insert_or_assign(key, key * 10);
    }
    return tree;
}

TEST(MyBinarySearchTree, EraseLeafAndOneChild)
{
    MyBinarySearchTree<int, int> tree = make_tree();
    EXPECT_TRUE(tree.erase(20));  // 리프
    EXPECT_TRUE(tree.erase(60));  // 오른쪽 자식만
    EXPECT_FALSE(tree.erase(60));
    EXPECT_EQ(tree.size(), 6u);
    EXPECT_EQ(tree.keys(), (vector<int>{30, 40, 50, 65, 70, 80}));
    ASSERT_NE(tree.find(65), nullptr);
    EXPECT_EQ(*tree.find(65), 650);
}

TEST(MyBinarySearchTree, EraseTwoChildrenUsesSuccessor)
{
    MyBinarySearchTree<int, int> tree = make_tree();
    EXPECT_TRUE(tree.erase(50));  // 후속자 60 (오른쪽 자식 65 를 가진다)
    EXPECT_EQ(tree.keys(), (vector<int>{20, 30, 40, 60, 65, 70, 80}));
    ASSERT_NE(tree.find(60), nullptr);
    EXPECT_EQ(*tree.find(60), 600);
    ASSERT_NE(tree.find(65), nullptr);
    EXPECT_EQ(tree.find(50), nullptr);

    EXPECT_TRUE(tree.erase(30));
    EXPECT_EQ(tree.keys(), (vector<int>{20, 40, 60, 65, 70, 80}));
    EXPECT_EQ(tree.size(), 6u);
}

TEST(MyBinarySearchTree, EraseUntilEmpty)
{
    MyBinarySearchTree<int, int> tree = make_tree();
    for (int key : {50, 30, 70, 20, 40, 60, 80, 65})
    {
        EXPECT_TRUE(tree.erase(key)) << key;
    }
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_TRUE(tree.keys().empty());
    EXPECT_TRUE(tree.insert_or_assign(1, 1));
}

TEST(MyBinarySearchTree, LowerBound)
{
    const MyBinarySearchTree<int, int> tree = make_tree();
    ASSERT_NE(tree.lower_bound(55), nullptr);
    EXPECT_EQ(*tree.lower_bound(55), 60);
    ASSERT_NE(tree.lower_bound(60), nullptr);
    EXPECT_EQ(*tree.lower_bound(60), 60);
    ASSERT_NE(tree.lower_bound(0), nullptr);
    EXPECT_EQ(*tree.lower_bound(0), 20);
    ASSERT_NE(tree.lower_bound(66), nullptr);
    EXPECT_EQ(*tree.lower_bound(66), 70);
    EXPECT_EQ(tree.lower_bound(81), nullptr);
}

TEST(MyBinarySearchTree, MatchesStdMap)
{
    MyBinarySearchTree<int, int> tree;
    map<int, int> expected;
    unsigned int seed = 7;
    for (int i = 0; i < 3000; ++i)
    {
        seed = seed * 1103515245u + 12345u;
        const int key = static_cast<int>((seed >> 16) % 500);
        if (i % 3 == 0)
        {
            ASSERT_EQ(tree.erase(key), expected.erase(key) == 1) << i;
        }
        else
        {
            ASSERT_EQ(tree.insert_or_assign(key, i), expected.count(key) == 0) << i;
            expected[key] = i;
        }
    }
    vector<int> expectedKeys;
    for (const auto& kv : expected)
    {
        expectedKeys.push_back(kv.first);
    }
    EXPECT_EQ(tree.keys(), expectedKeys);
    EXPECT_EQ(tree.size(), expected.size());
}
