#pragma once

// [27] variadic-template — 과제 (src/variadic_template_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - C++14 범위에서 푼다 (fold expression 금지). 재귀 또는 배열 초기화 목록으로 인자를 펼친다
// - 받은 인자를 다른 함수에 넘길 때는 값 범주를 지킨다 (forward). 단 B3 은 아래 조건을 따른다
// - 도우미 함수·구조체는 src/variadic_template_impl.hpp 에 자유롭게 추가한다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 인자 개수. sizeof... 로. constexpr
template <typename... Args>
constexpr size_t count_args(const Args&... args);

// A2. sum_all(first, rest...): 왼쪽부터 차례로 더한 값 ((a + b) + c) + ... 인자는 1개 이상
// - 반환 타입은 그 식의 타입 (sum_all(1, 2.5) 는 double)
// - 반환 타입을 고쳐야 하므로 선언과 정의가 src/variadic_template_impl.hpp 에 함께 있다. 스텁의 반환 타입 T 는 임시다

// A3. args 를 값 범주 그대로 T 의 생성자에 넘겨 만든 unique_ptr<T> (C++14 make_unique 처럼)
template <typename T, typename... Args>
unique_ptr<T> make_object(Args&&... args);

// A4. f(arg) 를 인자마다 왼쪽부터 차례로 부르고 부른 횟수. 인자는 값 범주 그대로 f 에 넘긴다
template <typename F, typename... Args>
size_t call_for_each(F&& f, Args&&... args);

// ---- B. 응용: 로그 포맷, 엔티티 생성, 이벤트 신호 ----

// B1. pattern 의 "{}" 를 차례로 인자로 바꾼다. 인자는 ostringstream 에 << 로 쓴다 (bool 은 true/false)
// - "{}" 의 수와 인자 수가 다르면 invalid_argument
// - 예: format_log("{} hit {} for {}", "orc", "bob", 12) → "orc hit bob for 12"
template <typename... Args>
string format_log(const string& pattern, const Args&... args);

class Entity
{
public:
    virtual ~Entity() = default;
    virtual string kind() const = 0;
};

// 엔티티를 소유하는 월드
class World
{
public:
    // B2. args 를 값 범주 그대로 넘겨 T 를 만들어 소유하고, 만든 객체의 포인터를 돌려준다
    // - T 는 Entity 를 상속한다
    template <typename T, typename... Args>
    T* spawn(Args&&... args);

    size_t size() const
    {
        return _entities.size();
    }

    const Entity& at(size_t index) const
    {
        return *_entities.at(index);
    }

private:
    vector<unique_ptr<Entity>> _entities;
};

// 연결된 모든 슬롯을 부르는 이벤트 신호 (예: Signal<int, string> on_damaged)
template <typename... Args>
class Signal
{
public:
    using Slot = function<void(Args...)>;

    void connect(Slot slot)
    {
        _slots.push_back(move(slot));
    }

    // B3. 연결된 순서대로 모든 슬롯을 args 로 부르고, 부른 슬롯 수를 돌려준다
    // - 모든 슬롯이 같은 값을 받는다 (rvalue 를 넘겨도 두 번째 슬롯이 옮겨진 껍데기를 받으면 안 된다)
    template <typename... CallArgs>
    size_t emit(CallArgs&&... args) const;

private:
    vector<Slot> _slots;
};

#include "variadic_template_impl.hpp"
