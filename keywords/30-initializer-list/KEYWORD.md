# [30] initializer-list

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `initializer_list<T>`, 중괄호 초기화, 목록 생성자 우선 규칙

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/initializer_list_usage.hpp`에 있다.

## 키워드 개요
`{1, 2, 3}`처럼 중괄호로 적은 목록은 `initializer_list<T>`로 받을 수 있다. 컴파일러가 const T 배열을 만들고,
initializer_list는 그 배열의 시작과 길이만 들고 있는 가벼운 보기(view)다. `vector<int> v{1, 2, 3}`이 이 생성자를 쓴다.

## 핵심 개념
- `begin()`, `end()`, `size()`만 있다. 원소는 **const**라 옮길(move) 수 없다.
- **목록 생성자 우선**: 중괄호 초기화에서 initializer_list 생성자가 맞으면 다른 생성자보다 먼저 고른다.
  `vector<int>{3, 7}`은 원소 둘, `vector<int>(3, 7)`은 7이 셋이다.
- 빈 중괄호 `{}`는 기본 생성자가 있으면 기본 생성자를 고른다.
- 함수 매개변수로 `initializer_list<int>`를 받으면 `f({1, 2})`처럼 부를 수 있다. 템플릿 `T`는 `{1, 2}`로 추론되지 않는다.

## 실무에서는
- **테스트·툴의 데이터 리터럴**: 작은 맵, 패킷 바이트, 드롭 표를 코드에 바로 적는다 (B부). 이 레포의 테스트도 많이 쓴다.
- **설정 기본값**: `const DropTable kDefault{{"potion", 70}, ...}`.
- **API 편의**: `send_to({id1, id2, id3}, packet)`처럼 개수가 정해지지 않은 인자를 받는 가장 간단한 방법이다 (같은 타입일 때).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `total`, `highest` | 목록 순회 | begin/end, 빈 목록 |
| A | `IdList` | 목록 생성자·덧붙이기·대입 | 중괄호 vs 소괄호 |
| B | `TileMap` | 중첩 목록 | initializer_list의 initializer_list |
| B | `DropTable` | 구조체 목록 | 원소별 중괄호, 검증 |

## 헷갈리는 포인트
1. **`IdList(3, 7)`과 `IdList{3, 7}`이 왜 다른가?**
   중괄호에서는 목록 생성자가 우선이다. 그래서 vector에 "크기 n"을 주려면 소괄호를 써야 한다. 클래스에 목록 생성자를 추가하면 기존 `{a, b}` 호출의 의미가 바뀔 수 있다.
2. **`IdList empty{}`는 목록 생성자를 부르나?**
   기본 생성자가 있으면 기본 생성자다. `IdList empty{{}}`나 `IdList empty({})`는 빈 목록 생성자다.
3. **initializer_list를 멤버로 저장해도 되나?**
   안 된다. 가리키는 배열은 그 식(또는 초기화)이 끝나면 사라진다. 내용을 vector에 복사해 둔다.
4. **원소가 string이면 복사가 일어나나?**
   그렇다. const라 이동할 수 없어 항상 복사다. 무거운 객체 목록은 initializer_list 대신 vector를 값으로 받아 이동하는 편이 낫다.
5. **`auto x = {1, 2};`의 타입은?**
   `initializer_list<int>`다. `auto x{1};`은 int다. 원래 C++14 규칙은 initializer_list<int>였지만 결함 수정(N3922)으로 바뀌었고, MSVC는 C++14 모드에서도 int로 처리한다.
6. **B1에서 `TileMap{{1, 2}, {3}}`이 다른 생성자로 해석되지 않나?**
   목록 생성자만 있으면 바깥 중괄호가 바깥 목록, 안쪽 중괄호가 각 행이 된다. 테스트에서 괄호로 한 번 감싼 이유는 매크로가 쉼표를 인자 구분으로 보기 때문이다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A3: 멤버 초기화 목록에서 `_ids(ids)`로 vector의 목록 생성자에 넘긴다. A4: `insert(end, ids.begin(), ids.end())`.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: `_rows = rows.size()`, 첫 행 길이를 `_cols`로. 각 행의 size가 다르면 예외, 같으면 원소를 _cells에 이어 붙인다.
</details>
