# [10] enum-class

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `enum class`, 기반 타입 지정(`: uint8_t`), `underlying_type`, `static_cast`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/enum_class_usage.hpp`에 있다.

## 키워드 개요
- 옛 `enum`은 열거자 이름이 바깥 범위로 새고(`Red`가 전역 이름), 정수로 **암묵 변환**된다.
- `enum class`는 이름이 `ItemGrade::Rare`처럼 범위 안에 있고, 정수로 암묵 변환되지 않는다. 기반 타입을 정할 수 있다.

## 핵심 개념
- **기반 타입**: `enum class ItemGrade : uint8_t`면 1바이트. 지정하지 않으면 `int`. 패킷·저장 형식에서 크기를 고정할 때 쓴다.
- **변환**: `static_cast<int>(grade)`, `static_cast<ItemGrade>(2)`. 기반 타입은 `underlying_type<E>::type`로 얻는다.
- **연산자 없음**: `|`, `&`, `++` 같은 연산이 없다. 필요하면 직접 오버로딩한다.
- **default 없는 switch**: 모든 열거자를 case로 쓰고 default를 빼면, 열거자가 늘었을 때 컴파일러 경고(C4062 등)로 빠진 곳을 찾을 수 있다.

## 실무에서는
- **패킷 타입, 상태 머신, 아이템 등급**: 값이 정해진 집합이고 실수로 정수와 섞이면 안 되는 곳.
- **비트 플래그**: 길드·채널 권한, 패킷 옵션(압축·암호화), 충돌 레이어. `|`, `&` 연산자를 붙여 쓴다 (B부).
- **문자열 변환**: 로그·설정 파일·관리 도구에서 이름 ↔ 값 변환 (A1·A2).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `grade_name`, `parse_grade` | 이름 ↔ 열거자 | default 없는 switch |
| A | `next_grade` | 다음 등급 | 기반 타입으로 계산 |
| B | `operator|` 등 5개, `has_all` | 권한 비트 플래그 | 열거형 연산자 오버로딩 |
| B | `role_permissions` | 역할 → 권한 | 플래그 조합 |

## 헷갈리는 포인트
1. **`enum class`인데 `if (grade == 2)`가 왜 안 되나?**
   정수로 암묵 변환되지 않기 때문이다. `grade == ItemGrade::Epic`이나 `static_cast<int>(grade) == 2`로 쓴다.
2. **범위 밖 값을 `static_cast<ItemGrade>(99)`로 만들면?**
   기반 타입을 지정한 enum은 그 타입의 모든 값을 가질 수 있어서 UB는 아니다. 하지만 switch의 어느 case에도 걸리지 않는다.
   default 없는 switch 뒤에 아무것도 없으면 함수 끝까지 가서 **반환값 없이 끝나는 UB**가 된다.
   외부에서 받은 값(패킷)은 변환 전에 범위를 검사한다.
3. **A3에서 Legendary를 따로 처리해야 하는 이유는?**
   `static_cast<ItemGrade>(value + 1)`은 4가 되어 정의된 열거자가 아니다. 마지막 값을 확인하거나 `min`으로 막는다.
4. **B1의 `~`는 왜 정의된 플래그 안에서만 뒤집나?**
   uint32_t를 그대로 뒤집으면 쓰지 않는 상위 27비트까지 켜진다. 그 값을 저장·비교하면 "모든 권한"과 다르게 보인다.
   `All` 마스크와 `&`해서 범위를 맞춘다.
5. **`|=`는 왜 참조를 돌려주나?**
   내장 대입 연산자처럼 `(a |= b) |= c`나 `if ((set &= mask) == ...)`가 되게 하려는 관례다.
6. **비트 플래그를 옛 enum으로 쓰면 편하지 않나?**
   연산자는 공짜지만 `Permission p = 37;`, `p + 1` 같은 것이 모두 컴파일되고 다른 enum과도 섞인다.
   실무에서는 enum class + 연산자 묶음을 매크로나 템플릿으로 한 번 만들어 재사용한다.
7. **열거형을 배열 인덱스로 쓰려면?**
   `table[static_cast<size_t>(grade)]`. 마지막에 `Count` 열거자를 두어 배열 크기로 쓰는 관례도 있다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B1은 모두 "기반 타입으로 바꿔 → 계산 → Permission으로 되돌리기"다. `using U = underlying_type<Permission>::type;`를 쓰면 편하다.
</details>

<details><summary>힌트 2 — 방향</summary>

`~`: 정의된 모든 플래그를 OR한 마스크를 만들고, 뒤집은 값과 AND한다. `has_all`: `(set & flags) == flags`.
</details>
