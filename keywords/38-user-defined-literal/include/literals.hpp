#pragma once

// [38] user-defined-literal — 과제 (src/literals.cpp, src/literals_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - constexpr 로 선언된 리터럴은 컴파일 시간에 계산할 수 있어야 한다 (테스트가 상수 문맥에서 쓴다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// 월드 길이 (미터)
struct Meters
{
    double value;
};

// A1. 길이 리터럴: 5_m → 5 m, 1.5_km → 1500 m, 250_cm → 2.5 m. 정수판(unsigned long long)과 실수판(long double)을 모두 만든다
constexpr Meters operator"" _m(unsigned long long value);
constexpr Meters operator"" _m(long double value);
constexpr Meters operator"" _km(unsigned long long value);
constexpr Meters operator"" _km(long double value);
constexpr Meters operator"" _cm(unsigned long long value);

// A2. 바이트 수: 4_kib → 4096, 3_mib → 3145728 (size_t). 버퍼 크기·array 크기로 쓴다
constexpr size_t operator"" _kib(unsigned long long value);
constexpr size_t operator"" _mib(unsigned long long value);

// A3. 각도: 180_deg → 라디안 π (double). 정수판과 실수판
constexpr double kPi = 3.14159265358979323846;
constexpr double operator"" _deg(unsigned long long value);
constexpr double operator"" _deg(long double value);

// A4. 문자열 리터럴: "hello"_upper → "HELLO" (string). 영문 소문자만 바꾼다
string operator"" _upper(const char* text, size_t length);

// ---- B. 응용: 색상, 문자열 id, 이진 마스크 ----

struct Color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

// B1. 0xFF8800_rgb → {255, 136, 0}. 0xFFFFFF 보다 크면 out_of_range 를 throw 한다 (컴파일 시간 평가에서는 컴파일 에러가 된다)
constexpr Color operator"" _rgb(unsigned long long value);

// 문자열의 컴파일 시간 해시 id. 이벤트·애니메이션·리소스 이름을 정수로 비교·switch 하려고 쓴다
struct StringId
{
    uint32_t value;
};

// B2. FNV-1a 32비트: hash = 2166136261, 글자마다 hash ^= 글자(unsigned char), hash *= 16777619
// - "jump"_sid 는 런타임 hash_string_id("jump") 와 같다
constexpr StringId operator"" _sid(const char* text, size_t length);

// 런타임 비교용 (AI 구현: B2 와 같은 공식)
inline uint32_t hash_string_id(const string& text)
{
    uint32_t hash = 2166136261u;
    for (char c : text)
    {
        hash ^= static_cast<unsigned char>(c);
        hash *= 16777619u;
    }
    return hash;
}

// B3. 리터럴 연산자 템플릿: 숫자 글자를 이진수로 읽는다 (1011_bin → 11). '0', '1' 이 아닌 글자는 static_assert 로 막는다
// - 선언과 정의가 src/literals_impl.hpp 에 있다 (template <char... Digits> constexpr uint64_t operator"" _bin())

#include "literals_impl.hpp"
