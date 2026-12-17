#pragma once

// [002] LIS — 가장 긴 증가하는 부분 수열 (세 가지 방법) — 과제 (src/lis.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언은 바꾸지 않는다
// - 부분 수열: 원래 순서를 지키며 골라낸 것 (연속일 필요 없음). 증가: 엄격히 증가 (a < b)
// - values 는 int 범위의 값이고 같은 값이 여러 번 나올 수 있다. 빈 수열의 길이는 0
// - 각 함수는 적힌 방법으로 푼다. 다른 함수를 불러 답을 얻지 않는다 (예: 3 에서 2 를 부르지 않는다)
// - map / set 금지
// - 시간 제한은 PROBLEM.md (성능 테스트: N = 10^6, dp 만 N = 10^4)

// 1. 동적 계획법: dp[i] = i 번 원소로 끝나는 LIS 길이. O(N²). 이분 탐색 금지
size_t lis_length_dp(const vector<int>& values);

// 2. 길이별 끝값의 최솟값 배열 + 이분 탐색 (lower_bound). O(N log N)
size_t lis_length_binary_search(const vector<int>& values);

// 3. 좌표 압축 + 펜윅 트리(또는 세그먼트 트리)의 구간 최댓값. O(N log N)
//    길이별 끝값 배열(2 의 방법) 금지. 좌표 압축의 sort / unique / lower_bound 는 된다
size_t lis_length_fenwick(const vector<int>& values);

// 4. LIS 하나를 실제 값으로 (여러 개면 아무거나). O(N log N)
vector<int> lis_sequence(const vector<int>& values);

// 5. 가장 긴 비감소 (a <= b) 부분 수열의 길이. O(N log N)
size_t longest_non_decreasing_length(const vector<int>& values);
