// [05] auto-decltype — 정답 테스트

#include <gtest/gtest.h>

#include "auto_decltype.hpp"

// 참조로 받은 결과가 target 과 같은 객체인지 본다 (값으로 돌려받으면 다른 주소)
template <typename T, typename U>
static bool same_object(T&& result, const U& target)
{
    return static_cast<const void*>(&result) == static_cast<const void*>(&target);
}

// ---- A1. level_up_all ----

TEST(LevelUpAll, ModifiesOriginals)
{
    vector<Player> players = {{"kim", 1}, {"lee", 9}};
    level_up_all(players);
    EXPECT_EQ(players[0].level, 2);
    EXPECT_EQ(players[1].level, 10);

    vector<Player> empty;
    level_up_all(empty);
    EXPECT_TRUE(empty.empty());
}

// ---- A2. element_at ----

TEST(ElementAt, ReturnsReference)
{
    vector<int> values = {10, 20, 30};
    EXPECT_TRUE((is_same<decltype(element_at(values, 1)), int&>::value));
    EXPECT_TRUE(same_object(element_at(values, 1), values[1]));
    EXPECT_EQ(element_at(values, 2), 30);
}

TEST(ElementAt, ConstContainerGivesConstReference)
{
    const vector<string> names = {"a", "b"};
    EXPECT_TRUE((is_same<decltype(element_at(names, 0)), const string&>::value));
    EXPECT_TRUE(same_object(element_at(names, 1), names[1]));
}

// ---- A3. add ----

TEST(Add, ResultTypeFollowsExpression)
{
    EXPECT_TRUE((is_same<decltype(add(1, 2.5)), double>::value));
    EXPECT_TRUE((is_same<decltype(add('a', 'b')), int>::value));
    EXPECT_TRUE((is_same<decltype(add(1u, 1)), unsigned int>::value));
    EXPECT_TRUE((is_same<decltype(add(string("ab"), "c")), string>::value));
}

TEST(Add, Values)
{
    EXPECT_DOUBLE_EQ(static_cast<double>(add(1, 2.5)), 3.5);
    EXPECT_EQ(add('a', 'b'), 97 + 98);
}

TEST(Add, StringConcatenation)
{
    ostringstream joined;
    joined << add(string("ab"), "c");
    EXPECT_EQ(joined.str(), "abc");
}

// ---- B1. profiled_call ----

TEST(ProfiledCall, ForwardsReference)
{
    CallStats stats;
    int counter = 5;
    auto get_counter = [&counter]() -> int& { return counter; };

    EXPECT_TRUE((is_same<decltype(profiled_call(stats, get_counter)), int&>::value));
    EXPECT_TRUE(same_object(profiled_call(stats, get_counter), counter));
    EXPECT_EQ(stats.calls, 1);
}

TEST(ProfiledCall, ForwardsValue)
{
    CallStats stats;
    auto make_name = []() { return string("guild"); };

    EXPECT_TRUE((is_same<decltype(profiled_call(stats, make_name)), string>::value));
    ostringstream name;
    name << profiled_call(stats, make_name);
    EXPECT_EQ(name.str(), "guild");
    EXPECT_EQ(stats.calls, 1);
}

TEST(ProfiledCall, CountsEveryCall)
{
    CallStats stats;
    int calls = 0;
    auto f = [&calls]() { return ++calls; };
    profiled_call(stats, f);
    profiled_call(stats, f);
    profiled_call(stats, f);
    EXPECT_EQ(stats.calls, 3);
    EXPECT_EQ(calls, 3);
}

// ---- B2. find_or_null ----

TEST(FindOrNull, MapGivesMutablePointer)
{
    map<int, Player> players = {{1, {"kim", 3}}, {2, {"lee", 7}}};
    EXPECT_TRUE((is_same<decltype(find_or_null(players, 1)), Player*>::value));
    EXPECT_EQ(find_or_null(players, 2), &players.at(2));
    EXPECT_EQ(find_or_null(players, 3), nullptr);
}

TEST(FindOrNull, ConstTableGivesConstPointer)
{
    const unordered_map<string, int> gold = {{"kim", 100}};
    EXPECT_TRUE((is_same<decltype(find_or_null(gold, string("kim"))), const int*>::value));
    EXPECT_EQ(find_or_null(gold, string("kim")), &gold.at("kim"));
    EXPECT_EQ(find_or_null(gold, string("lee")), nullptr);
}
