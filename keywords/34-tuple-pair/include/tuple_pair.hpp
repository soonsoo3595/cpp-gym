#pragma once

// [34] tuple-pair — 과제 (A·B1: src/tuple_pair.cpp, B2·B3: src/tuple_pair_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 여러 값은 pair / tuple 로 묶고, 풀기는 tie 또는 get 으로 한다 (C++17 구조적 바인딩 금지)
// - B2·B3 은 index_sequence 로 tuple 원소를 펼친다 (재귀로 get<I> 를 하나씩 부르지 않는다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. (최솟값, 최댓값, 평균). 합은 long long 으로 모은다. 비었으면 invalid_argument
tuple<int, int, double> damage_stats(const vector<int>& damages);

// A2. damage_stats 의 결과를 tie 로 풀어 "min~max (avg 평균)" 으로. 평균은 소수점 한 자리
// - 예: {10, 20, 40} → "10~40 (avg 23.3)"
string describe_damage(const vector<int>& damages);

// 랭킹 항목: (이름, 점수, 클리어 시간 초)
using Record = tuple<string, int, int>;

// A3. 점수 내림차순 → 클리어 시간 오름차순 → 이름 오름차순. 비교는 tie 로 한 번에 한다
void sort_ranking(vector<Record>& records);

// A4. (a, b, c) 를 (b, c, a) 로. tie 와 make_tuple 로 한 문장에
void rotate3(int& a, int& b, int& c);

// ---- B. 응용: 좌표 키, 지연 호출, 로그 출력 ----

// 칸마다 오브젝트 하나를 놓는 격자. 키는 (y, x) pair 라서 map 이 행 단위로 정렬된다
class ObjectGrid
{
public:
    // B1. 빈 칸이면 놓고 true, 이미 있으면 false
    bool place(int x, int y, const string& name);

    // B1. 그 칸의 오브젝트 이름. 없으면 ""
    string at(int x, int y) const;

    // B1. y 행의 오브젝트 이름을 x 오름차순으로. lower_bound 로 그 행의 시작을 찾는다 (전체를 훑지 않는다)
    vector<string> row(int y) const;

private:
    map<pair<int, int>, string> _objects;  // (y, x) → 이름
};

// 함수와 인자를 저장했다가 나중에 부르는 지연 호출 (작업 큐·타이머·RPC 에 넣는 것)
template <typename F, typename... Args>
class DeferredCall
{
public:
    DeferredCall(F f, Args... args) : _f(move(f)), _args(move(args)...)
    {
    }

    // B2. 저장한 인자들을 차례로 풀어 f 를 부르고 그 결과를 그대로 돌려준다
    // - 여러 번 부를 수 있다 (저장한 인자를 옮기지 않는다)
    decltype(auto) invoke();

private:
    F _f;
    tuple<Args...> _args;
};

// 인자 타입을 추론해 DeferredCall 을 만든다 (AI 구현)
template <typename F, typename... Args>
DeferredCall<decay_t<F>, decay_t<Args>...> make_deferred(F&& f, Args&&... args)
{
    return DeferredCall<decay_t<F>, decay_t<Args>...>(forward<F>(f), forward<Args>(args)...);
}

// B3. 원소마다 ostringstream 에 << 로 쓴 것을 ", " 로 이어 괄호로 감싼다 (패킷·이벤트 로그 출력용)
// - (1, "two", 3.5) → "(1, two, 3.5)", 빈 tuple → "()"
template <typename... Ts>
string tuple_to_string(const tuple<Ts...>& values);

#include "tuple_pair_impl.hpp"
