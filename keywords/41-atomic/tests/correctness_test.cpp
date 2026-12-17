// [41] atomic — 정답 테스트

#include <gtest/gtest.h>

#include "atomic_usage.hpp"

// threads 개 스레드에서 work(i) 를 돌리고 모두 join 한다
static void run_threads(int threads, const function<void(int)>& work)
{
    vector<thread> pool;
    for (int i = 0; i < threads; ++i)
    {
        pool.emplace_back(work, i);
    }
    for (thread& t : pool)
    {
        t.join();
    }
}

// ---- A1. HitCounter ----

TEST(HitCounter, ConcurrentRecords)
{
    HitCounter counter;
    run_threads(8, [&counter](int i) {
        for (int n = 0; n < 20000; ++n)
        {
            counter.record((n + i) % 4 == 0);
        }
    });
    EXPECT_EQ(counter.hits(), 40000);
    EXPECT_EQ(counter.misses(), 120000);
}

// ---- A2. IdGenerator ----

TEST(IdGenerator, UniqueIds)
{
    IdGenerator ids(1000);
    vector<vector<long long>> taken(8);
    run_threads(8, [&](int i) {
        for (int n = 0; n < 10000; ++n)
        {
            taken[i].push_back(ids.next());
        }
    });
    vector<long long> all;
    for (const auto& part : taken)
    {
        all.insert(all.end(), part.begin(), part.end());
    }
    sort(all.begin(), all.end());
    ASSERT_EQ(all.size(), 80000u);
    EXPECT_EQ(all.front(), 1000);
    EXPECT_EQ(all.back(), 80999);
    EXPECT_TRUE(adjacent_find(all.begin(), all.end()) == all.end());
}

// ---- A3. update_max ----

TEST(UpdateMax, SingleThread)
{
    atomic<int> best(10);
    EXPECT_TRUE(update_max(best, 15));
    EXPECT_FALSE(update_max(best, 15));
    EXPECT_FALSE(update_max(best, 3));
    EXPECT_EQ(best.load(), 15);
}

TEST(UpdateMax, Concurrent)
{
    atomic<int> best(-1);
    atomic<int> updates(0);
    run_threads(8, [&](int i) {
        for (int n = 0; n < 5000; ++n)
        {
            if (update_max(best, n * 8 + i))
            {
                ++updates;
            }
        }
    });
    EXPECT_EQ(best.load(), 4999 * 8 + 7);
    EXPECT_GE(updates.load(), 1);
}

// ---- A4. SpinLock ----

TEST(SpinLock, MutualExclusion)
{
    SpinLock lock;
    long long counter = 0;  // atomic 이 아니다: 잠금이 지켜 줘야 한다
    run_threads(4, [&](int) {
        for (int n = 0; n < 20000; ++n)
        {
            lock_guard<SpinLock> guard(lock);
            ++counter;
        }
    });
    EXPECT_EQ(counter, 80000);
}

TEST(SpinLock, TryLock)
{
    SpinLock lock;
    EXPECT_TRUE(lock.try_lock());
    EXPECT_FALSE(lock.try_lock());
    lock.unlock();
    EXPECT_TRUE(lock.try_lock());
    lock.unlock();
}

// ---- B1·B2. SpscQueue ----

TEST(SpscQueue, FullAndEmpty)
{
    SpscQueue queue(2);
    int value = 0;
    EXPECT_FALSE(queue.pop(value));
    EXPECT_TRUE(queue.push(1));
    EXPECT_TRUE(queue.push(2));
    EXPECT_FALSE(queue.push(3));
    ASSERT_TRUE(queue.pop(value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(queue.push(3));
    ASSERT_TRUE(queue.pop(value));
    EXPECT_EQ(value, 2);
    ASSERT_TRUE(queue.pop(value));
    EXPECT_EQ(value, 3);
    EXPECT_FALSE(queue.pop(value));
}

TEST(SpscQueue, ProducerConsumerInOrder)
{
    constexpr int kCount = 200000;
    const auto kStall = chrono::seconds(2);  // 이만큼 진전이 없으면 포기한다 (스텁에서 멈추지 않게)
    SpscQueue queue(64);
    bool producerGaveUp = false;
    thread producer([&]() {
        auto lastProgress = chrono::steady_clock::now();
        for (int i = 1; i <= kCount; ++i)
        {
            while (queue.push(i) == false)
            {
                if (chrono::steady_clock::now() - lastProgress > kStall)
                {
                    producerGaveUp = true;
                    return;
                }
                this_thread::yield();
            }
            lastProgress = chrono::steady_clock::now();
        }
    });

    int expected = 1;
    bool inOrder = true;
    auto lastProgress = chrono::steady_clock::now();
    while (expected <= kCount && chrono::steady_clock::now() - lastProgress < kStall)
    {
        int value = 0;
        if (queue.pop(value))
        {
            if (value != expected)
            {
                inOrder = false;
                break;
            }
            ++expected;
            lastProgress = chrono::steady_clock::now();
        }
        else
        {
            this_thread::yield();
        }
    }
    producer.join();
    EXPECT_FALSE(producerGaveUp);
    EXPECT_TRUE(inOrder);
    EXPECT_EQ(expected, kCount + 1);
}

// ---- B3. RefCount ----

TEST(RefCount, LastReleaseReportsZero)
{
    RefCount ref;
    ref.add_ref();
    ref.add_ref();
    EXPECT_EQ(ref.count(), 3);
    EXPECT_FALSE(ref.release());
    EXPECT_FALSE(ref.release());
    EXPECT_TRUE(ref.release());
    EXPECT_EQ(ref.count(), 0);
}

TEST(RefCount, ExactlyOneThreadSeesZero)
{
    for (int round = 0; round < 20; ++round)
    {
        RefCount ref;
        for (int i = 0; i < 7; ++i)
        {
            ref.add_ref();
        }
        atomic<int> zeroes(0);
        run_threads(8, [&](int) {
            if (ref.release())
            {
                ++zeroes;
            }
        });
        ASSERT_EQ(zeroes.load(), 1) << round;
    }
}
