// [40] iterator — 정답 테스트

#include <gtest/gtest.h>

#include "iterator_usage.hpp"

static vector<int> alive_ids(const AliveView& view)
{
    vector<int> ids;
    for (const Unit& unit : view)
    {
        ids.push_back(unit.id);
        if (ids.size() > 100)
        {
            break;  // 잘못된 ++ 로 끝나지 않는 경우를 막는다
        }
    }
    return ids;
}

// ---- A1. middle_value ----

TEST(MiddleValue, AllCategories)
{
    const vector<int> v = {1, 2, 3, 4, 5};
    const list<int> l = {10, 20, 30, 40};
    const forward_list<string> f = {"a", "b", "c"};
    EXPECT_EQ(middle_value(v.begin(), v.end()), 3);
    EXPECT_EQ(middle_value(l.begin(), l.end()), 30);
    EXPECT_EQ(middle_value(f.begin(), f.end()), "b");
    istringstream in("7 8 9");
    EXPECT_EQ(middle_value(istream_iterator<int>(in), istream_iterator<int>()), 8);  // 입력 반복자는 한 번만 지나간다
    const vector<int> empty;
    EXPECT_THROW(middle_value(empty.begin(), empty.end()), invalid_argument);
}

// ---- A2. iterator_kind ----

TEST(IteratorKind, TagDispatch)
{
    vector<int> v;
    list<int> l;
    forward_list<int> f;
    int raw[3] = {};
    vector<int> out;
    istringstream in("1");
    EXPECT_EQ(iterator_kind(v.begin()), "random_access");
    EXPECT_EQ(iterator_kind(raw), "random_access");
    EXPECT_EQ(iterator_kind(l.begin()), "bidirectional");
    EXPECT_EQ(iterator_kind(f.begin()), "forward");
    EXPECT_EQ(iterator_kind(istream_iterator<int>(in)), "input");
    EXPECT_EQ(iterator_kind(back_inserter(out)), "output");
    vector<Unit> units = {{1, 5}};
    EXPECT_EQ(iterator_kind(AliveView(units).begin()), "forward");
}

// ---- A3~A5. 반복자 어댑터 ----

TEST(ReadInts, StopsAtBadInput)
{
    istringstream in("1 2   3 x 4");
    EXPECT_EQ(read_ints(in), (vector<int>{1, 2, 3}));
    istringstream empty("");
    EXPECT_TRUE(read_ints(empty).empty());
}

TEST(JoinInts, Separator)
{
    EXPECT_EQ(join_ints({1, 2, 3}, ","), "1,2,3");
    EXPECT_EQ(join_ints({42}, ", "), "42");
    EXPECT_EQ(join_ints({}, ","), "");
}

TEST(ReversedList, FrontInserter)
{
    EXPECT_EQ(reversed_list({1, 2, 3}), (list<int>{3, 2, 1}));
    EXPECT_TRUE(reversed_list({}).empty());
}

// ---- B. AliveView ----

TEST(AliveView, SkipsDead)
{
    vector<Unit> units = {{1, 0}, {2, 10}, {3, -5}, {4, 7}, {5, 0}};
    const AliveView view(units);
    EXPECT_EQ(alive_ids(view), (vector<int>{2, 4}));

    vector<Unit> allDead = {{1, 0}, {2, 0}};
    EXPECT_TRUE(alive_ids(AliveView(allDead)).empty());
    vector<Unit> none;
    EXPECT_TRUE(alive_ids(AliveView(none)).empty());
}

TEST(AliveView, ModifyThroughView)
{
    vector<Unit> units = {{1, 10}, {2, 0}, {3, 4}};
    for (Unit& unit : AliveView(units))
    {
        unit.hp -= 5;
    }
    EXPECT_EQ(units[0].hp, 5);
    EXPECT_EQ(units[1].hp, 0);
    EXPECT_EQ(units[2].hp, -1);
}

TEST(AliveView, WorksWithAlgorithms)
{
    vector<Unit> units = {{1, 3}, {2, 0}, {3, 9}, {4, 1}, {5, 0}, {6, 12}};
    const AliveView view(units);
    EXPECT_EQ(distance(view.begin(), view.end()), 4);
    EXPECT_EQ(count_if(view.begin(), view.end(), [](const Unit& u) { return u.hp > 5; }), 2);
    const auto strong = find_if(view.begin(), view.end(), [](const Unit& u) { return u.hp > 5; });
    ASSERT_TRUE(strong != view.end());
    EXPECT_EQ(strong->id, 3);
    EXPECT_EQ(&*strong, &units[2]);
}

TEST(AliveView, PostIncrement)
{
    vector<Unit> units = {{1, 0}, {2, 5}, {3, 0}, {4, 5}};
    const AliveView view(units);
    AliveView::Iterator it = view.begin();
    ASSERT_TRUE(it != view.end());
    const AliveView::Iterator before = it++;
    EXPECT_EQ(before->id, 2);
    ASSERT_TRUE(it != view.end());
    EXPECT_EQ(it->id, 4);
    ++it;
    EXPECT_TRUE(it == view.end());
}
