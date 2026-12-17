// [41] atomic — 구현

#include "atomic_usage.hpp"

void HitCounter::record(bool hit)
{
    // TODO: 구현하세요
}

long long HitCounter::hits() const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

long long HitCounter::misses() const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

long long IdGenerator::next()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

bool update_max(atomic<int>& target, int value)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void SpinLock::lock()
{
    // TODO: 구현하세요
}

bool SpinLock::try_lock()
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void SpinLock::unlock()
{
    // TODO: 구현하세요
}

bool SpscQueue::push(int value)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

bool SpscQueue::pop(int& out)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void RefCount::add_ref()
{
    // TODO: 구현하세요
}

bool RefCount::release()
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}
