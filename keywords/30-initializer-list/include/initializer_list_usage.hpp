#pragma once

// [30] initializer-list — 과제 (src/initializer_list_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 목록은 initializer_list 로 받는다 (vector 로 받지 않는다)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 목록의 합. 빈 목록이면 0
long long total(initializer_list<int> values);

// A2. 목록 중 가장 큰 값. 빈 목록이면 invalid_argument
int highest(initializer_list<int> values);

// 아이템 id 목록
class IdList
{
public:
    IdList() = default;

    // 같은 id 를 count 개 (AI 구현)
    IdList(size_t count, int id) : _ids(count, id)
    {
    }

    // A3. 목록 그대로 담는다. IdList{3, 7} 은 {3, 7}, IdList(3, 7) 은 {7, 7, 7}
    IdList(initializer_list<int> ids);

    // A4. 목록을 끝에 덧붙인다
    void append(initializer_list<int> ids);

    // A5. 내용을 목록으로 바꾼다 (list = {1, 2})
    IdList& operator=(initializer_list<int> ids);

    const vector<int>& ids() const
    {
        return _ids;
    }

private:
    vector<int> _ids;
};

// ---- B. 응용: 맵 리터럴과 드롭 표 ----

// 테스트·툴에서 작은 맵을 리터럴로 적는 격자. '#' 벽, '.' 길 같은 칸 값을 int 로 담는다
class TileMap
{
public:
    // B1. 중첩 목록으로 만든다. 행 우선으로 _cells 한 줄에 담는다
    // - 행마다 길이가 다르면 invalid_argument. 빈 목록이면 0 × 0
    // - TileMap{{1, 2, 3}, {4, 5, 6}} 은 2 행 3 열
    TileMap(initializer_list<initializer_list<int>> rows);

    // B1. (row, col) 칸. 범위 밖이면 out_of_range
    int at(size_t row, size_t col) const;

    size_t rows() const
    {
        return _rows;
    }

    size_t cols() const
    {
        return _cols;
    }

private:
    size_t _rows = 0;
    size_t _cols = 0;
    vector<int> _cells;
};

struct Drop
{
    string item;
    int weight;
};

// 가중치 드롭 표. DropTable{{"potion", 70}, {"sword", 30}}
class DropTable
{
public:
    // B2. 목록 그대로 담는다. weight 가 0 이하인 항목이 있으면 invalid_argument
    DropTable(initializer_list<Drop> drops);

    // B3. 가중치 합
    int total_weight() const;

    // B3. 항목을 더한다. 이미 있는 item 이면 weight 를 더한다. weight 검사는 B2 와 같다
    void add(initializer_list<Drop> drops);

    const vector<Drop>& drops() const
    {
        return _drops;
    }

private:
    vector<Drop> _drops;
};
