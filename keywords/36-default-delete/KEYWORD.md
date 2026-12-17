# [36] default-delete

- 난이도: ★★★☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: `= default`, `= delete`, 특수 멤버 함수 자동 생성 규칙, 값 초기화, 삭제된 함수 템플릿

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/default_delete.hpp`에 있다.

## 키워드 개요
- `= default`: "컴파일러가 만드는 기본 구현을 써라". 직접 쓴 빈 본문과 달리 trivial할 수 있고 noexcept도 자동으로 따진다.
- `= delete`: "이 함수는 없다". 고르면 컴파일 에러다. 특수 멤버뿐 아니라 **아무 함수**나 지울 수 있다.

## 핵심 개념
- 자동 생성 규칙: 소멸자·복사 연산을 직접 선언하면 **이동 연산이 자동으로 생기지 않는다** (복사로 대신한다). 이동 연산을 선언하면 복사 연산이 삭제된다.
- 삭제된 함수도 **오버로드 해석에 참여한다**. 더 잘 맞는 후보로 골라진 뒤 에러가 난다. 그래서 `f(double) = delete`가 f(1.5)를 막는다 (int로 변환하는 대신).
- 함수 템플릿을 지우면 "정확히 이 타입 말고는 모두 막기"가 된다: 비템플릿 `f(uint16_t)`는 정확히 맞을 때 템플릿보다 우선한다.
- `T() = default;`(첫 선언에서)는 사용자 제공 생성자가 아니다. 그래서 `T{}`가 **값 초기화**되어 멤버가 0이 된다. `T() {}`는 사용자 제공이라 멤버가 쓰레기값이다.

## 실무에서는
- **소유 핸들**: 소켓, 파일, DB 연결, GPU 버퍼는 복사를 막고 이동만 허용한다 (A1). unique_ptr와 같은 의미.
- **스택 전용 가드**: lock_guard, 프로파일 구간, 트랜잭션 가드는 범위에 묶여야 의미가 있다. 복사·이동·new를 막는다 (B1).
- **위험한 변환 막기**: 패킷 id, 엔티티 id, 음량처럼 정수 타입이 섞이기 쉬운 API에서 의도하지 않은 변환을 컴파일 시간에 막는다 (A3·B2).
- **매달린 참조 막기**: 임시 객체를 받는 생성자를 지운다 (A5). string_view나 reference_wrapper(`ref(T&&) = delete`)도 같은 방법을 쓴다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `SocketHandle` | 이동 전용 핸들 | 복사 = delete, 이동 구현 |
| A | `Vec3` | 0 초기화 | = default와 값 초기화 |
| A | `AudioMixer` | int만 받기 | 오버로드 = delete |
| A | `CombatLog` | 이동 되살리기 | 5의 법칙, = default |
| A | `NameRef` | 임시 막기 | `T&&` 생성자 = delete |
| B | `ProfileScope` | 스택 전용 | operator new = delete |
| B | `send_packet` | 정확한 타입만 | 함수 템플릿 = delete |

## 헷갈리는 포인트
1. **A1의 이동 대입에서 원래 핸들을 닫지 않으면?**
   `c = move(b)` 후 c가 원래 갖던 9가 아무도 닫지 않은 채 사라진다 (자원 누수). 먼저 자기 핸들을 닫고 받아 온다. `this == &other` 자기 이동도 생각한다.
2. **A2에서 `Vec3() {}`와 `Vec3() = default;`는 무엇이 다른가?**
   빈 본문은 "사용자 제공"이라 `Vec3{}`가 그 생성자를 부르고 멤버는 초기화되지 않는다. `= default`는 값 초기화에서 먼저 0으로 채운다.
   멤버에 기본값(`float x = 0;`)을 주면 둘 다 0이지만, 그러면 trivial하지 않게 된다.
3. **A3에서 `set_volume(double) = delete`만 두면 float은?**
   float → double은 승격이고 float → int는 변환이라 double 쪽이 더 잘 맞아 막힌다. long long은 int와 double 모두 변환이라 모호해 에러가 난다.
   모든 다른 타입을 막고 싶으면 B2처럼 템플릿을 지운다.
4. **A4에서 소멸자를 `~CombatLog() = default;`로 바꾸면 충분하지 않나?**
   그래도 "사용자 선언" 소멸자라 이동 연산이 자동으로 생기지 않는다. 다섯 개를 모두 명시하거나, 소멸자 선언을 지운다 (0의 법칙).
5. **A5에서 `NameRef(string&&) = delete`만 두면 `NameRef(string("x"))`와 `NameRef("x")`가 모두 막히나?**
   `"x"`는 임시 string으로 변환된 뒤 `string&&` 쪽이 더 잘 맞아 막힌다. 둘 다 막힌다. `const string&&`까지 지우면 const 임시도 막는다.
6. **B1에서 operator new만 지우면 `new ProfileScope[3]`은?**
   배열은 `operator new[]`를 쓴다. 둘 다 지운다. placement new(`new (buf) T`)는 다른 오버로드라 그대로 쓸 수 있다.
7. **B2에서 템플릿을 지웠는데 `send_packet(login)`(uint16_t 변수)은 왜 되나?**
   비템플릿과 템플릿이 똑같이 잘 맞으면 비템플릿이 우선한다. 정확히 uint16_t일 때만 비템플릿이 이기고, 그 밖에는 템플릿(삭제됨)이 더 잘 맞는다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B2: `template <typename T> void send_packet(T) = delete;`. B1: `static void* operator new(size_t) = delete;`와 배열판.
</details>

<details><summary>힌트 2 — 방향</summary>

A1 이동 생성자: other의 id를 받고 other를 -1로. 이동 대입: 자기 자신이 아니면 close() 후 받아 오고 other를 -1로.
</details>
