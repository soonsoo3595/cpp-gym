#pragma once

// [04] constexpr — 과제 (src/constexpr_usage_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언과 inline 구현은 바꾸지 않는다
// - 모든 과제 함수는 constexpr 이고 컴파일 때 계산될 수 있어야 한다 (테스트가 상수 표현식으로 쓴다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. n KiB 의 바이트 수 (n * 1024)
constexpr int kibibytes(int n);

// A2. value 에서 1 인 비트 수. 반복문으로 센다 (C++14 constexpr)
constexpr int count_bits(unsigned int value);

// A3. value 이상인 가장 작은 2의 거듭제곱. value == 0 이면 1. 전제: 결과가 size_t 범위 안
constexpr size_t next_power_of_two(size_t value);

// A4. constexpr 생성자와 멤버 함수를 가진 2차원 정수 벡터
class Vec2
{
public:
    constexpr Vec2(int x, int y) : _x(x), _y(y)
    {
    }

    constexpr int x() const
    {
        return _x;
    }

    constexpr int y() const
    {
        return _y;
    }

    // A4. 두 벡터의 합
    constexpr Vec2 plus(Vec2 other) const;

    // A4. 내적 x*x' + y*y'
    constexpr int dot(Vec2 other) const;

private:
    int _x;
    int _y;
};

// ---- B. 응용: 문자열 명령 해시 ----

// B1. FNV-1a 32비트 해시. 널 문자 전까지 읽는다
// - hash = 2166136261u 로 시작, 바이트마다 hash ^= 바이트(unsigned char); hash *= 16777619u
// - 계산은 uint32_t 로 한다 (넘치면 버리는 것이 정의된 동작)
constexpr uint32_t fnv1a(const char* text);

enum class Command
{
    Unknown,
    Move,
    Attack,
    Chat,
    Logout
};

// B2. "move", "attack", "chat", "logout" 을 Command 로 바꾼다. 나머지는 Unknown
// - switch (fnv1a(text)) 의 case 레이블에 fnv1a("move") 같은 상수 표현식을 쓴다
// - 해시가 우연히 같은 다른 문자열을 걸러내려고 case 안에서 문자열도 비교한다
inline Command parse_command(const char* text);

#include "constexpr_usage_impl.hpp"
