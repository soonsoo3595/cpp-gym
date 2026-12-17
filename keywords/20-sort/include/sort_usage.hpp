#pragma once

// [20] sort — 과제 (A·B: src/sort_usage.cpp, C: src/sort_algorithms.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 표준 정렬 알고리즘(sort, stable_sort, partial_sort, nth_element)으로 푼다. 각 과제에 적힌 것을 쓴다
// - 성능 요구 없음 (C 는 아래 복잡도 조건이 있다)

// ---- A. 동작 익히기 ----

// A1. sort. 짧은 것부터, 길이가 같으면 사전 순
void sort_by_length(vector<string>& words);

struct Member
{
    string name;
    string guild;
};

// A2. stable_sort. 길드 이름 순으로 정렬하되, 같은 길드 안에서는 원래 순서(가입 순서)를 유지한다
void sort_by_guild(vector<Member>& members);

// A3. partial_sort. 큰 점수 n 개를 큰 것부터. n >= scores.size() 면 전부
vector<int> top_scores(vector<int> scores, size_t n);

// A4. nth_element. 중앙값 (개수가 짝수면 가운데 둘 중 작은 것). O(N) 평균. 비었으면 invalid_argument
int median(vector<int> values);

// ---- B. 응용: 랭킹과 인벤토리 정렬 ----

// B1. 점수가 높은 순서의 인덱스 목록 (점수 배열은 건드리지 않는다). 점수가 같으면 인덱스가 작은 것이 먼저
vector<size_t> rank_indices(const vector<int>& scores);

enum class ItemCategory
{
    Weapon,
    Armor,
    Potion,
    Misc
};

struct Item
{
    ItemCategory category;
    int grade;
    string name;
};

// B2. 인벤토리 정렬: 분류(Weapon, Armor, Potion, Misc 순), 등급 높은 순, 이름 순
// - 비교 함수에서 tie 로 키를 묶어 한 번에 비교한다 (등급은 내림차순이라 순서를 바꿔 묶는다)
void sort_inventory(vector<Item>& items);

// ---- C. 직접 구현: 정렬 알고리즘 네 가지 ----

// 공통: less(a, b) 가 true 면 a 가 앞. 원소는 이동만 할 수 있어도 된다 (복사하지 않는다)
// C1. 삽입 정렬. 안정. O(N^2)
template <typename T, typename Less>
void my_insertion_sort(vector<T>& values, Less less);

// C2. 병합 정렬. 안정. O(N log N), 추가 메모리 O(N)
template <typename T, typename Less>
void my_merge_sort(vector<T>& values, Less less);

// C3. 퀵 정렬. 제자리. 피벗은 처음·가운데·끝의 중앙값
// - 작은 쪽만 재귀하고 큰 쪽은 반복문으로 처리해서 재귀 깊이를 O(log N) 으로 둔다
// - 이미 정렬된 입력, 모두 같은 값도 O(N log N)
template <typename T, typename Less>
void my_quick_sort(vector<T>& values, Less less);

// C4. 힙 정렬. 제자리. O(N log N)
template <typename T, typename Less>
void my_heap_sort(vector<T>& values, Less less);

#include "sort_algorithms.hpp"
