// [01] function-bind — 정답 테스트

#include <gtest/gtest.h>

#include "function_usage.hpp"

static int plus_one(int x)
{
    return x + 1;
}

// ---- A1. call_or ----

TEST(CallOr, CallsFunctionPointerLambdaAndFunctionObject)
{
    EXPECT_EQ(call_or(plus_one, 5, -1), 6);
    EXPECT_EQ(call_or([](int x) { return x * 3; }, 2, -1), 6);
    EXPECT_EQ(call_or(negate<int>(), 4, -1), -4);
}

TEST(CallOr, EmptyReturnsFallback)
{
    EXPECT_EQ(call_or(function<int(int)>(), 1, 42), 42);
    EXPECT_EQ(call_or(nullptr, 1, -7), -7);
}

// ---- A2. make_multiplier ----

TEST(MakeMultiplier, FixesFactor)
{
    const function<int(int)> triple = make_multiplier(3);
    ASSERT_TRUE(triple);
    EXPECT_EQ(triple(4), 12);
    EXPECT_EQ(triple(-2), -6);
    EXPECT_EQ(triple(0), 0);
}

TEST(MakeMultiplier, ResultsAreIndependent)
{
    const function<int(int)> twice = make_multiplier(2);
    const function<int(int)> zero = make_multiplier(0);
    EXPECT_EQ(twice(5), 10);
    EXPECT_EQ(zero(5), 0);
}

// ---- A3. make_reversed_minus ----

TEST(MakeReversedMinus, SwapsArguments)
{
    const function<int(int, int)> f = make_reversed_minus();
    ASSERT_TRUE(f);
    EXPECT_EQ(f(10, 3), -7);  // 3 - 10
    EXPECT_EQ(f(3, 10), 7);
    EXPECT_EQ(f(5, 5), 0);
}

// ---- A4. make_accumulator ----

TEST(MakeAccumulator, ChangesOriginal)
{
    int total = 0;
    const function<void(int)> add = make_accumulator(total);
    ASSERT_TRUE(add);
    add(5);
    add(10);
    EXPECT_EQ(total, 15);
}

TEST(MakeAccumulator, SeesLaterChangesToOriginal)
{
    int total = 100;
    const function<void(int)> add = make_accumulator(total);
    total = 0;
    add(1);
    EXPECT_EQ(total, 1);
}

TEST(MakeAccumulator, CopiesShareTheSameVariable)
{
    int total = 0;
    const function<void(int)> add = make_accumulator(total);
    const function<void(int)> copy = add;  // NOLINT(performance-unnecessary-copy-initialization)
    add(1);
    copy(2);
    EXPECT_EQ(total, 3);
}

// ---- B1·B2. PacketDispatcher ----

TEST(PacketDispatcher, DispatchCallsHandlerWithPayload)
{
    PacketDispatcher dispatcher;
    string received;
    dispatcher.set_handler(7, [&received](const string& payload) { received = payload; });

    EXPECT_EQ(dispatcher.handler_count(), 1u);
    EXPECT_TRUE(dispatcher.dispatch(7, "hello"));
    EXPECT_EQ(received, "hello");
}

TEST(PacketDispatcher, UnknownIdReturnsFalse)
{
    PacketDispatcher dispatcher;
    EXPECT_FALSE(dispatcher.dispatch(1, "x"));

    int calls = 0;
    dispatcher.set_handler(1, [&calls](const string&) { ++calls; });
    EXPECT_FALSE(dispatcher.dispatch(2, "x"));
    EXPECT_EQ(calls, 0);
}

TEST(PacketDispatcher, SetHandlerReplacesExisting)
{
    PacketDispatcher dispatcher;
    string which;
    dispatcher.set_handler(1, [&which](const string&) { which = "old"; });
    dispatcher.set_handler(1, [&which](const string&) { which = "new"; });

    EXPECT_EQ(dispatcher.handler_count(), 1u);
    EXPECT_TRUE(dispatcher.dispatch(1, ""));
    EXPECT_EQ(which, "new");
}

TEST(PacketDispatcher, EmptyHandlerThrowsAndKeepsTable)
{
    PacketDispatcher dispatcher;
    string which;
    dispatcher.set_handler(1, [&which](const string&) { which = "kept"; });

    EXPECT_THROW(dispatcher.set_handler(1, PacketHandler()), invalid_argument);
    EXPECT_THROW(dispatcher.set_handler(2, nullptr), invalid_argument);

    EXPECT_EQ(dispatcher.handler_count(), 1u);
    EXPECT_TRUE(dispatcher.dispatch(1, ""));
    EXPECT_EQ(which, "kept");
    EXPECT_FALSE(dispatcher.dispatch(2, ""));
}

TEST(PacketDispatcher, HandlerExceptionPropagates)
{
    PacketDispatcher dispatcher;
    dispatcher.set_handler(1, [](const string&) { throw runtime_error("boom"); });
    EXPECT_THROW(dispatcher.dispatch(1, ""), runtime_error);
}

// ---- B3. ChatRoom::register_to ----

TEST(ChatRoom, RegistersBothChannels)
{
    PacketDispatcher dispatcher;
    ChatRoom room;
    room.register_to(dispatcher);

    EXPECT_EQ(dispatcher.handler_count(), 2u);
    EXPECT_TRUE(dispatcher.dispatch(kPacketChatGeneral, "hi"));
    EXPECT_TRUE(dispatcher.dispatch(kPacketChatGuild, "gg"));
    EXPECT_TRUE(dispatcher.dispatch(kPacketChatGeneral, "bye"));

    const vector<string> expected = {"0:hi", "1:gg", "0:bye"};
    EXPECT_EQ(room.log(), expected);  // 복사본에 쌓이면 비어 있다
}

TEST(ChatRoom, TwoRoomsKeepSeparateLogs)
{
    PacketDispatcher first;
    PacketDispatcher second;
    ChatRoom a;
    ChatRoom b;
    a.register_to(first);
    b.register_to(second);

    first.dispatch(kPacketChatGeneral, "to-a");
    second.dispatch(kPacketChatGuild, "to-b");

    EXPECT_EQ(a.log(), vector<string>{"0:to-a"});
    EXPECT_EQ(b.log(), vector<string>{"1:to-b"});
}

TEST(ChatRoom, LaterRoomReplacesEarlierHandlers)
{
    PacketDispatcher dispatcher;
    ChatRoom a;
    ChatRoom b;
    a.register_to(dispatcher);
    b.register_to(dispatcher);

    dispatcher.dispatch(kPacketChatGeneral, "x");

    EXPECT_TRUE(a.log().empty());
    EXPECT_EQ(b.log(), vector<string>{"0:x"});
}
