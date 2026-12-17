# [01] function-bind

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `function<R(Args...)>`, `bind`, `placeholders::_1 …`, `ref`/`cref` (`<functional>`)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/function_usage.hpp`에 있다.

## 키워드 개요
- `function<R(Args...)>`: 시그니처만 맞으면 함수 포인터, 람다, 함수 객체, bind 결과 등 어떤 callable이든 담는 래퍼.
  타입이 서로 다른 callable을 **같은 타입으로** 다룰 수 있어서, 콜백을 멤버 변수나 컨테이너에 담을 때 쓴다.
- `bind`: 기존 callable의 인자 일부를 미리 고정하거나 순서를 바꿔서 새 callable을 만든다.

## 핵심 개념
- **타입 지우기(type erasure)**: 람다마다 타입이 다르지만 `function<void(int)>`에는 모두 담긴다.
  대신 호출할 때 간접 호출 한 번이 더 들고, 큰 callable은 힙에 할당될 수 있다.
- **빈 function**: 기본 생성하거나 `nullptr`을 대입하면 비어 있다. `if (f)`로 확인한다.
- **자리표시자**: `placeholders::_1`은 "결과를 호출할 때 받은 첫 번째 인자"다.
- **bind는 인자를 복사해서 보관한다.** 원본을 가리키게 하려면 `ref(x)` / `cref(x)`로 감싼다.
- **멤버 함수 bind**: `bind(&Widget::resize, &widget, _1)`. 첫 인자는 호출 대상 객체(포인터 또는 `ref`)다.

## 실무에서는
- **패킷·메시지 디스패치**: 서버는 패킷 번호마다 처리 함수를 표(`unordered_map<int, function<...>>`)에 등록해 두고,
  패킷이 오면 번호로 찾아 부른다. B부의 `PacketDispatcher`가 이것을 줄인 것이다.
- **멤버 함수를 콜백으로 등록**: 채팅방·길드·매치 같은 객체가 자기 멤버 함수를 `this`와 묶어 등록한다.
  같은 함수에 채널 번호처럼 고정 인자를 붙여 여러 번 등록하기도 한다 (B부의 `ChatRoom`).
- 그 밖에 타이머 만료 콜백, 비동기 I/O 완료 콜백, UI·이벤트 시스템의 리스너 목록이 같은 구조다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `call_or` | 비어 있으면 fallback, 아니면 `f(x)` | function 받기, 비었는지 확인 |
| A | `make_multiplier` | 결과(x) == `multiply(x, factor)` | bind로 인자 고정 |
| A | `make_reversed_minus` | 결과(a, b) == `subtract(b, a)` | 자리표시자로 순서 바꾸기 |
| A | `make_accumulator` | 결과(amount)가 원본 total에 더한다 | `ref` |
| B | `PacketDispatcher::set_handler`, `dispatch` | 패킷 번호 → 핸들러 표 | function을 컨테이너에 담기 |
| B | `ChatRoom::register_to` | 멤버 함수를 채널 번호와 묶어 등록 | 멤버 함수 bind + 인자 고정 |

## 헷갈리는 포인트
1. **bind에 변수를 넘기면 원본이 바뀌나?**
   아니다. bind는 인자를 복사해 둔다. `bind(add_to, total, _1)`은 복사본에 더하고, 컴파일 에러도 나지 않는다.
   원본을 바꾸려면 `ref(total)`로 넘긴다. 그러면 bind 결과가 원본보다 오래 살면 댕글링이 된다.
2. **`_1`, `_2`는 bind 대상 함수의 매개변수 번호인가?**
   아니다. **결과를 호출할 때 받은 인자**의 번호다. `bind(subtract, _2, _1)(10, 3)`은 `subtract(3, 10)`이다.
3. **bind 결과에 인자를 더 많이 넘기면?**
   쓰지 않는 인자는 조용히 버려진다. `bind(f, _1)(1, 2, 3)`도 컴파일된다. `function`에 담으면 시그니처가 고정되므로 이런 실수가 줄어든다.
4. **멤버 함수를 bind할 때 객체를 그대로 넘기면?**
   `bind(&ChatRoom::on_chat, room, ...)`은 `room`을 **복사**해서 그 복사본의 멤버를 부른다. 원본의 로그는 그대로다.
   `this`(포인터)나 `ref(room)`을 넘겨야 원본이 바뀐다.
5. **`this`를 bind해서 등록했는데 객체가 먼저 사라지면?**
   디스패처는 죽은 객체의 포인터를 들고 있다. 그 핸들러를 부르면 정의되지 않은 동작이다.
   등록한 쪽이 디스패처보다 오래 살거나, 사라질 때 핸들러를 지워야 한다. (나중에 `weak_ptr`로 푸는 방법을 배운다)
6. **빈 function을 부르면?**
   `bad_function_call` 예외가 난다. 널 포인터 역참조처럼 죽지는 않지만, 호출 전에 `if (f)`로 확인하는 게 맞다.
7. **function을 복사하면 안에 든 상태도 공유되나?**
   아니다. 담긴 callable을 통째로 복사한다. 상태를 가진 함수 객체를 담은 function을 복사하면 상태가 둘로 갈라진다.
   (단, `ref`로 묶은 것은 복사본도 같은 원본을 가리킨다)
8. **bind와 람다 중 무엇을 쓰나?**
   C++14부터는 보통 람다가 더 읽기 쉽고, 컴파일러가 인라인하기도 쉽다. 이 과제는 bind 동작을 익히려고 bind를 쓰게 했다.
   기존 코드에 bind가 많으므로 읽을 줄은 알아야 한다.
9. **`function`을 매개변수로 받을 때 `const function<...>&`와 템플릿 중 무엇이 낫나?**
   템플릿(`template <typename F> void run(F f)`)은 타입 지우기 비용이 없지만 헤더에 구현이 있어야 한다.
   콜백을 **저장**해야 하면 `function`, 바로 한 번 부르고 끝이면 템플릿이 흔한 선택이다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A의 bind 과제는 모두 `return bind(...);` 한 줄이다. "미리 고정할 값"과 "호출 때 들어올 값(자리표시자)"을 먼저 정한다.
B의 `register_to`는 핸들러 하나마다 "어떤 객체의, 어떤 멤버 함수를, 어떤 채널로" 부를지 정한다.
</details>

<details><summary>힌트 2 — 방향</summary>

`dispatch`는 `find`로 찾고, 없으면 false. `register_to`는 `set_handler(패킷 번호, bind(멤버 함수 포인터, 객체 포인터, 채널, _1))`을 두 번 부른다.
</details>
