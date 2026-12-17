# [27] variadic-template

- 난이도: ★★★★☆
- 예상 소요 시간: 90분
- 관련 표준 기능: 가변 인자 템플릿, 매개변수 팩, `sizeof...`, 전달 참조 `T&&`, `forward`, 팩 펼치기

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/variadic_template.hpp`에 있다.

## 키워드 개요
`template <typename... Args>`는 타입 여러 개를 하나의 **팩**으로 받는다. `args...`로 펼쳐 다른 함수에 넘기거나,
재귀(첫 인자 + 나머지)로 하나씩 처리한다. `forward<Args>(args)...`와 함께 쓰면 받은 인자를 값 범주 그대로 넘길 수 있다 (완벽 전달).
`make_unique`, `emplace_back`, `thread`의 생성자가 모두 이 방식이다.

## 핵심 개념
- `sizeof...(Args)`: 팩의 원소 수 (컴파일 시간).
- 재귀: `f(first, rest...)`가 `f(rest...)`를 부르고, 인자가 없는(또는 하나인) 오버로드에서 멈춘다.
- 배열 초기화 펼치기 (C++14): `int dummy[] = {0, (g(args), 0)...};` — 초기화 목록은 **왼쪽부터 순서대로** 평가된다. 함수 인자 순서는 보장되지 않는다.
- 전달 참조: 템플릿 매개변수 `T&&`는 lvalue를 받으면 T가 `X&`로 추론된다. `forward<T>(x)`는 원래 rvalue였을 때만 rvalue로 바꾼다.

## 실무에서는
- **로그 포맷**: `LOG_INFO("{} joined {}", name, room)`처럼 타입이 다른 인자를 여러 개 받는 로거 (B1). fmt, spdlog가 같은 구조다.
- **팩토리·풀**: `world.spawn<Monster>(name, hp)`, `pool.acquire<Packet>(args...)`로 생성자 인자를 그대로 넘긴다 (B2).
- **이벤트·델리게이트**: `Signal<int, string>`처럼 인자 목록을 템플릿으로 받는 콜백 목록 (B3).
- **RPC·패킷 직렬화**: `send(packet_id, args...)`가 인자마다 직렬화 함수를 부른다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `count_args` | 인자 수 | sizeof... |
| A | `sum_all` | 차례로 더하기 | 재귀, 반환 타입 추론 |
| A | `make_object` | 생성자 인자 전달 | forward |
| A | `call_for_each` | 인자마다 호출 | 순서 보장 펼치기 |
| B | `format_log` | "{}" 치환 | 재귀로 하나씩 소비 |
| B | `World::spawn` | 엔티티 팩토리 | forward + 소유 |
| B | `Signal::emit` | 이벤트 신호 | 여러 번 쓰는 인자는 forward 하지 않기 |

## 헷갈리는 포인트
1. **A2의 반환 타입은 어떻게 쓰나?**
   C++14에서는 `auto`만 써도 된다. 재귀 호출이 다른 템플릿 인스턴스라 추론에 문제가 없다.
   C++11이면 `-> decltype(first + sum_all(rest...))`처럼 써야 하는데, 뒤 선언을 아직 모르는 문제가 있어 더 까다롭다.
2. **`Args&&... args`를 `make_unique<T>(args...)`로 넘기면?**
   이름이 있는 매개변수는 모두 lvalue라 rvalue로 받은 것도 복사된다. unique_ptr처럼 이동만 되는 타입은 컴파일되지 않는다.
   `forward<Args>(args)...`로 넘긴다.
3. **A4에서 `g(f(args)...)`처럼 함수 인자로 펼치면?**
   함수 인자의 평가 순서는 정해져 있지 않다 (MSVC는 보통 오른쪽부터). 순서가 필요하면 초기화 목록(`{...}`)에 펼친다.
4. **B3에서 `slot(forward<CallArgs>(args)...)`를 슬롯마다 하면?**
   첫 슬롯이 string을 값으로 받으며 이동해 가고, 두 번째 슬롯은 빈 문자열을 받는다. 여러 번 쓰는 인자는 forward하지 않고 lvalue로 넘긴다.
   forward는 "이번이 마지막 사용"일 때만 쓴다.
5. **B1에서 인자가 없는 경우는 어떻게 끝내나?**
   "남은 패턴과 남은 인자"를 받는 도우미를 두고, 인자가 없는 오버로드에서 남은 패턴에 "{}"가 더 있으면 예외를 던진다.
   인자가 남았는데 "{}"가 없을 때도 예외다.
6. **`template <typename T> void f(T&& x)`와 `void f(Widget&& x)`의 차이는?**
   앞은 전달 참조(무엇이든 받음), 뒤는 rvalue 참조(rvalue만 받음). `T`가 추론되는 자리에서만 `&&`가 전달 참조다.
7. **C++17이면?**
   fold expression `(f(args), ...)`로 A4가 한 줄이 되고, `if constexpr`로 재귀 종료 오버로드가 필요 없어진다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A2: 인자 하나짜리 sum_all을 따로 두면 재귀가 그곳에서 멈춘다. 두 번째 이상은 `sum_all(first + 둘째, 나머지...)`.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: 도우미가 `(ostringstream&, 패턴, 시작 위치, 첫 인자, 나머지...)`를 받아, 다음 "{}"를 찾아 그 앞 글자와 첫 인자를 쓰고 나머지로 재귀한다.
</details>
