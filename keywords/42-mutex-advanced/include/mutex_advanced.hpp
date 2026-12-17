#pragma once

// [42] mutex-advanced — 과제 (src/mutex_advanced.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 잠금은 RAII(lock_guard, unique_lock, shared_lock)로 잡는다. lock()/unlock() 을 직접 짝 맞추지 않는다
// - 바쁜 대기 금지. 기다릴 때는 condition_variable 이나 잠금 함수의 시간 제한을 쓴다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// 계좌마다 자기 mutex 를 가진다
class Account
{
public:
    explicit Account(long long balance) : _balance(balance)
    {
    }

    long long balance() const
    {
        lock_guard<mutex> lock(_mutex);
        return _balance;
    }

    friend bool transfer(Account& from, Account& to, long long amount);

private:
    mutable mutex _mutex;
    long long _balance;
};

// A1. from 에서 to 로 amount 를 옮기고 true. 잔액이 모자라거나 from 과 to 가 같으면 false
// - 두 계좌의 mutex 를 lock() 으로 한 번에 잡는다 (반대 방향 송금이 동시에 일어나도 교착이 없다)
bool transfer(Account& from, Account& to, long long amount);

// 이름 → 번호. 읽기가 대부분이라 여러 스레드가 동시에 읽을 수 있다
class NameRegistry
{
public:
    // A2. 쓰기: unique_lock<shared_timed_mutex>
    void set(const string& name, int id);

    // A2. 읽기: shared_lock. 있으면 out 에 넣고 true
    bool find(const string& name, int& out) const;

    // A2. 읽기 잠금을 잡은 채 visitor(번호) 를 부른다. 없으면 false (visitor 를 부르지 않는다)
    bool visit(const string& name, const function<void(int)>& visitor) const;

private:
    mutable shared_timed_mutex _mutex;
    unordered_map<string, int> _ids;
};

// A3. 처음 get 할 때 loader 를 딱 한 번 불러 값을 저장한다 (call_once)
// - loader 가 예외를 던지면 get 도 그 예외를 던지고, 다음 get 에서 다시 시도한다
class LazyValue
{
public:
    explicit LazyValue(function<string()> loader) : _loader(move(loader))
    {
    }

    const string& get();

private:
    function<string()> _loader;
    once_flag _once;
    string _value;
};

// A4. timeout 안에 guard 를 잡으면 work 를 실행하고 true. 못 잡으면 work 를 실행하지 않고 false (try_lock_for)
bool try_run_for(timed_mutex& guard, chrono::milliseconds timeout, const function<void()>& work);

// ---- B. 응용: 서버 시작 동기화와 리소스 캐시 ----

// 존 서버 여러 개가 준비될 때까지 기다리는 장치 (C++20 latch 와 같다)
class CountdownLatch
{
public:
    explicit CountdownLatch(int count) : _count(count)
    {
    }

    // B1. 하나 줄인다 (0 아래로는 내려가지 않는다). 0 이 되면 기다리는 모두를 깨운다
    void count_down();

    // B1. 0 이 될 때까지 기다린다
    void wait();

    // B1. timeout 안에 0 이 되면 true
    bool wait_for(chrono::milliseconds timeout);

    int count() const
    {
        lock_guard<mutex> lock(_mutex);
        return _count;
    }

private:
    mutable mutex _mutex;
    condition_variable _zero;
    int _count;
};

// 이름마다 한 번만 읽어 들이는 리소스 캐시
class ResourceCache
{
public:
    explicit ResourceCache(function<string(const string&)> loader) : _loader(move(loader))
    {
    }

    // B2. name 의 리소스. 처음이면 loader(name) 로 읽는다
    // - 같은 name 을 여러 스레드가 동시에 요청해도 loader 는 한 번만 불린다 (나머지는 끝날 때까지 기다린다)
    // - 서로 다른 name 은 동시에 읽을 수 있다: loader 를 부르는 동안 _mutex 를 잡고 있지 않는다
    // - 항목마다 once_flag 를 둔다
    const string& get(const string& name);

private:
    struct Entry
    {
        once_flag once;
        string value;
    };

    function<string(const string&)> _loader;
    mutex _mutex;  // _entries 를 지킨다
    unordered_map<string, unique_ptr<Entry>> _entries;
};
