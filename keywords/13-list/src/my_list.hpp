#pragma once

// [13] list — C. MyList 구현 (include/list_usage.hpp 맨 끝에서 include 된다)

template <typename T>
MyList<T>::~MyList()
{
    // TODO: 구현하세요
}

template <typename T>
void MyList<T>::clear() noexcept
{
    // TODO: 구현하세요
}

template <typename T>
void MyList<T>::push_back(const T& value)
{
    // TODO: 구현하세요
}

template <typename T>
void MyList<T>::push_front(const T& value)
{
    // TODO: 구현하세요
}

template <typename T>
void MyList<T>::pop_back()
{
    // TODO: 구현하세요
}

template <typename T>
void MyList<T>::pop_front()
{
    // TODO: 구현하세요
}

template <typename T>
typename MyList<T>::iterator MyList<T>::insert(const_iterator pos, const T& value)
{
    // TODO: 구현하세요
    return end();  // 임시 반환값
}

template <typename T>
typename MyList<T>::iterator MyList<T>::erase(const_iterator pos)
{
    // TODO: 구현하세요
    return end();  // 임시 반환값
}

template <typename T>
MyList<T>::MyList(const MyList& other) : MyList()
{
    // TODO: 구현하세요
}

template <typename T>
MyList<T>& MyList<T>::operator=(const MyList& other)
{
    // TODO: 구현하세요
    return *this;
}

template <typename T>
MyList<T>::MyList(MyList&& other) noexcept : MyList()
{
    // TODO: 구현하세요
}

template <typename T>
MyList<T>& MyList<T>::operator=(MyList&& other) noexcept
{
    // TODO: 구현하세요
    return *this;
}

template <typename T>
void MyList<T>::splice(const_iterator pos, MyList& other, const_iterator it)
{
    // TODO: 구현하세요
}
