# [05] auto-decltype

- 난이도: ★★★☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: `auto`, `decltype`, 후행 반환형(`-> decltype(...)`), `decltype(auto)` (C++14)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/auto_decltype.hpp`에 있다.

## 키워드 개요
- `auto`: 초기화 식에서 타입을 추론한다. **템플릿 인자 추론과 같은 규칙**이라 참조와 최상위 const가 떨어진다.
- `decltype(식)`: 식의 타입을 그대로 알려 준다. 참조·const를 지우지 않는다.
- `decltype(auto)`: "decltype 규칙으로 auto 추론". 반환형에 쓰면 반환 식의 타입을 정확히 유지한다.

## 핵심 개념
- `auto x = expr;` → 값 (복사). `auto& x = expr;` → 참조. `const auto& x` → const 참조. `auto&& x` → 전달 참조.
- `decltype(name)`은 선언된 타입, `decltype((name))`처럼 괄호를 치면 **식**으로 보아 lvalue면 `T&`.
- 반환형 `auto`(C++14)는 `return` 식을 auto 규칙으로 추론한다 → 참조를 돌려주지 못한다.
- 후행 반환형 `auto f(A a, B b) -> decltype(a + b)`은 매개변수 이름을 반환형에 쓸 수 있게 한다 (C++11).

## 실무에서는
- **긴 타입 줄이기**: `map<int, vector<Session>>::const_iterator` 대신 `auto it`.
- **범용 래퍼**: 프로파일러, 로깅, 락을 잡고 부르기 같은 래퍼는 감싼 함수의 반환 타입을 그대로 돌려줘야 한다 (B1).
- **컨테이너에 상관없는 도우미**: map이든 unordered_map이든, const든 아니든 맞는 타입을 돌려주는 조회 함수 (B2).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `level_up_all` | 원소를 제자리에서 바꾸기 | `auto&`와 `auto`의 차이 |
| A | `element_at` | 원소 참조 돌려주기 | 참조 반환과 const 전파 |
| A | `add` | 식의 타입 그대로 | 후행 반환형 `decltype(a + b)` |
| B | `profiled_call` | 래퍼가 반환 타입을 보존 | `decltype(auto)` |
| B | `find_or_null` | 테이블 조회 도우미 | 식에서 포인터 타입 얻기 |

## 헷갈리는 포인트
1. **`for (auto p : players) p.level++;`가 왜 원본을 안 바꾸나?**
   `auto`는 값으로 추론되어 원소를 복사한다. 바꾸려면 `auto&`, 읽기만 하면 `const auto&`.
   map을 `for (auto kv : m)`로 돌면 `pair<const K, V>`를 매번 복사한다. `pair<K, V>`로 적으면 타입이 달라 임시 객체까지 생긴다.
2. **`auto` 반환형으로 참조를 돌려줄 수 있나?**
   `auto f() { return v[i]; }`는 값(복사본)을 돌려준다. `auto& f()`나 `decltype(auto) f()`를 써야 참조다.
3. **`decltype(auto)`의 함정은?**
   `decltype(auto) f() { int x = 0; return (x); }` — 괄호 때문에 `int&`가 되어 **지역 변수의 참조를 반환**한다 (댕글링).
   `return x;`면 `int`다. decltype(auto)는 return 식의 모양에 민감하다.
4. **`auto x = {1, 2};`의 타입은?**
   `initializer_list<int>`다. `auto x{1};`은 C++14 규칙에 따라 컴파일러마다 달랐다 (C++17에서 int로 정리).
   정수 하나를 원하면 `auto x = 1;`로 쓴다.
5. **`decltype`은 식을 실행하나?**
   아니다. 타입만 계산하고 식은 평가하지 않는다 (unevaluated context). `decltype(f())`는 f를 부르지 않는다.
6. **`add('a', 'b')`가 왜 char가 아니라 int인가?**
   산술 연산 전에 int보다 작은 정수형은 int로 **승격**된다. decltype(a + b)는 그 결과 타입이다.
7. **B2에서 `table.find(key)->second`의 주소 타입을 어떻게 얻나?**
   `decltype(&table.begin()->second)`처럼 식으로 쓴다. const map이면 begin()이 const_iterator라서 자동으로 const 포인터가 된다.
   후행 반환형 안의 식은 평가되지 않으므로 빈 map이어도 안전하다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A2는 `auto&`로도, `decltype(auto)`로도 풀린다. A3·B2는 후행 반환형, B1은 decltype(auto)가 자연스럽다.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: 카운터를 늘린 뒤 `return f();`. 반환형이 decltype(auto)면 f()의 타입 그대로다. 괄호로 감싸지 않는다.
</details>
