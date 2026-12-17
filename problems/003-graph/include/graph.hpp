#pragma once

// [003] 그래프 — 인접 행렬과 인접 리스트 — 과제
// (src/adjacency_matrix_graph.cpp, src/adjacency_list_graph.cpp, src/graph_algorithms.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 무방향 단순 그래프: 간선 {u, v} 는 u 와 v 양쪽에서 보이고, 자기 루프와 중복 간선은 없다
// - 정점 번호는 0 ~ vertex_count()-1. 범위 밖이면 out_of_range 를 던지고 상태는 바뀌지 않는다
//   (범위 검사는 check_vertex 로, u == v 검사보다 먼저 한다)
// - add_edge(u, u) 는 invalid_argument, has_edge(u, u) 와 remove_edge(u, u) 는 false

// 그래프 인터페이스 (주어짐)
class Graph
{
public:
    virtual ~Graph() = default;

    virtual size_t vertex_count() const = 0;

    // 무방향 간선 하나는 1개로 센다
    virtual size_t edge_count() const = 0;

    // 간선 {u, v} 를 추가한다. 새로 추가했으면 true, 이미 있으면 false
    virtual bool add_edge(size_t u, size_t v) = 0;

    // 간선 {u, v} 를 지운다. 지웠으면 true, 없으면 false
    virtual bool remove_edge(size_t u, size_t v) = 0;

    virtual bool has_edge(size_t u, size_t v) const = 0;

    virtual size_t degree(size_t vertex) const = 0;

    // vertex 의 이웃들. 순서는 표현마다 다르다 (각 클래스의 주석 참고)
    virtual vector<size_t> neighbors(size_t vertex) const = 0;

protected:
    // Graph 로 직접 복사·이동하면 파생 클래스의 데이터가 잘려 나가므로(슬라이싱) 파생 클래스에서만
    // 쓰게 한다
    Graph() = default;
    Graph(const Graph&) = default;
    Graph& operator=(const Graph&) = default;
    Graph(Graph&&) = default;
    Graph& operator=(Graph&&) = default;
};

// 정점 번호 범위 검사 (AI 구현). 범위 밖이면 out_of_range
inline void check_vertex(const Graph& graph, size_t vertex)
{
    if (vertex >= graph.vertex_count())
    {
        throw out_of_range("vertex " + to_string(vertex) + " out of range");
    }
}

// 1. 인접 행렬: V×V 칸에 간선 여부를 기록한다. V <= 2000
// add_edge · remove_edge · has_edge · degree O(1), neighbors O(V) — 오름차순
class AdjacencyMatrixGraph final : public Graph
{
public:
    explicit AdjacencyMatrixGraph(size_t count) : _vertexCount(count), _cells(count * count, 0), _degrees(count, 0)
    {
    }

    size_t vertex_count() const override
    {
        return _vertexCount;
    }

    size_t edge_count() const override
    {
        return _edgeCount;
    }

    bool add_edge(size_t u, size_t v) override;
    bool remove_edge(size_t u, size_t v) override;
    bool has_edge(size_t u, size_t v) const override;
    size_t degree(size_t vertex) const override;
    vector<size_t> neighbors(size_t vertex) const override;

private:
    size_t _vertexCount;
    size_t _edgeCount = 0;
    vector<char> _cells;      // 행 우선 V×V. _cells[u * V + v] 가 1 이면 간선 {u, v} (양쪽 칸을 함께 바꾼다)
    vector<size_t> _degrees;  // 정점마다 이웃 수 (degree 를 O(1) 로)
};

// 2. 인접 리스트: 정점마다 이웃 목록을 둔다. V <= 10^5, E <= 10^6
// add_edge · remove_edge · has_edge O(degree), degree O(1), neighbors O(degree) — 추가한 순서 (지운
// 뒤 남은 이웃의 순서는 정하지 않는다)
class AdjacencyListGraph final : public Graph
{
public:
    explicit AdjacencyListGraph(size_t count) : _adjacency(count)
    {
    }

    size_t vertex_count() const override
    {
        return _adjacency.size();
    }

    size_t edge_count() const override
    {
        return _edgeCount;
    }

    bool add_edge(size_t u, size_t v) override;
    bool remove_edge(size_t u, size_t v) override;
    bool has_edge(size_t u, size_t v) const override;
    size_t degree(size_t vertex) const override;
    vector<size_t> neighbors(size_t vertex) const override;

private:
    vector<vector<size_t>> _adjacency;  // 정점마다 이웃 목록 (u 의 목록에 v, v 의 목록에 u)
    size_t _edgeCount = 0;
};
