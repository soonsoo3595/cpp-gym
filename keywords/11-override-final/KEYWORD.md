# [11] override-final

- 난이도: ★★☆☆☆
- 예상 소요 시간: 40분
- 관련 표준 기능: `override`, `final`, `using Base::name;`, `is_final` (`<type_traits>`, C++14)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/override_usage.hpp`에 있다.

## 키워드 개요
- 가상 함수를 재정의하려다 시그니처가 조금 달라지면(매개변수 타입, `const`), 재정의가 아니라 **새 함수**가 되어 조용히 기반 버전이 불린다.
- `override`는 "이 함수는 기반의 가상 함수를 재정의한다"고 선언한다. 아니면 컴파일 에러.
- `final`은 클래스에 붙이면 상속을, 가상 함수에 붙이면 그 아래 재정의를 막는다.

## 핵심 개념
- 재정의 조건: 이름, 매개변수 타입, `const`·`volatile`, 참조 한정자(`&`, `&&`)가 같아야 한다. 반환형은 같거나 공변(파생 클래스 포인터·참조).
- **이름 가리기(name hiding)**: 파생 클래스에 같은 이름의 함수가 하나라도 있으면 기반의 **같은 이름 함수가 모두** 가려진다.
  `using Monster::heal;`로 다시 보이게 한다.
- `final` 클래스는 가상 함수 호출을 컴파일러가 직접 호출로 바꿀 수 있다 (탈가상화).

## 실무에서는
- **큰 클래스 계층의 리팩터링**: 기반 클래스 시그니처를 바꾸면 override를 붙인 파생 클래스가 전부 컴파일 에러로 드러난다.
  override가 없으면 바뀐 시그니처를 따라가지 못한 파생 클래스가 조용히 동작을 잃는다.
- **확장 금지**: 프레임워크가 정해 둔 처리 순서(템플릿 메서드)나 보안상 바뀌면 안 되는 함수에 `final`.
- **원형 복제(prototype)**: 스포너가 원형 몬스터를 `clone()`으로 복제해 생성한다 (B부). 설정 파일로 읽은 원형을 복제하는 방식이 흔하다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `Goblin` | 시그니처 실수 세 가지 고치기 | override가 잡는 실수 |
| A | `Slime` | 상속 금지 | final 클래스 |
| A | `clone` 3개 | 같은 동적 타입 복사 | 가상 복사 |
| A | `Goblin::heal` | 가려진 오버로드 살리기 | using 선언 |
| B | `Spawner::spawn`, `damage_report` | 원형 복제, 다형 호출 | 실무 패턴 |

## 헷갈리는 포인트
1. **A1의 세 함수는 왜 override 없이도 컴파일되나?**
   `attack_damage(long)`, `type_name()`(const 없음), `on_hit(int) const`는 기반과 시그니처가 달라서 **새 함수**다.
   기반 참조로 부르면 Monster 버전이 불린다. override를 붙여야 컴파일러가 "재정의할 함수가 없다"고 알려 준다.
2. **`virtual`과 `override`를 함께 써야 하나?**
   재정의하는 함수는 기반이 virtual이면 자동으로 virtual이다. `override`만 쓰는 것이 관례다 (Core Guidelines C.128).
3. **`on_hit(int) const`에서 `_hp -= ...`가 왜 컴파일되지 않나?**
   const 멤버 함수 안에서는 멤버를 바꿀 수 없다. 이 에러가 "이 함수는 원래 const가 아니어야 한다"는 신호다.
4. **Goblin에 `heal(double)`만 두면 `goblin.heal(5)`는 무엇을 부르나?**
   기반의 `heal(int)`이 가려져서 **`heal(double)`이 5.0으로 불린다** (hp가 500 늘어난다). 컴파일 에러도 경고도 없다.
   `using Monster::heal;`을 넣으면 두 오버로드가 함께 후보가 되어 int 인자는 `heal(int)`로 간다.
5. **clone의 반환형을 `unique_ptr<Goblin>`으로 바꿀 수 있나?**
   생 포인터·참조는 공변 반환이 되지만 **스마트 포인터는 공변이 아니다**. `unique_ptr<Monster>`로 돌려준다.
6. **final 함수가 있는 클래스를 상속할 수 있나?**
   된다. 그 함수만 재정의하지 못한다 (Boss의 attack_damage). 클래스 자체를 막으려면 클래스에 final.
7. **소멸자도 override할 수 있나?**
   기반 소멸자가 virtual이면 `~Goblin() override`라고 쓸 수 있다. 기반 소멸자가 virtual인지 확인하는 용도로 쓰기도 한다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A1은 override부터 붙이고 컴파일 에러를 읽는다. 에러가 난 함수의 매개변수 타입과 const를 Monster와 비교한다.
</details>

<details><summary>힌트 2 — 방향</summary>

clone은 `make_unique<자기 타입>(*this)` 한 줄이다. B1은 map에서 찾고 원형의 clone을 돌려준다.
</details>
