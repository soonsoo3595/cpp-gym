// [12] vector — 정답 테스트

#include <gtest/gtest.h>

#include "vector_usage.hpp"

// 살아 있는 수, 복사·이동 횟수를 세는 원소
struct Tracker
{
    static int live;
    static int copies;
    static int moves;

    static void reset_counts()
    {
        copies = 0;
        moves = 0;
    }

    Tracker(int v = 0) : value(v)  // NOLINT(google-explicit-constructor)
    {
        ++live;
    }

    Tracker(const Tracker& other) : value(other.value)
    {
        ++live;
        ++copies;
    }

    Tracker(Tracker&& other) noexcept : value(other.value)
    {
        other.value = -1;
        ++live;
        ++moves;
    }

    Tracker& operator=(const Tracker& other)
    {
        value = other.value;
        ++copies;
        return *this;
    }

    Tracker& operator=(Tracker&& other) noexcept
    {
        value = other.value;
        other.value = -1;
        ++moves;
        return *this;
    }

    ~Tracker()
    {
        --live;
    }

    int value;
};

int Tracker::live = 0;
int Tracker::copies = 0;
int Tracker::moves = 0;

static vector<int> ids_of(const vector<Monster>& monsters)
{
    vector<int> ids;
    for (const Monster& m : monsters)
    {
        ids.push_back(m.id);
    }
    return ids;
}

// ---- A1. make_ids ----

TEST(MakeIds, ReservedExactly)
{
    const vector<int> ids = make_ids(1000);
    ASSERT_EQ(ids.size(), 1000u);
    EXPECT_EQ(ids.capacity(), 1000u);
    EXPECT_EQ(ids.front(), 0);
    EXPECT_EQ(ids.back(), 999);
    EXPECT_TRUE(make_ids(0).empty());
}

// ---- A2. remove_dead ----

TEST(RemoveDead, KeepsOrder)
{
    vector<Monster> monsters = {{1, 10}, {2, 0}, {3, -5}, {4, 1}, {5, 0}};
    remove_dead(monsters);
    EXPECT_EQ(ids_of(monsters), (vector<int>{1, 4}));

    vector<Monster> none;
    remove_dead(none);
    EXPECT_TRUE(none.empty());
}

// ---- A3. insert_sorted ----

TEST(InsertSorted, KeepsOrderAndInsertsAfterEqual)
{
    vector<int> values = {1, 3, 3, 7};
    insert_sorted(values, 3);
    insert_sorted(values, 0);
    insert_sorted(values, 9);
    insert_sorted(values, 5);
    EXPECT_EQ(values, (vector<int>{0, 1, 3, 3, 3, 5, 7, 9}));

    vector<int> empty;
    insert_sorted(empty, 4);
    EXPECT_EQ(empty, vector<int>{4});
}

// ---- A4. swap_remove ----

TEST(SwapRemove, MovesLastIntoHole)
{
    vector<int> values = {10, 20, 30, 40};
    swap_remove(values, 1);
    EXPECT_EQ(values, (vector<int>{10, 40, 30}));
    swap_remove(values, 2);
    EXPECT_EQ(values, (vector<int>{10, 40}));
}

TEST(SwapRemove, OutOfRange)
{
    vector<int> values = {1};
    EXPECT_THROW(swap_remove(values, 1), out_of_range);
    EXPECT_EQ(values, vector<int>{1});
    swap_remove(values, 0);
    EXPECT_TRUE(values.empty());
    EXPECT_THROW(swap_remove(values, 0), out_of_range);
}

// ---- B1. split_strong ----

TEST(SplitStrong, AppendsSplitsOnce)
{
    vector<Monster> monsters = {{1, 100}, {2, 30}, {3, 60}};
    monsters.shrink_to_fit();  // 첫 push_back 에서 재할당이 일어나게 한다
    split_strong(monsters);

    ASSERT_EQ(monsters.size(), 5u);
    EXPECT_EQ(ids_of(monsters), (vector<int>{1, 2, 3, 1001, 1003}));
    EXPECT_EQ(monsters[3].hp, 50);  // 50 은 다시 분열하지 않는다
    EXPECT_EQ(monsters[4].hp, 30);
}

TEST(SplitStrong, ManyReallocations)
{
    vector<Monster> monsters;
    for (int i = 0; i < 200; ++i)
    {
        monsters.push_back({i, 51 + i});
    }
    monsters.shrink_to_fit();
    split_strong(monsters);
    ASSERT_EQ(monsters.size(), 400u);
    for (int i = 0; i < 200; ++i)
    {
        EXPECT_EQ(monsters[static_cast<size_t>(200 + i)].id, 1000 + i);
        EXPECT_EQ(monsters[static_cast<size_t>(200 + i)].hp, (51 + i) / 2);
    }
}

// ---- C1·C4. 추가와 용량 ----

TEST(MyVector, PushBackGrowsByDoubling)
{
    MyVector<int> v;
    EXPECT_EQ(v.capacity(), 0u);
    EXPECT_EQ(v.data(), nullptr);

    vector<size_t> capacities;
    for (int i = 0; i < 17; ++i)
    {
        v.push_back(i);
        capacities.push_back(v.capacity());
    }
    ASSERT_EQ(v.size(), 17u);
    EXPECT_EQ(capacities, (vector<size_t>{1, 2, 4, 4, 8, 8, 8, 8, 16, 16, 16, 16, 16, 16, 16, 16, 32}));
    for (int i = 0; i < 17; ++i)
    {
        EXPECT_EQ(v[static_cast<size_t>(i)], i);
    }
}

TEST(MyVector, EmplaceBackReturnsNewElement)
{
    MyVector<string> v;
    string& first = v.emplace_back(3, 'x');
    ASSERT_EQ(v.size(), 1u);
    EXPECT_EQ(&first, &v[0]);
    EXPECT_EQ(v[0], "xxx");
    v.emplace_back("abc");
    ASSERT_EQ(v.size(), 2u);
    EXPECT_EQ(v[1], "abc");
}

TEST(MyVector, PushBackOwnElementDuringGrowth)
{
    MyVector<string> v;
    v.push_back(string(40, 'a'));  // 용량 1, 가득 참
    v.push_back(v[0]);             // 재할당 도중 v[0] 을 읽는다
    ASSERT_EQ(v.size(), 2u);
    EXPECT_EQ(v[1], string(40, 'a'));

    v.push_back(move(v[1]));  // 용량 2 → 4
    ASSERT_EQ(v.size(), 3u);
    EXPECT_EQ(v[2], string(40, 'a'));
}

TEST(MyVector, GrowthMovesNoexceptElements)
{
    const int before = Tracker::live;
    {
        MyVector<Tracker> v;
        Tracker::reset_counts();
        for (int i = 0; i < 9; ++i)
        {
            v.push_back(Tracker(i));
        }
        ASSERT_EQ(v.size(), 9u);
        EXPECT_EQ(Tracker::copies, 0);
        EXPECT_EQ(v[8].value, 8);
        EXPECT_EQ(Tracker::live, before + 9);
    }
    EXPECT_EQ(Tracker::live, before);  // C1: 소멸자가 모든 원소를 소멸시킨다
}

// ---- C3. reserve ----

TEST(MyVector, ReserveExactAndKeepsElements)
{
    MyVector<int> v;
    v.reserve(10);
    EXPECT_EQ(v.capacity(), 10u);
    v.push_back(1);
    v.push_back(2);
    const int* address = v.data();
    v.reserve(5);  // 줄이지 않는다
    EXPECT_EQ(v.capacity(), 10u);
    EXPECT_EQ(v.data(), address);

    v.reserve(100);
    EXPECT_EQ(v.capacity(), 100u);
    ASSERT_EQ(v.size(), 2u);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
}

// ---- C2. 복사·이동 ----

TEST(MyVector, CopyIsIndependent)
{
    MyVector<string> a;
    a.push_back("x");
    a.push_back("y");
    a.push_back("z");

    MyVector<string> b(a);
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b.capacity(), 3u);
    b[0] = "changed";
    EXPECT_EQ(a[0], "x");

    MyVector<string> c;
    c.push_back("old");
    c = a;
    ASSERT_EQ(c.size(), 3u);
    EXPECT_EQ(c[2], "z");

    const MyVector<string>& alias = c;
    c = alias;
    ASSERT_EQ(c.size(), 3u);
    EXPECT_EQ(c[1], "y");
}

TEST(MyVector, MoveStealsBuffer)
{
    MyVector<int> a;
    a.push_back(1);
    a.push_back(2);
    const int* address = a.data();

    MyVector<int> b(move(a));
    EXPECT_EQ(b.data(), address);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(a.data(), nullptr);
    EXPECT_EQ(a.size(), 0u);
    EXPECT_EQ(a.capacity(), 0u);

    MyVector<int> c;
    c.push_back(9);
    c = move(b);
    EXPECT_EQ(c.data(), address);
    EXPECT_EQ(c.size(), 2u);
    EXPECT_EQ(b.data(), nullptr);
}

// ---- C5. pop_back, clear, at ----

TEST(MyVector, PopBackAndClearDestroy)
{
    const int before = Tracker::live;
    MyVector<Tracker> v;
    v.push_back(Tracker(1));
    v.push_back(Tracker(2));
    v.push_back(Tracker(3));
    EXPECT_EQ(Tracker::live, before + 3);

    v.pop_back();
    EXPECT_EQ(v.size(), 2u);
    EXPECT_EQ(Tracker::live, before + 2);

    const size_t capacity = v.capacity();
    v.clear();
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.capacity(), capacity);
    EXPECT_EQ(Tracker::live, before);
}

TEST(MyVector, AtChecksRange)
{
    MyVector<int> v;
    EXPECT_THROW(v.at(0), out_of_range);
    v.push_back(5);
    EXPECT_EQ(v.at(0), 5);
    v.at(0) = 6;
    EXPECT_EQ(v[0], 6);
    const MyVector<int>& cv = v;
    EXPECT_EQ(cv.at(0), 6);
    EXPECT_THROW(cv.at(1), out_of_range);
}

TEST(MyVector, RangeForWorks)
{
    MyVector<int> v;
    for (int i = 1; i <= 4; ++i)
    {
        v.push_back(i);
    }
    int sum = 0;
    for (int x : v)
    {
        sum += x;
    }
    EXPECT_EQ(sum, 10);
}
