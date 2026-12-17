// [11] override-final — 구현

#include "override_usage.hpp"

int Goblin::attack_damage(long level) const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

string Goblin::type_name()
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

void Goblin::on_hit(int amount) const
{
    // TODO: 구현하세요
}

unique_ptr<Monster> Goblin::clone() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

void Goblin::heal(double ratio)
{
    // TODO: 구현하세요
}

int Slime::attack_damage(int level) const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

string Slime::type_name() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

unique_ptr<Monster> Slime::clone() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

int Boss::attack_damage(int level) const
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

string Boss::type_name() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

unique_ptr<Monster> Boss::clone() const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

unique_ptr<Monster> Spawner::spawn(const string& type) const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

string Spawner::damage_report(int level) const
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
