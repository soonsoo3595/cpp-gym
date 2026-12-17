#pragma once

// [27] variadic-template — 구현 (include/variadic_template.hpp 맨 끝에서 include 된다)

template <typename... Args>
constexpr size_t count_args(const Args&... args)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

template <typename T, typename... Rest>
T sum_all(T first, Rest... rest)
{
    // TODO: 구현하세요 (반환 타입도 고친다)
    return first;  // 임시 반환값
}

template <typename T, typename... Args>
unique_ptr<T> make_object(Args&&... args)
{
    // TODO: 구현하세요
    return nullptr;  // 임시 반환값
}

template <typename F, typename... Args>
size_t call_for_each(F&& f, Args&&... args)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

template <typename... Args>
string format_log(const string& pattern, const Args&... args)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

template <typename T, typename... Args>
T* World::spawn(Args&&... args)
{
    // TODO: 구현하세요
    return nullptr;  // 임시 반환값
}

template <typename... Args>
template <typename... CallArgs>
size_t Signal<Args...>::emit(CallArgs&&... args) const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}
