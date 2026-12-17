// [003] 그래프 — 성능 테스트 (Release 빌드에서 실행)
// PROBLEM.md의 최대 데이터 크기와 시간 제한을 그대로 사용한다. 그래프 만들기와 알고리즘을 함께
// 잰다. 알고리즘이 O(V + E)가 아니거나(모든 쌍에 has_edge 등) 행렬 연산이 O(1)이 아니면 제한을 크게
// 넘는다. 재귀로 탐색하면 정점 10^5개짜리 경로 그래프에서 스택이 넘친다.

#include <gtest/gtest.h>

#include "cppgym/perf.hpp"
#include "graph.hpp"
#include "graph_algorithms.hpp"
#include "graph_test_support.hpp"

constexpr size_t kMaxListV = 100'000;  // PROBLEM.md 입력 조건: 리스트 V ≤ 10^5, E ≤ 10^6
constexpr chrono::milliseconds kTimeLimit{1000};  // PROBLEM.md 시간 제한

// 층 100개 × 1000 = 정점 약 10^5, 간선 약 10^6
TEST(Performance, ListLayeredBfs)
{
    const LayeredGraph layered = make_layered_graph(100, 1000, 5, 4, 1);
    vector<int> distances;
    expect_within_time_limit(kTimeLimit,
                             [&]
                             {
                                 AdjacencyListGraph graph(layered.vertices);
                                 add_all(graph, layered.edges);
                                 distances = bfs_distances(graph, layered.start);
                             });
    EXPECT_TRUE(distances == layered.layer);
}

// 정점 v 는 그룹 v % kGroups. 같은 그룹끼리만 잇고(사슬 + 무작위), 간선 없는 정점을 뒤에 둔다
TEST(Performance, ListComponents)
{
    constexpr size_t kGroups = 100;
    constexpr size_t kIsolated = 50;
    const size_t grouped = kMaxListV - kIsolated;
    mt19937 random(2);
    vector<Edge> edges;
    for (size_t v = 0; v + kGroups < grouped; ++v)
    {
        edges.emplace_back(v, v + kGroups);
    }
    for (size_t v = 0; v < grouped; ++v)
    {
        for (int extra = 0; extra < 9; ++extra)
        {
            const size_t w = v % kGroups + kGroups * (random() % (grouped / kGroups));
            if (w != v)
            {
                edges.emplace_back(v, w);
            }
        }
    }

    size_t components = 0;
    expect_within_time_limit(kTimeLimit,
                             [&]
                             {
                                 AdjacencyListGraph graph(kMaxListV);
                                 add_all(graph, edges);
                                 components = count_components(graph);
                             });
    EXPECT_EQ(components, kGroups + kIsolated);
}

// 0 - 1 - 2 - ... - (V-1) 경로: 재귀 탐색이면 깊이가 10^5
TEST(Performance, ListDeepPath)
{
    vector<size_t> order;
    vector<size_t> path;
    expect_within_time_limit(kTimeLimit,
                             [&]
                             {
                                 AdjacencyListGraph graph(kMaxListV);
                                 for (size_t v = 0; v + 1 < kMaxListV; ++v)
                                 {
                                     graph.add_edge(v, v + 1);
                                 }
                                 order = dfs_order(graph, 0);
                                 path = shortest_path(graph, 0, kMaxListV - 1);
                             });
    vector<size_t> expected(kMaxListV);
    iota(expected.begin(), expected.end(), 0);
    EXPECT_TRUE(order == expected) << "dfs_order";
    EXPECT_TRUE(path == expected) << "shortest_path";
}

// 층 10개 × 199 = 정점 1991. 이웃한 층끼리, 같은 층끼리 모두 잇는다 (간선 553,618개)
TEST(Performance, MatrixDenseLayered)
{
    const LayeredGraph layered = make_layered_graph(10, 199, 199, 198, 4);
    constexpr size_t kExpectedEdges = 199 + 9 * 199 * 199 + 10 * (199 * 198 / 2);

    mt19937 random(5);
    vector<Edge> queries(1'000'000);
    for (Edge& query : queries)
    {
        query = Edge(random() % layered.vertices, random() % layered.vertices);
    }

    size_t edges = 0;
    vector<int> distances;
    size_t wrong_answers = 0;
    size_t components = 0;
    expect_within_time_limit(
        kTimeLimit,
        [&]
        {
            AdjacencyMatrixGraph graph(layered.vertices);
            add_all(graph, layered.edges);
            edges = graph.edge_count();
            distances = bfs_distances(graph, layered.start);
            wrong_answers = 0;
            for (const Edge& query : queries)
            {
                const int gap = layered.layer[query.first] - layered.layer[query.second];
                const bool expected = query.first != query.second && gap >= -1 && gap <= 1;
                if (graph.has_edge(query.first, query.second) != expected)
                {
                    ++wrong_answers;
                }
            }
            components = count_components(graph);
        });
    EXPECT_EQ(edges, kExpectedEdges);
    EXPECT_TRUE(distances == layered.layer);
    EXPECT_EQ(wrong_answers, 0u);
    EXPECT_EQ(components, 1u);
}
