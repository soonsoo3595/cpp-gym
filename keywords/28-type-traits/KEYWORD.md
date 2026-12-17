# [28] type-traits

- 난이도: ★★★★☆
- 예상 소요 시간: 90분
- 관련 표준 기능: `<type_traits>` (`is_integral`, `remove_reference`, `decay`, `common_type`, `underlying_type`, `is_trivially_copyable`), `enable_if`, SFINAE, 검출 관용구

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/type_traits_usage.hpp`에 있다.

## 키워드 개요
타입 특성(type trait)은 **타입에 대한 질문과 변환을 컴파일 시간에** 하는 템플릿이다.
`is_integral<T>::value`(질문), `remove_reference_t<T>`(변환)처럼 쓴다. 템플릿 코드가 타입마다 다른 길로 가야 할 때 쓴다.

## 핵심 개념
- 질문: `is_xxx<T>::value` (bool 상수). 변환: `xxx<T>::type` 또는 C++14 별칭 `xxx_t<T>`.
- `enable_if_t<조건, R>`: 조건이 거짓이면 타입이 없어서 그 템플릿이 **후보에서 빠진다** (SFINAE: 치환 실패는 오류가 아니다).
- 태그 디스패치: `f(x, is_integral<T>{})`처럼 true_type/false_type 인자로 오버로드를 고른다.
- 검출 관용구: `template <typename...> using void_t = void;`와 부분 특수화로 "이 식이 컴파일되는가"를 bool로 만든다 (C++17부터 `std::void_t`).

## 실무에서는
- **패킷·세이브 직렬화**: 산술 타입은 memcpy, 문자열은 길이+내용, 컨테이너는 개수+원소, 사용자 타입은 멤버 함수 — 타입별로 고르는 것이 B부 그대로다.
- **안전한 memcpy**: `static_assert(is_trivially_copyable<T>::value)`로 string 같은 타입을 바이트 복사하는 사고를 컴파일 시간에 막는다 (B3).
- **enum class를 패킷 필드로**: `underlying_type_t`로 정확한 크기의 정수로 바꾼다 (A4).
- **엔진 컨테이너**: trivially copyable이면 memcpy로 재할당, 아니면 원소마다 이동 (vector 구현이 실제로 이렇게 한다).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `describe_type` | 타입 분류 | is_xxx, decay와 remove_cv |
| A | `BareType` | 참조·cv 떼기 | 별칭 템플릿, 최상위 const |
| A | `max_of` | 공통 타입 | common_type_t |
| A | `to_underlying` | enum → 정수 | underlying_type_t, enable_if |
| B | `serialize` | 타입별 직렬화 | enable_if/태그 디스패치, 오버로드 우선순위 |
| B | `HasSerialize` | 멤버 함수 검출 | void_t, declval |
| B | `read_pod` | 바이트 → 값 | is_trivially_copyable, memcpy |

## 헷갈리는 포인트
1. **A1에서 `decay_t`를 쓰면?**
   decay는 배열을 포인터로 바꾼다. `int[3]`이 "pointer"가 되어 틀린다. 참조와 cv만 떼야 한다 (C++20의 `remove_cvref`).
2. **`BareType<const char*>`가 왜 `char*`가 아닌가?**
   `const char*`의 const는 가리키는 char에 붙어 있고, 포인터 자체는 const가 아니다. 최상위 const는 `char* const`의 const다.
3. **bool은 정수 타입인가?**
   그렇다. `is_integral<bool>`은 true다. 그래서 A1에서 bool을 **먼저** 확인한다.
4. **B1에서 `template <T> serialize(Buffer&, const T&)`와 `serialize(Buffer&, const string&)`을 둘 다 두면 string은 어디로 가나?**
   정확히 맞는 비템플릿이 우선이라 string 오버로드로 간다. 하지만 `"hi"`(const char[3])는 템플릿 쪽이 더 잘 맞는다.
   그래서 일반 템플릿은 enable_if로 산술·열거형·HasSerialize만 받게 좁혀 둔다.
5. **Position의 멤버 serialize 안에서 `::serialize`를 부르는 이유는?**
   멤버 함수 안에서 `serialize(buffer, x)`라고 쓰면 이름 찾기가 먼저 멤버 serialize를 찾고 멈춰서, 전역 함수를 보지 못한다 (인자 수가 달라 에러).
6. **B2에서 `decltype(&T::serialize)`로 검출하면?**
   이름만 있으면 시그니처가 달라도(WrongSignature) true가 된다. `decltype(declval<const T&>().serialize(declval<Buffer&>()))`처럼 **실제 호출식**으로 검출하면 정확하다.
7. **B3에서 `*reinterpret_cast<const T*>(&buffer[offset])`로 읽으면?**
   정렬되지 않은 주소에서 읽거나 엄격한 별칭 규칙을 어길 수 있다 (03번 키워드). memcpy로 지역 변수에 복사한다.
8. **MSVC 경고**: 산술 타입 serialize에서 `static_cast<uint16_t>(size)` 없이 size_t를 uint16_t에 넣으면 C4267(에러)이다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A4 반환 타입: `enable_if_t<is_enum<E>::value, underlying_type_t<E>>`. 같은 방식으로 B1의 산술·열거형·멤버 판단을 반환 타입에 건다 (조건끼리 겹치지 않게).
</details>

<details><summary>힌트 2 — 방향</summary>

B2: 기본 `HasSerialize<T, typename = void> : false_type`과, 호출식이 유효할 때만 맞는 부분 특수화 `HasSerialize<T, void_t<호출식의 decltype>> : true_type`. 헤더의 `HasSerialize<T>` 사용은 그대로 동작한다.
</details>
