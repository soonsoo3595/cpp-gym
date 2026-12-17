// [40] iterator — 구현

#include "iterator_usage.hpp"

vector<int> read_ints(istream& in)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

string join_ints(const vector<int>& values, const string& separator)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

list<int> reversed_list(const vector<int>& values)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

AliveView::Iterator::Iterator(vector<Unit>::iterator current, vector<Unit>::iterator end) : _current(current), _end(end)
{
    // TODO: 구현하세요
}

Unit& AliveView::Iterator::operator*() const
{
    // TODO: 구현하세요
    return *_current;  // 임시 반환값 (테스트는 begin != end 를 먼저 확인한다)
}

Unit* AliveView::Iterator::operator->() const
{
    // TODO: 구현하세요
    return nullptr;  // 임시 반환값
}

AliveView::Iterator& AliveView::Iterator::operator++()
{
    // TODO: 구현하세요
    return *this;
}

AliveView::Iterator AliveView::Iterator::operator++(int)
{
    // TODO: 구현하세요
    return *this;  // 임시 반환값
}

bool AliveView::Iterator::operator==(const Iterator& other) const
{
    // TODO: 구현하세요
    return true;  // 임시 반환값 (true 로 두어 스텁에서 순회가 바로 끝나게 한다)
}

bool AliveView::Iterator::operator!=(const Iterator& other) const
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

AliveView::Iterator AliveView::begin() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

AliveView::Iterator AliveView::end() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
