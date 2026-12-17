#pragma once

// [21] algorithm-search — 과제 (src/algorithm_search.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 각 과제에 적힌 표준 알고리즘으로 푼다. for·while 로 직접 훑지 않는다
// - 정렬된 입력의 찾기는 O(log N)

struct Player
{
    int id;
    int hp;
    bool ready;
};

// ---- A. 동작 익히기 ----

// A1. find_if. hp 가 threshold 이하인 첫 플레이어. 없으면 nullptr
const Player* first_low_hp(const vector<Player>& players, int threshold);

struct PartyCheck
{
    bool allReady;   // 모두 ready (빈 파티면 true)
    bool anyDead;    // hp <= 0 인 플레이어가 있다
    bool noneReady;  // 아무도 ready 가 아니다 (빈 파티면 true)
};

// A2. all_of, any_of, none_of
PartyCheck check_party(const vector<Player>& players);

// A3. equal_range. 오름차순으로 정렬된 levels 에서 level 과 같은 원소 수
size_t count_level(const vector<int>& sorted_levels, int level);

// A4. adjacent_find. 연속으로 두 번 받은 첫 패킷 번호의 위치. 없으면 -1
int first_repeated_packet(const vector<int>& sequence_numbers);

// A5. minmax_element. (가장 낮은 레벨, 가장 높은 레벨). 비었으면 invalid_argument
pair<int, int> level_spread(const vector<int>& levels);

// ---- B. 응용: 레벨표, 드롭 표, 콤보 입력 ----

// B1. upper_bound. required[i] 는 레벨 i+2 가 되는 데 필요한 누적 경험치 (오름차순)
// - exp 로 도달한 레벨. 레벨은 1 부터. 예: required = {100, 300}, exp 100 → 2, exp 299 → 2, exp 300 → 3
int level_for_exp(const vector<long long>& required, long long exp);

struct DropEntry
{
    string item;
    int weight;  // > 0
};

// B2. 가중치 드롭: roll 이 [0, 가중치 합) 일 때 고른 아이템
// - 누적 가중치 표를 partial_sum 으로 만들고 upper_bound 로 찾는다
// - 예: {a:1, b:3} 이면 roll 0 → a, roll 1~3 → b
// - 전제: entries 가 비지 않았고 roll 은 범위 안
string pick_drop(const vector<DropEntry>& entries, int roll);

// B3. search. inputs 에서 combo 가 처음 나오는 위치. 없거나 combo 가 비었으면 -1
int find_combo(const string& inputs, const string& combo);
