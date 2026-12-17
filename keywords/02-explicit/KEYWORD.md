# [02] explicit

- 난이도: ★☆☆☆☆
- 예상 소요 시간: 30분
- 관련 표준 기능: `explicit` 생성자, `explicit operator bool`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/explicit_usage.hpp`에 있다.

## 키워드 개요
- 인자 하나로 부를 수 있는 생성자와 변환 연산자는 **암묵 변환**에 쓰인다. `void f(PlayerLevel)`에 `f(5)`가 그냥 통과한다.
- `explicit`을 붙이면 그 변환은 직접 초기화(`T(x)`, `T{x}`)나 `static_cast`로 쓸 때만 일어난다.

## 핵심 개념
- **복사 초기화 vs 직접 초기화**: `T t = x;`, 함수 인자 전달, `return x;`는 복사 초기화라 explicit 생성자를 쓰지 않는다.
- **문맥상 bool 변환**: `if`, `while`, `!`, `&&`, `||`, `?:`의 조건, `static_cast<bool>`에서는 `explicit operator bool`도 쓰인다.
- 표준 예: `unique_ptr`의 포인터 생성자, `vector(size_t)` 생성자, 스트림·스마트 포인터의 `operator bool`은 모두 explicit이다.

## 실무에서는
- **강한 타입 ID**: 유저 ID, 세션 ID, 아이템 ID가 모두 `long long`이면 인자 순서를 바꿔 넘겨도 컴파일된다.
  각각 explicit 생성자를 가진 타입으로 감싸면 그런 실수가 컴파일 에러가 된다 (B부).
- **핸들·결과 객체의 유효성 검사**: `if (auto session = table.find(id))`처럼 쓰되, 실수로 정수 계산에 섞이지 않게 한다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `PlayerLevel` | int에서 암묵 변환 막기 | explicit 생성자 |
| A | `PlayerName` | 문자열에서 암묵 변환 허용 | explicit을 붙이지 않는 경우 |
| A | `Packet::operator bool` | 조건문에서만 bool로 쓰기 | explicit 변환 연산자 |
| B | `UserId`, `SessionId` | 정수·서로 간 변환 막기 | 강한 타입 |
| B | `SessionHandle::operator bool` | 찾은 핸들을 `if`로 검사 | 실무 패턴 |

## 헷갈리는 포인트
1. **explicit을 붙이면 `PlayerLevel l = 5;`만 막히나?**
   함수 인자 `f(5)`, `return 5;`, `vector<PlayerLevel> v = {1, 2};`도 모두 복사 초기화라서 함께 막힌다.
   `PlayerLevel l(5);`, `PlayerLevel l{5};`, `static_cast<PlayerLevel>(5)`는 된다.
2. **`operator bool`에 explicit을 안 붙이면 무엇이 문제인가?**
   bool은 int로 승격되므로 `packet + 1`, `int n = packet;`, 서로 다른 타입의 `a == b`(둘 다 bool로 바뀌어 비교)까지 컴파일된다.
   C++03은 이를 막으려고 "safe bool idiom"을 썼고, C++11의 explicit operator bool이 그것을 대신한다.
3. **explicit operator bool인데 `bool ok = packet;`은 왜 안 되나? `return packet;`(반환형 bool)은?**
   둘 다 복사 초기화라 안 된다. `return static_cast<bool>(packet);`이나 `return !!packet;`으로 쓴다.
4. **`emplace_back(5)`는 explicit 생성자로도 되는데 `push_back(5)`는 안 되는 이유는?**
   emplace_back은 내부에서 직접 초기화로 객체를 만들고, push_back은 인자를 먼저 `T`로 복사 초기화해야 하기 때문이다.
5. **인자가 둘 이상인 생성자에도 explicit이 의미가 있나?**
   있다. C++11부터 `Vec2 v = {1, 2};`, `return {1, 2};` 같은 복사 리스트 초기화를 막는다.
   기본 인자가 있어서 인자 하나로 부를 수 있는 생성자도 변환 생성자다.
6. **언제 explicit을 붙이지 않나?**
   변환이 정보 손실 없이 자연스러운 경우다: `string`의 `const char*` 생성자, `PlayerName`처럼 문자열과 같은 의미인 타입.
   복사·이동 생성자에는 붙이지 않는다 (값으로 넘기기와 반환이 막힌다).
   기본은 "인자 하나짜리 생성자에는 explicit"이고, 예외를 의식해서 둔다.
7. **explicit이면 `static_cast`로도 막히나?**
   아니다. explicit은 "보이는 곳에서 의도를 적어라"는 뜻이지 변환 금지가 아니다. 완전히 막으려면 `= delete`를 쓴다 (36번 키워드).

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A1·B1은 "어느 생성자에 explicit을 붙이는가"만 정하면 된다. A2는 붙이지 않는 게 답이다.
</details>

<details><summary>힌트 2 — 방향</summary>

A3·B2: 헤더의 `operator bool() const;` 앞에 explicit을 붙이고, src에서 비었는지·0인지 검사해 돌려준다.
</details>
