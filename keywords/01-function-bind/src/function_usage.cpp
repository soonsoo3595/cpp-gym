// [01] function-bind — 구현

#include "function_usage.hpp"

int call_or(const function<int(int)>& f, int x, int fallback)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

function<int(int)> make_multiplier(int factor)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

function<int(int, int)> make_reversed_minus()
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

function<void(int)> make_accumulator(int& total)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

void PacketDispatcher::set_handler(int id, PacketHandler handler)
{
    // TODO: 구현하세요
}

bool PacketDispatcher::dispatch(int id, const string& payload) const
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

void ChatRoom::register_to(PacketDispatcher& dispatcher)
{
    // TODO: 구현하세요
}
