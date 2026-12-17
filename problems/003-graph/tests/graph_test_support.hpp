#pragma once

// [003] 그래프 — 정답·성능 테스트가 같이 쓰는 도우미

using Edge = pair<size_t, size_t>;

inline void add_all(Graph& graph, const vector<Edge>& edges)
{
    for (const Edge& edge : edges)
    {
        graph.add_edge(edge.first, edge.second);
    }
}

// path 가 graph 에서 from → to 로 가는 올바른 경로인가 (이웃한 정점 사이에 간선이 있는가)
inline bool is_valid_path(const Graph& graph, const vector<size_t>& path, size_t from, size_t to)
{
    if (path.empty() || path.front() != from || path.back() != to)
    {
        return false;
    }
    for (size_t i = 0; i + 1 < path.size(); ++i)
    {
        if (graph.has_edge(path[i], path[i + 1]) == false)
        {
            return false;
        }
    }
    return true;
}

struct LayeredGraph
{
    size_t vertices = 0;
    size_t start = 0;
    vector<Edge> edges;
    vector<int> layer;  // 정점마다 층 번호 = start 에서의 거리
};

// start 하나(층 0)와 층 1 ~ layers (층마다 width 개). 간선은 같은 층이나 이웃한 층 사이에만 있고,
// start 는 층 1 전체와, 층 i(≥2)의 j번 정점은 층 i-1의 j번 정점과 반드시 이어진다 → start 에서의
// 거리 = 층 번호. cross: 정점마다 앞 층으로 더 잇는 무작위 간선 수 (width 이상이면 앞 층 전체와
// 잇는다) inner: 정점마다 같은 층으로 잇는 무작위 간선 수 (width - 1 이상이면 같은 층끼리 모두
// 잇는다) 정점 번호는 섞어서 번호 순서와 층 순서가 같지 않게 한다. 무작위 간선은 중복될 수 있다.
inline LayeredGraph make_layered_graph(size_t layers, size_t width, size_t cross, size_t inner,
                                       unsigned seed)
{
    mt19937 random(seed);
    LayeredGraph result;
    result.vertices = 1 + layers * width;

    vector<size_t> id(result.vertices);
    iota(id.begin(), id.end(), 0);
    shuffle(id.begin(), id.end(), random);
    const auto vertex = [&](size_t layer, size_t index)
    {
        return id[1 + (layer - 1) * width + index];
    };

    result.start = id[0];
    result.layer.assign(result.vertices, 0);
    for (size_t l = 1; l <= layers; ++l)
    {
        for (size_t j = 0; j < width; ++j)
        {
            result.layer[vertex(l, j)] = static_cast<int>(l);
        }
    }

    for (size_t j = 0; j < width; ++j)
    {
        result.edges.emplace_back(result.start, vertex(1, j));
    }
    for (size_t l = 2; l <= layers; ++l)
    {
        for (size_t j = 0; j < width; ++j)
        {
            if (cross >= width)
            {
                for (size_t k = 0; k < width; ++k)
                {
                    result.edges.emplace_back(vertex(l, j), vertex(l - 1, k));
                }
                continue;
            }
            result.edges.emplace_back(vertex(l, j), vertex(l - 1, j));
            for (size_t c = 0; c < cross; ++c)
            {
                result.edges.emplace_back(vertex(l, j), vertex(l - 1, random() % width));
            }
        }
    }
    for (size_t l = 1; l <= layers; ++l)
    {
        for (size_t j = 0; j < width; ++j)
        {
            if (inner + 1 >= width)
            {
                for (size_t k = j + 1; k < width; ++k)
                {
                    result.edges.emplace_back(vertex(l, j), vertex(l, k));
                }
                continue;
            }
            for (size_t c = 0; c < inner; ++c)
            {
                const size_t k = random() % width;
                if (k != j)
                {
                    result.edges.emplace_back(vertex(l, j), vertex(l, k));
                }
            }
        }
    }
    return result;
}
