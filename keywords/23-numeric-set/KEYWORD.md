# [23] numeric-set

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `accumulate`, `inner_product`, `partial_sum`, `adjacent_difference`, `iota`, `set_intersection`, `set_difference`, `set_symmetric_difference`, `includes`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/numeric_set.hpp`에 있다.

## 키워드 개요
`<numeric>`은 합·누적·차분 같은 수치 알고리즘을, `<algorithm>`의 집합 연산은 **정렬된** 두 범위의 교집합·합집합·차집합을 O(N + M)에 계산한다.

## 핵심 개념
- `accumulate(first, last, init, op)`: **결과 타입은 init의 타입**이다. `0`을 넘기면 int로 더한다.
- `inner_product(a.begin(), a.end(), b.begin(), init)`: Σ a[i]·b[i]. 곱도 원소 타입(int)으로 계산된다.
- `partial_sum`은 누적 합, `adjacent_difference`는 그 반대 (첫 원소는 그대로 복사).
- 집합 연산은 두 입력이 같은 기준으로 정렬돼 있어야 하고, 결과를 출력 반복자에 쓴다 (`back_inserter`).

## 실무에서는
- **보상 합계·인벤토리 가치·통계**: accumulate, inner_product (A1·A2).
- **누적 그래프**: 일별 경험치 → 누적 (A3). 반대로 서버의 누적 카운터(보낸 바이트 수 등)를 구간별 증가량으로 바꾸는 것이 adjacent_difference (A4).
- **친구·길드 목록 비교, 업적·조건 검사, 서버 간 상태 동기화 검증**: 정렬된 id 목록의 집합 연산 (B부).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `total_gold` | 합 | accumulate, init 타입 |
| A | `inventory_value` | 개수·가격 곱의 합 | inner_product, 곱의 넘침 |
| A | `cumulative_exp` | 누적 | partial_sum, 결과 타입 |
| A | `per_interval` | 증가량 | adjacent_difference |
| A | `slot_ids` | 연속 번호 | iota |
| A | `join_names` | 이어 붙이기 | accumulate와 string |
| B | 친구·업적·동기화 | 집합 연산 | 정렬 전제, back_inserter |

## 헷갈리는 포인트
1. **A1에서 `accumulate(..., 0, ...)`의 문제는?**
   init이 int라 합이 int로 계산되어 넘친다. `0LL`을 넘긴다. 실수 합에서 `0`을 넘겨 소수가 잘리는 것도 같은 실수다.
2. **A2에서 init을 `0LL`로 해도 넘칠 수 있나?**
   그렇다. `100000 * 100000`은 **곱셈 자체가 int**라 더하기 전에 넘친다. 곱셈 연산자를 직접 넘겨 long long으로 바꿔 곱한다.
3. **A3에서 `partial_sum(daily.begin(), daily.end(), out.begin())`의 누적은 어떤 타입으로 되나?**
   C++14의 partial_sum은 누적값을 **입력 원소 타입(int)**으로 들고 간다. 출력이 long long이어도 중간 합이 int에서 넘친다.
   입력을 먼저 long long vector로 옮기거나, 더하기 연산을 직접 넘겨도 누적 변수 타입은 그대로이므로 입력 타입부터 바꾼다.
4. **A6에서 accumulate로 문자열을 이으면 느리지 않나?**
   C++14에서는 매 단계 문자열을 복사해 O(N²)이 될 수 있다 (C++20부터 이동). 짧은 목록은 괜찮고, 길면 ostringstream이나 reserve 후 +=.
   첫 원소를 init으로 두고 두 번째부터 ", "를 붙이면 앞뒤 구분자 처리가 필요 없다.
5. **정렬되지 않은 목록에 set_intersection을 쓰면?**
   틀린 결과가 나온다 (UB). 입력이 정렬돼 있다는 전제를 지키고, unordered_set이 있다면 그쪽이 더 맞을 수 있다.
6. **unordered_set으로 하면 안 되나?**
   된다. 입력이 이미 정렬돼 있다면 집합 연산이 추가 메모리 없이 O(N + M)이고 결과도 정렬돼 나온다. 정렬돼 있지 않다면 정렬 비용과 비교해 고른다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A1·A6처럼 원소의 일부만 더하거나 원소와 다른 타입으로 쌓을 때는 `accumulate`에 `(누적값, 원소) -> 새 누적값` 람다를 넘긴다.
</details>

<details><summary>힌트 2 — 방향</summary>

A4: `adjacent_difference(in.begin(), in.end(), back_inserter(out))`. B부도 모두 `set_xxx(a..., b..., back_inserter(result))` 형태다.
</details>
