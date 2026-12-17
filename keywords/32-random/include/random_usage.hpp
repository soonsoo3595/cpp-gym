#pragma once

// [32] random — 과제 (src/random_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - <random> 의 엔진(mt19937)과 분포로 푼다. rand(), srand(), % 로 범위 줄이기 금지
// - seed 를 받는 함수는 같은 seed 면 항상 같은 결과를 낸다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. mt19937(seed) 의 처음 count 개 출력 그대로
vector<uint32_t> raw_sequence(uint32_t seed, size_t count);

// A2. 주사위 count 번 (각 1~6, 고르게)
vector<int> roll_dice(uint32_t seed, size_t count);

// A3. chance (0~1) 확률로 치명타가 나는 공격을 attacks 번 했을 때 치명타 수
int count_crits(uint32_t seed, double chance, int attacks);

// A4. values 를 섞은 사본 (shuffle)
vector<int> shuffled(vector<int> values, uint32_t seed);

// ---- B. 응용: 드롭 굴림과 일일 퀘스트 ----

// 엔진을 멤버로 두고 계속 쓰는 드롭 굴림기
class LootRoller
{
public:
    // B1. 아이템과 가중치. 가중치에 비례하는 확률로 고른다 (discrete_distribution)
    // - items 와 weights 의 크기가 다르거나 비었으면 invalid_argument
    LootRoller(uint32_t seed, vector<string> items, const vector<double>& weights);

    // B1. 한 번 굴린다. 같은 seed 로 만든 굴림기는 같은 순서로 고른다
    const string& roll();

private:
    mt19937 _engine;
    vector<string> _items;
    discrete_distribution<size_t> _pick;
};

// B2. pool 에서 서로 다른 퀘스트 k 개를 고르게 고른다 (같은 퀘스트를 두 번 고르지 않는다)
// - 결과는 pool 에서의 원래 순서대로. k > pool.size() 면 invalid_argument
// - 날마다 seed 를 바꾸면(예: 날짜) 모든 서버가 같은 오늘의 퀘스트를 고른다
vector<string> daily_quests(const vector<string>& pool, size_t k, uint32_t seed);
