// [22] algorithm-modify — 정답 테스트

#include <gtest/gtest.h>

#include "algorithm_modify.hpp"

static vector<int> ids_of(const vector<Entity>& entities)
{
    vector<int> ids;
    for (const Entity& e : entities)
    {
        ids.push_back(e.id);
    }
    return ids;
}

static const vector<Entity> kWorld = {
    {1, 10, true}, {2, 0, false}, {3, 5, false}, {4, -3, true}, {5, 7, true},
};

// ---- A1. scaled_damage ----

TEST(ScaledDamage, Transform)
{
    EXPECT_EQ(scaled_damage({100, 55, 9}, 150), (vector<int>{150, 82, 13}));
    EXPECT_EQ(scaled_damage({10}, 0), (vector<int>{0}));
    EXPECT_TRUE(scaled_damage({}, 200).empty());
}

// ---- A2. online_entities ----

TEST(OnlineEntities, CopyIf)
{
    EXPECT_EQ(ids_of(online_entities(kWorld)), (vector<int>{1, 4, 5}));
}

// ---- A3. erase_dead ----

TEST(EraseDead, RemoveIfThenErase)
{
    vector<Entity> world = kWorld;
    erase_dead(world);
    EXPECT_EQ(ids_of(world), (vector<int>{1, 3, 5}));  // remove_if 만 하고 erase 를 빼면 크기가 그대로다
}

// ---- A4. dedupe_ids ----

TEST(DedupeIds, SortUniqueErase)
{
    vector<int> ids = {5, 3, 5, 1, 3, 3, 9};
    dedupe_ids(ids);
    EXPECT_EQ(ids, (vector<int>{1, 3, 5, 9}));
    vector<int> empty;
    dedupe_ids(empty);
    EXPECT_TRUE(empty.empty());
}

// ---- A5. rotate_turns ----

TEST(RotateTurns, WrapsK)
{
    vector<int> order = {1, 2, 3, 4};
    rotate_turns(order, 1);
    EXPECT_EQ(order, (vector<int>{2, 3, 4, 1}));
    rotate_turns(order, 7);
    EXPECT_EQ(order, (vector<int>{1, 2, 3, 4}));
    rotate_turns(order, 4);
    EXPECT_EQ(order, (vector<int>{1, 2, 3, 4}));
    vector<int> empty;
    rotate_turns(empty, 3);
    EXPECT_TRUE(empty.empty());
}

// ---- A6. online_first ----

TEST(OnlineFirst, StablePartition)
{
    vector<Entity> world = kWorld;
    online_first(world);
    EXPECT_EQ(ids_of(world), (vector<int>{1, 4, 5, 2, 3}));
}

// ---- B1. despawn_dead ----

TEST(DespawnDead, ReturnsRemovedIdsInOrder)
{
    vector<Entity> world = kWorld;
    EXPECT_EQ(despawn_dead(world), (vector<int>{2, 4}));
    EXPECT_EQ(ids_of(world), (vector<int>{1, 3, 5}));
    EXPECT_TRUE(despawn_dead(world).empty());
    EXPECT_EQ(world.size(), 3u);
}

// ---- B2. censor ----

TEST(Censor, CaseInsensitive)
{
    EXPECT_EQ(censor("you NOOB, noob!", "noob"), "you ****, ****!");
    EXPECT_EQ(censor("Noobnoob", "noob"), "********");
    EXPECT_EQ(censor("clean text", "noob"), "clean text");
    EXPECT_EQ(censor("abc", ""), "abc");
    EXPECT_EQ(censor("", "x"), "");
}

TEST(Censor, ContinuesAfterMatch)
{
    EXPECT_EQ(censor("aaaa", "aa"), "****");
    EXPECT_EQ(censor("aaa", "aa"), "**a");
}
