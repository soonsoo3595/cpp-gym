#pragma once

// [15] priority-queue — C. MyPriorityQueue 구현 (include/priority_queue_usage.hpp 맨 끝에서 include 된다)

template <typename T, typename Compare>
MyPriorityQueue<T, Compare>::MyPriorityQueue(vector<T> values, Compare compare) : _compare(compare)
{
    // TODO: 구현하세요
}

template <typename T, typename Compare>
void MyPriorityQueue<T, Compare>::push(T value)
{
    // TODO: 구현하세요
}

template <typename T, typename Compare>
void MyPriorityQueue<T, Compare>::pop()
{
    // TODO: 구현하세요
}

template <typename T, typename Compare>
const T& MyPriorityQueue<T, Compare>::top() const
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static const T placeholder{};
    return placeholder;
}
