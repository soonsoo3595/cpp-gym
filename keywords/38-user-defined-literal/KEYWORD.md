# [38] user-defined-literal

- 난이도: ★★★☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: `operator"" _suffix`, 정수·실수·문자열 리터럴 연산자, 리터럴 연산자 템플릿, constexpr

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/literals.hpp`에 있다.

## 키워드 개요
사용자 정의 리터럴은 `5_m`, `"jump"_sid`처럼 리터럴 뒤에 접미사를 붙여 **단위나 의미를 가진 값**을 만든다.
표준에도 있다: `"abc"s`(string), `10ms`(chrono). 사용자 접미사는 반드시 `_`로 시작한다.

## 핵심 개념
- 매개변수로 고르는 형태: 정수 `(unsigned long long)`, 실수 `(long double)`, 문자열 `(const char*, size_t)`, 문자 `(char)`.
- 원시 형태 `(const char*)`와 템플릿 형태 `template <char...>`는 숫자를 **글자 그대로** 받는다 (B3).
- `-5_m`은 `-(5_m)`이다. 리터럴에 부호는 포함되지 않는다.
- constexpr로 만들면 배열 크기, switch case, 템플릿 인자처럼 컴파일 시간 상수가 필요한 곳에 쓸 수 있다.

## 실무에서는
- **단위가 있는 값**: 월드 길이, 각도, 버퍼 크기 (A부). 단위 실수(도와 라디안, cm와 m)를 줄인다.
- **문자열 id 해시**: 엔진은 이벤트·애니메이션·리소스 이름을 컴파일 시간에 해시해서 정수로 비교한다. `switch`에 쓸 수 있다 (B2). 언리얼의 FName, 많은 엔진의 StringId가 같은 생각이다.
- **색상 상수**: 디자이너가 주는 hex 값을 그대로 (B1).
- **주의**: 리터럴 남용은 읽기 어렵다. 단위처럼 뜻이 분명할 때만 쓴다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `_m`, `_km`, `_cm` | 길이 | 정수판·실수판 |
| A | `_kib`, `_mib` | 바이트 | constexpr, 상수 문맥 |
| A | `_deg` | 각도 | 단위 변환 |
| A | `_upper` | 문자열 변환 | 문자열 리터럴 연산자, 길이 |
| B | `_rgb` | 색상 | 비트 분해, constexpr에서 throw |
| B | `_sid` | 문자열 해시 | constexpr 반복문, switch |
| B | `_bin` | 이진 리터럴 | `template <char...>`, static_assert |

## 헷갈리는 포인트
1. **`1.5_km`에 정수판만 있으면?**
   실수 리터럴은 long double 판만 찾는다. 정수판으로 바뀌지 않아 컴파일 에러다. 두 판을 모두 둔다.
2. **실수판에서 `value * 1000`의 타입은?**
   long double이다. Meters의 double에 넣을 때 `static_cast<double>`이 필요하다 (경고 C4244가 에러로 처리될 수 있다).
3. **A4에서 `string(text)`로 만들면?**
   가운데 `'\0'`에서 잘린다. 길이를 받은 이유가 있다: `string(text, length)`.
4. **B1에서 constexpr 함수가 throw해도 되나?**
   된다. 컴파일 시간 평가에서 throw에 도달하면 **컴파일 에러**가 되고, 런타임 호출이면 보통 예외다. constexpr 함수의 검증 관용구다.
5. **B2에서 `hash *= 16777619u`가 넘치면 UB인가?**
   uint32_t는 부호 없는 정수라 넘치면 2^32로 나눈 나머지가 정의돼 있다. 대신 `uint32_t * uint32_t`가 int 승격되지 않는지(32비트 int 플랫폼에서는 안 된다) 확인한다.
   MSVC는 constexpr 안의 부호 없는 넘침에 경고(C4307)를 낼 수 있다.
6. **B3의 `template <char... Digits>`는 어떻게 계산하나?**
   `1011_bin`은 `operator"" _bin<'1', '0', '1', '1'>()`로 불린다. C++14 constexpr 함수에서 `const char digits[] = {Digits...};`로 배열을 만들고 for로 돈다. 글자 검사는 static_assert에 쓸 constexpr 도우미로 한다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A3: `value * kPi / 180`. 정수판은 `static_cast<double>(value)`부터.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: constexpr 함수 안에서 `uint32_t hash = 2166136261u; for (size_t i = 0; i < length; ++i) { ... }`. 글자는 `static_cast<unsigned char>(text[i])`.
</details>
