// [34] tuple-pair — 정답 테스트

#include <gtest/gtest.h>

#include "tuple_pair.hpp"

// ---- A1. damage_stats ----

TEST(DamageStats, MinMaxAvg)
{
    const tuple<int, int, double> stats = damage_stats({10, 20, 40});
    EXPECT_EQ(get<0>(stats), 10);
    EXPECT_EQ(get<1>(stats), 40);
    EXPECT_NEAR(get<2>(stats), 70.0 / 3.0, 1e-9);

    const tuple<int, int, double> big = damage_stats({2000000000, 2000000000});
    EXPECT_DOUBLE_EQ(get<2>(big), 2000000000.0);
    EXPECT_THROW(damage_stats({}), invalid_argument);
}

// ---- A2. describe_damage ----

TEST(DescribeDamage, Tie)
{
    EXPECT_EQ(describe_damage({10, 20, 40}), "10~40 (avg 23.3)");
    EXPECT_EQ(describe_damage({5}), "5~5 (avg 5.0)");
}

// ---- A3. sort_ranking ----

TEST(SortRanking, ThreeKeys)
{
    vector<Record> records = {
        Record{"cy", 900, 120}, Record{"ann", 1000, 300}, Record{"bob", 900, 100},
        Record{"abe", 900, 100}, Record{"dan", 1000, 200},
    };
    sort_ranking(records);
    vector<string> names;
    for (const Record& r : records)
    {
        names.push_back(get<0>(r));
    }
    EXPECT_EQ(names, (vector<string>{"dan", "ann", "abe", "bob", "cy"}));
}

// ---- A4. rotate3 ----

TEST(Rotate3, TieAssign)
{
    int a = 1;
    int b = 2;
    int c = 3;
    rotate3(a, b, c);
    EXPECT_EQ(a, 2);
    EXPECT_EQ(b, 3);
    EXPECT_EQ(c, 1);
}

// ---- B1. ObjectGrid ----

TEST(ObjectGrid, PlaceAndRows)
{
    ObjectGrid grid;
    EXPECT_TRUE(grid.place(5, 1, "chest"));
    EXPECT_TRUE(grid.place(2, 1, "npc"));
    EXPECT_TRUE(grid.place(9, 0, "tree"));
    EXPECT_TRUE(grid.place(-3, 1, "rock"));
    EXPECT_TRUE(grid.place(0, 2, "door"));
    EXPECT_FALSE(grid.place(2, 1, "other"));

    EXPECT_EQ(grid.at(2, 1), "npc");
    EXPECT_EQ(grid.at(1, 2), "");
    EXPECT_EQ(grid.row(1), (vector<string>{"rock", "npc", "chest"}));
    EXPECT_EQ(grid.row(0), (vector<string>{"tree"}));
    EXPECT_TRUE(grid.row(5).empty());
}

TEST(ObjectGrid, ExtremeCoordinates)
{
    ObjectGrid grid;
    grid.place(numeric_limits<int>::min(), 3, "left");
    grid.place(numeric_limits<int>::max(), 3, "right");
    grid.place(0, 4, "below");
    EXPECT_EQ(grid.row(3), (vector<string>{"left", "right"}));
}

// ---- B2. DeferredCall ----

// 참조를 받으면 대입하고, 값(임시)을 받으면 아무 일도 없다 (스텁에서도 컴파일되게)
template <typename T>
static void assign_through(T&& target, int value)
{
    target = value;
}

// 결과를 문자열로 (스텁의 임시 반환 타입이 달라도 컴파일되게)
template <typename T>
static string as_text(const T& value)
{
    ostringstream out;
    out << value;
    return out.str();
}

static int add3(int a, int b, int c)
{
    return a + b + c;
}

TEST(DeferredCall, InvokesWithStoredArgs)
{
    auto call = make_deferred(add3, 1, 2, 3);
    EXPECT_EQ(call.invoke(), 6);
    EXPECT_EQ(call.invoke(), 6);
    EXPECT_TRUE((is_same<decltype(call.invoke()), int>::value));
}

TEST(DeferredCall, ArgsAreCopiedAndKept)
{
    string name = "orc";
    auto greet = make_deferred([](const string& who, int times) {
        string out;
        for (int i = 0; i < times; ++i)
        {
            out += who;
        }
        return out;
    }, name, 2);
    name = "changed";
    EXPECT_EQ(as_text(greet.invoke()), "orcorc");
    EXPECT_EQ(as_text(greet.invoke()), "orcorc");  // 첫 호출에서 인자를 옮기면 두 번째가 빈 문자열이다
}

TEST(DeferredCall, ReturnsReference)
{
    vector<int> values = {1, 2, 3};
    auto pick = make_deferred([&values](size_t i) -> int& { return values[i]; }, size_t{1});
    assign_through(pick.invoke(), 20);
    EXPECT_EQ(values[1], 20);
    EXPECT_TRUE((is_same<decltype(pick.invoke()), int&>::value));
}

TEST(DeferredCall, MoveOnlyArgument)
{
    auto read = make_deferred([](const unique_ptr<int>& p) { return *p; }, make_unique<int>(42));
    EXPECT_EQ(read.invoke(), 42);
}

// ---- B3. tuple_to_string ----

TEST(TupleToString, Elements)
{
    EXPECT_EQ(tuple_to_string(make_tuple(1, string("two"), 3.5)), "(1, two, 3.5)");
    EXPECT_EQ(tuple_to_string(make_tuple('x')), "(x)");
    EXPECT_EQ(tuple_to_string(tuple<>()), "()");
}
