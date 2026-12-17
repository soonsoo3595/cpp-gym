// [15] priority-queue — 정답 테스트

#include <gtest/gtest.h>

#include "priority_queue_usage.hpp"

// 비교 횟수를 세는 비교 함수
struct CountingLess
{
    int* count;

    bool operator()(int a, int b) const
    {
        ++*count;
        return a < b;
    }
};

template <typename Queue>
static vector<int> drain(Queue& queue)
{
    vector<int> out;
    while (queue.empty() == false)
    {
        out.push_back(queue.top());
        queue.pop();
    }
    return out;
}

// ---- A1. top_k ----

TEST(TopK, LargestDescending)
{
    EXPECT_EQ(top_k({5, 1, 9, 3, 9, 7}, 3), (vector<int>{9, 9, 7}));
    EXPECT_EQ(top_k({2, 1}, 5), (vector<int>{2, 1}));
    EXPECT_TRUE(top_k({1, 2, 3}, 0).empty());
    EXPECT_TRUE(top_k({}, 3).empty());
}

TEST(TopK, MatchesSortOnLargeInput)
{
    vector<int> values;
    for (int i = 0; i < 5000; ++i)
    {
        values.push_back((i * 7919) % 10007);
    }
    vector<int> expected = values;
    sort(expected.begin(), expected.end(), greater<int>());
    expected.resize(10);
    EXPECT_EQ(top_k(values, 10), expected);
}

// ---- A2. order_by_deadline ----

TEST(OrderByDeadline, EarliestFirstThenId)
{
    const vector<Job> jobs = {{4, 30}, {2, 10}, {9, 20}, {1, 10}, {5, 20}};
    EXPECT_EQ(order_by_deadline(jobs), (vector<int>{1, 2, 5, 9, 4}));
    EXPECT_TRUE(order_by_deadline({}).empty());
}

// ---- A3. merge_sorted_lists ----

TEST(MergeSortedLists, Merges)
{
    EXPECT_EQ(merge_sorted_lists({{1, 4, 7}, {2, 5}, {}, {0, 3, 6, 9}}), (vector<int>{0, 1, 2, 3, 4, 5, 6, 7, 9}));
    EXPECT_EQ(merge_sorted_lists({{1, 1}, {1}}), (vector<int>{1, 1, 1}));
    EXPECT_TRUE(merge_sorted_lists({}).empty());
    EXPECT_TRUE(merge_sorted_lists({{}, {}}).empty());
}

// ---- B. TimerQueue ----

TEST(TimerQueue, PopsInTimeThenInsertionOrder)
{
    TimerQueue timers;
    timers.add(30, 1);
    timers.add(10, 2);
    timers.add(20, 3);
    timers.add(10, 4);
    EXPECT_EQ(timers.pending(), 4u);

    EXPECT_EQ(timers.pop_expired(5), vector<int>{});
    EXPECT_EQ(timers.pop_expired(20), (vector<int>{2, 4, 3}));
    EXPECT_EQ(timers.pending(), 1u);
    EXPECT_EQ(timers.pop_expired(100), vector<int>{1});
    EXPECT_EQ(timers.pending(), 0u);
}

TEST(TimerQueue, CancelSkipsTimer)
{
    TimerQueue timers;
    timers.add(10, 1);
    timers.add(10, 2);
    timers.add(20, 3);
    EXPECT_TRUE(timers.cancel(2));
    EXPECT_FALSE(timers.cancel(2));
    EXPECT_FALSE(timers.cancel(99));
    EXPECT_EQ(timers.pending(), 2u);

    EXPECT_EQ(timers.pop_expired(30), (vector<int>{1, 3}));
    EXPECT_FALSE(timers.cancel(1));  // 이미 울림
}

TEST(TimerQueue, ReuseIdAfterCancel)
{
    TimerQueue timers;
    timers.add(10, 7);
    EXPECT_TRUE(timers.cancel(7));
    timers.add(20, 7);  // 같은 id 로 다시 등록
    EXPECT_EQ(timers.pending(), 1u);
    EXPECT_EQ(timers.pop_expired(15), vector<int>{});  // 취소된 옛 타이머는 울리지 않는다
    EXPECT_EQ(timers.pop_expired(20), vector<int>{7});
}

// ---- C. MyPriorityQueue ----

TEST(MyPriorityQueue, PushPopMaxHeap)
{
    MyPriorityQueue<int> queue;
    for (int v : {5, 1, 9, 3, 7, 9, 0})
    {
        queue.push(v);
    }
    ASSERT_EQ(queue.size(), 7u);
    EXPECT_EQ(queue.top(), 9);
    EXPECT_EQ(drain(queue), (vector<int>{9, 9, 7, 5, 3, 1, 0}));
}

TEST(MyPriorityQueue, CustomCompareMinHeap)
{
    MyPriorityQueue<string, greater<string>> queue;
    queue.push("pear");
    queue.push("apple");
    queue.push("fig");
    ASSERT_EQ(queue.size(), 3u);
    EXPECT_EQ(queue.top(), "apple");
    queue.pop();
    EXPECT_EQ(queue.top(), "fig");
}

TEST(MyPriorityQueue, MatchesStdPriorityQueue)
{
    MyPriorityQueue<int> mine;
    priority_queue<int> expected;
    unsigned int seed = 12345;
    for (int i = 0; i < 2000; ++i)
    {
        seed = seed * 1103515245u + 12345u;
        const int v = static_cast<int>((seed >> 16) % 1000);
        if (v % 3 == 0 && expected.empty() == false)
        {
            ASSERT_EQ(mine.size(), expected.size());
            ASSERT_EQ(mine.top(), expected.top()) << i;
            mine.pop();
            expected.pop();
        }
        else
        {
            mine.push(v);
            expected.push(v);
        }
    }
    ASSERT_EQ(mine.size(), expected.size());
}

TEST(MyPriorityQueue, HeapifyFromVector)
{
    MyPriorityQueue<int> queue(vector<int>{3, 8, 1, 8, 2, 5});
    ASSERT_EQ(queue.size(), 6u);
    EXPECT_EQ(drain(queue), (vector<int>{8, 8, 5, 3, 2, 1}));

    MyPriorityQueue<int> empty{vector<int>{}};
    EXPECT_TRUE(empty.empty());
}

TEST(MyPriorityQueue, HeapifyIsLinear)
{
    constexpr int kN = 4096;
    vector<int> ascending(kN);
    iota(ascending.begin(), ascending.end(), 0);  // push 를 N 번 하면 매번 루트까지 올라간다 (N log N 비교)

    int comparisons = 0;
    MyPriorityQueue<int, CountingLess> queue(ascending, CountingLess{&comparisons});
    ASSERT_EQ(queue.size(), static_cast<size_t>(kN));
    EXPECT_LE(comparisons, 2 * kN);
    EXPECT_EQ(queue.top(), kN - 1);
}
