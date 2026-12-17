#pragma once

// [15] priority-queue — 과제 (A·B: src/priority_queue_usage.cpp, C: src/my_priority_queue.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 priority_queue 로 푼다 (전체 정렬 sort 금지)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 큰 값 k 개를 큰 것부터 돌려준다. 크기 k 인 최소 힙(greater<int>)을 유지한다. O(N log k)
// - k >= values.size() 면 전부, k == 0 이면 빈 벡터
vector<int> top_k(const vector<int>& values, size_t k);

struct Job
{
    int id;
    int deadline;
};

// A2. 마감이 이른 순서로 id 를 돌려준다. 마감이 같으면 id 가 작은 것이 먼저
// - priority_queue 의 비교에 람다를 쓴다 (decltype(람다) 를 세 번째 템플릿 인자로)
vector<int> order_by_deadline(const vector<Job>& jobs);

// A3. 정렬된 여러 목록을 하나의 정렬된 목록으로 합친다. 힙에는 목록마다 원소 하나씩만 둔다. O(N log k)
vector<int> merge_sorted_lists(const vector<vector<int>>& lists);

// ---- B. 응용: 취소할 수 있는 타이머 큐 ----

// 서버의 타이머. 시각이 된 타이머를 순서대로 꺼낸다
// - 같은 시각이면 먼저 추가한 것이 먼저
// - 취소는 힙에서 바로 지우지 않고 _alive 에서만 지운다. 꺼낼 때 _alive 에 같은 sequence 로 있는 것만 울린다 (지연 삭제)
// - 취소한 id 를 다시 add 해도 옛 타이머는 울리지 않는다
class TimerQueue
{
public:
    // B1. at 시각에 울릴 타이머 id 를 추가한다. 전제: 살아 있는 타이머의 id 와 겹치지 않는다
    void add(int at, int id);

    // B2. 살아 있는 타이머 id 를 취소하고 true. 없거나 이미 울렸거나 취소됐으면 false
    bool cancel(int id);

    // B3. at <= now 인 살아 있는 타이머 id 를 순서대로 꺼낸다 (취소된 것은 버린다)
    vector<int> pop_expired(int now);

    // 살아 있는 (울리지도 취소되지도 않은) 타이머 수
    size_t pending() const
    {
        return _alive.size();
    }

private:
    struct Timer
    {
        int at;
        long long sequence;  // 추가한 순서
        int id;
    };

    // priority_queue 는 "가장 큰" 것을 top 에 둔다. 늦은 것을 크다고 하면 가장 이른 것이 top
    struct Later
    {
        bool operator()(const Timer& a, const Timer& b) const
        {
            if (a.at != b.at)
            {
                return a.at > b.at;
            }
            return a.sequence > b.sequence;
        }
    };

    priority_queue<Timer, vector<Timer>, Later> _heap;
    unordered_map<int, long long> _alive;  // 살아 있는 타이머: id → 그 타이머의 sequence
    long long _nextSequence = 0;
};

// ---- C. 직접 구현: MyPriorityQueue ----

// vector 위의 이진 힙. compare(a, b) 가 true 면 a 가 b 보다 "작다" (top 은 가장 큰 원소)
// - 인덱스 i 의 자식은 2i+1, 2i+2, 부모는 (i-1)/2
template <typename T, typename Compare = less<T>>
class MyPriorityQueue
{
public:
    explicit MyPriorityQueue(Compare compare = Compare()) : _compare(compare)
    {
    }

    // C1. values 로 힙을 만든다. 아래에서부터 sift down 하는 O(N) 방법으로 (push 를 N 번 하지 않는다)
    explicit MyPriorityQueue(vector<T> values, Compare compare = Compare());

    // C2. 넣고 위로 올린다 (sift up). O(log N)
    void push(T value);

    // C3. top 을 지우고 마지막 원소를 루트로 옮겨 내린다 (sift down). O(log N). 전제: 비어 있지 않다
    void pop();

    // C4. 가장 큰 원소. 전제: 비어 있지 않다
    const T& top() const;

    size_t size() const
    {
        return _heap.size();
    }

    bool empty() const
    {
        return _heap.empty();
    }

private:
    vector<T> _heap;
    Compare _compare;
};

#include "my_priority_queue.hpp"
