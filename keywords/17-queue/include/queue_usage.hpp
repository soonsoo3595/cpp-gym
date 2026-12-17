#pragma once

// [17] queue — 과제 (A·B: src/queue_usage.cpp, C: src/my_queue.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 queue (또는 deque) 로 푼다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// 격자 지도. '.' 은 지나갈 수 있고 '#' 은 벽. 모든 행의 길이는 같다
using Grid = vector<string>;

struct Cell
{
    int row;
    int col;
};

// A1. 상하좌우로 한 칸씩 움직여 from 에서 to 까지의 최소 이동 수. 갈 수 없으면 -1
// - from == to 면 0. 전제: from, to 는 격자 안의 '.' 칸
int shortest_path(const Grid& grid, Cell from, Cell to);

struct Task
{
    int id;
    int remaining;  // 남은 작업량 (> 0)
};

// A2. 라운드 로빈: 앞에서 꺼내 quantum 만큼 처리하고, 남았으면 뒤에 다시 넣는다. 끝난 순서대로 id
// - 전제: quantum > 0
vector<int> round_robin(const vector<Task>& tasks, int quantum);

// ---- B. 응용: 요청 제한과 흐름장(flow field) ----

// 최근 window 동안 최대 max_requests 번까지만 허용한다 (슬라이딩 윈도)
// - 시각 t 의 요청은 (t - window, t] 안의 허용된 요청 수가 max_requests 보다 적으면 허용
class RateLimiter
{
public:
    RateLimiter(int max_requests, int window) : _maxRequests(max_requests), _window(window)
    {
    }

    // B1. now 시각의 요청을 허용하면 기록하고 true, 아니면 false (기록하지 않는다)
    // - 전제: now 는 이전 호출보다 작지 않다
    // - 윈도 밖으로 나간 기록은 앞에서부터 버린다
    bool allow(int now);

private:
    int _maxRequests;
    int _window;
    queue<int> _accepted;
};

// B2. 모든 '.' 칸에서 가장 가까운 목표 칸까지의 이동 수. 벽과 갈 수 없는 칸은 -1
// - 목표가 여러 개면 모두 시작점으로 한 번의 BFS (목표마다 따로 BFS 하지 않는다)
// - 결과는 grid 와 같은 크기
vector<vector<int>> distance_to_nearest(const Grid& grid, const vector<Cell>& targets);

// ---- C. 직접 구현: MyQueue ----

// 원형 버퍼 큐. _slots 의 _head 부터 _size 개가 원소다 (끝을 넘으면 0 으로 돌아간다)
// - 빈 큐의 _slots 크기는 0. 가득 차면 크기를 2배(0 이면 4)로 늘리고 원소를 앞에서부터 다시 놓는다
// - 전제: T 는 기본 생성할 수 있다
template <typename T>
class MyQueue
{
public:
    // C1. 끝에 넣는다
    void push(T value);

    // C2. 앞에서 뺀다. 전제: 비어 있지 않다
    void pop();

    // C2. 맨 앞 / 맨 뒤. 전제: 비어 있지 않다
    T& front();
    T& back();

    // C3. 앞에서 index 번째. index >= size() 면 out_of_range
    T& at(size_t index);

    size_t size() const
    {
        return _size;
    }

    bool empty() const
    {
        return _size == 0;
    }

    size_t capacity() const
    {
        return _slots.size();
    }

private:
    vector<T> _slots;
    size_t _head = 0;
    size_t _size = 0;
};

#include "my_queue.hpp"
