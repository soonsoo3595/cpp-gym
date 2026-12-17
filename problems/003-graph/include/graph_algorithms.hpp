#pragma once

// [003] 그래프 — 알고리즘 — 과제 (src/graph_algorithms.cpp 의 TODO 만 구현)
// 공통 조건
// - Graph 의 공개 함수만 써서 구현한다 (두 표현 모두에서 동작해야 한다)
// - 재귀 금지 (성능 테스트에 길이 10^5 사슬이 있다). 큐·스택을 직접 쓴다
// - 정점 번호가 범위 밖이면 out_of_range (check_vertex)
// - 복잡도: neighbors 를 정점마다 한 번씩만 불러 O(V + E) (인접 리스트 기준)

#include "graph.hpp"

// 3. start 에서 각 정점까지의 최단 거리 (간선 수). 갈 수 없으면 -1
vector<int> bfs_distances(const Graph& graph, size_t start);

// 4. start 에서 시작한 깊이 우선 탐색의 방문 순서. 이웃은 neighbors() 순서대로 시도한다 (재귀 DFS 와
// 같은 순서)
vector<size_t> dfs_order(const Graph& graph, size_t start);

// 5. 연결 요소의 개수. 정점이 없으면 0
size_t count_components(const Graph& graph);

// 6. from 에서 to 까지 간선 수가 가장 적은 경로 (양 끝 포함). 갈 수 없으면 빈 vector, from == to 이면
// {from}
vector<size_t> shortest_path(const Graph& graph, size_t from, size_t to);
