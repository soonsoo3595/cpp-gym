// [36] default-delete — 구현

#include "default_delete.hpp"

SocketHandle::SocketHandle(SocketHandle&& other) noexcept : _id(other._id)
{
    // TODO: 구현하세요
}

SocketHandle& SocketHandle::operator=(SocketHandle&& other) noexcept
{
    // TODO: 구현하세요
    return *this;
}

void send_packet(uint16_t id)
{
    sent_ids().push_back(id);
}

vector<uint16_t>& sent_ids()
{
    static vector<uint16_t> ids;
    return ids;
}
