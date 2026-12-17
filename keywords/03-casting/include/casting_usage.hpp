#pragma once

// [03] casting — 과제 (src/casting_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - C 스타일 캐스트 (T)x 와 함수형 캐스트 T(x) 로 형 변환하지 않는다. 각 과제에 적힌 C++ 캐스트를 쓴다
// - 성능 요구 없음

// ---- 주어진 도구 ----

class GameObject
{
public:
    explicit GameObject(string name) : _name(move(name))
    {
    }

    virtual ~GameObject() = default;

    const string& name() const
    {
        return _name;
    }

private:
    string _name;
};

// 피해를 받을 수 있는 것 (GameObject 와 따로 있는 인터페이스)
class Damageable
{
public:
    virtual ~Damageable() = default;
    virtual void take_damage(int amount) = 0;
};

class Monster : public GameObject, public Damageable
{
public:
    Monster(string name, int hp) : GameObject(move(name)), _hp(hp)
    {
    }

    void take_damage(int amount) override
    {
        _hp -= amount;
    }

    int hp() const
    {
        return _hp;
    }

private:
    int _hp;
};

class Boss : public Monster
{
public:
    Boss(string name, int hp) : Monster(move(name), hp)
    {
    }
};

class Npc : public GameObject
{
public:
    explicit Npc(string name) : GameObject(move(name))
    {
    }
};

// 상자는 몬스터가 아니지만 부술 수 있다
class Crate : public GameObject, public Damageable
{
public:
    Crate() : GameObject("crate")
    {
    }

    void take_damage(int amount) override
    {
        _broken = _broken || amount > 0;
    }

    bool broken() const
    {
        return _broken;
    }

private:
    bool _broken = false;
};

// 옛 C 라이브러리 함수: 내용을 바꾸지 않지만 const 가 아닌 포인터를 받는다
inline int legacy_checksum(char* text, size_t length)
{
    int sum = 0;
    for (size_t i = 0; i < length; ++i)
    {
        sum += static_cast<unsigned char>(text[i]);
    }
    return sum;
}

// ---- A. 동작 익히기 ----

// A1. static_cast. 명중률 hits / attempts 를 실수로 계산한다 (정수 나눗셈 금지). 전제: attempts > 0
double hit_rate(int hits, int attempts);

// A2. dynamic_cast (포인터). Monster 이거나 Monster 에서 파생된 객체 수. nullptr 원소는 세지 않는다
int count_monsters(const vector<unique_ptr<GameObject>>& objects);

// A3. dynamic_cast (참조). object 를 Monster& 로 돌려준다. Monster 가 아니면 bad_cast
Monster& as_monster(GameObject& object);

// A4. const_cast. legacy_checksum 으로 text 의 체크섬을 구한다. text 를 복사하지 않는다
int checksum(const string& text);

// ---- B. 응용: 게임 오브젝트 처리와 패킷 직렬화 ----

// B1. dynamic_cast (교차 캐스트). Damageable 을 구현한 객체마다 take_damage(amount). 나머지는 건드리지 않는다
// - 반환: 피해를 준 객체 수
int damage_all(vector<unique_ptr<GameObject>>& objects, int amount);

struct PacketHeader
{
    uint16_t size;
    uint16_t id;
};

// B2. reinterpret_cast. header 의 메모리를 그대로 out 끝에 sizeof(PacketHeader) 바이트 붙인다
void write_header(const PacketHeader& header, vector<unsigned char>& out);

// B3. bytes 에서 sizeof(PacketHeader) 바이트를 읽어 PacketHeader 로 돌려준다
// - bytes 는 정렬되지 않은 주소일 수 있다
// - bytes 를 PacketHeader* 로 reinterpret_cast 해서 역참조하지 않는다. memcpy 로 복사한다
PacketHeader read_header(const unsigned char* bytes);
