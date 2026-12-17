#pragma once

// [05] auto-decltype — 과제 (src/auto_decltype_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 템플릿 과제(A2, A3, B1, B2)는 선언과 정의 모두 impl 에 있다. 스텁의 반환형은 임시다. 요구한 반환형이 되게 고친다
// - 반환형에 구체적인 타입 이름(int&, double, Player* 등)을 직접 쓰지 않는다. auto, decltype, decltype(auto) 로 정한다
// - 이 헤더의 선언과 inline 구현은 바꾸지 않는다
// - 성능 요구 없음

struct Player
{
    string name;
    int level;
};

// 호출 횟수를 세는 통계
struct CallStats
{
    int calls = 0;
};

// ---- A. 동작 익히기 ----

// A1. 모든 플레이어의 level 을 1 올린다. 범위 for 와 auto 를 쓴다
inline void level_up_all(vector<Player>& players);

// A2. element_at(values, index): values[index] 를 참조로 돌려준다 (반환값으로 원소를 바꿀 수 있다)
// - vector<T>& 를 받으면 T&, const vector<T>& 를 받으면 const T&
// - 전제: index < values.size()

// A3. add(a, b): a + b 를 그 식의 타입 그대로 돌려준다
// - add(1, 2.5) 는 double, add('a', 'b') 는 int (정수 승격), add(string, "x") 는 string

// ---- B. 응용: 범용 도우미 ----

// B1. profiled_call(stats, f): stats.calls 를 1 늘리고 f() 를 불러 그 결과를 돌려준다
// - f() 가 참조를 돌려주면 같은 참조를, 값을 돌려주면 값을 돌려준다 (반환 타입이 f() 와 정확히 같다)
// - f() 는 인자가 없고 void 가 아닌 값을 돌려준다

// B2. find_or_null(table, key): table 에서 key 의 값을 가리키는 포인터. 없으면 nullptr
// - map, unordered_map 모두 된다
// - table 이 const 이면 const 값을 가리키는 포인터 (map<int, Player> 면 Player*, const 면 const Player*)

#include "auto_decltype_impl.hpp"
