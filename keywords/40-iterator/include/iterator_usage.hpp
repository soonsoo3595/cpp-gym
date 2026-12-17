#pragma once

// [40] iterator — 과제 (src/iterator_usage.cpp, src/iterator_usage_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 반복자와 반복자 어댑터(istream_iterator, ostream_iterator, inserter 들)로 푼다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. middle_value(first, last): [first, last) 의 가운데 원소 값 (원소가 n 개면 0 부터 센 n / 2 번째)
// - 모든 반복자 범주에서 동작한다 (advance, distance). 비었으면 invalid_argument
// - 함수 템플릿이라 선언과 정의가 src/iterator_usage_impl.hpp 에 있다

// A2. iterator_kind(it): 범주 이름. "random_access", "bidirectional", "forward", "input", "output"
// - iterator_traits 의 iterator_category 로 태그 디스패치한다 (if 로 is_same 을 나열하지 않는다)
// - 함수 템플릿이라 src/iterator_usage_impl.hpp 에 있다

// A3. istream_iterator. 스트림에서 정수를 읽을 수 있는 데까지 ("1 2 3 x 4" → {1, 2, 3})
vector<int> read_ints(istream& in);

// A4. ostream_iterator + copy. 원소 사이에 separator ({1, 2, 3}, ",") → "1,2,3", 빈 목록 → ""
string join_ints(const vector<int>& values, const string& separator);

// A5. copy + front_inserter. values 를 거꾸로 담은 list
list<int> reversed_list(const vector<int>& values);

// ---- B. 응용: 살아 있는 유닛만 도는 보기 ----

struct Unit
{
    int id;
    int hp;  // 0 이하면 죽음
};

// vector<Unit> 에서 hp > 0 인 유닛만 도는 범위. 범위 기반 for 와 표준 알고리즘에 그대로 쓴다
// (게임 루프에서 죽은 유닛을 지우지 않고 건너뛰며 순회하는 보기)
class AliveView
{
public:
    // 정방향 반복자. 죽은 유닛을 건너뛴다
    class Iterator
    {
    public:
        using iterator_category = forward_iterator_tag;
        using value_type = Unit;
        using difference_type = ptrdiff_t;
        using pointer = Unit*;
        using reference = Unit&;

        Iterator() = default;

        // B1. current 부터 살아 있는 첫 유닛으로 옮긴다 (없으면 end)
        Iterator(vector<Unit>::iterator current, vector<Unit>::iterator end);

        // B2. 역참조와 이동
        Unit& operator*() const;
        Unit* operator->() const;
        Iterator& operator++();    // 다음 살아 있는 유닛으로
        Iterator operator++(int);  // 후위: 옮기기 전 반복자를 돌려준다

        // B3. 같은 위치인가
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    private:
        vector<Unit>::iterator _current;
        vector<Unit>::iterator _end;
    };

    explicit AliveView(vector<Unit>& units) : _units(&units)
    {
    }

    // B4. 첫 살아 있는 유닛 / 끝
    Iterator begin() const;
    Iterator end() const;

private:
    vector<Unit>* _units;
};

#include "iterator_usage_impl.hpp"
