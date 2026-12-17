// [37] operator-overloading — 정답 테스트

#include <gtest/gtest.h>

#include "fraction.hpp"

template <typename T>
static string to_text(const T& value)
{
    ostringstream out;
    out << value;
    return out.str();
}

// ---- A. Vec2 ----

TEST(Vec2, CompoundAssignment)
{
    Vec2 v{1, 2};
    Vec2& self = (v += Vec2{3, 4});
    EXPECT_EQ(&self, &v);
    EXPECT_EQ(v, (Vec2{4, 6}));
    v -= Vec2{1, 1};
    EXPECT_EQ(v, (Vec2{3, 5}));
    (v *= 2) *= 0.5f;
    EXPECT_EQ(v, (Vec2{3, 5}));
}

TEST(Vec2, BinaryAndUnary)
{
    const Vec2 a{1, 2};
    const Vec2 b{0.5f, -1};
    EXPECT_EQ(a + b, (Vec2{1.5f, 1}));
    EXPECT_EQ(a - b, (Vec2{0.5f, 3}));
    EXPECT_EQ(a * 3, (Vec2{3, 6}));
    EXPECT_EQ(3 * a, (Vec2{3, 6}));
    EXPECT_EQ(-a, (Vec2{-1, -2}));
    EXPECT_EQ(a, (Vec2{1, 2}));  // 이항 연산은 피연산자를 바꾸지 않는다
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a != a);
}

TEST(Vec2, Stream)
{
    EXPECT_EQ(to_text(Vec2{1.5f, -2}), "(1.5, -2)");
    ostringstream out;
    out << Vec2{1, 2} << " " << Vec2{3, 4};  // 연쇄
    EXPECT_EQ(out.str(), "(1, 2) (3, 4)");
}

// ---- B1. Fraction normalize ----

TEST(Fraction, Normalized)
{
    const Fraction f(6, -8);
    EXPECT_EQ(f.numerator(), -3);
    EXPECT_EQ(f.denominator(), 4);
    const Fraction zero(0, 5);
    EXPECT_EQ(zero.numerator(), 0);
    EXPECT_EQ(zero.denominator(), 1);
    const Fraction whole = 7;
    EXPECT_EQ(whole.denominator(), 1);
    EXPECT_THROW(Fraction(1, 0), invalid_argument);
}

// ---- B2. Fraction 연산 ----

TEST(Fraction, Arithmetic)
{
    const Fraction half(1, 2);
    const Fraction third(1, 3);
    EXPECT_EQ(half + third, Fraction(5, 6));
    EXPECT_EQ(half - third, Fraction(1, 6));
    EXPECT_EQ(half * third, Fraction(1, 6));
    EXPECT_EQ(half / third, Fraction(3, 2));
    EXPECT_EQ(half + 1, Fraction(3, 2));
    EXPECT_EQ(1 + half, Fraction(3, 2));  // 왼쪽 피연산자 변환: 멤버 함수면 컴파일되지 않는다
    EXPECT_EQ(2 * half, Fraction(1));
    EXPECT_THROW(half / Fraction(0), domain_error);
}

TEST(Fraction, CompoundAndCompare)
{
    Fraction chance(1, 4);
    chance += Fraction(1, 4);
    EXPECT_EQ(chance, Fraction(1, 2));
    chance *= 2;
    EXPECT_EQ(chance, Fraction(1));
    chance -= Fraction(1, 3);
    chance /= Fraction(2, 3);
    EXPECT_EQ(chance, Fraction(1));

    EXPECT_TRUE(Fraction(1, 3) < Fraction(1, 2));
    EXPECT_FALSE(Fraction(1, 2) < Fraction(1, 2));
    EXPECT_TRUE(Fraction(-1, 2) < Fraction(1, 3));
    EXPECT_TRUE(Fraction(2, 4) == Fraction(1, 2));
    EXPECT_TRUE(Fraction(2, 4) != Fraction(1, 3));
}

TEST(Fraction, DropChanceProduct)
{
    // 1/100 상자에서 1/50 아이템, 10 번 연속 실패할 확률 비교 등에서 실수 오차가 없다
    Fraction p(1);
    for (int i = 0; i < 10; ++i)
    {
        p *= Fraction(9, 10);
    }
    EXPECT_EQ(p, Fraction(3486784401LL, 10000000000LL));
    EXPECT_EQ(Fraction(1, 100) * Fraction(1, 50), Fraction(1, 5000));
}

// ---- B3. 변환과 출력 ----

TEST(Fraction, ExplicitDoubleAndStream)
{
    EXPECT_FALSE((is_convertible<Fraction, double>::value));
    EXPECT_DOUBLE_EQ(static_cast<double>(Fraction(3, 4)), 0.75);
    EXPECT_EQ(to_text(Fraction(-2, 4)), "-1/2");
    EXPECT_EQ(to_text(Fraction(8, 4)), "2");
    EXPECT_EQ(to_text(Fraction(0)), "0");
}

// ---- B4·B5. ResourceBag ----

TEST(ResourceBag, Subscript)
{
    ResourceBag bag;
    bag["wood"] += 5;
    bag["stone"] = 2;
    ++bag["wood"];
    EXPECT_EQ(bag["wood"], 6);
    EXPECT_EQ(bag.kinds(), 2u);

    const ResourceBag& view = bag;
    EXPECT_EQ(view["stone"], 2);
    EXPECT_EQ(view["gold"], 0);
    EXPECT_EQ(bag.kinds(), 2u);  // const 판은 만들지 않는다
}

TEST(ResourceBag, MergeAndCovers)
{
    ResourceBag a;
    a["wood"] = 3;
    a["iron"] = 1;
    ResourceBag b;
    b["wood"] = 2;
    b["gem"] = 1;
    const ResourceBag sum = a + b;
    EXPECT_EQ(sum["wood"], 5);
    EXPECT_EQ(sum["iron"], 1);
    EXPECT_EQ(sum["gem"], 1);
    EXPECT_EQ(a["wood"], 3);

    ResourceBag recipe;
    recipe["wood"] = 4;
    recipe["iron"] = 1;
    EXPECT_TRUE(sum.covers(recipe));
    EXPECT_FALSE(a.covers(recipe));
    EXPECT_TRUE(a.covers(ResourceBag()));
}
