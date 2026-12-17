#pragma once

// [29] template-specialization — 구현 (include/specialization.hpp 맨 끝에서 include 된다)
// 특수화를 여기에 추가한다. 아래 정의들은 테스트가 컴파일되도록 둔 임시 코드다

// A1·A2: TypeName 특수화를 추가한다

// A3. TODO: 구현하세요 (임시: 모든 N 에서 0)
template <unsigned N>
struct Fibonacci
{
    static constexpr unsigned long long value = 0;
};

// A4. TODO: 구현하세요 (임시: T 그대로)
template <typename T>
struct RemoveAllPointers
{
    using type = T;
};

// B1. TODO: 구현하세요 (임시: 항상 0)
namespace std
{
template <>
struct hash<ItemKey>
{
    size_t operator()(const ItemKey& key) const
    {
        return 0;
    }
};
}  // namespace std

// B2. TODO: 구현하세요 (임시: 기본 템플릿을 정의해 둔다. 특수화를 만든 뒤 이 정의를 지운다)
template <typename P>
struct PacketTraits
{
    static constexpr uint16_t id = 0;

    static const char* name()
    {
        return "";
    }
};

// B3. TODO: 구현하세요 (임시: 기본 템플릿을 정의해 둔다. 특수화를 만든 뒤 이 정의를 지운다)
template <typename T>
T parse_value(const string& text)
{
    return T{};
}
