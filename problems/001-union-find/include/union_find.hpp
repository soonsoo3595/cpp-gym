#pragma once

// [001] Union-Find (서로소 집합) — 과제 (src/union_find.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 원소 번호가 element_count() 이상이면 out_of_range. 이때 상태는 바뀌지 않는다 (강한 예외 보장)
// - find / unite / connected / set_size 는 분할 상환 O(α(N)) (성능 테스트: N = 10^6, 연산 약 2×10^6, 1초)
// - 크기 기준 합치기와 경로 압축을 함께 쓴다. _size 는 루트의 값만 의미가 있다
// - 재귀 금지 (길이 10^6 사슬에서 스택이 넘친다). 반복문으로 쓴다
// - 노드 기반 컨테이너(map, set, list …) 금지

// 원소 0 ~ N-1 을 서로 겹치지 않는 집합들로 관리한다. 처음에는 원소마다 혼자인 집합이다
class UnionFind
{
public:
    // 원소 count 개, 각자 독립된 집합 (AI 구현)
    explicit UnionFind(size_t count) : _parent(count), _size(count, 1), _setCount(count)
    {
        iota(_parent.begin(), _parent.end(), size_t{0});
    }

    // 1. element 가 속한 집합의 대표(루트). 지나간 노드들을 루트에 바로 붙인다 (경로 압축)
    size_t find(size_t element);

    // 2. 두 집합을 합친다. 작은 집합의 루트를 큰 집합의 루트 밑에 붙인다
    //    합쳤으면 true, 이미 같은 집합이면 false (자기 자신과 합치기도 false)
    bool unite(size_t first, size_t second);

    // 3. 두 원소가 같은 집합인가
    bool connected(size_t first, size_t second);

    // 4. element 가 속한 집합의 원소 수
    size_t set_size(size_t element);

    size_t set_count() const
    {
        return _setCount;
    }

    size_t element_count() const
    {
        return _parent.size();
    }

private:
    vector<size_t> _parent;  // 루트는 자기 자신을 가리킨다
    vector<size_t> _size;    // 루트에서만 유효: 그 집합의 원소 수
    size_t _setCount;
};

// 5. 응용: 존(맵 구역) zone_count 개가 포털로 이어져 있다. 포털은 양방향이다
//    서로 오갈 수 있는 존끼리 묶은 그룹의 수 (같은 그룹이면 같은 채널 서버에 배치한다)
//    - 포털의 존 번호가 범위 밖이면 out_of_range
size_t count_zone_groups(size_t zone_count, const vector<pair<size_t, size_t>>& portals);
