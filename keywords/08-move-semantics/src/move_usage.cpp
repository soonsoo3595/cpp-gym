// [08] move semantics — 구현

#include "move_usage.hpp"

void append_moved(vector<string>& dest, vector<string>& source)
{
    // TODO: 구현하세요
}

void NameTag::set_name(string name)
{
    // TODO: 구현하세요
}

string NameTag::release_name()
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

string pop_longest(vector<string>& words)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

ByteBuffer::ByteBuffer(ByteBuffer&& other) noexcept
{
    // TODO: 구현하세요
}

ByteBuffer& ByteBuffer::operator=(ByteBuffer&& other) noexcept
{
    // TODO: 구현하세요
    return *this;
}

void ByteBuffer::swap(ByteBuffer& other) noexcept
{
    // TODO: 구현하세요
}

ByteBuffer& ByteBuffer::operator=(const ByteBuffer& other)
{
    // TODO: 구현하세요
    return *this;
}

void SendQueue::push(ByteBuffer&& buffer)
{
    // TODO: 구현하세요
}

ByteBuffer SendQueue::pop_front()
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
