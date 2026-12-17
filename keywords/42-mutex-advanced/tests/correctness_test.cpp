// [42] mutex-advanced — 정답 테스트

#include <gtest/gtest.h>

#include "mutex_advanced.hpp"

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

// ---- A1. transfer ----

TEST(Transfer, Rules)
{
    Account a(100);
    Account b(0);
    EXPECT_TRUE(transfer(a, b, 30));
    EXPECT_EQ(a.balance(), 70);
    EXPECT_EQ(b.balance(), 30);
    EXPECT_FALSE(transfer(a, b, 71));
    EXPECT_FALSE(transfer(a, a, 10));  // 같은 mutex 를 두 번 잡으면 교착이다
    EXPECT_EQ(a.balance(), 70);
}

TEST(Transfer, OppositeDirectionsNoDeadlock)
{
    Account a(1000000);
    Account b(1000000);
    atomic<int> succeeded(0);
    run_threads(4, [&](int i) {
        for (int n = 0; n < 20000; ++n)
        {
            const bool ok = (i % 2 == 0) ? transfer(a, b, 3) : transfer(b, a, 3);
            if (ok)
            {
                ++succeeded;
            }
        }
    });
    EXPECT_EQ(succeeded.load(), 80000);
    EXPECT_EQ(a.balance() + b.balance(), 2000000);
    EXPECT_EQ(a.balance(), 1000000);  // 양쪽으로 같은 횟수만큼 옮겼다
}

// ---- A2. NameRegistry ----

TEST(NameRegistry, SetFind)
{
    NameRegistry registry;
    registry.set("kim", 1);
    registry.set("lee", 2);
    registry.set("kim", 3);
    int id = 0;
    ASSERT_TRUE(registry.find("kim", id));
    EXPECT_EQ(id, 3);
    EXPECT_FALSE(registry.find("park", id));
    EXPECT_FALSE(registry.visit("park", [](int) {}));
}

TEST(NameRegistry, ReadersShareTheLock)
{
    NameRegistry registry;
    registry.set("boss", 99);
    mutex m;
    condition_variable cv;
    int inside = 0;
    int sawBoth = 0;
    run_threads(2, [&](int) {
        registry.visit("boss", [&](int) {
            unique_lock<mutex> lock(m);
            ++inside;
            cv.notify_all();
            // 읽기 잠금이 공유되어야 두 스레드가 동시에 이 안에 있을 수 있다
            if (cv.wait_for(lock, chrono::seconds(1), [&]() { return inside == 2; }))
            {
                ++sawBoth;
            }
        });
    });
    EXPECT_EQ(sawBoth, 2);
}

TEST(NameRegistry, ConcurrentWritersAndReaders)
{
    NameRegistry registry;
    run_threads(6, [&](int i) {
        for (int n = 0; n < 2000; ++n)
        {
            if (i < 2)
            {
                registry.set("p" + to_string(n % 100), n);
            }
            else
            {
                int id = 0;
                registry.find("p" + to_string(n % 100), id);
            }
        }
    });
    int id = -1;
    ASSERT_TRUE(registry.find("p99", id));
    EXPECT_EQ(id % 100, 99);
}

// ---- A3. LazyValue ----

TEST(LazyValue, LoadsOnce)
{
    atomic<int> calls(0);
    LazyValue config([&calls]() {
        ++calls;
        this_thread::sleep_for(chrono::milliseconds(20));
        return string("port=7777");
    });
    vector<string> seen(8);
    run_threads(8, [&](int i) { seen[i] = config.get(); });
    EXPECT_EQ(calls.load(), 1);
    for (const string& s : seen)
    {
        EXPECT_EQ(s, "port=7777");
    }
}

TEST(LazyValue, RetriesAfterException)
{
    int calls = 0;
    LazyValue config([&calls]() -> string {
        ++calls;
        if (calls == 1)
        {
            throw runtime_error("disk busy");
        }
        return "ok";
    });
    EXPECT_THROW(config.get(), runtime_error);
    EXPECT_EQ(config.get(), "ok");
    EXPECT_EQ(config.get(), "ok");
    EXPECT_EQ(calls, 2);
}

// ---- A4. try_run_for ----

TEST(TryRunFor, TimesOut)
{
    timed_mutex guard;
    int runs = 0;
    EXPECT_TRUE(try_run_for(guard, chrono::milliseconds(10), [&runs]() { ++runs; }));
    EXPECT_EQ(runs, 1);

    {
        unique_lock<timed_mutex> held(guard);
        bool result = true;
        thread other([&]() { result = try_run_for(guard, chrono::milliseconds(50), [&runs]() { ++runs; }); });
        other.join();
        EXPECT_FALSE(result);
        EXPECT_EQ(runs, 1);
    }
    EXPECT_TRUE(guard.try_lock());  // try_run_for 가 잠금을 풀었다
    guard.unlock();
}

// ---- B1. CountdownLatch ----

TEST(CountdownLatch, ReleasesWaitersAtZero)
{
    CountdownLatch latch(3);
    atomic<int> released(0);
    vector<thread> waiters;
    for (int i = 0; i < 3; ++i)
    {
        waiters.emplace_back([&]() {
            if (latch.wait_for(chrono::seconds(5)))
            {
                ++released;
            }
        });
    }
    this_thread::sleep_for(chrono::milliseconds(50));
    EXPECT_EQ(released.load(), 0);
    latch.count_down();
    latch.count_down();
    this_thread::sleep_for(chrono::milliseconds(50));
    EXPECT_EQ(released.load(), 0);
    latch.count_down();
    for (thread& t : waiters)
    {
        t.join();
    }
    EXPECT_EQ(released.load(), 3);
    latch.count_down();
    EXPECT_EQ(latch.count(), 0);
}

TEST(CountdownLatch, WaitForTimesOut)
{
    CountdownLatch latch(1);
    const auto start = chrono::steady_clock::now();
    EXPECT_FALSE(latch.wait_for(chrono::milliseconds(50)));
    EXPECT_GE(chrono::steady_clock::now() - start, chrono::milliseconds(45));
    latch.count_down();
    EXPECT_TRUE(latch.wait_for(chrono::milliseconds(0)));
    latch.wait();  // 이미 0 이면 바로 돌아온다
}

// ---- B2. ResourceCache ----

TEST(ResourceCache, LoadsEachNameOnce)
{
    mutex m;
    map<string, int> loads;
    ResourceCache cache([&](const string& name) {
        {
            lock_guard<mutex> lock(m);
            ++loads[name];
        }
        this_thread::sleep_for(chrono::milliseconds(10));
        return "data:" + name;
    });
    vector<string> results(8);
    run_threads(8, [&](int i) { results[i] = cache.get(i % 2 == 0 ? "map01" : "map02"); });
    EXPECT_EQ(loads["map01"], 1);
    EXPECT_EQ(loads["map02"], 1);
    for (int i = 0; i < 8; ++i)
    {
        EXPECT_EQ(results[i], i % 2 == 0 ? "data:map01" : "data:map02");
    }
    EXPECT_EQ(&cache.get("map01"), &cache.get("map01"));
}

TEST(ResourceCache, DifferentNamesLoadConcurrently)
{
    mutex m;
    condition_variable cv;
    bool bStarted = false;
    bool aSawB = false;
    ResourceCache cache([&](const string& name) {
        unique_lock<mutex> lock(m);
        if (name == "b")
        {
            bStarted = true;
            cv.notify_all();
        }
        else
        {
            // a 를 읽는 중에 b 읽기가 시작될 수 있어야 한다 (캐시 잠금을 잡고 loader 를 부르면 b 가 기다린다)
            aSawB = cv.wait_for(lock, chrono::seconds(1), [&]() { return bStarted; });
        }
        return name;
    });
    thread first([&]() { cache.get("a"); });
    this_thread::sleep_for(chrono::milliseconds(50));
    thread second([&]() { cache.get("b"); });
    first.join();
    second.join();
    EXPECT_TRUE(aSawB);
}
