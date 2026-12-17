#pragma once

// [22] algorithm-modify — 과제 (src/algorithm_modify.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 각 과제에 적힌 표준 알고리즘으로 푼다. for·while 로 직접 훑지 않는다 (B2 의 "다시 찾기" 반복은 허용)
// - 성능 요구 없음

struct Entity
{
    int id;
    int hp;
    bool online;
};

// ---- A. 동작 익히기 ----

// A1. transform. 기본 데미지에 percent% 를 곱한 값 (정수 나눗셈, 0 쪽으로 버림)
vector<int> scaled_damage(const vector<int>& base, int percent);

// A2. copy_if + back_inserter. online 인 엔티티만 원래 순서로
vector<Entity> online_entities(const vector<Entity>& entities);

// A3. remove_if + erase. hp <= 0 인 엔티티를 지운다. 남은 것의 순서는 유지
void erase_dead(vector<Entity>& entities);

// A4. sort + unique + erase. 중복 id 를 없애고 오름차순으로
void dedupe_ids(vector<int>& ids);

// A5. rotate. 턴 순서를 k 칸 앞으로 돌린다 ({1,2,3,4}, k=1 → {2,3,4,1}). k 는 size 보다 클 수 있다
void rotate_turns(vector<int>& order, size_t k);

// A6. stable_partition. online 인 엔티티를 앞으로 모은다. 각 그룹 안의 순서는 유지
void online_first(vector<Entity>& entities);

// ---- B. 응용: 디스폰 처리와 채팅 필터 ----

// B1. hp <= 0 인 엔티티를 지우고, 지운 엔티티의 id 를 원래 순서로 돌려준다 (클라이언트에 디스폰 알림)
// - stable_partition 으로 산 것과 죽은 것을 나누고, 죽은 쪽 id 를 transform 으로 뽑은 뒤 erase 한다
vector<int> despawn_dead(vector<Entity>& entities);

// B2. text 안에서 banned 가 나오는 곳을 모두 '*' 로 덮는다. 대소문자를 구분하지 않는다
// - search (대소문자 무시 비교 람다) 로 찾고 fill_n 으로 덮는다. 덮은 뒤 그 다음 글자부터 다시 찾는다
// - banned 가 비었으면 그대로
string censor(string text, const string& banned);
