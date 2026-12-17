#pragma once

// [04] constexpr — 구현 (include/constexpr_usage.hpp 맨 끝에서 include 된다)

constexpr int kibibytes(int n)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

constexpr int count_bits(unsigned int value)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

constexpr size_t next_power_of_two(size_t value)
{
    // TODO: 구현하세요
    return 1;  // 임시 반환값 (테스트가 배열 크기로 써서 0 이 아닌 값을 둔다)
}

constexpr Vec2 Vec2::plus(Vec2 other) const
{
    // TODO: 구현하세요
    return Vec2(0, 0);  // 임시 반환값
}

constexpr int Vec2::dot(Vec2 other) const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

constexpr uint32_t fnv1a(const char* text)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

inline Command parse_command(const char* text)
{
    // TODO: 구현하세요
    return Command::Unknown;  // 임시 반환값
}
