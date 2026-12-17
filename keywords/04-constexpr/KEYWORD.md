# [04] constexpr

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `constexpr` 변수·함수·생성자, `integral_constant`, `static_assert`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/constexpr_usage.hpp`에 있다.

## 키워드 개요
- `constexpr` 함수는 인자가 상수면 **컴파일 때** 계산될 수 있고, 아니면 보통 함수처럼 실행 중에 계산된다.
- `constexpr` 변수는 반드시 컴파일 때 값이 정해진다. 배열 크기, 템플릿 인자, `case` 레이블, `static_assert`에 쓸 수 있다.

## 핵심 개념
- **C++11 vs C++14**: C++11 constexpr 함수는 `return` 한 줄만 가능했다. C++14부터 지역 변수, `if`, 반복문을 쓸 수 있다.
- **상수 표현식이 필요한 자리**: 배열 크기, 템플릿 인자(`array<int, N>`, `integral_constant<int, N>`), `case`, `static_assert`.
- **리터럴 타입**: constexpr 생성자가 있는 클래스는 상수 표현식 안에서 객체로 만들 수 있다.
- constexpr 함수는 정의가 호출하는 곳에서 보여야 하므로 **헤더에** 둔다 (암묵적으로 inline).

## 실무에서는
- **문자열 해시 디스패치**: 명령어·리소스 이름을 컴파일 때 해시해서 `switch`의 `case`에 쓴다 (B부).
  게임 엔진이 이벤트 이름, 셰이더 파라미터 이름을 이렇게 처리한다.
- **버퍼·테이블 크기 계산**: 링 버퍼 크기를 2의 거듭제곱으로 맞추기(A3), 패킷 최대 크기 상수.
- **설정 상수**: `#define` 대신 타입이 있는 `constexpr` 상수.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `kibibytes` | 곱셈 하나 | constexpr 함수 기본 |
| A | `count_bits`, `next_power_of_two` | 반복문 계산 | C++14 완화된 constexpr |
| A | `Vec2::plus`, `dot` | 값 객체 계산 | constexpr 생성자·멤버 함수 |
| B | `fnv1a`, `parse_command` | 명령 문자열 → enum | 컴파일 시간 해시와 switch |

## 헷갈리는 포인트
1. **constexpr 함수는 항상 컴파일 때 계산되나?**
   아니다. 상수 표현식이 **필요한 자리**에서 쓰이거나 결과를 constexpr 변수에 담을 때만 보장된다.
   `int n = 3; kibibytes(n);`은 실행 중에 계산된다. 그래서 테스트는 `integral_constant`로 강제한다.
2. **constexpr 함수 안에서 하면 안 되는 것은?** (C++14 기준)
   `static` 지역 변수, `try`, `goto`, 가상 함수 호출, 리터럴 타입이 아닌 변수(`string` 등), 초기화하지 않은 지역 변수.
   그런 코드가 있어도 상수 표현식으로 쓰지 않으면 일부 컴파일러는 통과시키지만, 상수로 쓰는 순간 에러가 난다.
3. **C++14에서 constexpr 멤버 함수는 자동으로 const인가?**
   C++11에서는 자동으로 const였지만 **C++14부터 아니다**. 상태를 읽기만 하면 `const`를 직접 붙인다.
4. **`const`와 `constexpr` 변수의 차이는?**
   `const int n = read();`는 실행 중에 정해져도 된다. `constexpr int n = ...;`는 컴파일 때 정해져야 한다.
   정수형 `const` 변수가 상수로 초기화되면 상수 표현식처럼 쓸 수도 있지만, 의도를 보이려면 constexpr이 낫다.
5. **B1에서 `text[i]`를 그대로 xor하면?**
   MSVC의 `char`는 부호가 있어서 `'\xff'`가 -1이 되고, uint32_t로 바뀌며 0xFFFFFFFF가 섞인다.
   해시·체크섬은 항상 `unsigned char`로 바꿔서 계산한다.
6. **부호 없는 정수의 곱셈이 넘치는 것은 괜찮나?**
   unsigned 산술은 2^N으로 나눈 나머지로 정의되어 있어서 괜찮다. 부호 있는 정수의 넘침은 UB이고,
   상수 표현식 안에서 UB가 나면 컴파일 에러가 된다 (컴파일러가 UB를 잡아 주는 드문 경우).
7. **B2의 case 안에서 문자열을 다시 비교하는 이유는?**
   해시는 충돌할 수 있다. "move"와 해시가 같은 다른 문자열이 들어오면 잘못된 명령이 실행된다.
   실무에서는 충돌 확률이 낮아 비교를 생략하기도 하지만, 외부 입력이면 비교하는 편이 안전하다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A2·A3·B1은 보통 함수처럼 반복문으로 쓰면 된다. 앞에 constexpr이 붙어 있을 뿐이다.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: `switch`의 조건은 입력의 해시, 각 `case`는 명령 문자열 리터럴의 해시다. case 안에서 `strcmp`로 한 번 더 확인한다.
</details>
