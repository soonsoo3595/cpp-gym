# [21] algorithm-search

- 난이도: ★★☆☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: `find_if`, `all_of`/`any_of`/`none_of`, `equal_range`, `adjacent_find`, `minmax_element`, `lower_bound`/`upper_bound`, `search`, `partial_sum`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/algorithm_search.hpp`에 있다.

## 키워드 개요
`<algorithm>`의 찾기 알고리즘은 반복자 범위 `[first, last)`를 받아 반복자(또는 bool, 개수)를 돌려준다.
못 찾으면 `last`를 돌려준다. 직접 쓴 for문보다 의도가 이름에 드러나고, 경계 실수가 줄어든다.

## 핵심 개념
- 선형 찾기: `find`, `find_if`, `count_if`, `adjacent_find`, `search`, `mismatch` — O(N), 정렬 필요 없음.
- 이진 찾기: `lower_bound`(이상 첫 위치), `upper_bound`(초과 첫 위치), `equal_range`(둘 다), `binary_search`(있나만) — **정렬된** 범위, O(log N).
- `all_of`는 빈 범위에서 true, `any_of`는 false, `none_of`는 true (수학의 "모든"·"존재"와 같다).
- `min_element`·`max_element`·`minmax_element`는 반복자를 돌려준다. 빈 범위면 `last`라 역참조하면 안 된다.

## 실무에서는
- **레벨·등급 표**: 누적 경험치 표에서 현재 레벨 찾기 (B1). 데미지 구간표, 가격 구간표도 같다.
- **가중치 랜덤 드롭**: 누적 가중치 + `upper_bound`는 드롭 테이블·가챠·스폰 확률의 표준 구현이다 (B2).
- **중복 패킷 검출**: 재전송으로 같은 순번이 연달아 오는지 (A4).
- **입력 버퍼에서 콤보 찾기**, 패킷 스트림에서 매직 넘버 찾기: `search` (B3).
- **파티 상태 확인**: 시작 전에 모두 준비됐는지 (A2).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `first_low_hp` | 조건에 맞는 첫 원소 | find_if, 반복자 → 포인터 |
| A | `check_party` | 파티 상태 | all_of / any_of / none_of, 빈 범위 |
| A | `count_level` | 같은 값 개수 | equal_range |
| A | `first_repeated_packet` | 연속 중복 | adjacent_find |
| A | `level_spread` | 최소·최대 | minmax_element |
| B | `level_for_exp` | 레벨표 | upper_bound 경계 |
| B | `pick_drop` | 가중치 드롭 | partial_sum + upper_bound |
| B | `find_combo` | 콤보 입력 | search |

## 헷갈리는 포인트
1. **A1에서 반복자를 포인터로 바꾸는 방법은?**
   `it == end()`이면 nullptr, 아니면 `&*it`. vector 반복자를 그대로 포인터로 쓸 수 있다고 가정하면 안 된다 (MSVC Debug에서는 클래스다).
2. **B1에서 lower_bound를 쓰면?**
   exp가 정확히 필요 경험치와 같을 때(100) 레벨업이 안 된 것으로 나온다. "필요량 이하인 항목 수"는 `upper_bound(exp) - begin`이다.
3. **B2에서 lower_bound를 쓰면?**
   누적 {6, 9, 10}에서 roll 6은 common이 아니라 rare여야 한다. `roll < 누적값`인 첫 항목, 즉 upper_bound다. lower_bound는 경계 값에서 한 칸 앞을 고른다.
4. **정렬되지 않은 범위에 lower_bound를 쓰면?**
   컴파일되고 아무 값이나 나온다 (MSVC Debug는 정렬 여부를 일부 검사해 assert한다). 전제를 지키는 것은 호출하는 쪽의 책임이다.
5. **`search`와 `find`의 차이는?**
   find는 원소 하나, search는 부분 범위를 찾는다. 문자열은 `string::find`가 더 간단하지만, search는 vector·deque 같은 모든 범위에 쓸 수 있다.
   빈 패턴이면 search는 first를 돌려준다 (B3이 -1로 따로 처리하는 이유).
6. **`count_level`을 `count`로 하면?**
   답은 같지만 O(N)이다. 정렬돼 있다는 정보를 쓰지 않은 것이다. LargeInput 테스트에서 시간 차이가 크다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

위치를 정수로 바꿀 때는 `distance(begin, it)` 또는 `it - begin` (임의 접근 반복자). 반환형에 맞게 static_cast한다.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: 가중치만 담은 vector를 만들고 `partial_sum`으로 누적한 뒤 `upper_bound(누적, roll)`의 인덱스로 entries를 찾는다.
</details>
