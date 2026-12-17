// [17] queue — 정답 테스트

#include <gtest/gtest.h>

#include "queue_usage.hpp"

static const Grid kMaze = {
    "....#",
    ".##.#",
    "...#.",
    "#....",
};

// ---- A1. shortest_path ----

TEST(ShortestPath, FindsMinimum)
{
    EXPECT_EQ(shortest_path(kMaze, {0, 0}, {0, 0}), 0);
    EXPECT_EQ(shortest_path(kMaze, {0, 0}, {0, 3}), 3);
    EXPECT_EQ(shortest_path(kMaze, {0, 0}, {2, 4}), 8);
    EXPECT_EQ(shortest_path(kMaze, {3, 1}, {1, 3}), 8);
}

TEST(ShortestPath, Unreachable)
{
    const Grid grid = {
        "..#..",
        "..#..",
    };
    EXPECT_EQ(shortest_path(grid, {0, 0}, {1, 4}), -1);
}

TEST(ShortestPath, LargeOpenGrid)
{
    const Grid grid(300, string(300, '.'));
    EXPECT_EQ(shortest_path(grid, {0, 0}, {299, 299}), 598);
}

// ---- A2. round_robin ----

TEST(RoundRobin, CompletionOrder)
{
    // 1:5, 2:2, 3:4, quantum 2
    // 1(3) 2(끝) 3(2) 1(1) 3(끝) 1(끝)
    EXPECT_EQ(round_robin({{1, 5}, {2, 2}, {3, 4}}, 2), (vector<int>{2, 3, 1}));
    EXPECT_EQ(round_robin({{7, 1}, {8, 1}}, 10), (vector<int>{7, 8}));
    EXPECT_TRUE(round_robin({}, 3).empty());
}

// ---- B1. RateLimiter ----

TEST(RateLimiter, SlidingWindow)
{
    RateLimiter limiter(3, 10);
    EXPECT_TRUE(limiter.allow(1));
    EXPECT_TRUE(limiter.allow(2));
    EXPECT_TRUE(limiter.allow(5));
    EXPECT_FALSE(limiter.allow(9));   // (−1, 9] 에 3개
    EXPECT_FALSE(limiter.allow(10));  // (0, 10] 에 1, 2, 5
    EXPECT_TRUE(limiter.allow(11));   // 1 이 빠짐
    EXPECT_TRUE(limiter.allow(12));   // 2 가 빠짐
    EXPECT_FALSE(limiter.allow(12));
    EXPECT_TRUE(limiter.allow(25));
}

TEST(RateLimiter, RejectedRequestsAreNotCounted)
{
    RateLimiter limiter(1, 5);
    EXPECT_TRUE(limiter.allow(0));
    EXPECT_FALSE(limiter.allow(1));
    EXPECT_FALSE(limiter.allow(4));
    EXPECT_TRUE(limiter.allow(5));  // 거절된 1, 4 는 기록되지 않았다
}

// ---- B2. distance_to_nearest ----

TEST(DistanceToNearest, MultiSource)
{
    const Grid grid = {
        "...",
        ".#.",
        "...",
    };
    const vector<vector<int>> expected = {
        {0, 1, 2},
        {1, -1, 1},
        {2, 1, 0},
    };
    EXPECT_EQ(distance_to_nearest(grid, {{0, 0}, {2, 2}}), expected);
}

TEST(DistanceToNearest, UnreachableCells)
{
    const Grid grid = {
        ".#.",
    };
    const vector<vector<int>> expected = {{0, -1, -1}};
    EXPECT_EQ(distance_to_nearest(grid, {{0, 0}}), expected);
}

TEST(DistanceToNearest, ManyTargetsSingleBfs)
{
    const Grid grid(200, string(200, '.'));
    vector<Cell> targets;
    for (int r = 0; r < 200; ++r)
    {
        targets.push_back({r, 0});
    }
    const vector<vector<int>> distances = distance_to_nearest(grid, targets);
    ASSERT_EQ(distances.size(), 200u);
    ASSERT_EQ(distances[0].size(), 200u);
    EXPECT_EQ(distances[123][0], 0);
    EXPECT_EQ(distances[5][199], 199);
}

// ---- C. MyQueue ----

TEST(MyQueue, FifoOrder)
{
    MyQueue<int> queue;
    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.capacity(), 0u);
    queue.push(1);
    queue.push(2);
    queue.push(3);
    ASSERT_EQ(queue.size(), 3u);
    EXPECT_EQ(queue.capacity(), 4u);
    EXPECT_EQ(queue.front(), 1);
    EXPECT_EQ(queue.back(), 3);
    queue.pop();
    EXPECT_EQ(queue.front(), 2);
    EXPECT_EQ(queue.size(), 2u);
}

TEST(MyQueue, WrapsAroundWithoutGrowing)
{
    MyQueue<int> queue;
    for (int i = 0; i < 4; ++i)
    {
        queue.push(i);
    }
    ASSERT_EQ(queue.capacity(), 4u);
    for (int round = 0; round < 100; ++round)
    {
        ASSERT_EQ(queue.front(), round);
        queue.pop();
        queue.push(round + 4);
    }
    EXPECT_EQ(queue.capacity(), 4u);
    EXPECT_EQ(queue.size(), 4u);
    EXPECT_EQ(queue.at(0), 100);
    EXPECT_EQ(queue.at(3), 103);
}

TEST(MyQueue, GrowsAfterWrapKeepingOrder)
{
    MyQueue<string> queue;
    for (int i = 0; i < 4; ++i)
    {
        queue.push(to_string(i));
    }
    ASSERT_EQ(queue.size(), 4u);
    queue.pop();
    queue.pop();
    queue.push("4");
    queue.push("5");  // _head 가 가운데인 채로 가득 참
    queue.push("6");  // 늘어나며 다시 놓는다
    EXPECT_EQ(queue.capacity(), 8u);
    ASSERT_EQ(queue.size(), 5u);
    vector<string> order;
    for (size_t i = 0; i < queue.size(); ++i)
    {
        order.push_back(queue.at(i));
    }
    EXPECT_EQ(order, (vector<string>{"2", "3", "4", "5", "6"}));
}

TEST(MyQueue, AtChecksRange)
{
    MyQueue<int> queue;
    EXPECT_THROW(queue.at(0), out_of_range);
    queue.push(5);
    EXPECT_EQ(queue.at(0), 5);
    EXPECT_THROW(queue.at(1), out_of_range);
}

TEST(MyQueue, MatchesStdQueue)
{
    MyQueue<int> mine;
    queue<int> expected;
    for (int i = 0; i < 5000; ++i)
    {
        if (i % 3 == 2 && expected.empty() == false)
        {
            ASSERT_EQ(mine.size(), expected.size());
            ASSERT_EQ(mine.front(), expected.front()) << i;
            mine.pop();
            expected.pop();
        }
        else
        {
            mine.push(i);
            expected.push(i);
        }
    }
    ASSERT_EQ(mine.size(), expected.size());
    ASSERT_EQ(mine.back(), expected.back());
}
