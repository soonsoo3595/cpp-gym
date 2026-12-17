#pragma once

// [16] stack — C. MyStack 구현 (include/stack_usage.hpp 맨 끝에서 include 된다)

template <typename T>
MyStack<T>::~MyStack()
{
    // TODO: 구현하세요
}

template <typename T>
void MyStack<T>::push(T value)
{
    // TODO: 구현하세요
}

template <typename T>
void MyStack<T>::pop()
{
    // TODO: 구현하세요
}

template <typename T>
T& MyStack<T>::top()
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static T placeholder{};
    return placeholder;
}

template <typename T>
const T& MyStack<T>::top() const
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static const T placeholder{};
    return placeholder;
}

template <typename T>
MyStack<T>::MyStack(const MyStack& other)
{
    // TODO: 구현하세요
}

template <typename T>
MyStack<T>& MyStack<T>::operator=(const MyStack& other)
{
    // TODO: 구현하세요
    return *this;
}

template <typename T>
MyStack<T>::MyStack(MyStack&& other) noexcept
{
    // TODO: 구현하세요
}

template <typename T>
MyStack<T>& MyStack<T>::operator=(MyStack&& other) noexcept
{
    // TODO: 구현하세요
    return *this;
}
