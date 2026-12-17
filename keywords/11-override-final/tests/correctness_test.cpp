// [11] override-final — 정답 테스트
// 기반 클래스 참조로 불러서 실제로 재정의됐는지 확인한다.

#include <gtest/gtest.h>

#include "override_usage.hpp"

// ---- A1. Goblin 재정의 ----

TEST(Goblin, OverridesThroughBaseReference)
{
    Goblin goblin;
    Monster& monster = goblin;
    EXPECT_EQ(monster.attack_damage(3), 6);
    EXPECT_EQ(monster.type_name(), "goblin");
    monster.on_hit(10);
    EXPECT_EQ(monster.hp(), 80);
}

// ---- A2. Slime final ----

TEST(Slime, FinalAndOverrides)
{
    EXPECT_TRUE(is_final<Slime>::value);
    EXPECT_FALSE(is_final<Goblin>::value);

    Slime slime;
    Monster& monster = slime;
    EXPECT_EQ(monster.attack_damage(50), 1);
    EXPECT_EQ(monster.type_name(), "slime");
    monster.on_hit(10);
    EXPECT_EQ(monster.hp(), 90);  // Monster::on_hit 그대로
}

TEST(Boss, Overrides)
{
    Boss boss;
    Monster& monster = boss;
    EXPECT_EQ(monster.attack_damage(3), 30);
    EXPECT_EQ(monster.type_name(), "boss");
}

// ---- A3. clone ----

TEST(Clone, ReturnsSameDynamicType)
{
    Goblin goblin;
    goblin.on_hit(5);  // hp 90
    const unique_ptr<Monster> copy = static_cast<const Monster&>(goblin).clone();
    ASSERT_NE(copy, nullptr);
    EXPECT_NE(dynamic_cast<Goblin*>(copy.get()), nullptr);
    EXPECT_EQ(copy->hp(), 90);

    const Slime slime;
    const unique_ptr<Monster> slimeCopy = slime.clone();
    ASSERT_NE(slimeCopy, nullptr);
    EXPECT_NE(dynamic_cast<Slime*>(slimeCopy.get()), nullptr);

    const Boss boss;
    const unique_ptr<Monster> bossCopy = boss.clone();
    ASSERT_NE(bossCopy, nullptr);
    EXPECT_NE(dynamic_cast<Boss*>(bossCopy.get()), nullptr);
}

// ---- A4. using 으로 가려진 heal(int) 살리기 ----

TEST(Goblin, BothHealOverloads)
{
    Goblin goblin;
    goblin.on_hit(30);  // hp 40
    goblin.heal(5);     // Monster::heal(int)
    EXPECT_EQ(goblin.hp(), 45);
    goblin.heal(0.5);   // Goblin::heal(double)
    EXPECT_EQ(goblin.hp(), 95);
}

// ---- B1. Spawner::spawn ----

static Spawner make_spawner()
{
    Spawner spawner;
    spawner.add_prototype(make_unique<Goblin>());
    spawner.add_prototype(make_unique<Slime>());
    spawner.add_prototype(make_unique<Boss>());
    return spawner;
}

TEST(Spawner, SpawnsIndependentCopies)
{
    const Spawner spawner = make_spawner();
    unique_ptr<Monster> first = spawner.spawn("goblin");
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->type_name(), "goblin");
    first->on_hit(10);
    EXPECT_EQ(first->hp(), 80);

    const unique_ptr<Monster> second = spawner.spawn("goblin");
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->hp(), 100);  // 원형은 그대로
    EXPECT_NE(first.get(), second.get());
}

TEST(Spawner, UnknownTypeIsNull)
{
    const Spawner spawner = make_spawner();
    EXPECT_EQ(spawner.spawn("dragon"), nullptr);
    const Spawner empty;
    EXPECT_EQ(empty.spawn("goblin"), nullptr);
}

// ---- B2. Spawner::damage_report ----

TEST(Spawner, DamageReportInNameOrder)
{
    const Spawner spawner = make_spawner();
    EXPECT_EQ(spawner.damage_report(3), "boss:30,goblin:6,slime:1");
    EXPECT_EQ(Spawner().damage_report(3), "");
}
