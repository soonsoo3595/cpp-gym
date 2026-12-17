// [001] Union-Find — 정답 테스트

#include <gtest/gtest.h>

#include "union_find.hpp"

constexpr size_t kMaxN = 1'000'000;  // PROBLEM.md 입력 조건: N ≤ 10^6

// 기대값 계산용: 지금까지 합친 간선으로 그래프를 만들고 BFS 로 연결 요소 번호를 매긴다
static vector<size_t> component_labels(const vector<vector<size_t>>& adjacency)
{
    const size_t unlabeled = numeric_limits<size_t>::max();
    vector<size_t> labels(adjacency.size(), unlabeled);
    size_t next_label = 0;
    for (size_t start = 0; start < adjacency.size(); ++start)
    {
        if (labels[start] != unlabeled)
        {
            continue;
        }
        queue<size_t> pending;
        pending.push(start);
        labels[start] = next_label;
        while (pending.empty() == false)
        {
            const size_t node = pending.front();
            pending.pop();
            for (size_t neighbor : adjacency[node])
            {
                if (labels[neighbor] == unlabeled)
                {
                    labels[neighbor] = next_label;
                    pending.push(neighbor);
                }
            }
        }
        ++next_label;
    }
    return labels;
}

TEST(Construct, EachElementAlone)
{
    UnionFind sets(5);
    EXPECT_EQ(sets.element_count(), 5u);
    EXPECT_EQ(sets.set_count(), 5u);
    for (size_t i = 0; i < 5; ++i)
    {
        EXPECT_EQ(sets.find(i), i) << "혼자인 집합의 대표는 자기 자신";
        EXPECT_EQ(sets.set_size(i), 1u);
        EXPECT_TRUE(sets.connected(i, i));
    }
    EXPECT_FALSE(sets.connected(0, 1));
}

TEST(Construct, Empty)
{
    UnionFind sets(0);
    EXPECT_EQ(sets.element_count(), 0u);
    EXPECT_EQ(sets.set_count(), 0u);
    EXPECT_THROW(sets.find(0), out_of_range);
}

TEST(Unite, ReturnsWhetherMerged)
{
    UnionFind sets(4);
    EXPECT_TRUE(sets.unite(0, 1));
    EXPECT_FALSE(sets.unite(1, 0)) << "이미 같은 집합";
    EXPECT_FALSE(sets.unite(2, 2)) << "자기 자신";
    EXPECT_EQ(sets.set_count(), 3u);
}

TEST(Unite, Transitive)
{
    UnionFind sets(5);
    sets.unite(0, 1);
    sets.unite(2, 3);
    EXPECT_FALSE(sets.connected(0, 3));
    EXPECT_TRUE(sets.unite(1, 2));
    EXPECT_TRUE(sets.connected(0, 3));
    EXPECT_TRUE(sets.connected(3, 0));
    EXPECT_EQ(sets.find(0), sets.find(3));
    EXPECT_FALSE(sets.connected(0, 4));
    EXPECT_EQ(sets.set_count(), 2u);
}

TEST(Find, RepresentativeIsMember)
{
    UnionFind sets(6);
    sets.unite(0, 2);
    sets.unite(4, 2);
    const size_t representative = sets.find(4);
    EXPECT_TRUE(representative == 0 || representative == 2 || representative == 4)
        << representative;
    EXPECT_EQ(sets.find(0), representative);
    EXPECT_EQ(sets.find(2), representative);
    EXPECT_EQ(sets.find(4), representative) << "여러 번 불러도 같다";
    EXPECT_EQ(sets.find(1), 1u);
}

TEST(SetSize, TracksMerges)
{
    UnionFind sets(10);
    sets.unite(0, 1);
    sets.unite(2, 3);
    sets.unite(0, 2);
    EXPECT_EQ(sets.set_size(3), 4u);
    EXPECT_FALSE(sets.unite(1, 3));
    EXPECT_EQ(sets.set_size(0), 4u) << "이미 같은 집합을 합칠 때 크기를 더하지 않는다";
    EXPECT_EQ(sets.set_size(5), 1u);
    EXPECT_EQ(sets.set_count(), 7u);
}

TEST(Exceptions, OutOfRange)
{
    UnionFind sets(3);
    EXPECT_THROW(sets.find(3), out_of_range);
    EXPECT_THROW(sets.find(numeric_limits<size_t>::max()), out_of_range);
    EXPECT_THROW(sets.unite(0, 3), out_of_range);
    EXPECT_THROW(sets.unite(3, 0), out_of_range);
    EXPECT_THROW(sets.connected(0, 5), out_of_range);
    EXPECT_THROW(sets.set_size(3), out_of_range);
}

TEST(Exceptions, StrongGuarantee)
{
    UnionFind sets(3);
    sets.unite(0, 1);
    EXPECT_THROW(sets.unite(2, 3), out_of_range);
    EXPECT_THROW(sets.unite(3, 2), out_of_range);
    EXPECT_EQ(sets.set_count(), 2u) << "예외가 나면 상태가 바뀌지 않아야 한다";
    EXPECT_TRUE(sets.connected(0, 1));
    EXPECT_FALSE(sets.connected(1, 2));
    EXPECT_EQ(sets.set_size(2), 1u);
    EXPECT_EQ(sets.set_size(0), 2u);
}

TEST(Large, MaxSize)
{
    UnionFind sets(kMaxN);
    const size_t half = kMaxN / 2;
    for (size_t i = 0; i < half; ++i)
    {
        sets.unite(i, i + half);
    }
    EXPECT_EQ(sets.element_count(), kMaxN);
    EXPECT_EQ(sets.set_count(), half);
    EXPECT_TRUE(sets.connected(0, half));
    EXPECT_FALSE(sets.connected(0, 1));
    EXPECT_EQ(sets.set_size(kMaxN - 1), 2u);
    EXPECT_THROW(sets.find(kMaxN), out_of_range);
}

TEST(Random, MatchesGraphSearch)
{
    const size_t count = 40;
    mt19937 random(11);
    UnionFind sets(count);
    vector<vector<size_t>> adjacency(count);

    for (int step = 0; step < 300; ++step)
    {
        const size_t a = random() % count;
        const size_t b = random() % count;
        vector<size_t> labels = component_labels(adjacency);

        const bool expected_merge = labels[a] != labels[b];
        ASSERT_EQ(sets.unite(a, b), expected_merge)
            << step << "번째 unite(" << a << ", " << b << ")";
        adjacency[a].push_back(b);
        adjacency[b].push_back(a);

        labels = component_labels(adjacency);
        const size_t components =
            static_cast<size_t>(*max_element(labels.begin(), labels.end())) + 1;
        ASSERT_EQ(sets.set_count(), components) << step << "번째 연산 후";

        const size_t c = random() % count;
        const size_t d = random() % count;
        ASSERT_EQ(sets.connected(c, d), labels[c] == labels[d])
            << step << "번째 connected(" << c << ", " << d << ")";
        const size_t expected_size = static_cast<size_t>(count_if(
            labels.begin(), labels.end(), [&](size_t label) { return label == labels[c]; }));
        ASSERT_EQ(sets.set_size(c), expected_size) << step << "번째 set_size(" << c << ")";
    }
}

// ---- 5. count_zone_groups ----

TEST(CountZoneGroups, Portals)
{
    EXPECT_EQ(count_zone_groups(6, {{0, 1}, {1, 2}, {4, 5}}), 3u);  // {0,1,2} {3} {4,5}
    EXPECT_EQ(count_zone_groups(4, {{0, 1}, {1, 0}, {2, 2}}), 3u);
    EXPECT_EQ(count_zone_groups(3, {}), 3u);
    EXPECT_EQ(count_zone_groups(0, {}), 0u);
    EXPECT_THROW(count_zone_groups(3, {{0, 3}}), out_of_range);
}
