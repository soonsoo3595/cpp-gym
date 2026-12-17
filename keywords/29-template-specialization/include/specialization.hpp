#pragma once

// [29] template-specialization — 과제 (src/specialization_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 타입마다 다른 동작은 특수화(완전·부분)로 만든다. 기본 템플릿 안에서 if 나 type_traits 로 나누지 않는다
// - 특수화는 src/specialization_impl.hpp 에 추가한다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 완전 특수화: TypeName<int>, <double>, <bool>, <string> 의 name() 은 "int", "double", "bool", "string"
//     기본 템플릿은 "unknown"
// A2. 부분 특수화: TypeName<T*> 는 TypeName<T>::name() + "*", TypeName<vector<T>> 는 "vector<" + 원소 이름 + ">"
//     예: TypeName<vector<int*>>::name() == "vector<int*>"
template <typename T>
struct TypeName
{
    static string name()
    {
        return "unknown";
    }
};

// A3. Fibonacci<N>::value: N 번째 피보나치 수 (0 → 0, 1 → 1, 10 → 55). 컴파일 시간 상수 (unsigned long long)
//     재귀를 멈추는 것은 완전 특수화다
template <unsigned N>
struct Fibonacci;

// A4. RemoveAllPointers<T>::type: 포인터를 모두 벗긴 타입 (int*** → int, const char* const* → const char)
template <typename T>
struct RemoveAllPointers;

// ---- B. 응용: 키 해시, 패킷 특성, 설정 값 읽기 ----

// 아이템 키: 아이템 번호 + 강화 단계
struct ItemKey
{
    int itemId;
    int enhance;

    bool operator==(const ItemKey& other) const
    {
        return itemId == other.itemId && enhance == other.enhance;
    }
};

// B1. hash<ItemKey> 를 특수화해서 unordered_map<ItemKey, ...> 를 해시 인자 없이 쓸 수 있게 한다
//     itemId 와 enhance 가 다르면 해시도 대부분 달라야 한다 (둘을 섞는다)

struct LoginPacket
{
    string account;
};

struct MovePacket
{
    int x;
    int y;
};

struct ChatPacket
{
    string text;
};

// B2. PacketTraits<P>: 패킷 타입마다 컴파일 시간 id (uint16_t) 와 이름
//     LoginPacket: 1, "Login"   MovePacket: 2, "Move"   ChatPacket: 3, "Chat"
//     - static constexpr uint16_t id; static const char* name();
//     - 등록하지 않은 패킷 타입은 컴파일 에러 (기본 템플릿은 정의하지 않는다)
template <typename P>
struct PacketTraits;

// PacketTraits 를 쓰는 헤더 만들기 (AI 구현)
struct PacketHeader
{
    uint16_t id;
    string name;
};

template <typename P>
PacketHeader make_header(const P&)
{
    return PacketHeader{PacketTraits<P>::id, PacketTraits<P>::name()};
}

// B3. parse_value<T>(text): 설정 문자열을 T 로. 함수 템플릿의 완전 특수화로 int, double, bool, string 을 만든다
//     - int, double: 전체가 숫자여야 한다. 아니면 invalid_argument
//     - bool: "true" / "false" 만. 아니면 invalid_argument
//     - string: 그대로
//     - 그 밖의 타입은 쓸 수 없다 (기본 템플릿은 선언만 한다)
template <typename T>
T parse_value(const string& text);

#include "specialization_impl.hpp"
