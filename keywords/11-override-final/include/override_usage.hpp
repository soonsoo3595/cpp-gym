#pragma once

// [11] override-final — 과제 (TODO(선언) 은 이 헤더에서, 나머지 TODO 는 src/override_usage.cpp 에서)
// 공통 조건
// - Monster 와 Spawner 의 데이터 멤버, Monster 의 선언과 inline 구현은 바꾸지 않는다
// - 재정의하는 함수에는 모두 override 를 붙인다
// - 성능 요구 없음

class Monster
{
public:
    virtual ~Monster() = default;

    virtual int attack_damage(int level) const
    {
        return level;
    }

    virtual string type_name() const
    {
        return "monster";
    }

    virtual void on_hit(int amount)
    {
        _hp -= amount;
    }

    void heal(int amount)
    {
        _hp += amount;
    }

    virtual unique_ptr<Monster> clone() const = 0;

    int hp() const
    {
        return _hp;
    }

protected:
    int _hp = 100;
};

// ---- A. 동작 익히기 ----

// A1. TODO(선언): 아래 세 함수는 Monster 의 가상 함수를 재정의해야 한다
// - 각각 override 를 붙이고, 컴파일 에러가 나는 시그니처를 Monster 와 맞게 고친다 (src 도 함께)
// - attack_damage: level * 2 / type_name: "goblin" / on_hit: amount 의 2배만큼 _hp 가 준다
// A3. clone: 자신과 같은 Goblin 을 make_unique 로 복사해 돌려준다
// A4. TODO(선언): Goblin 에서도 Monster::heal(int) 를 부를 수 있게 한다 (heal(5) 는 _hp += 5)
// - heal(double ratio): _hp 를 최대 100 의 ratio 비율만큼 늘린다 (_hp += static_cast<int>(100 * ratio))
class Goblin : public Monster
{
public:
    int attack_damage(long level) const;
    string type_name();
    void on_hit(int amount) const;
    unique_ptr<Monster> clone() const override;

    void heal(double ratio);
};

// A2. TODO(선언): Slime 을 상속할 수 없게 한다
// - attack_damage: 항상 1 / type_name: "slime" / on_hit 은 재정의하지 않는다
// A3. clone: 자신과 같은 Slime 을 복사해 돌려준다
class Slime : public Monster
{
public:
    int attack_damage(int level) const override;
    string type_name() const override;
    unique_ptr<Monster> clone() const override;
};

// Boss 를 상속한 클래스가 attack_damage 를 바꾸지 못하게 final 로 막아 두었다
// - attack_damage: level * 10 / type_name: "boss"
// A3. clone: 자신과 같은 Boss 를 복사해 돌려준다
class Boss : public Monster
{
public:
    int attack_damage(int level) const final;
    string type_name() const override;
    unique_ptr<Monster> clone() const override;
};

// ---- B. 응용: 원형을 복제하는 몬스터 스포너 ----

class Spawner
{
public:
    // type_name() 을 이름으로 원형을 등록한다. 같은 이름이면 바꾼다
    void add_prototype(unique_ptr<Monster> prototype)
    {
        const string name = prototype->type_name();
        _prototypes[name] = move(prototype);
    }

    // B1. type 원형의 복제본을 돌려준다. 없으면 nullptr
    // - 원형과 복제본은 서로 독립이다 (복제본이 맞아도 원형의 hp 는 그대로)
    unique_ptr<Monster> spawn(const string& type) const;

    // B2. 각 원형의 "이름:attack_damage(level)" 를 이름 순서로 ',' 로 이어 붙인다. 원형이 없으면 ""
    // - 예: "boss:30,goblin:6,slime:1"
    string damage_report(int level) const;

private:
    map<string, unique_ptr<Monster>> _prototypes;
};
