// [03] casting — 구현

#include "casting_usage.hpp"

double hit_rate(int hits, int attempts)
{
    // TODO: 구현하세요
    return 0.0;  // 임시 반환값
}

int count_monsters(const vector<unique_ptr<GameObject>>& objects)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

Monster& as_monster(GameObject& object)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static Monster placeholder("placeholder", 0);
    return placeholder;
}

int checksum(const string& text)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

int damage_all(vector<unique_ptr<GameObject>>& objects, int amount)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

void write_header(const PacketHeader& header, vector<unsigned char>& out)
{
    // TODO: 구현하세요
}

PacketHeader read_header(const unsigned char* bytes)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
