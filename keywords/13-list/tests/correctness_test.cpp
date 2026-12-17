// [13] list — 정답 테스트

#include <gtest/gtest.h>

#include "list_usage.hpp"

template <typename List>
static vector<int> to_vector(const List& values)
{
    vector<int> out;
    for (auto it = values.begin(); it != values.end(); ++it)
    {
        out.push_back(*it);
    }
    return out;
}

// ---- A1. move_to_front ----

TEST(MoveToFront, SplicesWithoutCopy)
{
    list<int> values = {1, 2, 3, 4};
    auto it = next(values.begin(), 2);
    const int* address = &*it;

    move_to_front(values, it);
    EXPECT_EQ(to_vector(values), (vector<int>{3, 1, 2, 4}));
    EXPECT_EQ(&*it, address);
    EXPECT_EQ(&values.front(), address);

    move_to_front(values, values.begin());
    EXPECT_EQ(to_vector(values), (vector<int>{3, 1, 2, 4}));
}

// ---- A2. remove_expired ----

TEST(RemoveExpired, RemovesDueBuffs)
{
    list<Buff> buffs = {{"haste", 10}, {"shield", 5}, {"regen", 20}, {"poison", 10}};
    remove_expired(buffs, 10);
    ASSERT_EQ(buffs.size(), 1u);
    EXPECT_EQ(buffs.front().name, "regen");
}

// ---- A3. merge_sorted ----

TEST(MergeSorted, StableMerge)
{
    list<int> a = {1, 4, 4, 9};
    list<int> b = {0, 4, 10};
    const int* aFour = &*next(a.begin(), 1);
    merge_sorted(a, b);
    EXPECT_EQ(to_vector(a), (vector<int>{0, 1, 4, 4, 4, 9, 10}));
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(&*next(a.begin(), 2), aFour);  // a 의 4 가 b 의 4 보다 앞, 노드는 그대로
}

// ---- B. LruCache ----

TEST(LruCache, GetRefreshesRecency)
{
    LruCache cache(3);
    cache.put(1, "one");
    cache.put(2, "two");
    cache.put(3, "three");
    EXPECT_EQ(cache.keys_by_recency(), (vector<int>{3, 2, 1}));

    string out;
    EXPECT_TRUE(cache.get(1, out));
    EXPECT_EQ(out, "one");
    EXPECT_EQ(cache.keys_by_recency(), (vector<int>{1, 3, 2}));

    out = "keep";
    EXPECT_FALSE(cache.get(9, out));
    EXPECT_EQ(out, "keep");
}

TEST(LruCache, EvictsLeastRecentlyUsed)
{
    LruCache cache(2);
    cache.put(1, "a");
    cache.put(2, "b");
    string out;
    cache.get(1, out);
    cache.put(3, "c");  // 2 가 가장 오래됨

    EXPECT_EQ(cache.size(), 2u);
    EXPECT_FALSE(cache.get(2, out));
    EXPECT_TRUE(cache.get(1, out));
    EXPECT_TRUE(cache.get(3, out));
    EXPECT_EQ(out, "c");
}

TEST(LruCache, PutExistingUpdatesWithoutEviction)
{
    LruCache cache(2);
    cache.put(1, "a");
    cache.put(2, "b");
    cache.put(1, "A");
    EXPECT_EQ(cache.size(), 2u);
    EXPECT_EQ(cache.keys_by_recency(), (vector<int>{1, 2}));
    string out;
    EXPECT_TRUE(cache.get(1, out));
    EXPECT_EQ(out, "A");
    EXPECT_TRUE(cache.get(2, out));
}

TEST(LruCache, ZeroCapacity)
{
    LruCache cache(0);
    cache.put(1, "a");
    EXPECT_EQ(cache.size(), 0u);
    string out;
    EXPECT_FALSE(cache.get(1, out));
}

TEST(LruCache, ManyOperations)
{
    LruCache cache(100);
    for (int i = 0; i < 1000; ++i)
    {
        cache.put(i, to_string(i));
    }
    EXPECT_EQ(cache.size(), 100u);
    string out;
    EXPECT_FALSE(cache.get(899, out));
    EXPECT_TRUE(cache.get(900, out));
    EXPECT_EQ(out, "900");
}

// ---- C1·C2. MyList 기본 ----

TEST(MyList, PushAndPop)
{
    MyList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());

    list.push_back(2);
    list.push_back(3);
    list.push_front(1);
    ASSERT_EQ(list.size(), 3u);
    EXPECT_EQ(to_vector(list), (vector<int>{1, 2, 3}));

    list.pop_front();
    list.pop_back();
    ASSERT_EQ(list.size(), 1u);
    EXPECT_EQ(to_vector(list), vector<int>{2});
    list.pop_back();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

TEST(MyList, BackwardIteration)
{
    MyList<int> list;
    for (int i = 1; i <= 3; ++i)
    {
        list.push_back(i);
    }
    ASSERT_EQ(list.size(), 3u);
    vector<int> reversed;
    for (auto it = list.end(); it != list.begin();)
    {
        --it;
        reversed.push_back(*it);
    }
    EXPECT_EQ(reversed, (vector<int>{3, 2, 1}));
}

TEST(MyList, ClearAndReuse)
{
    MyList<string> list;
    list.push_back(string(40, 'a'));
    list.push_back(string(40, 'b'));
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
    list.push_back("c");
    EXPECT_EQ(list.size(), 1u);
}  // 소멸자가 노드를 지우지 않으면 누수 검사가 실패한다

// ---- C3. insert, erase ----

TEST(MyList, InsertAndErase)
{
    MyList<int> list;
    list.push_back(1);
    list.push_back(3);
    ASSERT_EQ(list.size(), 2u);

    auto it = list.insert(++list.begin(), 2);  // 3 앞
    ASSERT_NE(it, list.end());
    EXPECT_EQ(*it, 2);
    list.insert(list.end(), 4);
    list.insert(list.begin(), 0);
    EXPECT_EQ(to_vector(list), (vector<int>{0, 1, 2, 3, 4}));

    auto after = list.erase(it);
    ASSERT_NE(after, list.end());
    EXPECT_EQ(*after, 3);
    after = list.erase(--list.end());
    EXPECT_EQ(after, list.end());
    EXPECT_EQ(to_vector(list), (vector<int>{0, 1, 3}));
    EXPECT_EQ(list.size(), 3u);
}

// ---- C4. 복사·이동 ----

TEST(MyList, CopyIsIndependent)
{
    MyList<int> a;
    a.push_back(1);
    a.push_back(2);
    MyList<int> b(a);
    ASSERT_EQ(b.size(), 2u);
    b.push_back(3);
    EXPECT_EQ(to_vector(a), (vector<int>{1, 2}));
    EXPECT_EQ(to_vector(b), (vector<int>{1, 2, 3}));

    a = b;
    EXPECT_EQ(to_vector(a), (vector<int>{1, 2, 3}));
    const MyList<int>& alias = a;
    a = alias;
    EXPECT_EQ(to_vector(a), (vector<int>{1, 2, 3}));
}

TEST(MyList, MoveRelinksNodes)
{
    MyList<int> a;
    a.push_back(1);
    a.push_back(2);
    ASSERT_EQ(a.size(), 2u);
    const int* first = &*a.begin();

    MyList<int> b(move(a));
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.begin(), a.end());
    ASSERT_EQ(b.size(), 2u);
    EXPECT_EQ(&*b.begin(), first);
    EXPECT_EQ(to_vector(b), (vector<int>{1, 2}));
    b.push_back(3);  // 끝(더미 노드)이 b 의 것으로 바뀌었는지
    EXPECT_EQ(to_vector(b), (vector<int>{1, 2, 3}));

    MyList<int> c;
    c.push_back(9);
    c = move(b);
    EXPECT_EQ(to_vector(c), (vector<int>{1, 2, 3}));
    EXPECT_TRUE(b.empty());
    a.push_back(7);  // 이동된 쪽도 다시 쓸 수 있다
    EXPECT_EQ(to_vector(a), vector<int>{7});
}

TEST(MyList, MoveEmpty)
{
    MyList<int> a;
    MyList<int> b(move(a));
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(b.begin(), b.end());
    b.push_back(1);
    EXPECT_EQ(to_vector(b), vector<int>{1});
}

// ---- C5. splice ----

TEST(MyList, SpliceBetweenLists)
{
    MyList<int> a;
    MyList<int> b;
    a.push_back(1);
    a.push_back(3);
    b.push_back(2);
    b.push_back(9);
    ASSERT_EQ(b.size(), 2u);
    const int* moved = &*b.begin();

    a.splice(++a.begin(), b, b.begin());
    EXPECT_EQ(to_vector(a), (vector<int>{1, 2, 3}));
    EXPECT_EQ(to_vector(b), vector<int>{9});
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(&*(++a.begin()), moved);
}

TEST(MyList, SpliceWithinSameList)
{
    MyList<int> a;
    for (int i = 1; i <= 4; ++i)
    {
        a.push_back(i);
    }
    ASSERT_EQ(a.size(), 4u);
    a.splice(a.begin(), a, --a.end());  // 4 를 맨 앞으로
    EXPECT_EQ(to_vector(a), (vector<int>{4, 1, 2, 3}));
    EXPECT_EQ(a.size(), 4u);
    a.splice(a.end(), a, a.begin());  // 다시 맨 뒤로
    EXPECT_EQ(to_vector(a), (vector<int>{1, 2, 3, 4}));
}
