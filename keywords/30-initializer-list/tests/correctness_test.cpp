// [30] initializer-list — 정답 테스트

#include <gtest/gtest.h>

#include "initializer_list_usage.hpp"

// ---- A1·A2. total, highest ----

TEST(Total, SumsList)
{
    EXPECT_EQ(total({1, 2, 3}), 6);
    EXPECT_EQ(total({}), 0);
    EXPECT_EQ(total({2000000000, 2000000000}), 4000000000LL);
}

TEST(Highest, MaxOfList)
{
    EXPECT_EQ(highest({3, 9, -1}), 9);
    EXPECT_EQ(highest({-5}), -5);
    EXPECT_THROW(highest({}), invalid_argument);
}

// ---- A3~A5. IdList ----

TEST(IdList, BracesVersusParentheses)
{
    const IdList braces{3, 7};
    const IdList parens(3, 7);
    EXPECT_EQ(braces.ids(), (vector<int>{3, 7}));
    EXPECT_EQ(parens.ids(), (vector<int>{7, 7, 7}));
    const IdList empty{};
    EXPECT_TRUE(empty.ids().empty());  // 빈 중괄호는 기본 생성자
}

TEST(IdList, AppendAndAssign)
{
    IdList list{1};
    list.append({2, 3});
    list.append({});
    EXPECT_EQ(list.ids(), (vector<int>{1, 2, 3}));
    list = {9, 8};
    EXPECT_EQ(list.ids(), (vector<int>{9, 8}));
    list = {};
    EXPECT_TRUE(list.ids().empty());
}

// ---- B1. TileMap ----

TEST(TileMap, NestedLists)
{
    const TileMap map{{1, 2, 3}, {4, 5, 6}};
    ASSERT_EQ(map.rows(), 2u);
    ASSERT_EQ(map.cols(), 3u);
    EXPECT_EQ(map.at(0, 0), 1);
    EXPECT_EQ(map.at(0, 2), 3);
    EXPECT_EQ(map.at(1, 0), 4);
    EXPECT_EQ(map.at(1, 2), 6);
    EXPECT_THROW(map.at(2, 0), out_of_range);
    EXPECT_THROW(map.at(0, 3), out_of_range);
}

TEST(TileMap, JaggedAndEmpty)
{
    EXPECT_THROW((TileMap{{1, 2}, {3}}), invalid_argument);
    const TileMap empty{};
    EXPECT_EQ(empty.rows(), 0u);
    EXPECT_EQ(empty.cols(), 0u);
    const TileMap single{{7}};
    EXPECT_EQ(single.rows(), 1u);
    EXPECT_EQ(single.at(0, 0), 7);
}

// ---- B2·B3. DropTable ----

TEST(DropTable, BuildAndTotal)
{
    const DropTable table{{"potion", 70}, {"sword", 25}, {"gem", 5}};
    ASSERT_EQ(table.drops().size(), 3u);
    EXPECT_EQ(table.drops()[1].item, "sword");
    EXPECT_EQ(table.total_weight(), 100);
    EXPECT_THROW((DropTable{{"bad", 0}}), invalid_argument);
    EXPECT_THROW((DropTable{{"ok", 1}, {"bad", -3}}), invalid_argument);
}

TEST(DropTable, AddMergesSameItem)
{
    DropTable table{{"potion", 10}};
    table.add({{"potion", 5}, {"gem", 1}});
    ASSERT_EQ(table.drops().size(), 2u);
    EXPECT_EQ(table.drops()[0].weight, 15);
    EXPECT_EQ(table.drops()[1].item, "gem");
    EXPECT_EQ(table.total_weight(), 16);
    EXPECT_THROW(table.add({{"x", 0}}), invalid_argument);
}
