// [26] thread — 구현

#include "thread_usage.hpp"

long long parallel_sum(const vector<int>& values, int thread_count)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

vector<int> gather_ids(int thread_count, int per_thread)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

future<long long> checksum_async(vector<uint8_t> data)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값 (빈 future: get 하면 future_error)
}

future<size_t> load_level_async(string name)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값 (빈 future: get 하면 future_error)
}

bool TaskQueue::push(Task task)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

bool TaskQueue::pop(Task& out)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void TaskQueue::close()
{
    // TODO: 구현하세요
}

WorkerPool::WorkerPool(int worker_count)
{
    // TODO: 구현하세요
}

WorkerPool::~WorkerPool()
{
    // TODO: 구현하세요
}

void WorkerPool::submit(Task task)
{
    // TODO: 구현하세요
}
