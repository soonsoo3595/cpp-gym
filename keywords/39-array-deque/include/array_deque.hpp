#pragma once

// [39] array-deque — 과제 (src/array_deque.cpp, src/array_deque_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 크기가 정해진 것은 array, 앞뒤로 넣고 빼는 것은 deque 로 푼다
// - B2 는 O(N) (성능 테스트: N = 10^6, k = 5000, 100ms)

// ---- A. 동작 익히기 ----

// A1. 영문 소문자 'a'~'z' 의 개수. counts[0] 이 'a'. 다른 글자는 무시한다
array<int, 26> letter_counts(const string& text);

// A2. sum_array(values): array<int, N> 의 합 (long long). N 은 0 이어도 된다
// - 함수 템플릿이라 선언과 정의가 src/array_deque_impl.hpp 에 있다

// 3×3 틱택토 판. 'X', 'O', '.'(빈칸)
using Board = array<array<char, 3>, 3>;

// A3. 가로·세로·대각선 중 한 줄을 모두 차지한 쪽 ('X' 또는 'O'). 없으면 '.'. 전제: 이긴 쪽은 많아야 하나
char winner(const Board& board);

// A4. 명령을 차례로 실행한 뒤 deque 의 내용 (앞에서부터)
// - "front x" 는 앞에 x, "back x" 는 뒤에 x, "pop_front", "pop_back" 은 빼기 (비었으면 무시)
vector<int> run_deque_commands(const vector<string>& commands);

// ---- B. 응용: 채팅 기록과 지연 시간 모니터링 ----

// 최근 capacity 줄만 기억하는 채팅 기록
class ChatHistory
{
public:
    explicit ChatHistory(size_t capacity) : _capacity(capacity)
    {
    }

    // B1. 줄을 넣는다. capacity 를 넘으면 가장 오래된 줄을 버린다. capacity 가 0 이면 아무것도 남지 않는다
    void push(const string& line);

    // B1. 가장 최근 n 줄을 오래된 것부터. n 이 저장된 수보다 크면 전부
    vector<string> recent(size_t n) const;

    size_t size() const
    {
        return _lines.size();
    }

private:
    size_t _capacity;
    deque<string> _lines;
};

// B2. 길이 k 인 연속 구간마다 최댓값 (왼쪽 구간부터, 결과 크기 N - k + 1). 최근 k 틱의 최대 지연 시간
// - 단조 deque 에 인덱스를 둔다. O(N)
// - 전제: 1 <= k <= values.size()
vector<int> sliding_window_max(const vector<int>& values, size_t k);

#include "array_deque_impl.hpp"
