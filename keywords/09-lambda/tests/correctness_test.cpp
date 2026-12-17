// [09] lambda — 정답 테스트

#include <gtest/gtest.h>

#include "lambda_usage.hpp"

// ---- A1. count_greater ----

TEST(CountGreater, Basic)
{
    EXPECT_EQ(count_greater({1, 5, 3, 8, 5}, 4), 3);
    EXPECT_EQ(count_greater({1, 2}, 2), 0);
    EXPECT_EQ(count_greater({}, 0), 0);
    EXPECT_EQ(count_greater({-3, -1}, -2), 1);
}

// ---- A2. make_counter ----

TEST(MakeCounter, CountsFromStart)
{
    function<int()> counter = make_counter(10);
    ASSERT_TRUE(static_cast<bool>(counter));
    EXPECT_EQ(counter(), 10);
    EXPECT_EQ(counter(), 11);
    EXPECT_EQ(counter(), 12);
}

TEST(MakeCounter, IndependentCounters)
{
    function<int()> a = make_counter(0);
    function<int()> b = make_counter(100);
    ASSERT_TRUE(static_cast<bool>(a));
    ASSERT_TRUE(static_cast<bool>(b));
    EXPECT_EQ(a(), 0);
    EXPECT_EQ(a(), 1);
    EXPECT_EQ(b(), 100);
    EXPECT_EQ(a(), 2);
}

TEST(MakeCounter, CopyHasItsOwnState)
{
    function<int()> original = make_counter(1);
    ASSERT_TRUE(static_cast<bool>(original));
    original();                       // 1
    function<int()> copy = original;  // 상태(다음 값 2)까지 복사된다
    EXPECT_EQ(copy(), 2);
    EXPECT_EQ(copy(), 3);
    EXPECT_EQ(original(), 2);
}

// ---- A3. sort_by_level ----

TEST(SortByLevel, DescendingThenName)
{
    vector<Player> players = {{"kim", 3}, {"lee", 7}, {"ahn", 3}, {"park", 7}, {"cho", 1}};
    sort_by_level(players);

    vector<string> names;
    for (const Player& p : players)
    {
        names.push_back(p.name);
    }
    EXPECT_EQ(names, (vector<string>{"lee", "park", "ahn", "kim", "cho"}));
}

TEST(SortByLevel, Empty)
{
    vector<Player> players;
    sort_by_level(players);
    EXPECT_TRUE(players.empty());
}

// ---- A4. remove_short_names ----

TEST(RemoveShortNames, KeepsOrder)
{
    vector<string> names = {"al", "bob", "c", "dave", "ed"};
    remove_short_names(names, 3);
    EXPECT_EQ(names, (vector<string>{"bob", "dave"}));
}

TEST(RemoveShortNames, NothingOrEverything)
{
    vector<string> names = {"abc", "de"};
    remove_short_names(names, 0);
    EXPECT_EQ(names.size(), 2u);
    remove_short_names(names, 10);
    EXPECT_TRUE(names.empty());
}

// ---- B1·B2. Room ----

TEST(Room, ScheduledMessagesRunInTimeOrder)
{
    TaskScheduler scheduler;
    const shared_ptr<Room> room = make_shared<Room>("lobby");
    room->schedule_message(scheduler, 20, "second");
    room->schedule_message(scheduler, 10, "first");
    room->schedule_message(scheduler, 30, "third");
    EXPECT_EQ(scheduler.pending(), 3u);

    EXPECT_EQ(scheduler.run_until(20), 2);
    EXPECT_EQ(room->log(), (vector<string>{"first", "second"}));
    EXPECT_EQ(scheduler.run_until(100), 1);
    EXPECT_EQ(room->log(), (vector<string>{"first", "second", "third"}));
}

TEST(Room, MessageIsCapturedNotReferenced)
{
    TaskScheduler scheduler;
    const shared_ptr<Room> room = make_shared<Room>("lobby");
    {
        string message = "hello";
        room->schedule_message(scheduler, 1, message);
        message = "changed";
    }
    scheduler.run_until(1);
    EXPECT_EQ(room->log(), vector<string>{"hello"});
}

TEST(Room, ScheduleClose)
{
    TaskScheduler scheduler;
    const shared_ptr<Room> room = make_shared<Room>("lobby");
    room->schedule_close(scheduler, 5);
    scheduler.run_until(4);
    EXPECT_FALSE(room->closed());
    scheduler.run_until(5);
    EXPECT_TRUE(room->closed());
}

TEST(Room, TasksDoNotKeepRoomAlive)
{
    TaskScheduler scheduler;
    weak_ptr<Room> watcher;
    {
        const shared_ptr<Room> room = make_shared<Room>("temp");
        room->schedule_message(scheduler, 1, "late");
        room->schedule_close(scheduler, 2);
        watcher = room;
    }
    EXPECT_TRUE(watcher.expired());          // shared_ptr 을 캡처하면 여기서 살아 있다
    EXPECT_EQ(scheduler.pending(), 2u);      // 작업은 등록되어 있어야 한다
    EXPECT_EQ(scheduler.run_until(10), 2);   // this 를 캡처하면 해제된 메모리를 쓴다 (ASan)
}
