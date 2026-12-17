#pragma once

// [12] vector — C. MyVector 구현 (include/vector_usage.hpp 맨 끝에서 include 된다)

template <typename T>
MyVector<T>::~MyVector()
{
    // TODO: 구현하세요
}

template <typename T>
MyVector<T>::MyVector(const MyVector& other)
{
    // TODO: 구현하세요
}

template <typename T>
MyVector<T>& MyVector<T>::operator=(const MyVector& other)
{
    // TODO: 구현하세요
    return *this;
}

template <typename T>
MyVector<T>::MyVector(MyVector&& other) noexcept
{
    // TODO: 구현하세요
}

template <typename T>
MyVector<T>& MyVector<T>::operator=(MyVector&& other) noexcept
{
    // TODO: 구현하세요
    return *this;
}

template <typename T>
void MyVector<T>::reserve(size_t new_capacity)
{
    // TODO: 구현하세요
}

template <typename T>
void MyVector<T>::push_back(const T& value)
{
    // TODO: 구현하세요
}

template <typename T>
void MyVector<T>::push_back(T&& value)
{
    // TODO: 구현하세요
}

template <typename T>
template <typename... Args>
T& MyVector<T>::emplace_back(Args&&... args)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static T placeholder{};
    return placeholder;
}

template <typename T>
void MyVector<T>::pop_back()
{
    // TODO: 구현하세요
}

template <typename T>
void MyVector<T>::clear() noexcept
{
    // TODO: 구현하세요
}

template <typename T>
T& MyVector<T>::at(size_t index)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static T placeholder{};
    return placeholder;
}

template <typename T>
const T& MyVector<T>::at(size_t index) const
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static const T placeholder{};
    return placeholder;
}
