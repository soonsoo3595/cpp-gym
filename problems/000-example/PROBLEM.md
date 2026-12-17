# [000] 정수 배열의 합 (예제)

- 난이도: ★☆☆☆☆
- 예상 소요 시간: 10분
- 상태: 예제

> 채점 파이프라인(빌드 → 정답 테스트 → Sanitizer → 성능 테스트)을 검증하기 위한 예제다.
> 규칙의 유일한 예외로 **구현까지 완성된 상태**로 제공된다. 새 문제를 만들 때 형식 참고용으로 쓴다.

## 학습 포인트
- `const vector<int>&`로 배열을 복사 없이 전달하기
- 누적 타입 선택: `int` 합계의 오버플로는 정의되지 않은 동작(UB)이다
- 잘못된 인자를 예외(`out_of_range`)로 알리기, `noexcept`

## 문제 설명
정수 배열의 **전체 합**과 **구간 합**을 구하는 함수 두 개를 구현한다.

## 구현할 인터페이스
`include/array_sum.hpp`

```cpp
long long sum(const vector<int>& values) noexcept;
long long range_sum(const vector<int>& values, size_t first, size_t last);
```

- `sum`: 모든 원소의 합. 빈 배열이면 0.
- `range_sum`: 반열린 구간 `[first, last)`의 합. `first == last`이면 0.

## 입력 조건
- 데이터 개수: 0 ≤ N ≤ 10,000,000
- 값의 범위: -10^9 ≤ v ≤ 10^9 (합의 절댓값은 최대 10^16 → 64비트 정수에 들어간다)
- 예외 상황: `range_sum`에서 `first > last` 또는 `last > values.size()`이면 `out_of_range`

## 제한
- 시간 제한: N = 10^7에서 함수 한 번 호출당 100 ms (Release 빌드)
- 메모리 제한: 입력 외 추가 메모리 O(1)
- 요구 시간 복잡도: O(N)
- 요구 공간 복잡도: O(1)

## 금지 사항
- `accumulate` 등 합계를 대신 계산하는 표준 알고리즘 사용 금지
- 입력 배열 복사 금지

## 예시
```cpp
sum({1, 2, 3})                 // 6
sum({})                        // 0
range_sum({1, 2, 3, 4}, 1, 3)  // 5 (2 + 3)
range_sum({1, 2, 3}, 3, 3)     // 0 (빈 구간)
range_sum({1, 2, 3}, 2, 1)     // out_of_range
```

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

`int`의 최댓값은 약 2.1 × 10^9 이다. 10^9을 세 번만 더해도 넘친다.
부호 있는 정수 오버플로는 "값이 돌아간다"가 아니라 정의되지 않은 동작이다.
</details>
<details><summary>힌트 2 — 방향</summary>

합계는 처음부터 64비트 타입(`long long`)으로 누적한다.
`range_sum`은 구간을 먼저 검사한 뒤 인덱스 `first`부터 `last - 1`까지 더한다.
</details>
<details><summary>힌트 3 — 의사코드</summary>

```
sum(values):
    total ← 0 (64비트)
    for v in values: total ← total + v
    return total

range_sum(values, first, last):
    if first > last or last > size(values): throw out_of_range
    total ← 0 (64비트)
    for i in [first, last): total ← total + values[i]
    return total
```
</details>
