// [35] exception — 구현

#include "exception_usage.hpp"

int parse_positive(const string& text)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

ConfigError::ConfigError(int line, const string& message) : runtime_error(message), _line(line)
{
    // TODO: 구현하세요 (what() 이 "line N: message" 가 되도록 초기화 목록을 고친다)
}

string classify(const function<void()>& work)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

void Inventory::add_all(const vector<Item>& items)
{
    // TODO: 구현하세요
}

ScopeGuard::ScopeGuard(function<void()> action)
{
    // TODO: 구현하세요
}

ScopeGuard::~ScopeGuard()
{
    // TODO: 구현하세요
}

void ScopeGuard::dismiss()
{
    // TODO: 구현하세요
}

void trade(Inventory& from, Inventory& to, const string& item_name)
{
    // TODO: 구현하세요
}
