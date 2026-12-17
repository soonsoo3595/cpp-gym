// [02] explicit — 정답 테스트

#include <gtest/gtest.h>

#include "explicit_usage.hpp"

// ---- A1. PlayerLevel ----

TEST(PlayerLevel, NoImplicitConversionFromInt)
{
    EXPECT_FALSE((is_convertible<int, PlayerLevel>::value));
    EXPECT_TRUE((is_constructible<PlayerLevel, int>::value));
    EXPECT_EQ(PlayerLevel(5).value(), 5);
}

// ---- A2. PlayerName ----

TEST(PlayerName, ImplicitFromStringLiteralAndString)
{
    EXPECT_TRUE((is_convertible<const char*, PlayerName>::value));
    EXPECT_TRUE((is_convertible<string, PlayerName>::value));
    EXPECT_EQ(greet("Kim"), "Hello, Kim");
    EXPECT_EQ(greet(string("Lee")), "Hello, Lee");
}

// ---- A3. Packet::operator bool ----

TEST(Packet, ContextualBoolOnly)
{
    EXPECT_TRUE((is_constructible<bool, Packet>::value));
    EXPECT_FALSE((is_convertible<Packet, bool>::value));
    EXPECT_FALSE((is_convertible<Packet, int>::value));
}

TEST(Packet, ValidWhenNotEmpty)
{
    const Packet empty;
    const Packet one(vector<unsigned char>{0x01});

    EXPECT_FALSE(static_cast<bool>(empty));
    EXPECT_TRUE(static_cast<bool>(one));
    EXPECT_TRUE(!empty);
    EXPECT_FALSE(!one);

    int handled = 0;
    if (one)
    {
        ++handled;
    }
    if (empty)
    {
        ++handled;
    }
    EXPECT_EQ(handled, 1);
}

// ---- B1. UserId, SessionId ----

TEST(StrongId, NoImplicitConversions)
{
    EXPECT_FALSE((is_convertible<long long, UserId>::value));
    EXPECT_FALSE((is_convertible<int, UserId>::value));
    EXPECT_FALSE((is_convertible<long long, SessionId>::value));
    EXPECT_FALSE((is_convertible<int, SessionId>::value));
    EXPECT_FALSE((is_convertible<UserId, SessionId>::value));
    EXPECT_FALSE((is_convertible<SessionId, UserId>::value));
    EXPECT_EQ(UserId(3).value(), 3);
    EXPECT_EQ(SessionId(7).value(), 7);
}

// ---- B2. SessionHandle::operator bool ----

TEST(SessionHandle, ContextualBoolOnly)
{
    EXPECT_TRUE((is_constructible<bool, SessionHandle>::value));
    EXPECT_FALSE((is_convertible<SessionHandle, bool>::value));
    EXPECT_FALSE((is_convertible<SessionHandle, int>::value));
}

TEST(SessionHandle, ValidWhenUserNotZero)
{
    EXPECT_FALSE(static_cast<bool>(SessionHandle()));
    EXPECT_FALSE(static_cast<bool>(SessionHandle(UserId(0), SessionId(5))));
    EXPECT_TRUE(static_cast<bool>(SessionHandle(UserId(9), SessionId(0))));
}

TEST(SessionTable, FindReturnsUsableHandle)
{
    SessionTable table;
    table.bind(UserId(1), SessionId(100));
    table.bind(UserId(2), SessionId(200));

    const SessionHandle found = table.find(UserId(2));
    ASSERT_TRUE(static_cast<bool>(found));
    EXPECT_EQ(found.session().value(), 200);

    if (const SessionHandle missing = table.find(UserId(3)))
    {
        ADD_FAILURE() << "없는 유저인데 핸들이 유효하다";
    }
}
