// [31] chrono — 정답 테스트

#include <gtest/gtest.h>

#include "chrono_usage.hpp"

// ---- A1. format_hms ----

TEST(FormatHms, Fields)
{
    EXPECT_EQ(format_hms(milliseconds(3723004)), "01:02:03.004");
    EXPECT_EQ(format_hms(milliseconds(0)), "00:00:00.000");
    EXPECT_EQ(format_hms(milliseconds(59999)), "00:00:59.999");
    EXPECT_EQ(format_hms(hours(100)), "100:00:00.000");
    EXPECT_EQ(format_hms(minutes(61) + milliseconds(5)), "01:01:00.005");
}

// ---- A2. average_ms ----

TEST(AverageMs, FloatingDuration)
{
    const duration<double, milli> avg = average_ms({microseconds(1000), microseconds(2000), microseconds(4000)});
    EXPECT_NEAR(avg.count(), 7.0 / 3.0, 1e-9);
    EXPECT_DOUBLE_EQ(average_ms({microseconds(1500)}).count(), 1.5);
    EXPECT_DOUBLE_EQ(average_ms({}).count(), 0.0);
}

// ---- A3. round_to_seconds ----

TEST(RoundToSeconds, HalfAwayFromZero)
{
    EXPECT_EQ(round_to_seconds(milliseconds(1500)), seconds(2));
    EXPECT_EQ(round_to_seconds(milliseconds(1499)), seconds(1));
    EXPECT_EQ(round_to_seconds(milliseconds(2500)), seconds(3));
    EXPECT_EQ(round_to_seconds(milliseconds(-1500)), seconds(-2));
    EXPECT_EQ(round_to_seconds(milliseconds(-1499)), seconds(-1));
    EXPECT_EQ(round_to_seconds(milliseconds(999)), seconds(1));  // duration_cast 는 버림이라 0 이 된다
    EXPECT_EQ(round_to_seconds(milliseconds(0)), seconds(0));
}

// ---- A4. measure ----

TEST(Measure, SteadyClock)
{
    const nanoseconds took = measure([]() { this_thread::sleep_for(milliseconds(30)); });
    EXPECT_GE(took, milliseconds(25));
    EXPECT_LT(took, seconds(5));

    int calls = 0;
    measure([&calls]() { ++calls; });
    EXPECT_EQ(calls, 1);
    EXPECT_THROW(measure([]() { throw runtime_error("boom"); }), runtime_error);
}

// ---- B1·B2. Cooldown ----

TEST(Cooldown, UseAndWait)
{
    const Clock::time_point t0 = Clock::now();
    Cooldown dash(milliseconds(500));
    EXPECT_EQ(dash.remaining(t0), milliseconds(0));
    EXPECT_TRUE(dash.try_use(t0));
    EXPECT_EQ(dash.remaining(t0 + milliseconds(200)), milliseconds(300));
    EXPECT_FALSE(dash.try_use(t0 + milliseconds(499)));
    EXPECT_TRUE(dash.try_use(t0 + milliseconds(500)));  // 정확히 끝난 시각
    EXPECT_EQ(dash.remaining(t0 + milliseconds(600)), milliseconds(400));
    EXPECT_EQ(dash.remaining(t0 + seconds(10)), milliseconds(0));
}

TEST(Cooldown, FailedUseDoesNotRestart)
{
    const Clock::time_point t0 = Clock::now();
    Cooldown skill(seconds(1));
    EXPECT_TRUE(skill.try_use(t0));
    EXPECT_FALSE(skill.try_use(t0 + milliseconds(900)));
    EXPECT_TRUE(skill.try_use(t0 + milliseconds(1000)));
}

TEST(Cooldown, RemainingRoundsUp)
{
    const Clock::time_point t0 = Clock::now();
    Cooldown skill(milliseconds(10));
    skill.try_use(t0);
    // 9.5ms 남았을 때 0 으로 버리면 "쓸 수 있다"처럼 보인다
    EXPECT_EQ(skill.remaining(t0 + microseconds(500)), milliseconds(10));
    EXPECT_EQ(skill.remaining(t0 + microseconds(9999)), milliseconds(1));
}

// ---- B3. advance_fixed_step ----

TEST(AdvanceFixedStep, SplitsIntoSteps)
{
    const nanoseconds step = milliseconds(16);
    StepResult r = advance_fixed_step(nanoseconds(0), milliseconds(40), step, 5);
    EXPECT_EQ(r.steps, 2);
    EXPECT_EQ(r.leftover, milliseconds(8));

    r = advance_fixed_step(r.leftover, milliseconds(10), step, 5);
    EXPECT_EQ(r.steps, 1);
    EXPECT_EQ(r.leftover, milliseconds(2));

    r = advance_fixed_step(milliseconds(2), milliseconds(5), step, 5);
    EXPECT_EQ(r.steps, 0);
    EXPECT_EQ(r.leftover, milliseconds(7));
}

TEST(AdvanceFixedStep, ClampsSpiral)
{
    const StepResult r = advance_fixed_step(nanoseconds(0), seconds(2), milliseconds(16), 5);
    EXPECT_EQ(r.steps, 5);
    EXPECT_EQ(r.leftover, nanoseconds(0));
}
