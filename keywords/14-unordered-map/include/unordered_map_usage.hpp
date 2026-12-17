#pragma once

// [14] unordered-map — 과제 (A·B: src/unordered_map_usage.cpp, C: src/my_hash_map.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 unordered_map 으로 푼다. 평균 O(1) 연산만 쓴다 (전체를 훑어서 찾지 않는다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 단어별 등장 횟수. operator[] 로 센다
unordered_map<string, int> count_words(const vector<string>& words);

// A2. name 의 값. 없으면 fallback. table 에 원소를 추가하지 않는다 (find)
int value_or(const unordered_map<string, int>& table, const string& name, int fallback);

// A3. name 이 없으면 id 로 등록하고 true. 이미 있으면 바꾸지 않고 false
// - 한 번의 조회로 끝낸다 (insert/emplace 의 반환값 pair<iterator, bool> 을 쓴다)
bool try_register(unordered_map<string, int>& names, const string& name, int id);

// ---- B. 응용: 플레이어 등록부와 공간 해시 ----

struct PlayerInfo
{
    int id;
    string name;
    int level;
};

// id 와 이름 두 가지로 찾을 수 있는 등록부. 이름은 겹치지 않는다
class PlayerRegistry
{
public:
    // B1. 등록한다. id 나 이름이 이미 있으면 바꾸지 않고 false
    bool add(const PlayerInfo& player);

    // B1. id 로 찾는다. 없으면 nullptr
    const PlayerInfo* find_by_id(int id) const;

    // B1. 이름으로 찾는다. 없으면 nullptr
    const PlayerInfo* find_by_name(const string& name) const;

    // B2. 이름을 바꾼다. id 가 없거나 new_name 을 다른 플레이어가 쓰면 false (아무것도 바뀌지 않는다)
    // - 같은 이름으로 바꾸면 true
    bool rename(int id, const string& new_name);

    // B2. 지운다. 없으면 false
    bool remove(int id);

    size_t size() const
    {
        return _byId.size();
    }

private:
    unordered_map<int, PlayerInfo> _byId;
    unordered_map<string, int> _idByName;
};

// 격자 칸 좌표
struct GridCell
{
    int x;
    int y;

    bool operator==(const GridCell& other) const
    {
        return x == other.x && y == other.y;
    }
};

// B3. GridCell 의 해시. x, y 를 섞어서 (x, y) 와 (y, x) 가 보통 다른 값이 되게 한다
struct GridCellHash
{
    size_t operator()(const GridCell& cell) const;
};

struct Position
{
    int x;
    int y;
};

// B3. 위치를 cell_size 크기 칸으로 묶어 칸별 개수를 센다. 칸 좌표는 x / cell_size 를 내림한 값 (음수도 내림)
// - 전제: cell_size > 0
unordered_map<GridCell, int, GridCellHash> count_by_cell(const vector<Position>& positions, int cell_size);

// ---- C. 직접 구현: MyHashMap ----

// 체이닝 해시 맵. 버킷마다 (키, 값) 목록을 둔다
// - 처음 버킷 수는 8. 키의 버킷 = Hash()(key) % bucket_count()
// - 원소 수가 버킷 수를 넘으면 (load factor > 1) 버킷 수를 2배로 늘리고 모두 다시 나눈다
template <typename K, typename V, typename Hash = hash<K>>
class MyHashMap
{
public:
    MyHashMap() : _buckets(8)
    {
    }

    // C1. 없으면 넣고 true, 있으면 값을 바꾸고 false
    bool insert_or_assign(const K& key, const V& value);

    // C1. 값을 가리키는 포인터. 없으면 nullptr
    V* find(const K& key);
    const V* find(const K& key) const;

    // C2. 지우고 true. 없으면 false
    bool erase(const K& key);

    // C3. 원소 count 개를 넣어도 rehash 되지 않게 버킷 수를 늘린다 (count 이상인 가장 작은 8 × 2^k). 줄이지는 않는다
    void reserve(size_t count);

    // C4. 키가 없으면 V() 를 넣고, 값의 참조를 돌려준다
    V& operator[](const K& key);

    size_t size() const
    {
        return _size;
    }

    size_t bucket_count() const
    {
        return _buckets.size();
    }

private:
    vector<vector<pair<K, V>>> _buckets;
    size_t _size = 0;
};

#include "my_hash_map.hpp"
