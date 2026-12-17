// [10] enum-class — 구현

#include "enum_class_usage.hpp"

const char* grade_name(ItemGrade grade)
{
    // TODO: 구현하세요
    return "";  // 임시 반환값
}

bool parse_grade(const string& text, ItemGrade& out)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

ItemGrade next_grade(ItemGrade grade)
{
    // TODO: 구현하세요
    return ItemGrade::Common;  // 임시 반환값
}

Permission operator|(Permission a, Permission b)
{
    // TODO: 구현하세요
    return Permission::None;  // 임시 반환값
}

Permission operator&(Permission a, Permission b)
{
    // TODO: 구현하세요
    return Permission::None;  // 임시 반환값
}

Permission operator~(Permission a)
{
    // TODO: 구현하세요
    return Permission::None;  // 임시 반환값
}

Permission& operator|=(Permission& a, Permission b)
{
    // TODO: 구현하세요
    return a;
}

Permission& operator&=(Permission& a, Permission b)
{
    // TODO: 구현하세요
    return a;
}

bool has_all(Permission set, Permission flags)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

Permission role_permissions(GuildRole role)
{
    // TODO: 구현하세요
    return Permission::None;  // 임시 반환값
}
