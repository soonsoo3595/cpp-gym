#pragma once

// [23] numeric-set — 과제 (src/numeric_set.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 각 과제에 적힌 표준 알고리즘(<numeric>, 정렬된 범위의 집합 연산)으로 푼다. for·while 로 직접 훑지 않는다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

struct LootDrop
{
    string item;
    int gold;
};

// A1. accumulate. 골드 합 (합은 int 범위를 넘을 수 있다)
long long total_gold(const vector<LootDrop>& drops);

// A2. inner_product. 개수 × 가격의 합. 전제: 두 vector 의 크기가 같다
long long inventory_value(const vector<int>& counts, const vector<int>& prices);

// A3. partial_sum. 날마다 얻은 경험치 → 그날까지의 누적 경험치
vector<long long> cumulative_exp(const vector<int>& daily);

// A4. adjacent_difference. 누적 카운터 기록 → 구간마다 늘어난 양 (첫 원소는 그대로)
vector<int> per_interval(const vector<int>& counter);

// A5. iota. first 부터 1 씩 늘어나는 슬롯 번호 count 개
vector<int> slot_ids(int first, size_t count);

// A6. accumulate (string). 이름을 ", " 로 잇는다. 비었으면 ""
string join_names(const vector<string>& names);

// ---- B. 응용: 친구 목록과 업적 ----
// 모든 id 목록은 오름차순으로 정렬돼 있고 중복이 없다. 결과도 오름차순

// B1. set_intersection. 두 사람의 공통 친구
vector<int> mutual_friends(const vector<int>& a, const vector<int>& b);

// B2. set_difference. 이번에 새로 얻은 업적 (after 에만 있는 것)
vector<int> newly_unlocked(const vector<int>& before, const vector<int>& after);

// B3. includes. 입장 조건: required 업적을 모두 가졌는가
bool meets_requirements(const vector<int>& owned, const vector<int>& required);

// B4. set_symmetric_difference. 두 서버의 접속자 목록 중 한쪽에만 있는 id (동기화 검증)
vector<int> out_of_sync(const vector<int>& server_a, const vector<int>& server_b);
