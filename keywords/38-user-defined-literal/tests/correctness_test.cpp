// [38] user-defined-literal — 정답 테스트

#include <gtest/gtest.h>

#include "literals.hpp"

// ---- A1. 길이 ----

TEST(LengthLiterals, IntegerAndFloating)
{
    EXPECT_DOUBLE_EQ((5_m).value, 5.0);
    EXPECT_DOUBLE_EQ((2.5_m).value, 2.5);
    EXPECT_DOUBLE_EQ((3_km).value, 3000.0);
    EXPECT_DOUBLE_EQ((1.5_km).value, 1500.0);
    EXPECT_DOUBLE_EQ((250_cm).value, 2.5);
    constexpr Meters view = 1.2_km;  // 컴파일 시간 상수
    EXPECT_DOUBLE_EQ(view.value, 1200.0);
}

// ---- A2. 바이트 ----

TEST(ByteLiterals, CompileTimeSize)
{
    EXPECT_EQ((integral_constant<size_t, 4_kib>::value), 4096u);
    EXPECT_EQ((integral_constant<size_t, 3_mib>::value), 3145728u);
    const array<uint8_t, 2_kib> buffer{};
    EXPECT_EQ(buffer.size(), 2048u);
}

// ---- A3. 각도 ----

TEST(DegreeLiterals, Radians)
{
    EXPECT_DOUBLE_EQ(180_deg, kPi);
    EXPECT_DOUBLE_EQ(90_deg, kPi / 2);
    EXPECT_DOUBLE_EQ(45.0_deg, kPi / 4);
    EXPECT_DOUBLE_EQ(0_deg, 0.0);
    constexpr double turn = 360_deg;
    EXPECT_DOUBLE_EQ(turn, 2 * kPi);
}

// ---- A4. _upper ----

TEST(UpperLiteral, StringLiteral)
{
    EXPECT_EQ("hello"_upper, "HELLO");
    EXPECT_EQ("Mix3d_case!"_upper, "MIX3D_CASE!");
    EXPECT_EQ(""_upper, "");
    EXPECT_EQ(string("a\0b"_upper), string("A\0B", 3));  // 길이로 받으므로 가운데 '\0' 도 남는다
}

// ---- B1. _rgb ----

TEST(RgbLiteral, Channels)
{
    constexpr Color orange = 0xFF8800_rgb;
    EXPECT_EQ(orange.r, 255);
    EXPECT_EQ(orange.g, 136);
    EXPECT_EQ(orange.b, 0);
    constexpr Color teal = 0x008080_rgb;
    EXPECT_EQ(teal.r, 0);
    EXPECT_EQ(teal.g, 128);
    EXPECT_EQ(teal.b, 128);
    EXPECT_THROW(operator"" _rgb(0x1000000ULL), out_of_range);  // 런타임 호출이면 예외
}

// ---- B2. _sid ----

TEST(StringIdLiteral, CompileTimeHash)
{
    EXPECT_EQ(("jump"_sid).value, hash_string_id("jump"));
    EXPECT_EQ((""_sid).value, 2166136261u);
    EXPECT_EQ(("a"_sid).value, 0xE40C292Cu);  // FNV-1a("a") 표준값
    EXPECT_NE(("jump"_sid).value, ("attack"_sid).value);
    // 컴파일 시간 상수라 템플릿 인자(그리고 switch 의 case)에 쓸 수 있다
    EXPECT_EQ((integral_constant<uint32_t, ("attack"_sid).value>::value), hash_string_id("attack"));
}

// ---- B3. _bin ----

TEST(BinaryLiteral, Template)
{
    EXPECT_EQ((integral_constant<uint64_t, 1011_bin>::value), 11u);
    EXPECT_EQ((integral_constant<uint64_t, 0_bin>::value), 0u);
    EXPECT_EQ((integral_constant<uint64_t, 100000000_bin>::value), 256u);
    EXPECT_EQ(1111111111111111_bin, 65535u);
}
