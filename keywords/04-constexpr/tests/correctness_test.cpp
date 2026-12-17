// [04] constexpr — 정답 테스트
// integral_constant<T, 식> 의 식은 상수 표현식이어야 컴파일된다. 컴파일 때 계산되는지 이렇게 확인한다.

#include <gtest/gtest.h>

#include "constexpr_usage.hpp"

// ---- A1. kibibytes ----

TEST(Kibibytes, CompileTime)
{
    EXPECT_EQ((integral_constant<int, kibibytes(0)>::value), 0);
    EXPECT_EQ((integral_constant<int, kibibytes(1)>::value), 1024);
    EXPECT_EQ((integral_constant<int, kibibytes(64)>::value), 65536);
}

TEST(Kibibytes, RunTimeToo)
{
    int n = 3;
    EXPECT_EQ(kibibytes(n), 3072);
}

// ---- A2. count_bits ----

TEST(CountBits, CompileTime)
{
    EXPECT_EQ((integral_constant<int, count_bits(0u)>::value), 0);
    EXPECT_EQ((integral_constant<int, count_bits(1u)>::value), 1);
    EXPECT_EQ((integral_constant<int, count_bits(0xF0F0u)>::value), 8);
    EXPECT_EQ((integral_constant<int, count_bits(0xFFFFFFFFu)>::value), 32);
}

// ---- A3. next_power_of_two ----

TEST(NextPowerOfTwo, CompileTime)
{
    EXPECT_EQ((integral_constant<size_t, next_power_of_two(0)>::value), 1u);
    EXPECT_EQ((integral_constant<size_t, next_power_of_two(1)>::value), 1u);
    EXPECT_EQ((integral_constant<size_t, next_power_of_two(5)>::value), 8u);
    EXPECT_EQ((integral_constant<size_t, next_power_of_two(64)>::value), 64u);
    EXPECT_EQ((integral_constant<size_t, next_power_of_two(65)>::value), 128u);
}

TEST(NextPowerOfTwo, UsableAsArraySize)
{
    array<int, next_power_of_two(100)> ring{};
    EXPECT_EQ(ring.size(), 128u);
}

// ---- A4. Vec2 ----

TEST(Vec2, CompileTime)
{
    constexpr Vec2 a(1, 2);
    constexpr Vec2 b(3, -4);
    constexpr Vec2 sum = a.plus(b);
    EXPECT_EQ((integral_constant<int, sum.x()>::value), 4);
    EXPECT_EQ((integral_constant<int, sum.y()>::value), -2);
    EXPECT_EQ((integral_constant<int, a.dot(b)>::value), 3 - 8);
}

// ---- B1. fnv1a ----

TEST(Fnv1a, KnownValues)
{
    EXPECT_EQ((integral_constant<uint32_t, fnv1a("")>::value), 2166136261u);
    EXPECT_EQ((integral_constant<uint32_t, fnv1a("a")>::value), 0xE40C292Cu);
    EXPECT_EQ((integral_constant<uint32_t, fnv1a("foobar")>::value), 0xBF9CF968u);
}

TEST(Fnv1a, HighBytesAreUnsigned)
{
    // char 가 부호 있는 타입이어도 0xFF 는 255 로 섞여야 한다
    const uint32_t expected = (2166136261u ^ 0xFFu) * 16777619u;
    EXPECT_EQ(fnv1a("\xff"), expected);
}

// ---- B2. parse_command ----

TEST(ParseCommand, KnownCommands)
{
    EXPECT_EQ(parse_command("move"), Command::Move);
    EXPECT_EQ(parse_command("attack"), Command::Attack);
    EXPECT_EQ(parse_command("chat"), Command::Chat);
    EXPECT_EQ(parse_command("logout"), Command::Logout);
}

TEST(ParseCommand, UnknownCommands)
{
    EXPECT_EQ(parse_command(""), Command::Unknown);
    EXPECT_EQ(parse_command("Move"), Command::Unknown);
    EXPECT_EQ(parse_command("moves"), Command::Unknown);
}

TEST(ParseCommand, RuntimeString)
{
    const string text = string("lo") + "gout";
    EXPECT_EQ(parse_command(text.c_str()), Command::Logout);
}
