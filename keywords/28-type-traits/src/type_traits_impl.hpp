#pragma once

// [28] type-traits — 구현 (include/type_traits_usage.hpp 맨 끝에서 include 된다)

// A1
template <typename T>
string describe_type()
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

// A2
template <typename T>
using BareType = T;  // TODO: 구현하세요 (임시: T 그대로)

// A3
template <typename A, typename B>
A max_of(A a, B b)  // TODO: 반환 타입을 고친다
{
    // TODO: 구현하세요
    return a;  // 임시 반환값
}

// A4
template <typename E>
int to_underlying(E e)  // TODO: 반환 타입과 enable_if 를 고친다
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

// B2
template <typename T>
struct HasSerialize : false_type  // TODO: 구현하세요 (임시: 항상 false)
{
};

// B1
template <typename T>
void serialize(Buffer& buffer, const T& value)  // TODO: 타입별로 나눈다
{
    // TODO: 구현하세요
}

// B3
template <typename T>
T read_pod(const Buffer& buffer, size_t& offset)
{
    // TODO: 구현하세요
    return T{};  // 임시 반환값
}
