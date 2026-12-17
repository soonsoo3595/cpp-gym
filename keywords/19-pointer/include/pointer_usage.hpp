#pragma once

// [19] pointer — 과제 (src/pointer_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 배열은 포인터와 포인터 산술로 다룬다 (인덱스 연산자 [] 금지, vector·string 으로 옮기지 않는다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. [begin, end) 의 합. 전제: begin <= end (같으면 빈 범위)
long long sum_range(const int* begin, const int* end);

// A2. data[0, size) 에서 value 인 첫 원소의 포인터 (그 원소를 바꿀 수 있다). 없으면 nullptr
int* find_value(int* data, size_t size, int value);

// A3. 널 문자로 끝나는 C 문자열에서 공백(' ')으로 나뉜 단어 수. text 가 nullptr 이면 0
size_t count_words(const char* text);

struct Node
{
    int value;
    Node* next;
};

// A4. 단방향 연결 리스트에서 value 인 노드를 모두 delete 하고 이어 붙인다
// - 이중 포인터(Node**)로 "가리키는 자리"를 따라가서, 맨 앞 노드를 특별히 다루지 않는다
void remove_all(Node** head, int value);

// ---- B. 응용: 명령 디스패치 표 ----

// 함수 포인터 타입
using BinaryOp = int (*)(int, int);

inline int add_op(int a, int b)
{
    return a + b;
}

inline int sub_op(int a, int b)
{
    return a - b;
}

inline int mul_op(int a, int b)
{
    return a * b;
}

// B1. "+", "-", "*" 에 맞는 함수 포인터. 없으면 nullptr
BinaryOp find_op(const string& symbol);

class Character
{
public:
    void heal(int amount)
    {
        _hp += amount;
    }

    void damage(int amount)
    {
        _hp -= amount;
    }

    void gain_exp(int amount)
    {
        _exp += amount;
    }

    int hp() const
    {
        return _hp;
    }

    int exp() const
    {
        return _exp;
    }

private:
    int _hp = 100;
    int _exp = 0;
};

// 멤버 함수 포인터 타입
using CharacterAction = void (Character::*)(int);

// B2. "heal", "damage", "exp" 에 맞는 Character 의 멤버 함수 포인터. 없으면 nullptr
// - 이름 → 멤버 함수 포인터 표(정적 배열)를 두고 찾는다
CharacterAction find_action(const string& name);

// B3. "이름 수치" 형식의 명령을 실행하고 true. 이름을 모르거나 형식이 틀리면 false (character 그대로)
// - find_action 으로 얻은 멤버 함수 포인터를 (character.*action)(amount) 로 부른다
bool run_command(Character& character, const string& command);
