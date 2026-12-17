// [10] enum-class — 정답 테스트

#include <gtest/gtest.h>

#include "enum_class_usage.hpp"

static uint32_t bits(Permission p)
{
    return static_cast<uint32_t>(p);
}

// ---- 열거형 성질 (표준 동작 확인) ----

TEST(EnumClass, ScopedAndSized)
{
    EXPECT_FALSE((is_convertible<ItemGrade, int>::value));
    EXPECT_EQ(sizeof(ItemGrade), 1u);
    EXPECT_TRUE((is_same<underlying_type<Permission>::type, uint32_t>::value));
}

// ---- A1. grade_name ----

TEST(GradeName, AllGrades)
{
    EXPECT_STREQ(grade_name(ItemGrade::Common), "Common");
    EXPECT_STREQ(grade_name(ItemGrade::Rare), "Rare");
    EXPECT_STREQ(grade_name(ItemGrade::Epic), "Epic");
    EXPECT_STREQ(grade_name(ItemGrade::Legendary), "Legendary");
}

// ---- A2. parse_grade ----

TEST(ParseGrade, RoundTrip)
{
    for (ItemGrade g : {ItemGrade::Common, ItemGrade::Rare, ItemGrade::Epic, ItemGrade::Legendary})
    {
        ItemGrade out = ItemGrade::Common;
        EXPECT_TRUE(parse_grade(grade_name(g), out)) << static_cast<int>(g);
        EXPECT_EQ(out, g);
    }
}

TEST(ParseGrade, UnknownKeepsOut)
{
    ItemGrade out = ItemGrade::Epic;
    EXPECT_FALSE(parse_grade("epic", out));
    EXPECT_FALSE(parse_grade("", out));
    EXPECT_FALSE(parse_grade("Mythic", out));
    EXPECT_EQ(out, ItemGrade::Epic);
}

// ---- A3. next_grade ----

TEST(NextGrade, StepsUpAndStops)
{
    EXPECT_EQ(next_grade(ItemGrade::Common), ItemGrade::Rare);
    EXPECT_EQ(next_grade(ItemGrade::Rare), ItemGrade::Epic);
    EXPECT_EQ(next_grade(ItemGrade::Epic), ItemGrade::Legendary);
    EXPECT_EQ(next_grade(ItemGrade::Legendary), ItemGrade::Legendary);
}

// ---- B1. 비트 연산자 ----

TEST(Permission, OrAndAnd)
{
    const Permission set = Permission::Chat | Permission::Kick;
    EXPECT_EQ(bits(set), 0b01001u);
    EXPECT_EQ(bits(set & Permission::Kick), bits(Permission::Kick));
    EXPECT_EQ(bits(set & Permission::Trade), 0u);
}

TEST(Permission, NotStaysInsideDefinedFlags)
{
    EXPECT_EQ(bits(~Permission::None), 0b11111u);
    EXPECT_EQ(bits(~Permission::Chat), 0b11110u);
    EXPECT_EQ(bits(~(Permission::Chat | Permission::Disband)), 0b01110u);
}

TEST(Permission, CompoundAssignment)
{
    Permission set = Permission::None;
    set |= Permission::Trade;
    set |= Permission::Invite;
    EXPECT_EQ(bits(set), 0b00110u);

    Permission& same = (set &= ~Permission::Trade);
    EXPECT_EQ(&same, &set);
    EXPECT_EQ(bits(set), 0b00100u);
}

// ---- B2. has_all ----

TEST(Permission, HasAll)
{
    const Permission set = Permission::Chat | Permission::Trade | Permission::Kick;
    EXPECT_TRUE(has_all(set, Permission::Chat));
    EXPECT_TRUE(has_all(set, Permission::Chat | Permission::Kick));
    EXPECT_FALSE(has_all(set, Permission::Chat | Permission::Disband));
    EXPECT_FALSE(has_all(Permission::None, Permission::Chat));
    EXPECT_TRUE(has_all(set, Permission::None));
}

// ---- B3. role_permissions ----

TEST(RolePermissions, EachRole)
{
    EXPECT_EQ(bits(role_permissions(GuildRole::Member)), bits(Permission::Chat));
    EXPECT_EQ(bits(role_permissions(GuildRole::Officer)), 0b01111u);
    EXPECT_EQ(bits(role_permissions(GuildRole::Leader)), 0b11111u);
    EXPECT_FALSE(has_all(role_permissions(GuildRole::Officer), Permission::Disband));
    EXPECT_TRUE(has_all(role_permissions(GuildRole::Leader), Permission::Disband | Permission::Kick));
}
