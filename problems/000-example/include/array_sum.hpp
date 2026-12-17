#pragma once

// 모든 원소의 합을 반환한다. 빈 배열이면 0을 반환한다.
// 복잡도: 시간 O(N), 추가 공간 O(1)
long long sum(const vector<int>& values) noexcept;

// [first, last) 구간의 합을 반환한다. first == last 이면 0을 반환한다.
// 예외: first > last 이거나 last > values.size() 이면 out_of_range
// 복잡도: 시간 O(last - first), 추가 공간 O(1)
long long range_sum(const vector<int>& values, size_t first, size_t last);
