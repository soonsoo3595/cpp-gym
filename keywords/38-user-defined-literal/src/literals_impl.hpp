#pragma once

// [38] user-defined-literal — constexpr 리터럴 구현 (include/literals.hpp 맨 끝에서 include 된다)
// constexpr 함수는 헤더에 있어야 다른 파일에서 컴파일 시간에 쓸 수 있다
// C++14 constexpr: 지역 변수, if, for 를 쓸 수 있다

constexpr Meters operator"" _m(unsigned long long value)
{
    // TODO: 구현하세요
    return Meters{0};  // 임시 반환값
}

constexpr Meters operator"" _m(long double value)
{
    // TODO: 구현하세요
    return Meters{0};  // 임시 반환값
}

constexpr Meters operator"" _km(unsigned long long value)
{
    // TODO: 구현하세요
    return Meters{0};  // 임시 반환값
}

constexpr Meters operator"" _km(long double value)
{
    // TODO: 구현하세요
    return Meters{0};  // 임시 반환값
}

constexpr Meters operator"" _cm(unsigned long long value)
{
    // TODO: 구현하세요
    return Meters{0};  // 임시 반환값
}

constexpr size_t operator"" _kib(unsigned long long value)
{
    // TODO: 구현하세요
    return 1;  // 임시 반환값 (array 크기로 쓰여서 0 이 아니게 둔다)
}

constexpr size_t operator"" _mib(unsigned long long value)
{
    // TODO: 구현하세요
    return 1;  // 임시 반환값
}

constexpr double operator"" _deg(unsigned long long value)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

constexpr double operator"" _deg(long double value)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

constexpr Color operator"" _rgb(unsigned long long value)
{
    // TODO: 구현하세요
    return Color{0, 0, 0};  // 임시 반환값
}

constexpr StringId operator"" _sid(const char* text, size_t length)
{
    // TODO: 구현하세요
    return StringId{0};  // 임시 반환값
}

template <char... Digits>
constexpr uint64_t operator"" _bin()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}
