#pragma once

// [18] map — 과제 (A·B: src/map_usage.cpp, C: src/my_binary_search_tree.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 map / set 으로 푼다. 찾기는 lower_bound·upper_bound·find 로 한다 (전체를 훑어서 찾지 않는다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 길드별 점수 합. 결과를 길드 이름 순서로 "이름=합" 을 ',' 로 이어 붙인다. 비었으면 ""
// - 예: {("b", 3), ("a", 1), ("b", 2)} → "a=1,b=5"
string guild_totals(const vector<pair<string, int>>& scores);

// A2. [low, high] 안의 값 개수. 전제: low <= high
size_t count_in_range(const set<int>& values, int low, int high);

// A3. target 과 가장 가까운 값. 거리가 같으면 작은 값. values 가 비었으면 out_of_range
int closest_value(const set<int>& values, int target);

// ---- B. 응용: 레이드 예약표와 랭킹 ----

// 레이드 던전 예약. 시간 구간 [start, end) 가 겹치지 않게 받는다
class RaidCalendar
{
public:
    // B1. [start, end) 가 기존 예약과 겹치지 않으면 넣고 true, 겹치면 false
    // - 끝과 시작이 같으면 겹치지 않는다 ([1, 3) 과 [3, 5))
    // - 전제: start < end
    // - 앞뒤 예약 하나씩만 확인한다 (lower_bound). O(log N)
    bool book(int start, int end);

    // B2. time 을 포함하는 예약의 시작 시각. 없으면 -1
    int booking_at(int time) const;

private:
    map<int, int> _bookings;  // 시작 → 끝
};

// ---- C. 직접 구현: MyBinarySearchTree ----

// 균형을 맞추지 않는 이진 탐색 트리. 키가 작으면 왼쪽
template <typename K, typename V>
class MyBinarySearchTree
{
    struct Node
    {
        K key;
        V value;
        unique_ptr<Node> left;
        unique_ptr<Node> right;
    };

public:
    MyBinarySearchTree() = default;
    MyBinarySearchTree(MyBinarySearchTree&&) noexcept = default;
    MyBinarySearchTree& operator=(MyBinarySearchTree&&) noexcept = default;

    // C1. 없으면 넣고 true, 있으면 값을 바꾸고 false
    bool insert_or_assign(const K& key, const V& value);

    // C1. 값을 가리키는 포인터. 없으면 nullptr
    const V* find(const K& key) const;

    // C2. 지우고 true, 없으면 false
    // - 자식이 둘이면 오른쪽 서브트리의 가장 작은 노드(후속자)의 키·값을 옮겨 오고 그 노드를 지운다
    bool erase(const K& key);

    // C3. key 이상인 가장 작은 키를 가리키는 포인터. 없으면 nullptr
    const K* lower_bound(const K& key) const;

    // C4. 키를 오름차순으로 (중위 순회)
    vector<K> keys() const;

    size_t size() const
    {
        return _size;
    }

private:
    unique_ptr<Node> _root;
    size_t _size = 0;
};

#include "my_binary_search_tree.hpp"
