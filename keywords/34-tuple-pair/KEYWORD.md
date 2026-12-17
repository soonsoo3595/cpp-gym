# [34] tuple-pair

- 난이도: ★★★★☆
- 예상 소요 시간: 80분
- 관련 표준 기능: `pair`, `tuple`, `make_tuple`, `tie`, `get<I>`, `tuple_cat`, `index_sequence`, `decltype(auto)`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/tuple_pair.hpp`에 있다.

## 키워드 개요
`pair`는 값 둘, `tuple`은 값 여럿을 이름 없이 묶는다. 함수에서 여러 값을 돌려주거나, 여러 키로 비교하거나,
인자 목록을 저장할 때 쓴다. 원소는 `get<0>(t)`처럼 **컴파일 시간 인덱스**로 꺼낸다.

## 핵심 개념
- `tie(a, b, c)`는 참조들의 tuple이다. `tie(a, b) = f();`로 풀고, `tie(x.a, x.b) < tie(y.a, y.b)`로 사전식 비교한다.
- pair와 tuple은 `<`가 앞 원소부터 사전식으로 정의돼 있어 map의 키로 그대로 쓸 수 있다.
- `index_sequence<0, 1, 2>`: 컴파일 시간 정수 목록. `make_index_sequence<N>`으로 만들고, `get<I>(t)...`처럼 펼친다 (C++14).
- `decltype(auto)`: 반환식의 타입을 참조까지 그대로 돌려준다. `auto`는 참조를 뗀다.

## 실무에서는
- **여러 값 반환**: 통계, (성공 여부, 값, 오류 메시지). 다만 필드가 의미 있는 이름을 가져야 하면 구조체가 낫다.
- **여러 기준 정렬**: 랭킹·인벤토리 비교를 tie 한 줄로 (A3).
- **좌표 키**: `map<pair<int,int>, T>`로 격자 오브젝트를 행 단위로 정렬해 두고 범위로 꺼낸다 (B1).
- **지연 호출·작업 큐·RPC**: 함수와 인자를 tuple에 저장했다가 다른 스레드나 다음 틱에 부른다 (B2). C++17의 `std::apply`가 바로 이것이다.
- **로그**: 이벤트 인자를 tuple로 받아 출력 (B3).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `damage_stats` | 세 값 반환 | make_tuple |
| A | `describe_damage` | 풀어서 쓰기 | tie로 풀기 |
| A | `sort_ranking` | 세 기준 정렬 | tie 비교, 내림차순 키 |
| A | `rotate3` | 세 값 돌리기 | tie = make_tuple |
| B | `ObjectGrid` | 좌표 키 격자 | pair 순서, lower_bound |
| B | `DeferredCall::invoke` | 저장한 인자로 호출 | index_sequence, decltype(auto) |
| B | `tuple_to_string` | tuple 출력 | 팩 펼치기, 구분자 |

## 헷갈리는 포인트
1. **A4에서 `tie(a, b, c) = tie(b, c, a);`는?**
   오른쪽도 참조라 대입하며 값이 바뀐다: a = b가 먼저 되고, c = a에서 이미 바뀐 a를 읽는다. 오른쪽은 `make_tuple`로 **값을 먼저 복사**해야 한다.
2. **A3에서 점수 내림차순을 tie로 어떻게 쓰나?**
   점수 자리만 a와 b를 바꿔 묶는다: `tie(get<1>(b), get<2>(a), get<0>(a)) < tie(get<1>(a), get<2>(b), get<0>(b))`.
3. **B1에서 키를 (x, y)로 하면?**
   map이 x 기준으로 정렬되어 한 행의 오브젝트가 흩어진다. 행 질의를 범위로 하려면 행(y)이 첫 번째 키여야 한다.
   행의 시작은 `lower_bound({y, INT_MIN})`, 끝은 첫 원소가 y가 아닌 곳이다. ExtremeCoordinates 테스트가 `x = INT_MIN`을 쓰는 이유다.
4. **B2에서 `f(get<I>(move(_args))...)`로 넘기면?**
   첫 호출에서 string이 옮겨져 두 번째 호출이 빈 값을 받는다. 저장한 인자는 lvalue로 넘긴다.
5. **B2의 반환 타입을 `auto`로 하면?**
   f가 `int&`를 돌려줘도 `int` 복사가 된다. `pick.invoke() = 20`이 원본을 바꾸지 못한다. `decltype(auto)`가 참조를 지킨다.
   도우미 함수도 `decltype(auto)`여야 끝까지 참조가 유지된다.
6. **B3에서 원소 사이에만 ", "를 넣으려면?**
   index_sequence로 펼칠 때 `(I == 0 ? "" : ", ")`를 앞에 쓴다. 초기화 목록 펼치기로 순서를 지킨다 (27번 키워드).
7. **C++17이면?**
   구조적 바인딩 `auto [lo, hi, avg] = damage_stats(v);`, `std::apply(f, args)`로 A2와 B2가 짧아진다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B2: invoke는 `make_index_sequence<sizeof...(Args)>{}`를 도우미에 넘기고, 도우미는 `index_sequence<I...>`를 받아 `f(get<I>(args)...)`를 부른다.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: row는 lower_bound로 찾은 반복자에서 시작해, 키의 first가 y인 동안 이름을 모은다.
</details>
