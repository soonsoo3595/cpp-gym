# [09] lambda

- 난이도: ★★★☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: 람다 식, 캡처(`[x]`, `[&x]`, `[=]`, `[&]`, `[this]`), `mutable`, 초기화 캡처(C++14), 제네릭 람다(C++14)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/lambda_usage.hpp`에 있다.

## 키워드 개요
람다는 그 자리에서 이름 없는 함수 객체를 만든다. 컴파일러가 캡처한 변수를 멤버로 가진 클래스를 만들고,
`operator()`를 람다 본문으로 채운다고 생각하면 동작이 전부 설명된다.

## 핵심 개념
- **값 캡처 `[x]`**: 람다를 만들 때 복사한다. 이후 원본이 바뀌어도 람다 안의 값은 그대로.
- **참조 캡처 `[&x]`**: 원본을 가리킨다. 람다가 원본보다 오래 살면 댕글링.
- **`mutable`**: `operator()`가 기본으로 const라서 값 캡처한 멤버를 바꾸려면 mutable이 필요하다.
- **초기화 캡처(C++14)**: `[msg = move(message)]`, `[count = 0]`처럼 새 멤버를 만들며 초기화한다. 이동 전용 타입도 담을 수 있다.
- **제네릭 람다(C++14)**: `[](const auto& a, const auto& b) { return a < b; }` — `operator()`가 템플릿이다.

## 실무에서는
- **알고리즘의 조건·비교**: `count_if`, `sort`, `remove_if`에 그 자리에서 조건을 넘긴다 (A부).
- **지연 실행·타이머·비동기 콜백**: 나중에 실행될 작업을 등록할 때. 이때 **캡처 수명**이 가장 흔한 버그 원인이다 (B부).
  게임 서버에서 "3초 뒤 방 닫기", "DB 응답이 오면 유저에게 전송" 같은 콜백이 등록한 객체보다 늦게 실행된다.
- **weak_ptr 캡처 패턴**: 콜백이 객체를 살려 두지도 않고(누수·지연 해제 방지), 죽은 객체에 접근하지도 않게 한다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `count_greater` | 조건 세기 | 값 캡처 |
| A | `make_counter` | 상태 있는 함수 | mutable / 초기화 캡처 |
| A | `sort_by_level` | 두 기준 정렬 | 비교 람다 |
| A | `remove_short_names` | 조건 삭제 | erase-remove_if |
| B | `Room::schedule_message`, `schedule_close` | 지연 작업 등록 | 초기화 캡처, weak_ptr 캡처 |

## 헷갈리는 포인트
1. **`[=]`로 쓰면 멤버 변수도 값으로 복사되나?**
   아니다. 멤버 함수 안의 `[=]`는 **`this` 포인터를 복사**한다 (C++20에서 deprecated). 그래서 `_log`를 쓰면 `this->_log`다.
   객체가 사라진 뒤 실행되면 댕글링. B부에서 `this` 캡처를 금지한 이유다.
2. **B부에서 `shared_from_this()`를 캡처하면 안전하지 않나?**
   접근은 안전하지만 작업이 실행될 때까지 Room이 **살아 있게** 된다. 타이머가 길거나 작업이 쌓이면 방이 해제되지 않고,
   Room이 스케줄러를 들고 있으면 순환 참조가 된다. weak_ptr을 캡처하고 실행 때 `lock()`하는 것이 표준 패턴이다.
3. **`make_counter`에서 `[start]() mutable { return start++; }`와 `[&start]`의 차이는?**
   `[&start]`는 함수가 끝나 사라진 매개변수를 가리킨다 (댕글링). 반환하는 람다는 거의 항상 값·초기화 캡처다.
4. **`function`에 담긴 상태 있는 람다를 복사하면?**
   람다 객체가 통째로 복사되어 상태가 갈라진다 (CopyHasItsOwnState 테스트). 공유하려면 `shared_ptr<int>`를 캡처한다.
5. **sort 비교 람다에 `<=`를 쓰면?**
   비교는 **엄격한 약순서**(strict weak ordering)여야 한다. `a <= b`는 같은 원소에 true를 돌려서 정의되지 않은 동작이다.
   MSVC Debug는 "invalid comparator" assert를 낸다. 두 기준은 `if (a.level != b.level) return a.level > b.level; return a.name < b.name;`처럼 쓴다.
6. **캡처 없는 람다는 함수 포인터로 바뀌나?**
   된다. C API 콜백(`void(*)(int)`)에 넘길 수 있다. 캡처가 하나라도 있으면 안 된다.
7. **람다의 타입을 적을 수 있나?**
   못 한다 (컴파일러만 아는 고유 타입). `auto`로 받거나, 저장하려면 `function`, 템플릿 매개변수로 받는다.
   `function`은 타입 지우기 비용이 있으니, 바로 부르고 끝나는 곳에서는 템플릿이 낫다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B1: 캡처 목록에 `weak_ptr<Room>`과 메시지를 초기화 캡처로 둔다. 본문 첫 줄에서 lock하고, 비어 있으면 바로 끝낸다.
</details>

<details><summary>힌트 2 — 방향</summary>

초기화 캡처 두 개: 하나는 `shared_from_this()`로 만든 weak_ptr, 하나는 `move(message)`. 본문에서는 lock 결과를 통해 `_log`에 넣는다.
</details>
