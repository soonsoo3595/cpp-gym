#pragma once

// [37] operator-overloading — 과제 (src/fraction.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 연산자의 의미는 내장 타입과 같게: + 는 새 값, += 는 자기를 바꾸고 *this 참조를 돌려준다
// - 대칭인 이항 연산자(+, -, *, ==, <)는 멤버가 아닌 함수로 둔다 (왼쪽 피연산자도 변환될 수 있게)
// - 성능 요구 없음

// ---- A. 동작 익히기: 2D 벡터 ----

struct Vec2
{
    float x;
    float y;

    // A1. 복합 대입
    Vec2& operator+=(const Vec2& other);
    Vec2& operator-=(const Vec2& other);
    Vec2& operator*=(float scale);
};

// A2. 이항 연산은 복합 대입으로 구현한다
Vec2 operator+(Vec2 a, const Vec2& b);
Vec2 operator-(Vec2 a, const Vec2& b);
Vec2 operator*(Vec2 v, float scale);
Vec2 operator*(float scale, Vec2 v);

// A3. 단항 -
Vec2 operator-(const Vec2& v);

// A4. 비교 (정확히 같은지)
bool operator==(const Vec2& a, const Vec2& b);
bool operator!=(const Vec2& a, const Vec2& b);

// A5. 출력: "(x, y)". ostream 의 기본 실수 형식 그대로
ostream& operator<<(ostream& out, const Vec2& v);

// ---- B. 응용: 확률 분수와 자원 주머니 ----

// 드롭 확률처럼 정확히 계산해야 하는 비율. 항상 기약분수, 분모 > 0 으로 저장한다
class Fraction
{
public:
    // 정수 n 은 n/1 (암시적 변환 허용: f + 1 이 된다)
    Fraction(long long numerator = 0, long long denominator = 1);

    long long numerator() const
    {
        return _numerator;
    }

    long long denominator() const
    {
        return _denominator;
    }

    // B2. 복합 대입
    Fraction& operator+=(const Fraction& other);
    Fraction& operator-=(const Fraction& other);
    Fraction& operator*=(const Fraction& other);
    Fraction& operator/=(const Fraction& other);  // 0 으로 나누면 domain_error

    // B3. 실수로 바꾸기. 암시적 변환은 막는다
    explicit operator double() const;

private:
    // B1. 기약분수로 만들고 분모를 양수로. 분모가 0 이면 invalid_argument
    void normalize();

    long long _numerator;
    long long _denominator;
};

// B2. 이항 연산과 비교
Fraction operator+(Fraction a, const Fraction& b);
Fraction operator-(Fraction a, const Fraction& b);
Fraction operator*(Fraction a, const Fraction& b);
Fraction operator/(Fraction a, const Fraction& b);
bool operator==(const Fraction& a, const Fraction& b);
bool operator!=(const Fraction& a, const Fraction& b);
bool operator<(const Fraction& a, const Fraction& b);

// B3. 출력: 분모가 1 이면 "n", 아니면 "n/d" ("-1/2")
ostream& operator<<(ostream& out, const Fraction& f);

// 자원 이름 → 개수
class ResourceBag
{
public:
    // B4. 이름의 개수를 바꿀 수 있는 참조. 없으면 0 으로 만든다
    int& operator[](const string& name);

    // B4. const 판: 개수. 없으면 0 (만들지 않는다)
    int operator[](const string& name) const;

    // B5. 두 주머니를 합친 새 주머니
    friend ResourceBag operator+(const ResourceBag& a, const ResourceBag& b);

    // B5. 모든 자원이 other 이상인가 (제작 재료가 충분한가)
    bool covers(const ResourceBag& other) const;

    size_t kinds() const
    {
        return _counts.size();
    }

private:
    map<string, int> _counts;
};
