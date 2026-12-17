// [06] smart-pointer — 정답 테스트

#include <gtest/gtest.h>

#include "smart_pointer_usage.hpp"

// ---- A1. make_item ----

TEST(MakeItem, OwnsNewItem)
{
    const unique_ptr<Item> item = make_item("sword");
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(item->name, "sword");
}

// ---- A2. transfer_item ----

TEST(TransferItem, MovesOwnershipWithoutCopy)
{
    vector<unique_ptr<Item>> bag;
    bag.push_back(make_unique<Item>("a"));
    bag.push_back(make_unique<Item>("b"));
    bag.push_back(make_unique<Item>("c"));
    vector<unique_ptr<Item>> storage;
    storage.push_back(make_unique<Item>("x"));

    const Item* moved = bag[1].get();
    transfer_item(bag, 1, storage);

    ASSERT_EQ(bag.size(), 2u);
    EXPECT_EQ(bag[0]->name, "a");
    EXPECT_EQ(bag[1]->name, "c");
    ASSERT_EQ(storage.size(), 2u);
    EXPECT_EQ(storage[1].get(), moved);
}

TEST(TransferItem, OutOfRangeKeepsBoth)
{
    vector<unique_ptr<Item>> bag;
    bag.push_back(make_unique<Item>("a"));
    vector<unique_ptr<Item>> storage;

    EXPECT_THROW(transfer_item(bag, 1, storage), out_of_range);
    EXPECT_EQ(bag.size(), 1u);
    EXPECT_NE(bag[0], nullptr);
    EXPECT_TRUE(storage.empty());

    vector<unique_ptr<Item>> empty;
    EXPECT_THROW(transfer_item(empty, 0, storage), out_of_range);
}

// ---- A3. open_connection ----

TEST(OpenConnection, ClosesOnScopeExit)
{
    const int before = legacy_open_count();
    {
        const ConnectionPtr connection = open_connection(42);
        ASSERT_NE(connection, nullptr);
        EXPECT_EQ(connection->id, 42);
        EXPECT_EQ(legacy_open_count(), before + 1);
    }
    EXPECT_EQ(legacy_open_count(), before);
}

TEST(OpenConnection, MovedOwnerClosesOnce)
{
    const int before = legacy_open_count();
    {
        ConnectionPtr first = open_connection(1);
        ConnectionPtr second = move(first);
        EXPECT_EQ(first, nullptr);
        ASSERT_NE(second, nullptr);
        EXPECT_EQ(legacy_open_count(), before + 1);
    }
    EXPECT_EQ(legacy_open_count(), before);
}

// ---- B1. TextureCache::get ----

TEST(TextureCache, SharesLiveTexture)
{
    TextureCache cache;
    const shared_ptr<Texture> first = cache.get("grass");
    const shared_ptr<Texture> second = cache.get("grass");

    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->name, "grass");
    EXPECT_EQ(first, second);
    EXPECT_EQ(cache.load_count(), 1);
    EXPECT_EQ(first.use_count(), 2);  // 캐시는 소유하지 않는다
}

TEST(TextureCache, ReloadsAfterRelease)
{
    TextureCache cache;
    weak_ptr<Texture> watcher;
    {
        const shared_ptr<Texture> texture = cache.get("stone");
        watcher = texture;
    }
    EXPECT_TRUE(watcher.expired());  // 캐시가 붙잡고 있으면 해제되지 않는다

    const shared_ptr<Texture> again = cache.get("stone");
    ASSERT_NE(again, nullptr);
    EXPECT_EQ(again->name, "stone");
    EXPECT_EQ(cache.load_count(), 2);
}

TEST(TextureCache, DifferentNamesAreDifferentTextures)
{
    TextureCache cache;
    const shared_ptr<Texture> a = cache.get("a");
    const shared_ptr<Texture> b = cache.get("b");
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    EXPECT_NE(a, b);
    EXPECT_EQ(cache.load_count(), 2);
}

// ---- B2. TextureCache::purge ----

TEST(TextureCache, PurgeRemovesOnlyExpired)
{
    TextureCache cache;
    const shared_ptr<Texture> kept = cache.get("kept");
    cache.get("gone1");
    cache.get("gone2");
    EXPECT_EQ(cache.entry_count(), 3u);

    EXPECT_EQ(cache.purge(), 2u);
    EXPECT_EQ(cache.entry_count(), 1u);
    EXPECT_EQ(cache.get("kept"), kept);
    EXPECT_EQ(cache.purge(), 0u);
}

// ---- B3·B4. Party, Member ----

TEST(Party, MemberSeesParty)
{
    const shared_ptr<Party> party = make_shared<Party>("raiders");
    const shared_ptr<Member> kim = make_shared<Member>("kim");
    const shared_ptr<Member> lee = make_shared<Member>("lee");
    party->add(kim);
    party->add(lee);

    EXPECT_EQ(party->size(), 2u);
    EXPECT_EQ(kim->party_name(), "raiders");
    EXPECT_EQ(lee->party_name(), "raiders");
    EXPECT_EQ(party.use_count(), 1);  // 멤버는 파티를 소유하지 않는다
}

TEST(Party, NoPartyOrReleasedParty)
{
    const shared_ptr<Member> solo = make_shared<Member>("solo");
    EXPECT_EQ(solo->party_name(), "");

    weak_ptr<Party> watcher;
    {
        const shared_ptr<Party> party = make_shared<Party>("temp");
        party->add(solo);
        watcher = party;
        EXPECT_EQ(solo->party_name(), "temp");
    }
    EXPECT_TRUE(watcher.expired());  // 순환 참조가 있으면 해제되지 않는다
    EXPECT_EQ(solo->party_name(), "");
}
