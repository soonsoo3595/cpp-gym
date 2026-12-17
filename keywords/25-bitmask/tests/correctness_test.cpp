// [25] bitmask — 정답 테스트

#include <gtest/gtest.h>

#include "bitmask_usage.hpp"

// ---- A1. 비트 하나 다루기 ----

TEST(SingleBit, SetClearToggle)
{
    EXPECT_TRUE(has_bit(0b1010, 1));
    EXPECT_FALSE(has_bit(0b1010, 2));
    EXPECT_EQ(set_bit(0b1000, 0), 0b1001u);
    EXPECT_EQ(set_bit(0b1000, 3), 0b1000u);
    EXPECT_EQ(clear_bit(0b1111, 2), 0b1011u);
    EXPECT_EQ(toggle_bit(0b0101, 0), 0b0100u);
    EXPECT_EQ(toggle_bit(0b0101, 1), 0b0111u);
}

TEST(SingleBit, HighBits)
{
    // 1 << 40 은 int 로 계산되어 정의되지 않은 동작이다. 64 비트 1 을 밀어야 한다
    EXPECT_EQ(set_bit(0, 40), 1ULL << 40);
    EXPECT_EQ(set_bit(0, 63), 1ULL << 63);
    EXPECT_TRUE(has_bit(1ULL << 63, 63));
    EXPECT_EQ(clear_bit(~0ULL, 63), ~0ULL >> 1);
    EXPECT_EQ(toggle_bit(0, 50), 1ULL << 50);
}

// ---- A2. count_bits ----

TEST(CountBits, Bitset)
{
    EXPECT_EQ(count_bits(0), 0u);
    EXPECT_EQ(count_bits(0b1011), 3u);
    EXPECT_EQ(count_bits(~0ULL), 64u);
}

// ---- A3. lowest_bit ----

TEST(LowestBit, IsolatesLowest)
{
    EXPECT_EQ(lowest_bit(0b101000), 0b1000u);
    EXPECT_EQ(lowest_bit(1), 1u);
    EXPECT_EQ(lowest_bit(0), 0u);
    EXPECT_EQ(lowest_bit(1ULL << 63), 1ULL << 63);
}

// ---- A4. to_binary ----

TEST(ToBinary, Width)
{
    EXPECT_EQ(to_binary(5, 4), "0101");
    EXPECT_EQ(to_binary(5, 1), "1");
    EXPECT_EQ(to_binary(0xFFFFFFFFu, 32), string(32, '1'));
    EXPECT_EQ(to_binary(6, 8), "00000110");
}

// ---- B1~B3. SlotAllocator ----

TEST(SlotAllocator, AcquiresLowestFree)
{
    SlotAllocator slots;
    EXPECT_EQ(slots.acquire(), 0);
    EXPECT_EQ(slots.acquire(), 1);
    EXPECT_EQ(slots.acquire(), 2);
    EXPECT_TRUE(slots.release(1));
    EXPECT_FALSE(slots.release(1));
    EXPECT_FALSE(slots.release(64));
    EXPECT_EQ(slots.acquire(), 1);
    EXPECT_EQ(slots.acquire(), 3);
    EXPECT_EQ(slots.used_count(), 4u);
}

TEST(SlotAllocator, FullAndHighSlots)
{
    SlotAllocator slots;
    for (int i = 0; i < 64; ++i)
    {
        ASSERT_EQ(slots.acquire(), i);
    }
    EXPECT_EQ(slots.acquire(), -1);
    EXPECT_EQ(slots.used_count(), 64u);

    EXPECT_TRUE(slots.release(63));
    EXPECT_TRUE(slots.release(40));
    EXPECT_FALSE(slots.is_used(40));
    EXPECT_EQ(slots.acquire(), 40);
    EXPECT_EQ(slots.acquire(), 63);
    EXPECT_EQ(slots.acquire(), -1);
}

// ---- B4. min_party_size ----

TEST(MinPartySize, CoversRoles)
{
    const vector<uint32_t> candidates = {
        kDealer,
        kTank | kDealer,
        kHealer,
        kHealer | kSupport,
        kDealer,
    };
    EXPECT_EQ(min_party_size(candidates, kTank | kHealer), 2);
    EXPECT_EQ(min_party_size(candidates, kTank | kHealer | kSupport | kDealer), 2);
    EXPECT_EQ(min_party_size(candidates, kDealer), 1);
    EXPECT_EQ(min_party_size(candidates, 0), 0);
    EXPECT_EQ(min_party_size({kDealer, kHealer}, kTank), -1);
    EXPECT_EQ(min_party_size({}, kTank), -1);
}

TEST(MinPartySize, SixteenCandidates)
{
    vector<uint32_t> candidates(16, kDealer);
    candidates[15] = kTank;
    candidates[7] = kHealer;
    candidates[3] = kSupport;
    EXPECT_EQ(min_party_size(candidates, kTank | kHealer | kSupport | kDealer), 4);
}
