// [06] smart-pointer — 구현

#include "smart_pointer_usage.hpp"

unique_ptr<Item> make_item(string name)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

void transfer_item(vector<unique_ptr<Item>>& from, size_t index, vector<unique_ptr<Item>>& to)
{
    // TODO: 구현하세요
}

ConnectionPtr open_connection(int id)
{
    // TODO: 구현하세요
    return ConnectionPtr(nullptr, legacy_disconnect);  // 임시 반환값
}

shared_ptr<Texture> TextureCache::get(const string& name)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

size_t TextureCache::purge()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

void Party::add(shared_ptr<Member> member)
{
    // TODO: 구현하세요
}

string Member::party_name() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
