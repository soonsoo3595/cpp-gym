#pragma once

// 모든 소스 파일에 자동으로 포함되는 공용 헤더 (CMake가 MSVC /FI 옵션으로 강제 포함한다).
//   - 자주 쓰는 C++11/14 표준 헤더를 모두 포함한다. 각 파일에서 표준 헤더를 따로 include 하지
//   않아도 된다.
//   - using namespace std; 를 적용한다. 표준 라이브러리는 std:: 없이 쓴다.
//
// 주의: 전역 함수·클래스 이름을 표준 라이브러리 이름(count, distance, size, data, swap, min, max,
//       next, prev, hash, list, array, function …)과 같게 지으면 모호한 호출 오류가 날 수 있다.

// ---- C 라이브러리 ----
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

// ---- 컨테이너 ----
#include <array>
#include <bitset>
#include <deque>
#include <forward_list>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// ---- 문자열·입출력 ----
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

// ---- 알고리즘·반복자·수치 ----
#include <algorithm>
#include <functional>
#include <iterator>
#include <limits>
#include <numeric>
#include <random>
#include <ratio>
#include <regex>

// ---- 메모리·타입·유틸리티 ----
#include <exception>
#include <initializer_list>
#include <memory>
#include <new>
#include <stdexcept>
#include <system_error>
#include <tuple>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <utility>

// ---- 시간·동시성 ----
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <future>
#include <mutex>
#include <shared_mutex>
#include <thread>

using namespace std;
