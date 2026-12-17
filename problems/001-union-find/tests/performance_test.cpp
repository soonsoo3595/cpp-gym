// [001] Union-Find — 성능 테스트 (Release 빌드에서 실행)
// PROBLEM.md의 최대 데이터 크기와 시간 제한을 그대로 사용한다.
// 사슬 모양으로 합치는 입력에서, 크기 기준 합치기도 경로 압축도 없는 풀이는 find 가 O(N)이 되어
// 제한을 크게 넘는다.

#include <gtest/gtest.h>

#include "cppgym/perf.hpp"
#include "union_find.hpp"

constexpr size_t kMaxN = 1'000'000;  // PROBLEM.md 입력 조건: N ≤ 10^6
constexpr size_t kQueries = 1'000'000;  // 합치기 약 10^6 번 + 질의 10^6 번 = 연산 약 2×10^6
constexpr chrono::milliseconds kTimeLimit{1000};  // PROBLEM.md 시간 제한

// 0-1-2-...-(N-1) 사슬로 합친 뒤 여기저기를 묻는다. forward 면 unite(i, i+1), 아니면 unite(i+1, i)
static void run_chain(bool forward)
{
    size_t connected_answers = 0;
    size_t sets_left = 0;
    size_t first_set_size = 0;
    expect_within_time_limit(kTimeLimit,
                             [&]
                             {
                                 UnionFind sets(kMaxN);
                                 for (size_t i = 0; i + 1 < kMaxN; ++i)
                                 {
                                     if (forward)
                                     {
                                         sets.unite(i, i + 1);
                                     }
                                     else
                                     {
                                         sets.unite(i + 1, i);
                                     }
                                 }
                                 connected_answers = 0;
                                 for (size_t q = 0; q < kQueries; ++q)
                                 {
                                     const size_t a = (q * 7919) % kMaxN;
                                     const size_t b = kMaxN - 1 - (q * 104729) % kMaxN;
                                     if (sets.connected(a, b))
                                     {
                                         ++connected_answers;
                                     }
                                 }
                                 sets_left = sets.set_count();
                                 first_set_size = sets.set_size(0);
                             });
    EXPECT_EQ(connected_answers, kQueries);
    EXPECT_EQ(sets_left, 1u);
    EXPECT_EQ(first_set_size, kMaxN);
}

TEST(Performance, ChainForward)
{
    run_chain(true);
}

TEST(Performance, ChainBackward)
{
    run_chain(false);
}

// i 와 i + kGroups 를 무작위 순서로 합쳐 i % kGroups 가 같은 원소끼리 한 집합이 되게 한다
TEST(Performance, RandomOrderGroups)
{
    constexpr size_t kGroups = 1000;
    mt19937 random(2024);

    vector<pair<size_t, size_t>> edges;
    edges.reserve(kMaxN - kGroups);
    for (size_t i = 0; i + kGroups < kMaxN; ++i)
    {
        edges.emplace_back(i, i + kGroups);
    }
    shuffle(edges.begin(), edges.end(), random);

    // 절반은 같은 그룹, 절반은 무작위 쌍
    vector<pair<size_t, size_t>> queries(kQueries);
    for (size_t q = 0; q < kQueries; ++q)
    {
        const size_t a = random() % kMaxN;
        const size_t b = (q % 2 == 0) ? (a % kGroups) + kGroups * (random() % (kMaxN / kGroups))
                                      : random() % kMaxN;
        queries[q] = make_pair(a, b);
    }

    size_t wrong_answers = 0;
    size_t sets_left = 0;
    size_t group_size = 0;
    expect_within_time_limit(kTimeLimit,
                             [&]
                             {
                                 UnionFind sets(kMaxN);
                                 for (const auto& edge : edges)
                                 {
                                     sets.unite(edge.first, edge.second);
                                 }
                                 wrong_answers = 0;
                                 for (const auto& query : queries)
                                 {
                                     const bool expected =
                                         query.first % kGroups == query.second % kGroups;
                                     if (sets.connected(query.first, query.second) != expected)
                                     {
                                         ++wrong_answers;
                                     }
                                 }
                                 sets_left = sets.set_count();
                                 group_size = sets.set_size(kMaxN - 1);
                             });
    EXPECT_EQ(wrong_answers, 0u);
    EXPECT_EQ(sets_left, kGroups);
    EXPECT_EQ(group_size, kMaxN / kGroups);
}
