#pragma once

// [41] atomic — 과제 (src/atomic_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 공유 상태는 atomic 연산으로만 다룬다. mutex·condition_variable 금지
// - 메모리 순서(memory_order)는 과제에 적힌 것을 쓴다. 적혀 있지 않으면 기본값(seq_cst)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 여러 스레드가 동시에 record 하는 적중·실패 수. 통계 값이라 relaxed 로 센다
class HitCounter
{
public:
    void record(bool hit);
    long long hits() const;
    long long misses() const;

private:
    atomic<long long> _hits{0};
    atomic<long long> _misses{0};
};

// A2. 여러 스레드가 동시에 불러도 겹치지 않는 번호 first, first + 1, ... (fetch_add)
class IdGenerator
{
public:
    explicit IdGenerator(long long first) : _next(first)
    {
    }

    long long next();

private:
    atomic<long long> _next;
};

// A3. target 이 value 보다 작으면 value 로 바꾸고 true, 아니면 그대로 두고 false
// - compare_exchange_weak 반복문으로 한다 (동시 최고 기록 갱신)
bool update_max(atomic<int>& target, int value);

// A4. atomic_flag 로 만든 스핀락. lock_guard<SpinLock> 으로 쓸 수 있다
// - lock 은 test_and_set(acquire), unlock 은 clear(release)
class SpinLock
{
public:
    void lock();
    bool try_lock();
    void unlock();

private:
    atomic_flag _flag = ATOMIC_FLAG_INIT;
};

// ---- B. 응용: 스레드 간 링 버퍼와 참조 횟수 ----

// 생산자 스레드 하나, 소비자 스레드 하나가 쓰는 고정 크기 큐 (네트워크 스레드 → 로직 스레드)
// - 칸은 capacity + 1 개. _head == _tail 이면 비었고, (_tail + 1) % 칸 수 == _head 면 가득 찼다
// - _tail 은 생산자만, _head 는 소비자만 쓴다
// - 상대가 쓴 인덱스는 acquire 로 읽고, 자기 인덱스는 release 로 쓴다 (칸의 값이 먼저 보이도록)
class SpscQueue
{
public:
    explicit SpscQueue(size_t capacity) : _slots(capacity + 1)
    {
    }

    // B1. 생산자: 가득 찼으면 false
    bool push(int value);

    // B2. 소비자: 비었으면 false
    bool pop(int& out);

private:
    vector<int> _slots;
    atomic<size_t> _head{0};
    atomic<size_t> _tail{0};
};

// 공유 자원의 참조 횟수 (shared_ptr 의 제어 블록처럼). 처음 1 에서 시작한다
class RefCount
{
public:
    // B3. 하나 늘린다 (relaxed)
    void add_ref();

    // B3. 하나 줄이고, 0 이 됐으면 true (그 스레드가 자원을 지운다). 줄일 때 acq_rel
    bool release();

    long long count() const
    {
        return _count.load();
    }

private:
    atomic<long long> _count{1};
};
