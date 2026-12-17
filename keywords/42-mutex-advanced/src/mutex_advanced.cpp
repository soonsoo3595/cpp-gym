// [42] mutex-advanced — 구현

#include "mutex_advanced.hpp"

bool transfer(Account& from, Account& to, long long amount)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void NameRegistry::set(const string& name, int id)
{
    // TODO: 구현하세요
}

bool NameRegistry::find(const string& name, int& out) const
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

bool NameRegistry::visit(const string& name, const function<void(int)>& visitor) const
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

const string& LazyValue::get()
{
    // TODO: 구현하세요
    return _value;  // 임시 반환값
}

bool try_run_for(timed_mutex& guard, chrono::milliseconds timeout, const function<void()>& work)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void CountdownLatch::count_down()
{
    // TODO: 구현하세요
}

void CountdownLatch::wait()
{
    // TODO: 구현하세요
}

bool CountdownLatch::wait_for(chrono::milliseconds timeout)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

const string& ResourceCache::get(const string& name)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static const string placeholder;
    return placeholder;
}
