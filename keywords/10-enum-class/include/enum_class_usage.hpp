#pragma once

// [10] enum-class — 과제 (src/enum_class_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언과 열거형 정의는 바꾸지 않는다
// - 열거형 ↔ 정수 변환은 static_cast 로 한다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

enum class ItemGrade : uint8_t
{
    Common,
    Rare,
    Epic,
    Legendary
};

// A1. "Common", "Rare", "Epic", "Legendary"
// - switch 로 모든 열거자를 처리한다. default 를 쓰지 않는다 (열거자가 늘면 경고로 알 수 있게)
const char* grade_name(ItemGrade grade);

// A2. grade_name 의 반대. 대소문자까지 같아야 한다. 성공하면 out 에 넣고 true, 아니면 out 은 그대로 false
bool parse_grade(const string& text, ItemGrade& out);

// A3. 한 단계 높은 등급. Legendary 는 Legendary
// - 기반 타입 값으로 계산한다 (switch 금지)
ItemGrade next_grade(ItemGrade grade);

// ---- B. 응용: 길드 권한 비트 플래그 ----

enum class Permission : uint32_t
{
    None = 0,
    Chat = 1u << 0,
    Trade = 1u << 1,
    Invite = 1u << 2,
    Kick = 1u << 3,
    Disband = 1u << 4
};

// B1. 비트 연산자. 기반 타입(uint32_t)으로 바꿔 계산하고 Permission 으로 돌려준다
Permission operator|(Permission a, Permission b);
Permission operator&(Permission a, Permission b);
Permission operator~(Permission a);  // 정의된 플래그(Chat ~ Disband) 안에서만 뒤집는다
Permission& operator|=(Permission& a, Permission b);
Permission& operator&=(Permission& a, Permission b);

// B2. set 이 flags 의 비트를 모두 가지고 있으면 true. flags 가 None 이면 true
bool has_all(Permission set, Permission flags);

enum class GuildRole
{
    Member,
    Officer,
    Leader
};

// B3. 역할별 권한. switch 로 모든 열거자를 처리하고 default 를 쓰지 않는다
// - Member: Chat
// - Officer: Chat, Trade, Invite, Kick
// - Leader: 모든 권한
Permission role_permissions(GuildRole role);
