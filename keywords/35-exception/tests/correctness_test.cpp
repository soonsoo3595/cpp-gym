// [35] exception — 정답 테스트

#include <gtest/gtest.h>

#include "exception_usage.hpp"

static vector<string> names_of(const Inventory& inventory)
{
    vector<string> names;
    for (const Item& item : inventory.items())
    {
        names.push_back(item.name);
    }
    return names;
}

// ---- A1. parse_positive ----

TEST(ParsePositive, ValuesAndErrors)
{
    EXPECT_EQ(parse_positive("42"), 42);
    EXPECT_EQ(parse_positive("1"), 1);
    EXPECT_THROW(parse_positive("abc"), invalid_argument);
    EXPECT_THROW(parse_positive("12x"), invalid_argument);
    EXPECT_THROW(parse_positive(""), invalid_argument);
    EXPECT_THROW(parse_positive("0"), out_of_range);
    EXPECT_THROW(parse_positive("-5"), out_of_range);
    EXPECT_THROW(parse_positive("99999999999"), out_of_range);
}

TEST(ParsePositive, MessageHasText)
{
    try
    {
        parse_positive("12x");
        FAIL();
    }
    catch (const invalid_argument& e)
    {
        EXPECT_NE(string(e.what()).find("12x"), string::npos) << e.what();
    }
}

// ---- A2. ConfigError ----

TEST(ConfigError, MessageAndLine)
{
    const ConfigError error(7, "missing '='");
    EXPECT_STREQ(error.what(), "line 7: missing '='");
    EXPECT_EQ(error.line(), 7);
    const runtime_error& base = error;  // runtime_error 로 받아도 같은 메시지
    EXPECT_STREQ(base.what(), "line 7: missing '='");
}

// ---- A3. classify ----

TEST(Classify, CatchOrder)
{
    EXPECT_EQ(classify([]() {}), "ok");
    EXPECT_EQ(classify([]() { throw ConfigError(3, "bad"); }), "config:3");
    EXPECT_EQ(classify([]() { throw invalid_argument("x"); }), "invalid:x");
    EXPECT_EQ(classify([]() { throw out_of_range("range"); }), "error:range");
    EXPECT_EQ(classify([]() { throw runtime_error("rt"); }), "error:rt");
    EXPECT_EQ(classify([]() { throw 42; }), "unknown");
}

// ---- A4. Packet noexcept move ----

TEST(Packet, NoexceptMoveAvoidsCopies)
{
    EXPECT_TRUE(is_nothrow_move_constructible<Packet>::value);
    Packet::copies() = 0;
    vector<Packet> queue;
    for (int i = 0; i < 100; ++i)
    {
        queue.emplace_back(64);
    }
    EXPECT_EQ(Packet::copies(), 0) << "vector 가 늘어날 때 복사했다";
}

// ---- B1. add_all ----

TEST(InventoryAddAll, StrongGuarantee)
{
    Inventory bag(10);
    bag.add({"sword", 4});
    EXPECT_THROW(bag.add_all({{"shield", 3}, {"potion", 1}, {"anvil", 5}}), InventoryFull);
    EXPECT_EQ(names_of(bag), (vector<string>{"sword"}));
    EXPECT_EQ(bag.weight(), 4);

    bag.add_all({{"shield", 3}, {"potion", 1}});
    EXPECT_EQ(names_of(bag), (vector<string>{"sword", "shield", "potion"}));
    EXPECT_EQ(bag.weight(), 8);
    bag.add_all({});
    EXPECT_EQ(bag.weight(), 8);
}

// ---- B2. ScopeGuard ----

TEST(ScopeGuard, RunsOnExitUnlessDismissed)
{
    int calls = 0;
    {
        ScopeGuard guard([&calls]() { ++calls; });
    }
    EXPECT_EQ(calls, 1);
    {
        ScopeGuard guard([&calls]() { ++calls; });
        guard.dismiss();
    }
    EXPECT_EQ(calls, 1);
}

TEST(ScopeGuard, RunsDuringException)
{
    int calls = 0;
    try
    {
        ScopeGuard guard([&calls]() { ++calls; });
        throw runtime_error("fail");
    }
    catch (const runtime_error&)
    {
    }
    EXPECT_EQ(calls, 1);
}

TEST(ScopeGuard, SwallowsActionException)
{
    EXPECT_NO_THROW({ ScopeGuard guard([]() { throw runtime_error("in destructor"); }); });
}

// ---- B3. trade ----

TEST(Trade, MovesItem)
{
    Inventory a(10);
    Inventory b(10);
    a.add({"gem", 2});
    a.add({"ore", 5});
    trade(a, b, "ore");
    EXPECT_EQ(names_of(a), (vector<string>{"gem"}));
    EXPECT_EQ(names_of(b), (vector<string>{"ore"}));
}

TEST(Trade, RollsBackWhenReceiverFull)
{
    Inventory a(10);
    Inventory b(3);
    a.add({"gem", 2});
    a.add({"ore", 5});
    EXPECT_THROW(trade(a, b, "ore"), InventoryFull);
    EXPECT_EQ(a.weight(), 7);
    EXPECT_EQ(a.items().size(), 2u);
    EXPECT_TRUE(b.items().empty());
}

TEST(Trade, MissingItem)
{
    Inventory a(10);
    Inventory b(10);
    a.add({"gem", 2});
    EXPECT_THROW(trade(a, b, "sword"), invalid_argument);
    EXPECT_EQ(names_of(a), (vector<string>{"gem"}));
    EXPECT_TRUE(b.items().empty());
}
