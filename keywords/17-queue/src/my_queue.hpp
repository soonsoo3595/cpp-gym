#pragma once

// [17] queue — C. MyQueue 구현 (include/queue_usage.hpp 맨 끝에서 include 된다)

template <typename T>
void MyQueue<T>::push(T value)
{
    // TODO: 구현하세요
}

template <typename T>
void MyQueue<T>::pop()
{
    // TODO: 구현하세요
}

template <typename T>
T& MyQueue<T>::front()
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static T placeholder{};
    return placeholder;
}

template <typename T>
T& MyQueue<T>::back()
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static T placeholder{};
    return placeholder;
}

template <typename T>
T& MyQueue<T>::at(size_t index)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static T placeholder{};
    return placeholder;
}
