// [37] operator-overloading — 구현

#include "fraction.hpp"

Vec2& Vec2::operator+=(const Vec2& other)
{
    // TODO: 구현하세요
    return *this;
}

Vec2& Vec2::operator-=(const Vec2& other)
{
    // TODO: 구현하세요
    return *this;
}

Vec2& Vec2::operator*=(float scale)
{
    // TODO: 구현하세요
    return *this;
}

Vec2 operator+(Vec2 a, const Vec2& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Vec2 operator-(Vec2 a, const Vec2& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Vec2 operator*(Vec2 v, float scale)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Vec2 operator*(float scale, Vec2 v)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Vec2 operator-(const Vec2& v)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

bool operator==(const Vec2& a, const Vec2& b)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

bool operator!=(const Vec2& a, const Vec2& b)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

ostream& operator<<(ostream& out, const Vec2& v)
{
    // TODO: 구현하세요
    return out;
}

Fraction::Fraction(long long numerator, long long denominator) : _numerator(numerator), _denominator(denominator)
{
    normalize();
}

void Fraction::normalize()
{
    // TODO: 구현하세요
}

Fraction& Fraction::operator+=(const Fraction& other)
{
    // TODO: 구현하세요
    return *this;
}

Fraction& Fraction::operator-=(const Fraction& other)
{
    // TODO: 구현하세요
    return *this;
}

Fraction& Fraction::operator*=(const Fraction& other)
{
    // TODO: 구현하세요
    return *this;
}

Fraction& Fraction::operator/=(const Fraction& other)
{
    // TODO: 구현하세요
    return *this;
}

Fraction::operator double() const
{
    // TODO: 구현하세요
    return 0.0;  // 임시 반환값
}

Fraction operator+(Fraction a, const Fraction& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Fraction operator-(Fraction a, const Fraction& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Fraction operator*(Fraction a, const Fraction& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

Fraction operator/(Fraction a, const Fraction& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

bool operator==(const Fraction& a, const Fraction& b)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

bool operator!=(const Fraction& a, const Fraction& b)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

bool operator<(const Fraction& a, const Fraction& b)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

ostream& operator<<(ostream& out, const Fraction& f)
{
    // TODO: 구현하세요
    return out;
}

int& ResourceBag::operator[](const string& name)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static int placeholder = 0;
    return placeholder;
}

int ResourceBag::operator[](const string& name) const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

ResourceBag operator+(const ResourceBag& a, const ResourceBag& b)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

bool ResourceBag::covers(const ResourceBag& other) const
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}
