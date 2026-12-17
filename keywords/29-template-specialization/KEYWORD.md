# [29] template-specialization

- 난이도: ★★★☆☆
- 예상 소요 시간: 60분
- 관련 표준 기능: 완전 특수화 `template <>`, 부분 특수화, 함수 템플릿 특수화, `std::hash` 특수화, 특성(traits) 클래스

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/specialization.hpp`에 있다.

## 키워드 개요
특수화는 "이 타입(또는 이 모양의 타입)에 대해서는 템플릿을 다르게 정의한다"는 선언이다.
- **완전 특수화**: 모든 템플릿 인자를 정한다. `template <> struct TypeName<int>`.
- **부분 특수화**: 일부 모양만 정한다. `template <typename T> struct TypeName<T*>`. 클래스 템플릿만 가능하다.

## 핵심 개념
- 컴파일러는 맞는 것 중 **가장 특수한** 특수화를 고른다. `TypeName<int*>`는 기본보다 `T*`가 더 특수하다.
- 부분 특수화는 재귀적으로 쓸 수 있다: `TypeName<T*>`가 `TypeName<T>`를 부르면 `int**`도 처리된다.
- 함수 템플릿은 **완전 특수화만** 된다. 부분 특수화가 필요하면 오버로드나 클래스 템플릿에 위임한다.
- 표준 템플릿(`hash`, `less` 등)을 **사용자 타입에 대해** 특수화하는 것은 허용된다 (std에 다른 것을 추가하는 것은 UB).

## 실무에서는
- **사용자 타입을 해시 키로**: `hash<ItemKey>` 특수화 하나로 모든 unordered 컨테이너에서 쓸 수 있다 (B1).
- **패킷 특성 표**: 패킷 구조체마다 id·이름·최대 크기를 컴파일 시간에 연결한다. 등록하지 않은 패킷을 보내면 컴파일 에러가 나므로 안전하다 (B2).
- **설정·DB 값 변환**: `get<int>("port")`, `get<string>("name")`처럼 타입별 파서를 특수화로 둔다 (B3).
- **직렬화·로깅 확장점**: 라이브러리가 기본 템플릿을 두고, 사용자가 자기 타입용 특수화를 추가한다 (fmt의 formatter, nlohmann::json의 adl_serializer).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `TypeName` | 타입 이름 | 완전 특수화 |
| A | `TypeName<T*>`, `TypeName<vector<T>>` | 모양별 이름 | 부분 특수화, 재귀 |
| A | `Fibonacci` | 컴파일 시간 수열 | 재귀를 멈추는 특수화 |
| A | `RemoveAllPointers` | 포인터 벗기기 | cv 붙은 포인터 처리 |
| B | `hash<ItemKey>` | 해시 키 | std 템플릿 특수화, 해시 섞기 |
| B | `PacketTraits` | 패킷 id | 특성 클래스, 정의 없는 기본 템플릿 |
| B | `parse_value` | 설정 값 변환 | 함수 템플릿 완전 특수화 |

## 헷갈리는 포인트
1. **`TypeName<int* const>`는 `T*` 특수화에 맞나?**
   맞지 않는다. `int* const`는 `T* const` 모양이다. A4에서 `int* volatile`처럼 cv가 붙은 포인터를 처리하려면 `T* const`, `T* volatile`, `T* const volatile` 특수화를 더 두거나, 먼저 remove_cv를 한다.
2. **B1에서 `hash<int>()(id) ^ hash<int>()(enhance)`로 섞으면?**
   MSVC의 `hash<int>`는 FNV 기반이라 흩어지긴 하지만, XOR은 순서를 모른다: (1, 2)와 (2, 1)이 같아진다. 하나를 시프트하거나 곱해서 섞는다 (boost::hash_combine 방식).
   두 int를 64비트 하나로 합쳐 해시하는 방법도 있다.
3. **B2에서 기본 템플릿을 정의해 두면?**
   등록하지 않은 패킷이 id 0으로 조용히 통과한다. 선언만 두면 "불완전한 타입" 컴파일 에러로 막힌다. `static_assert(sizeof(P) == 0, ...)`를 넣는 방법도 있다.
4. **`static constexpr uint16_t id = 1;`을 다른 곳에서 참조(ODR-use)하면 링크 에러가 나나?**
   C++14에서는 클래스 밖 정의가 필요할 수 있다 (예: `const uint16_t&`로 받기). 값으로 쓰면 괜찮다. C++17부터는 inline 변수라 필요 없다.
5. **함수 템플릿을 특수화할지 오버로드할지?**
   특수화는 오버로드 해석에 참여하지 않고, 기본 템플릿이 골라진 **뒤에** 적용된다. 그래서 예상과 다른 것이 불리는 일이 있다 (Sutter의 "Why Not Specialize Function Templates?").
   B3은 `parse_value<int>("1")`처럼 T를 명시하고 인자로 추론할 수 없어서 오버로드가 안 되므로 특수화가 맞다.
6. **완전 특수화를 헤더에 정의할 때 주의할 점은?**
   함수 템플릿의 완전 특수화는 **보통 함수**와 같아서, 헤더에 두면 `inline`이 필요하다. 없으면 여러 cpp가 include할 때 중복 정의 링크 에러가 난다.
   클래스 템플릿 특수화의 멤버 함수도 클래스 안에서 정의하면 암묵적으로 inline이다.
7. **Fibonacci<90>을 재귀로 계산하면 컴파일이 느리지 않나?**
   클래스 템플릿은 인자마다 한 번만 인스턴스화되므로 (메모이제이션) 91번이면 끝난다. constexpr 함수 재귀로 하면 지수 시간이 된다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A3: 기본 템플릿은 `Fibonacci<N-1>::value + Fibonacci<N-2>::value`, 완전 특수화 `Fibonacci<0>`과 `Fibonacci<1>`이 재귀를 멈춘다.
</details>

<details><summary>힌트 2 — 방향</summary>

B3: 기본 템플릿을 선언만 남기고 `template <> inline int parse_value<int>(const string& text)` 같은 특수화를 넷 만든다. 숫자는 24번 키워드의 stoi + pos 확인을 쓴다.
</details>
