// [20] sort — 정답 테스트

#include <gtest/gtest.h>

#include "sort_usage.hpp"

static vector<int> random_values(size_t n, unsigned int seed, int range)
{
    vector<int> values;
    for (size_t i = 0; i < n; ++i)
    {
        seed = seed * 1103515245u + 12345u;
        values.push_back(static_cast<int>((seed >> 16) % static_cast<unsigned int>(range)));
    }
    return values;
}

// 안정성 확인용: key 로만 비교한다
struct Keyed
{
    int key;
    int order;
};

static bool by_key(const Keyed& a, const Keyed& b)
{
    return a.key < b.key;
}

static vector<Keyed> make_keyed(size_t n)
{
    vector<Keyed> values;
    const vector<int> keys = random_values(n, 99, 10);
    for (size_t i = 0; i < n; ++i)
    {
        values.push_back({keys[i], static_cast<int>(i)});
    }
    return values;
}

static bool same_as_stable_sort(vector<Keyed> sorted, vector<Keyed> original)
{
    stable_sort(original.begin(), original.end(), by_key);
    for (size_t i = 0; i < sorted.size(); ++i)
    {
        if (sorted[i].key != original[i].key || sorted[i].order != original[i].order)
        {
            return false;
        }
    }
    return sorted.size() == original.size();
}

// ---- A1. sort_by_length ----

TEST(SortByLength, LengthThenAlpha)
{
    vector<string> words = {"pear", "fig", "apple", "kiwi", "a", "date"};
    sort_by_length(words);
    EXPECT_EQ(words, (vector<string>{"a", "fig", "date", "kiwi", "pear", "apple"}));
}

// ---- A2. sort_by_guild ----

TEST(SortByGuild, KeepsJoinOrderWithinGuild)
{
    vector<Member> members = {{"m1", "red"}, {"m2", "blue"}, {"m3", "red"}, {"m4", "blue"}, {"m5", "green"}, {"m6", "red"}};
    sort_by_guild(members);
    vector<string> names;
    for (const Member& m : members)
    {
        names.push_back(m.name);
    }
    EXPECT_EQ(names, (vector<string>{"m2", "m4", "m5", "m1", "m3", "m6"}));
}

// ---- A3. top_scores ----

TEST(TopScores, LargestDescending)
{
    EXPECT_EQ(top_scores({4, 9, 1, 9, 6}, 3), (vector<int>{9, 9, 6}));
    EXPECT_EQ(top_scores({2, 1}, 5), (vector<int>{2, 1}));
    EXPECT_TRUE(top_scores({1}, 0).empty());
}

// ---- A4. median ----

TEST(Median, LowerMiddle)
{
    EXPECT_EQ(median({5, 1, 3}), 3);
    EXPECT_EQ(median({4, 1, 3, 2}), 2);
    EXPECT_EQ(median({7}), 7);
    EXPECT_THROW(median({}), invalid_argument);

    const vector<int> values = random_values(10001, 3, 1000000);
    vector<int> sorted = values;
    sort(sorted.begin(), sorted.end());
    EXPECT_EQ(median(values), sorted[5000]);
}

// ---- B1. rank_indices ----

TEST(RankIndices, HighestFirstTieByIndex)
{
    const vector<int> scores = {50, 90, 70, 90, 10};
    EXPECT_EQ(rank_indices(scores), (vector<size_t>{1, 3, 2, 0, 4}));
    EXPECT_TRUE(rank_indices({}).empty());
}

// ---- B2. sort_inventory ----

TEST(SortInventory, CategoryGradeName)
{
    vector<Item> items = {
        {ItemCategory::Potion, 1, "hp"},     {ItemCategory::Weapon, 3, "sword"}, {ItemCategory::Misc, 5, "rock"},
        {ItemCategory::Weapon, 5, "axe"},    {ItemCategory::Weapon, 3, "bow"},   {ItemCategory::Armor, 2, "helm"},
        {ItemCategory::Potion, 1, "antidote"},
    };
    sort_inventory(items);
    vector<string> names;
    for (const Item& item : items)
    {
        names.push_back(item.name);
    }
    EXPECT_EQ(names, (vector<string>{"axe", "bow", "sword", "helm", "antidote", "hp", "rock"}));
}

// ---- C. 정렬 알고리즘 ----

template <typename Sort>
static void expect_sorts_like_std(Sort sort_fn, size_t n)
{
    for (unsigned int seed : {1u, 2u, 3u})
    {
        vector<int> values = random_values(n, seed, 1000);
        vector<int> expected = values;
        sort(expected.begin(), expected.end());
        sort_fn(values);
        ASSERT_EQ(values, expected) << "seed " << seed;
    }
    vector<int> empty;
    sort_fn(empty);
    EXPECT_TRUE(empty.empty());
    vector<int> one = {5};
    sort_fn(one);
    EXPECT_EQ(one, vector<int>{5});
}

TEST(MyInsertionSort, SortsAndIsStable)
{
    expect_sorts_like_std([](vector<int>& v) { my_insertion_sort(v, less<int>()); }, 2000);
    vector<Keyed> keyed = make_keyed(500);
    const vector<Keyed> original = keyed;
    my_insertion_sort(keyed, by_key);
    EXPECT_TRUE(same_as_stable_sort(keyed, original));
}

TEST(MyMergeSort, SortsAndIsStable)
{
    expect_sorts_like_std([](vector<int>& v) { my_merge_sort(v, less<int>()); }, 50000);
    vector<Keyed> keyed = make_keyed(20000);
    const vector<Keyed> original = keyed;
    my_merge_sort(keyed, by_key);
    EXPECT_TRUE(same_as_stable_sort(keyed, original));
}

TEST(MyQuickSort, Sorts)
{
    expect_sorts_like_std([](vector<int>& v) { my_quick_sort(v, less<int>()); }, 50000);
}

TEST(MyQuickSort, SortedReversedAndEqualInputs)
{
    constexpr int kN = 200000;
    vector<int> sorted(kN);
    iota(sorted.begin(), sorted.end(), 0);
    vector<int> values = sorted;
    my_quick_sort(values, less<int>());
    EXPECT_EQ(values, sorted);

    vector<int> reversed(sorted.rbegin(), sorted.rend());
    my_quick_sort(reversed, less<int>());
    EXPECT_EQ(reversed, sorted);

    vector<int> equal(kN, 7);
    my_quick_sort(equal, less<int>());
    EXPECT_EQ(equal, vector<int>(kN, 7));
}

TEST(MyHeapSort, Sorts)
{
    expect_sorts_like_std([](vector<int>& v) { my_heap_sort(v, less<int>()); }, 50000);
}

TEST(SortAlgorithms, CustomOrderAndMoveOnly)
{
    const auto by_value_desc = [](const unique_ptr<int>& a, const unique_ptr<int>& b) { return *a > *b; };
    const auto make = []() {
        vector<unique_ptr<int>> v;
        for (int x : {3, 1, 4, 1, 5, 9, 2, 6})
        {
            v.push_back(make_unique<int>(x));
        }
        return v;
    };
    const auto values_of = [](const vector<unique_ptr<int>>& v) {
        vector<int> out;
        for (const auto& p : v)
        {
            out.push_back(p ? *p : -1);
        }
        return out;
    };
    const vector<int> expected = {9, 6, 5, 4, 3, 2, 1, 1};

    vector<unique_ptr<int>> a = make();
    my_insertion_sort(a, by_value_desc);
    EXPECT_EQ(values_of(a), expected);

    vector<unique_ptr<int>> b = make();
    my_merge_sort(b, by_value_desc);
    EXPECT_EQ(values_of(b), expected);

    vector<unique_ptr<int>> c = make();
    my_quick_sort(c, by_value_desc);
    EXPECT_EQ(values_of(c), expected);

    vector<unique_ptr<int>> d = make();
    my_heap_sort(d, by_value_desc);
    EXPECT_EQ(values_of(d), expected);
}
