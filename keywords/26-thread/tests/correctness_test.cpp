// [26] thread — 정답 테스트

#include <gtest/gtest.h>

#include "thread_usage.hpp"

// 빈 future 를 get 하면 future_error 가 나므로, 유효한지 먼저 확인한다
template <typename T>
static bool ready_within(future<T>& f, chrono::milliseconds timeout)
{
    return f.valid() && f.wait_for(timeout) == future_status::ready;
}

// ---- A1. parallel_sum ----

TEST(ParallelSum, MatchesSerialSum)
{
    vector<int> values(100000);
    iota(values.begin(), values.end(), -50000);
    const long long expected = accumulate(values.begin(), values.end(), 0LL);
    for (int threads : {1, 2, 3, 8})
    {
        EXPECT_EQ(parallel_sum(values, threads), expected) << threads;
    }
    EXPECT_EQ(parallel_sum({5, 6}, 8), 11);
    EXPECT_EQ(parallel_sum({}, 4), 0);
    EXPECT_EQ(parallel_sum({2000000000, 2000000000}, 2), 4000000000LL);
}

// ---- A2. gather_ids ----

TEST(GatherIds, NoLostPushes)
{
    for (int round = 0; round < 5; ++round)
    {
        const vector<int> ids = gather_ids(8, 5000);
        ASSERT_EQ(ids.size(), 40000u);
        vector<int> expected(40000);
        iota(expected.begin(), expected.end(), 0);
        ASSERT_EQ(ids, expected);
    }
}

// ---- A3. checksum_async ----

TEST(ChecksumAsync, RunsOnAnotherThread)
{
    future<long long> result;
    {
        vector<uint8_t> data(1000, 200);
        result = checksum_async(move(data));
    }  // data 는 이미 사라졌다
    ASSERT_TRUE(ready_within(result, chrono::seconds(10)));
    EXPECT_EQ(result.get(), 200000);
}

// ---- A4. load_level_async ----

TEST(LoadLevelAsync, ExceptionThroughFuture)
{
    future<size_t> ok = load_level_async("dungeon_03");
    ASSERT_TRUE(ready_within(ok, chrono::seconds(10)));
    EXPECT_EQ(ok.get(), 10u);

    future<size_t> bad = load_level_async("");
    ASSERT_TRUE(ready_within(bad, chrono::seconds(10)));
    EXPECT_THROW(bad.get(), invalid_argument);
}

// ---- B1~B3. TaskQueue ----

TEST(TaskQueue, FifoAndClose)
{
    TaskQueue queue;
    vector<int> log;
    EXPECT_TRUE(queue.push([&log]() { log.push_back(1); }));
    EXPECT_TRUE(queue.push([&log]() { log.push_back(2); }));
    queue.close();
    EXPECT_FALSE(queue.push([&log]() { log.push_back(3); }));

    Task task;
    ASSERT_TRUE(queue.pop(task));  // 닫혀도 남은 작업은 꺼낸다
    task();
    ASSERT_TRUE(queue.pop(task));
    task();
    EXPECT_FALSE(queue.pop(task));
    EXPECT_EQ(log, (vector<int>{1, 2}));
}

TEST(TaskQueue, PopBlocksUntilPush)
{
    TaskQueue queue;
    mutex m;
    bool returned = false;
    bool gotTask = false;
    thread consumer([&]() {
        Task task;
        const bool ok = queue.pop(task);
        lock_guard<mutex> lock(m);
        returned = true;
        gotTask = ok && static_cast<bool>(task);
    });

    this_thread::sleep_for(chrono::milliseconds(100));
    {
        lock_guard<mutex> lock(m);
        EXPECT_FALSE(returned) << "작업이 없는데 pop 이 돌아왔다";
    }
    queue.push([]() {});
    consumer.join();
    EXPECT_TRUE(returned);
    EXPECT_TRUE(gotTask);
}

TEST(TaskQueue, CloseWakesAllWaiters)
{
    TaskQueue queue;
    mutex m;
    int falseCount = 0;
    vector<thread> waiters;
    for (int i = 0; i < 4; ++i)
    {
        waiters.emplace_back([&]() {
            Task task;
            const bool ok = queue.pop(task);
            lock_guard<mutex> lock(m);
            if (ok == false)
            {
                ++falseCount;
            }
        });
    }
    this_thread::sleep_for(chrono::milliseconds(100));
    queue.close();
    for (thread& t : waiters)
    {
        t.join();
    }
    EXPECT_EQ(falseCount, 4);
}

// ---- B4. WorkerPool ----

TEST(WorkerPool, RunsAllSubmittedTasksBeforeDestruction)
{
    mutex m;
    long long sum = 0;
    set<thread::id> workerIds;
    {
        WorkerPool pool(4);
        EXPECT_EQ(pool.worker_count(), 4u);
        for (int i = 1; i <= 2000; ++i)
        {
            pool.submit([&, i]() {
                lock_guard<mutex> lock(m);
                sum += i;
                workerIds.insert(this_thread::get_id());
            });
        }
    }  // 소멸자: 남은 작업을 모두 실행하고 join
    EXPECT_EQ(sum, 2001000);
    EXPECT_GE(workerIds.size(), 1u);
    EXPECT_EQ(workerIds.count(this_thread::get_id()), 0u);  // 작업은 워커 스레드에서 돈다
}

TEST(WorkerPool, TasksRunInParallel)
{
    mutex m;
    condition_variable cv;
    int arrived = 0;
    int sawAll = 0;
    {
        WorkerPool pool(3);
        for (int i = 0; i < 3; ++i)
        {
            pool.submit([&]() {
                unique_lock<mutex> lock(m);
                ++arrived;
                cv.notify_all();
                // 세 작업이 동시에 돌아야만 셋 다 모인다. 1초 안에 안 모이면 포기한다
                if (cv.wait_for(lock, chrono::seconds(1), [&]() { return arrived == 3; }))
                {
                    ++sawAll;
                }
            });
        }
    }
    EXPECT_EQ(arrived, 3);
    EXPECT_EQ(sawAll, 3);  // 하나씩 차례로 돌면 마지막 작업만 셋이 모인 것을 본다
}
