// [14] unordered-map — 정답 테스트

#include <gtest/gtest.h>

#include "unordered_map_usage.hpp"

// 모든 키를 한 버킷에 넣어 충돌 처리를 확인하는 해시
struct ZeroHash
{
    size_t operator()(int) const
    {
        return 0;
    }
};

// ---- A1. count_words ----

TEST(CountWords, Counts)
{
    const unordered_map<string, int> counts = count_words({"hp", "mp", "hp", "hp", "exp"});
    EXPECT_EQ(counts.size(), 3u);
    EXPECT_EQ(counts.at("hp"), 3);
    EXPECT_EQ(counts.at("mp"), 1);
    EXPECT_EQ(counts.at("exp"), 1);
    EXPECT_TRUE(count_words({}).empty());
}

// ---- A2. value_or ----

TEST(ValueOr, FoundAndMissing)
{
    const unordered_map<string, int> gold = {{"kim", 100}, {"lee", 0}};
    EXPECT_EQ(value_or(gold, "kim", -1), 100);
    EXPECT_EQ(value_or(gold, "lee", -1), 0);
    EXPECT_EQ(value_or(gold, "park", -1), -1);
    EXPECT_EQ(gold.size(), 2u);
}

// ---- A3. try_register ----

TEST(TryRegister, RefusesDuplicate)
{
    unordered_map<string, int> names;
    EXPECT_TRUE(try_register(names, "kim", 1));
    EXPECT_TRUE(try_register(names, "lee", 2));
    EXPECT_FALSE(try_register(names, "kim", 3));
    EXPECT_EQ(names.at("kim"), 1);
    EXPECT_EQ(names.size(), 2u);
}

// ---- B1·B2. PlayerRegistry ----

TEST(PlayerRegistry, AddAndFind)
{
    PlayerRegistry registry;
    EXPECT_TRUE(registry.add({1, "kim", 10}));
    EXPECT_TRUE(registry.add({2, "lee", 20}));
    EXPECT_FALSE(registry.add({1, "park", 30}));  // id 중복
    EXPECT_FALSE(registry.add({3, "lee", 30}));   // 이름 중복
    EXPECT_EQ(registry.size(), 2u);

    const PlayerInfo* byId = registry.find_by_id(2);
    ASSERT_NE(byId, nullptr);
    EXPECT_EQ(byId->name, "lee");
    const PlayerInfo* byName = registry.find_by_name("kim");
    ASSERT_NE(byName, nullptr);
    EXPECT_EQ(byName->id, 1);
    EXPECT_EQ(registry.find_by_id(3), nullptr);
    EXPECT_EQ(registry.find_by_name("park"), nullptr);
}

TEST(PlayerRegistry, RenameKeepsBothIndexesInSync)
{
    PlayerRegistry registry;
    registry.add({1, "kim", 10});
    registry.add({2, "lee", 20});

    EXPECT_TRUE(registry.rename(1, "kang"));
    EXPECT_EQ(registry.find_by_name("kim"), nullptr);
    const PlayerInfo* renamed = registry.find_by_name("kang");
    ASSERT_NE(renamed, nullptr);
    EXPECT_EQ(renamed->id, 1);
    ASSERT_NE(registry.find_by_id(1), nullptr);
    EXPECT_EQ(registry.find_by_id(1)->name, "kang");

    EXPECT_FALSE(registry.rename(1, "lee"));  // 다른 플레이어의 이름
    EXPECT_EQ(registry.find_by_id(1)->name, "kang");
    EXPECT_FALSE(registry.rename(9, "new"));  // 없는 id
    EXPECT_EQ(registry.find_by_name("new"), nullptr);
    EXPECT_TRUE(registry.rename(2, "lee"));  // 같은 이름
}

TEST(PlayerRegistry, Remove)
{
    PlayerRegistry registry;
    registry.add({1, "kim", 10});
    EXPECT_TRUE(registry.remove(1));
    EXPECT_FALSE(registry.remove(1));
    EXPECT_EQ(registry.size(), 0u);
    EXPECT_EQ(registry.find_by_name("kim"), nullptr);
    EXPECT_TRUE(registry.add({2, "kim", 5}));  // 이름을 다시 쓸 수 있다
}

// ---- B3. GridCellHash, count_by_cell ----

TEST(GridCellHash, ConsistentAndOrderSensitive)
{
    const GridCellHash hasher;
    EXPECT_EQ(hasher({3, 7}), hasher({3, 7}));
    EXPECT_NE(hasher({1, 2}), hasher({2, 1}));
    EXPECT_NE(hasher({0, 1}), hasher({1, 0}));
}

TEST(GridCellHash, SpreadsSmallGrid)
{
    const GridCellHash hasher;
    unordered_set<size_t> hashes;
    for (int x = -20; x < 20; ++x)
    {
        for (int y = -20; y < 20; ++y)
        {
            hashes.insert(hasher({x, y}));
        }
    }
    EXPECT_EQ(hashes.size(), 1600u);
}

TEST(CountByCell, GroupsWithFloorDivision)
{
    const vector<Position> positions = {{0, 0}, {9, 9}, {10, 0}, {-1, 0}, {-10, -10}, {-11, 5}};
    const auto counts = count_by_cell(positions, 10);
    EXPECT_EQ(counts.size(), 5u);
    EXPECT_EQ(counts.count({0, 0}) ? counts.at({0, 0}) : 0, 2);    // (0,0) (9,9)
    EXPECT_EQ(counts.count({1, 0}) ? counts.at({1, 0}) : 0, 1);    // (10,0)
    EXPECT_EQ(counts.count({-1, 0}) ? counts.at({-1, 0}) : 0, 1);  // (-1,0)
    EXPECT_EQ(counts.count({-1, -1}) ? counts.at({-1, -1}) : 0, 1);
    EXPECT_EQ(counts.count({-2, 0}) ? counts.at({-2, 0}) : 0, 1);
}

// ---- C1. insert_or_assign, find ----

TEST(MyHashMap, InsertFindAssign)
{
    MyHashMap<string, int> map;
    EXPECT_TRUE(map.insert_or_assign("a", 1));
    EXPECT_TRUE(map.insert_or_assign("b", 2));
    EXPECT_FALSE(map.insert_or_assign("a", 10));
    EXPECT_EQ(map.size(), 2u);

    int* a = map.find("a");
    ASSERT_NE(a, nullptr);
    EXPECT_EQ(*a, 10);
    *a = 11;
    const MyHashMap<string, int>& cmap = map;
    ASSERT_NE(cmap.find("a"), nullptr);
    EXPECT_EQ(*cmap.find("a"), 11);
    EXPECT_EQ(map.find("z"), nullptr);
}

TEST(MyHashMap, CollisionsInOneBucket)
{
    MyHashMap<int, int, ZeroHash> map;
    for (int i = 0; i < 50; ++i)
    {
        EXPECT_TRUE(map.insert_or_assign(i, i * i));
    }
    EXPECT_EQ(map.size(), 50u);
    for (int i = 0; i < 50; ++i)
    {
        const int* value = map.find(i);
        ASSERT_NE(value, nullptr) << i;
        EXPECT_EQ(*value, i * i);
    }
}

// ---- C2. erase ----

TEST(MyHashMap, Erase)
{
    MyHashMap<int, int, ZeroHash> map;
    map.insert_or_assign(1, 1);
    map.insert_or_assign(2, 2);
    map.insert_or_assign(3, 3);
    EXPECT_TRUE(map.erase(2));
    EXPECT_FALSE(map.erase(2));
    EXPECT_EQ(map.size(), 2u);
    EXPECT_EQ(map.find(2), nullptr);
    ASSERT_NE(map.find(3), nullptr);
    EXPECT_EQ(*map.find(3), 3);
}

// ---- C1·C3. rehash, reserve ----

TEST(MyHashMap, RehashKeepsLoadFactorAtMostOne)
{
    MyHashMap<int, int> map;
    EXPECT_EQ(map.bucket_count(), 8u);
    for (int i = 0; i < 8; ++i)
    {
        map.insert_or_assign(i, i);
    }
    EXPECT_EQ(map.bucket_count(), 8u);
    map.insert_or_assign(8, 8);
    EXPECT_EQ(map.bucket_count(), 16u);
    for (int i = 9; i < 1000; ++i)
    {
        map.insert_or_assign(i, i);
    }
    EXPECT_EQ(map.bucket_count(), 1024u);
    for (int i = 0; i < 1000; ++i)
    {
        ASSERT_NE(map.find(i), nullptr) << i;
        EXPECT_EQ(*map.find(i), i);
    }
}

TEST(MyHashMap, ReservePreventsRehash)
{
    MyHashMap<int, int> map;
    map.reserve(8);
    EXPECT_EQ(map.bucket_count(), 8u);
    map.insert_or_assign(1, 1);
    map.reserve(100);
    EXPECT_EQ(map.bucket_count(), 128u);
    ASSERT_NE(map.find(1), nullptr);
    for (int i = 0; i < 100; ++i)
    {
        map.insert_or_assign(i, i);
    }
    EXPECT_EQ(map.bucket_count(), 128u);
    map.reserve(10);
    EXPECT_EQ(map.bucket_count(), 128u);
}

// ---- C4. operator[] ----

TEST(MyHashMap, SubscriptInsertsDefault)
{
    MyHashMap<string, int> map;
    map["hp"] += 5;
    map["hp"] += 5;
    map["mp"];
    EXPECT_EQ(map.size(), 2u);
    ASSERT_NE(map.find("hp"), nullptr);
    EXPECT_EQ(*map.find("hp"), 10);
    ASSERT_NE(map.find("mp"), nullptr);
    EXPECT_EQ(*map.find("mp"), 0);
}
