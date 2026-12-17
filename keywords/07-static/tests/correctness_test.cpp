// [07] static — 정답 테스트
// 상태가 프로세스 전체에 남으므로, 테스트 순서와 상관없이 "직전 값과의 차이"로 확인한다.

#include <gtest/gtest.h>

#include "static_usage.hpp"

// ---- A1. next_request_id ----

TEST(NextRequestId, IncreasesByOne)
{
    const int first = next_request_id();
    const int second = next_request_id();
    const int third = next_request_id();
    EXPECT_GE(first, 1);
    EXPECT_EQ(second, first + 1);
    EXPECT_EQ(third, first + 2);
}

// ---- A2. default_config ----

TEST(DefaultConfig, CreatedOnceAndShared)
{
    const Config& a = default_config();
    const int created = Config::construct_count();
    const Config& b = default_config();
    const Config& c = default_config();

    EXPECT_EQ(&a, &b);
    EXPECT_EQ(&a, &c);
    EXPECT_EQ(Config::construct_count(), created);
    EXPECT_EQ(a.max_players, 100);
    EXPECT_EQ(a.tick_rate, 30);
}

// ---- A3. Temperature ----

TEST(Temperature, FromCelsius)
{
    const Temperature boiling = Temperature::from_celsius(100.0);
    EXPECT_DOUBLE_EQ(boiling.celsius(), 100.0);
    EXPECT_DOUBLE_EQ(boiling.fahrenheit(), 212.0);
}

TEST(Temperature, FromFahrenheit)
{
    const Temperature freezing = Temperature::from_fahrenheit(32.0);
    EXPECT_DOUBLE_EQ(freezing.celsius(), 0.0);
    const Temperature minus40 = Temperature::from_fahrenheit(-40.0);
    EXPECT_DOUBLE_EQ(minus40.celsius(), -40.0);
    const Temperature body = Temperature::from_fahrenheit(98.6);
    EXPECT_NEAR(body.celsius(), 37.0, 1e-9);
}

TEST(Temperature, NotConstructibleFromDouble)
{
    EXPECT_FALSE((is_constructible<Temperature, double>::value));
}

// ---- B1. Session ----

TEST(Session, CountsLiveSessions)
{
    const int before = Session::active_count();
    {
        Session a;
        EXPECT_EQ(Session::active_count(), before + 1);
        {
            Session b;
            Session c;
            EXPECT_EQ(Session::active_count(), before + 3);
        }
        EXPECT_EQ(Session::active_count(), before + 1);
    }
    EXPECT_EQ(Session::active_count(), before);
}

TEST(Session, IdsIncreaseAndAreNotReused)
{
    int firstId = 0;
    {
        Session first;
        firstId = first.id();
        EXPECT_GE(firstId, 1);
    }
    Session second;
    Session third;
    EXPECT_EQ(second.id(), firstId + 1);
    EXPECT_EQ(third.id(), firstId + 2);
}

TEST(Session, HeapSessionsCountToo)
{
    const int before = Session::active_count();
    unique_ptr<Session> session = make_unique<Session>();
    EXPECT_EQ(Session::active_count(), before + 1);
    session.reset();
    EXPECT_EQ(Session::active_count(), before);
}

// ---- B2. component_type_id ----

TEST(ComponentTypeId, ConsecutivePerNewType)
{
    struct Position
    {
    };
    struct Velocity
    {
    };
    struct Health
    {
    };

    const int position = component_type_id<Position>();
    const int velocity = component_type_id<Velocity>();
    const int health = component_type_id<Health>();
    EXPECT_GE(position, 0);
    EXPECT_EQ(velocity, position + 1);
    EXPECT_EQ(health, position + 2);
}

TEST(ComponentTypeId, SameTypeSameId)
{
    struct Sprite
    {
    };
    const int first = component_type_id<Sprite>();
    EXPECT_EQ(component_type_id<Sprite>(), first);
    EXPECT_EQ(component_type_id<Sprite>(), first);
    EXPECT_NE(component_type_id<int>(), component_type_id<double>());
    EXPECT_EQ(component_type_id<int>(), component_type_id<int>());
}
