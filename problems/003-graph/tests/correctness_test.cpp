// [003] 그래프 — 정답 테스트
// GraphTest.* 는 인접 행렬과 인접 리스트 모두에 대해 실행된다 (typed test).

#include <gtest/gtest.h>

#include "graph.hpp"
#include "graph_algorithms.hpp"
#include "graph_test_support.hpp"

constexpr size_t kMaxMatrixV = 2'000;  // PROBLEM.md 입력 조건: 행렬 V ≤ 2000
constexpr size_t kMaxListV = 100'000;  // PROBLEM.md 입력 조건: 리스트 V ≤ 10^5

template <typename T>
class GraphTest : public ::testing::Test
{
};

using GraphTypes = ::testing::Types<AdjacencyMatrixGraph, AdjacencyListGraph>;
TYPED_TEST_SUITE(GraphTest, GraphTypes);

// BFS 예시 그래프: 0-1-2-3, 0-4-3, 5-6, 7 은 혼자
static void build_example(Graph& graph)
{
    add_all(graph, {{0, 1}, {1, 2}, {2, 3}, {0, 4}, {4, 3}, {5, 6}});
}

static vector<size_t> sorted_neighbors(const Graph& graph, size_t vertex)
{
    vector<size_t> result = graph.neighbors(vertex);
    sort(result.begin(), result.end());
    return result;
}

// ---- 기본 연산 ----

TYPED_TEST(GraphTest, StartsWithoutEdges)
{
    const TypeParam graph(4);
    EXPECT_EQ(graph.vertex_count(), 4u);
    EXPECT_EQ(graph.edge_count(), 0u);
    for (size_t v = 0; v < 4; ++v)
    {
        EXPECT_EQ(graph.degree(v), 0u);
        EXPECT_TRUE(graph.neighbors(v).empty());
    }
    EXPECT_FALSE(graph.has_edge(0, 1));
}

TYPED_TEST(GraphTest, NoVertices)
{
    const TypeParam graph(0);
    EXPECT_EQ(graph.vertex_count(), 0u);
    EXPECT_EQ(count_components(graph), 0u);
    EXPECT_THROW(graph.degree(0), out_of_range);
}

TYPED_TEST(GraphTest, AddEdgeIsUndirected)
{
    TypeParam graph(4);
    EXPECT_TRUE(graph.add_edge(0, 1));
    EXPECT_FALSE(graph.add_edge(1, 0)) << "{0, 1} 과 {1, 0} 은 같은 간선";
    EXPECT_FALSE(graph.add_edge(0, 1));
    EXPECT_TRUE(graph.has_edge(0, 1));
    EXPECT_TRUE(graph.has_edge(1, 0));
    EXPECT_EQ(graph.edge_count(), 1u);
    EXPECT_TRUE(graph.add_edge(1, 2));
    EXPECT_EQ(graph.degree(0), 1u);
    EXPECT_EQ(graph.degree(1), 2u);
    EXPECT_EQ(graph.degree(3), 0u);
    EXPECT_EQ(graph.edge_count(), 2u);
    EXPECT_EQ(sorted_neighbors(graph, 1), (vector<size_t>{0, 2}));
}

TYPED_TEST(GraphTest, InvalidArguments)
{
    TypeParam graph(4);
    graph.add_edge(0, 1);
    EXPECT_THROW(graph.add_edge(2, 2), invalid_argument) << "자기 루프";
    EXPECT_THROW(graph.add_edge(0, 4), out_of_range);
    EXPECT_THROW(graph.add_edge(4, 0), out_of_range);
    EXPECT_THROW(graph.add_edge(9, 9), out_of_range) << "범위 검사가 먼저";
    EXPECT_THROW(graph.remove_edge(0, 4), out_of_range);
    EXPECT_THROW(graph.has_edge(5, 0), out_of_range);
    EXPECT_THROW(graph.degree(4), out_of_range);
    EXPECT_THROW(graph.neighbors(4), out_of_range);
    EXPECT_FALSE(graph.has_edge(1, 1));
    EXPECT_FALSE(graph.remove_edge(1, 1));
    EXPECT_EQ(graph.edge_count(), 1u) << "예외가 나도 상태는 그대로";
    EXPECT_EQ(graph.degree(0), 1u);
}

TYPED_TEST(GraphTest, RemoveEdge)
{
    TypeParam graph(4);
    add_all(graph, {{0, 1}, {0, 2}, {1, 2}, {2, 3}});
    EXPECT_TRUE(graph.remove_edge(1, 0));
    EXPECT_FALSE(graph.has_edge(0, 1));
    EXPECT_FALSE(graph.has_edge(1, 0));
    EXPECT_FALSE(graph.remove_edge(0, 1)) << "이미 지웠다";
    EXPECT_FALSE(graph.remove_edge(0, 3)) << "원래 없다";
    EXPECT_EQ(graph.edge_count(), 3u);
    EXPECT_EQ(graph.degree(0), 1u);
    EXPECT_EQ(graph.degree(1), 1u);
    EXPECT_EQ(sorted_neighbors(graph, 2), (vector<size_t>{0, 1, 3}));
    EXPECT_TRUE(graph.add_edge(0, 1)) << "다시 추가할 수 있다";
    EXPECT_EQ(graph.edge_count(), 4u);
}

TYPED_TEST(GraphTest, UsableThroughBasePointer)
{
    unique_ptr<Graph> graph = make_unique<TypeParam>(3);
    EXPECT_TRUE(graph->add_edge(0, 2));
    EXPECT_EQ(graph->edge_count(), 1u);
    EXPECT_EQ(count_components(*graph), 2u);
}  // 기반 클래스 포인터로 지워도 파생 클래스 소멸자가 불린다 (가상 소멸자)

// ---- 알고리즘 ----

TYPED_TEST(GraphTest, BfsDistances)
{
    TypeParam graph(8);
    build_example(graph);
    EXPECT_EQ(bfs_distances(graph, 0), (vector<int>{0, 1, 2, 2, 1, -1, -1, -1}));
    EXPECT_EQ(bfs_distances(graph, 6), (vector<int>{-1, -1, -1, -1, -1, 1, 0, -1}));
    EXPECT_EQ(bfs_distances(graph, 7), (vector<int>{-1, -1, -1, -1, -1, -1, -1, 0}));
    EXPECT_THROW(bfs_distances(graph, 8), out_of_range);
}

TYPED_TEST(GraphTest, DfsOrderMatchesRecursiveOrder)
{
    // 간선을 오름차순으로 넣으면 두 표현의 neighbors() 순서가 같다 (모두 오름차순)
    TypeParam graph(8);
    add_all(graph, {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {5, 6}});
    // 재귀 DFS: 0 → 1 → 3 → 2 (3 의 첫 미방문 이웃) → 4 (3 으로 돌아와 다음 이웃)
    EXPECT_EQ(dfs_order(graph, 0), (vector<size_t>{0, 1, 3, 2, 4}))
        << "넣을 때 방문 표시를 하는 스택 방식이면 0, 1, 3, 4, 2 가 된다";
    EXPECT_EQ(dfs_order(graph, 4), (vector<size_t>{4, 3, 1, 0, 2}));
    EXPECT_EQ(dfs_order(graph, 5), (vector<size_t>{5, 6}));
    EXPECT_EQ(dfs_order(graph, 7), (vector<size_t>{7}));
    EXPECT_THROW(dfs_order(graph, 8), out_of_range);
}

TYPED_TEST(GraphTest, CountComponents)
{
    TypeParam graph(8);
    build_example(graph);
    EXPECT_EQ(count_components(graph), 3u) << "{0,1,2,3,4} {5,6} {7}";
    graph.remove_edge(2, 3);
    EXPECT_EQ(count_components(graph), 3u) << "0-4-3 으로 아직 이어져 있다";
    graph.remove_edge(4, 3);
    EXPECT_EQ(count_components(graph), 4u);
    EXPECT_EQ(count_components(TypeParam(5)), 5u) << "간선이 없으면 정점마다 하나";
}

TYPED_TEST(GraphTest, ShortestPath)
{
    TypeParam graph(8);
    build_example(graph);
    EXPECT_EQ(shortest_path(graph, 0, 3), (vector<size_t>{0, 4, 3}));
    EXPECT_EQ(shortest_path(graph, 1, 4), (vector<size_t>{1, 0, 4}));
    EXPECT_EQ(shortest_path(graph, 2, 2), (vector<size_t>{2}));
    EXPECT_TRUE(shortest_path(graph, 0, 5).empty());
    EXPECT_TRUE(shortest_path(graph, 7, 0).empty());
    EXPECT_THROW(shortest_path(graph, 0, 8), out_of_range);
    EXPECT_THROW(shortest_path(graph, 8, 0), out_of_range);
}

// 기대값은 플로이드-워셜(모든 쌍 최단 거리)로 구한다
TYPED_TEST(GraphTest, RandomGraphsMatchAllPairsDistances)
{
    const size_t n = 25;
    const int unreachable = 1000000;
    mt19937 random(9);
    for (int round = 0; round < 20; ++round)
    {
        TypeParam graph(n);
        for (int op = 0; op < 60; ++op)
        {
            const size_t u = random() % n;
            const size_t v = random() % n;
            if (u == v)
            {
                continue;
            }
            if (random() % 4 == 0)
            {
                graph.remove_edge(u, v);
            }
            else
            {
                graph.add_edge(u, v);
            }
        }

        vector<vector<int>> dist(n, vector<int>(n, unreachable));
        for (size_t u = 0; u < n; ++u)
        {
            dist[u][u] = 0;
            for (size_t v = 0; v < n; ++v)
            {
                if (u != v && graph.has_edge(u, v))
                {
                    dist[u][v] = 1;
                }
            }
        }
        for (size_t k = 0; k < n; ++k)
        {
            for (size_t i = 0; i < n; ++i)
            {
                for (size_t j = 0; j < n; ++j)
                {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }

        size_t components = 0;
        vector<bool> counted(n, false);
        for (size_t u = 0; u < n; ++u)
        {
            if (counted[u] == false)
            {
                ++components;
                for (size_t v = 0; v < n; ++v)
                {
                    counted[v] = counted[v] || dist[u][v] < unreachable;
                }
            }
        }

        SCOPED_TRACE("round " + to_string(round));
        ASSERT_EQ(count_components(graph), components);
        for (size_t start = 0; start < n; ++start)
        {
            const vector<int> distances = bfs_distances(graph, start);
            ASSERT_EQ(distances.size(), n);
            for (size_t v = 0; v < n; ++v)
            {
                const int expected = dist[start][v] < unreachable ? dist[start][v] : -1;
                ASSERT_EQ(distances[v], expected) << "bfs_distances(" << start << ")[" << v << "]";
            }
            const size_t target = random() % n;
            const vector<size_t> path = shortest_path(graph, start, target);
            if (dist[start][target] >= unreachable)
            {
                ASSERT_TRUE(path.empty());
            }
            else
            {
                ASSERT_TRUE(is_valid_path(graph, path, start, target));
                ASSERT_EQ(path.size(), static_cast<size_t>(dist[start][target]) + 1);
            }
        }
    }
}

// ---- 표현마다 다른 점 ----

TEST(AdjacencyMatrixGraph, NeighborsAscending)
{
    AdjacencyMatrixGraph graph(4);
    add_all(graph, {{0, 3}, {0, 1}, {0, 2}});
    EXPECT_EQ(graph.neighbors(0), (vector<size_t>{1, 2, 3}));
    EXPECT_EQ(dfs_order(graph, 0), (vector<size_t>{0, 1, 2, 3}));
}

TEST(AdjacencyListGraph, NeighborsInInsertionOrder)
{
    AdjacencyListGraph graph(4);
    add_all(graph, {{0, 3}, {0, 1}, {0, 2}});
    EXPECT_EQ(graph.neighbors(0), (vector<size_t>{3, 1, 2}));
    EXPECT_EQ(dfs_order(graph, 0), (vector<size_t>{0, 3, 1, 2}))
        << "DFS 는 neighbors() 순서를 따른다";
}

TEST(AdjacencyMatrixGraph, MaxSize)
{
    AdjacencyMatrixGraph graph(kMaxMatrixV);
    EXPECT_TRUE(graph.add_edge(0, kMaxMatrixV - 1));
    EXPECT_TRUE(graph.has_edge(kMaxMatrixV - 1, 0));
    EXPECT_EQ(graph.degree(kMaxMatrixV - 1), 1u);
    EXPECT_EQ(count_components(graph), kMaxMatrixV - 1);
}

TEST(AdjacencyListGraph, MaxSizeChain)
{
    AdjacencyListGraph graph(kMaxListV);
    for (size_t v = 0; v + 1 < kMaxListV; ++v)
    {
        graph.add_edge(v, v + 1);
    }
    EXPECT_EQ(graph.edge_count(), kMaxListV - 1);
    EXPECT_EQ(count_components(graph), 1u);
    const vector<int> distances = bfs_distances(graph, 0);
    ASSERT_EQ(distances.size(), kMaxListV);
    EXPECT_EQ(distances.back(), static_cast<int>(kMaxListV - 1));
}

TEST(LayeredGraph, SmallLayeredDistances)
{
    const LayeredGraph layered = make_layered_graph(6, 8, 2, 2, 3);
    AdjacencyListGraph list(layered.vertices);
    AdjacencyMatrixGraph matrix(layered.vertices);
    add_all(list, layered.edges);
    add_all(matrix, layered.edges);
    EXPECT_EQ(bfs_distances(list, layered.start), layered.layer);
    EXPECT_EQ(bfs_distances(matrix, layered.start), layered.layer);
    EXPECT_EQ(list.edge_count(), matrix.edge_count());
}
