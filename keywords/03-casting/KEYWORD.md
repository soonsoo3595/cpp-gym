# [03] casting

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `static_cast`, `dynamic_cast`, `const_cast`, `reinterpret_cast`, `bad_cast` (`<typeinfo>`)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/casting_usage.hpp`에 있다.

## 키워드 개요
C 스타일 캐스트 `(T)x`는 상황에 따라 아래 네 가지 중 하나(또는 조합)로 동작해서 의도가 드러나지 않는다.
C++ 캐스트는 하는 일을 이름으로 나눠, 위험한 변환을 찾기 쉽고 컴파일러가 잘못된 조합을 막게 한다.

## 핵심 개념
- `static_cast`: 컴파일 때 정해지는 변환. 수 변환, `enum` ↔ 정수, 업캐스트, **검사 없는** 다운캐스트, `void*` → `T*`.
- `dynamic_cast`: 실행 중 타입을 검사하는 변환. 다형 타입(가상 함수가 하나 이상)에만 쓴다.
  포인터면 실패 시 `nullptr`, 참조면 `bad_cast` 예외. 형제 인터페이스로 가는 **교차 캐스트**도 된다.
- `const_cast`: const·volatile만 붙이거나 뗀다. 원래 const인 객체를 그렇게 해서 수정하면 정의되지 않은 동작이다.
- `reinterpret_cast`: 비트를 다른 포인터·정수 타입으로 다시 해석한다. 이식성이 없고, 결과를 써도 되는 경우가 좁다.

## 실무에서는
- `static_cast`: 크기·비율 계산(`size_t` ↔ `int`, 정수 → 실수), enum class를 배열 인덱스로 쓸 때.
- `dynamic_cast`: 공용 기반 클래스 목록에서 특정 능력(인터페이스)을 가진 객체만 골라 처리할 때 (B1의 Damageable).
  호출이 잦으면 비용이 있으므로, 설계로 피할 수 있으면(가상 함수, 타입별 목록) 그쪽을 먼저 고려한다.
- `const_cast`: const를 모르는 옛 C API에 읽기 전용 데이터를 넘길 때 (A4).
- `reinterpret_cast`: 네트워크 송신 버퍼에 구조체 바이트를 그대로 쓸 때 (B2), OS API의 핸들·포인터 변환.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `hit_rate` | 실수 나눗셈 | static_cast |
| A | `count_monsters` | 파생 타입 세기 | dynamic_cast 포인터 |
| A | `as_monster` | 실패하면 예외 | dynamic_cast 참조 |
| A | `checksum` | 옛 API에 const 데이터 넘기기 | const_cast |
| B | `damage_all` | 인터페이스를 가진 객체만 처리 | 교차 캐스트 |
| B | `write_header`, `read_header` | 패킷 헤더 직렬화 | reinterpret_cast의 한계, memcpy |

## 헷갈리는 포인트
1. **다운캐스트는 static_cast로도 되는데 왜 dynamic_cast를 쓰나?**
   static_cast는 검사하지 않는다. 실제 객체가 Npc인데 `static_cast<Monster*>`로 바꿔 쓰면 정의되지 않은 동작이다.
   실제 타입이 확실할 때만 static_cast, 확인이 필요하면 dynamic_cast.
2. **`dynamic_cast<Damageable*>(GameObject*)`는 둘이 상속 관계가 아닌데 왜 되나?**
   dynamic_cast는 실제 객체 전체를 보고, 그 객체가 Damageable 부분을 가지고 있으면 그 주소를 준다 (교차 캐스트).
   static_cast로는 컴파일되지 않는다.
3. **`dynamic_cast`가 컴파일되지 않는 경우는?**
   원본 타입이 다형 타입이 아닐 때 (가상 함수가 없을 때). 기반 클래스에 가상 소멸자 하나만 있어도 된다.
4. **nullptr 원소에 dynamic_cast를 하면?**
   포인터 dynamic_cast는 nullptr을 받으면 nullptr을 돌려준다. 예외도 나지 않는다.
   단, `unique_ptr`에서 꺼낼 때 `*ptr`로 역참조한 뒤 참조 캐스트를 하면 그 역참조가 이미 UB다.
5. **A4에서 const_cast로 떼어 낸 포인터로 쓰기를 하면?**
   `string`의 내용은 원래 const 객체가 아닐 수도 있지만, `const string&`으로 받은 이상 바꾸지 않는다는 약속이다.
   legacy 함수가 실제로 쓰지 않는다는 것이 const_cast를 써도 되는 근거다. 쓰는 함수라면 복사본을 넘겨야 한다.
6. **B3에서 `*reinterpret_cast<const PacketHeader*>(bytes)`는 왜 안 되나?**
   두 가지 문제가 있다. ① `bytes`가 2바이트 정렬이 아닐 수 있다 (x86은 대개 동작하지만 다른 CPU에선 죽는다).
   ② 그 메모리에는 PacketHeader 객체가 없으므로 strict aliasing 규칙 위반이다.
   반대로 **어떤 객체든 `unsigned char*`로 바이트를 읽는 것은 허용된다** (B2가 안전한 이유).
   바이트 → 구조체는 `memcpy`로 복사하는 것이 표준 방법이고, 컴파일러가 보통 한 번의 load로 최적화한다.
7. **실제 네트워크 코드에서는 구조체 바이트를 그대로 보내도 되나?**
   같은 컴파일러·같은 CPU끼리라면 동작하지만, 바이트 순서(엔디언)와 패딩이 다르면 깨진다.
   서버끼리 다른 플랫폼이면 필드마다 정해진 바이트 순서로 직렬화한다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A2·B1은 반복문 안에서 원소마다 `dynamic_cast<원하는 타입*>(ptr.get())`이 nullptr인지 본다.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: `reinterpret_cast<const unsigned char*>(&header)`부터 sizeof 바이트를 `out.insert`. B3: 지역 PacketHeader에 memcpy.
</details>
