// [07] static — 구현

#include "static_usage.hpp"

// static 데이터 멤버의 정의 (C++14 는 클래스 밖에 한 번 정의해야 한다)
int Session::_nextId = 1;
int Session::_activeCount = 0;

int next_request_id()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

const Config& default_config()
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 객체를 둔다. 구현할 때 지운다
    static const Config placeholder;
    return placeholder;
}

Temperature Temperature::from_celsius(double celsius)
{
    // TODO: 구현하세요
    return Temperature(0.0);  // 임시 반환값
}

Temperature Temperature::from_fahrenheit(double fahrenheit)
{
    // TODO: 구현하세요
    return Temperature(0.0);  // 임시 반환값
}

Session::Session() : _id(0)
{
    // TODO: 구현하세요
}

Session::~Session()
{
    // TODO: 구현하세요
}

int Session::active_count()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

int next_component_index()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}
