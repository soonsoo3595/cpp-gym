#pragma once

// [07] static — 과제 (src/static_usage.cpp, src/static_usage_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 전역 변수와 네임스페이스 범위 변수를 새로 만들지 않는다. 상태는 각 과제에 적힌 static 으로 둔다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. static 지역 변수. 부를 때마다 1, 2, 3, ... 을 돌려준다
int next_request_id();

struct Config
{
    Config() : max_players(100), tick_rate(30)
    {
        ++construct_count();
    }

    // 지금까지 만들어진 Config 수
    static int& construct_count()
    {
        static int count = 0;
        return count;
    }

    int max_players;
    int tick_rate;
};

// A2. static 지역 변수. 처음 부를 때 한 번만 만든 Config 를 돌려준다. 이후에는 같은 객체
const Config& default_config();

// 온도. 이름 붙은 생성 함수로만 만든다. 화씨 = 섭씨 × 9 / 5 + 32
class Temperature
{
public:
    // A3. static 멤버 함수. 섭씨·화씨 값으로 만든다
    static Temperature from_celsius(double celsius);
    static Temperature from_fahrenheit(double fahrenheit);

    double celsius() const
    {
        return _celsius;
    }

    double fahrenheit() const
    {
        return _celsius * 9.0 / 5.0 + 32.0;
    }

private:
    explicit Temperature(double celsius) : _celsius(celsius)
    {
    }

    double _celsius;
};

// ---- B. 응용: 세션 수 세기와 컴포넌트 타입 ID ----

// 서버 접속 세션. 만들어질 때 번호를 받고, 살아 있는 세션 수를 클래스가 센다
class Session
{
public:
    // B1. _nextId 로 번호를 받고(1, 2, 3, ... 지워진 번호는 다시 쓰지 않는다) _activeCount 를 1 늘린다
    Session();
    // B1. _activeCount 를 1 줄인다
    ~Session();

    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    int id() const
    {
        return _id;
    }

    // B1. 지금 살아 있는 Session 수
    static int active_count();

private:
    int _id;
    static int _nextId;       // 정의는 src/static_usage.cpp
    static int _activeCount;  // 정의는 src/static_usage.cpp
};

// B2. 타입마다 다른 번호. 처음 불린 순서대로 0, 1, 2, ... 같은 타입은 항상 같은 번호
// - 템플릿 함수의 static 지역 변수로 타입별 번호를 기억한다
// - 다음 번호는 next_component_index() 의 static 지역 변수에서 받는다
int next_component_index();

template <typename T>
int component_type_id();

#include "static_usage_impl.hpp"
