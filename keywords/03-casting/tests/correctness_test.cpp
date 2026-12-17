// [03] casting — 정답 테스트

#include <gtest/gtest.h>

#include "casting_usage.hpp"

static vector<unique_ptr<GameObject>> make_world()
{
    vector<unique_ptr<GameObject>> world;
    world.push_back(make_unique<Monster>("slime", 10));
    world.push_back(make_unique<Npc>("merchant"));
    world.push_back(make_unique<Boss>("dragon", 100));
    world.push_back(nullptr);
    world.push_back(make_unique<Crate>());
    return world;
}

// ---- A1. hit_rate ----

TEST(HitRate, UsesFloatingPointDivision)
{
    EXPECT_DOUBLE_EQ(hit_rate(1, 2), 0.5);
    EXPECT_DOUBLE_EQ(hit_rate(1, 3), 1.0 / 3.0);
    EXPECT_DOUBLE_EQ(hit_rate(0, 7), 0.0);
    EXPECT_DOUBLE_EQ(hit_rate(5, 4), 1.25);
    EXPECT_DOUBLE_EQ(hit_rate(-1, 4), -0.25);
}

// ---- A2. count_monsters ----

TEST(CountMonsters, CountsDerivedAndSkipsNull)
{
    EXPECT_EQ(count_monsters(make_world()), 2);  // slime, dragon
    EXPECT_EQ(count_monsters({}), 0);
}

// ---- A3. as_monster ----

TEST(AsMonster, ReturnsSameObject)
{
    Boss boss("dragon", 100);
    GameObject& object = boss;
    Monster& monster = as_monster(object);
    EXPECT_EQ(&monster, static_cast<Monster*>(&boss));
    monster.take_damage(30);
    EXPECT_EQ(boss.hp(), 70);
}

TEST(AsMonster, ThrowsBadCastForNonMonster)
{
    Npc npc("merchant");
    EXPECT_THROW(as_monster(npc), bad_cast);
    Crate crate;
    EXPECT_THROW(as_monster(crate), bad_cast);
}

// ---- A4. checksum ----

TEST(Checksum, MatchesLegacyFunction)
{
    EXPECT_EQ(checksum(""), 0);
    EXPECT_EQ(checksum("A"), 65);
    EXPECT_EQ(checksum("abc"), 97 + 98 + 99);
    const string high = "\xff\x01";
    EXPECT_EQ(checksum(high), 255 + 1);
}

// ---- B1. damage_all ----

TEST(DamageAll, HitsEveryDamageable)
{
    vector<unique_ptr<GameObject>> world = make_world();
    EXPECT_EQ(damage_all(world, 3), 3);  // slime, dragon, crate

    EXPECT_EQ(static_cast<Monster*>(world[0].get())->hp(), 7);
    EXPECT_EQ(static_cast<Boss*>(world[2].get())->hp(), 97);
    EXPECT_TRUE(static_cast<Crate*>(world[4].get())->broken());
}

TEST(DamageAll, EmptyWorld)
{
    vector<unique_ptr<GameObject>> world;
    EXPECT_EQ(damage_all(world, 10), 0);
}

// ---- B2·B3. write_header, read_header ----

TEST(PacketHeader, WriteAppendsRawBytes)
{
    const PacketHeader header = {0x1234, 0xABCD};
    vector<unsigned char> out = {0xEE};
    write_header(header, out);

    ASSERT_EQ(out.size(), 1 + sizeof(PacketHeader));
    EXPECT_EQ(out[0], 0xEE);
    EXPECT_EQ(memcmp(out.data() + 1, &header, sizeof(PacketHeader)), 0);
}

TEST(PacketHeader, RoundTripAtUnalignedOffset)
{
    const PacketHeader header = {512, 77};
    vector<unsigned char> buffer = {0x00};  // 1 바이트 뒤라서 정렬되지 않은 위치
    write_header(header, buffer);
    write_header(PacketHeader{1, 2}, buffer);

    const PacketHeader first = read_header(buffer.data() + 1);
    EXPECT_EQ(first.size, 512);
    EXPECT_EQ(first.id, 77);

    const PacketHeader second = read_header(buffer.data() + 1 + sizeof(PacketHeader));
    EXPECT_EQ(second.size, 1);
    EXPECT_EQ(second.id, 2);
}
