# problems/ — 베이스 코드 작성 기술 규약

루트 `AGENTS.md`의 규칙을 그대로 따른다. 이 문서는 문제 폴더의 CMake·헤더·스텁·테스트를
**어떤 형식으로** 만드는지만 정한다. 형식 예시는 `000-example/`을 참고한다.

**키워드 폴더(`keywords/<2자리 번호>-<키워드>/`)도 이 규약을 그대로 따른다.** 차이점만:
- 문서는 PROBLEM.md 대신 KEYWORD.md (`templates/KEYWORD.md`), 폴더는 `scripts\new-keyword.cmd`로 만든다.
- CMakeLists.txt는 `cppgym_add_keyword()`. 타깃 이름은 `keyword-<폴더 이름>_impl` 등이다.
- 아래 문서에서 "PROBLEM.md"는 키워드의 경우 "KEYWORD.md"로 읽는다.

## 1. 폴더 구성

새 폴더는 직접 만들지 말고 `scripts\new-problem.cmd <번호> <주제>`로 만든 뒤 채운다.

```
problems/<번호>-<주제>/
├── PROBLEM.md                 문제 (AI)
├── REVIEW.md                  제출 이력(스크립트 자동 기록) + 리뷰(AI)
├── CMakeLists.txt             cppgym_add_problem() 한 줄
├── include/<주제>.hpp          과제 조건·인터페이스·데이터 멤버·보조 코드 (AI)
├── src/<주제>.cpp              핵심 함수 구현 (학습자, TODO 스텁으로 시작)
└── tests/
    ├── correctness_test.cpp   정답 테스트 (AI)
    └── performance_test.cpp   성능 테스트 (AI)
```

- 폴더 이름: `<3자리 번호>-<kebab-case 주제명>` (CMake가 검사한다)
- 파일을 추가했으면 `.gitkeep`은 지운다.

## 2. CMakeLists.txt

```cmake
cppgym_add_problem()                                   # 기본: src/*.cpp 자동 등록
cppgym_add_problem(LIBRARIES 004-memory-pool_impl)     # 이전 문제의 구현을 재사용할 때
```

자동으로 만들어지는 것:

| 타깃 | 내용 |
|---|---|
| `<id>_impl` | `src/*.cpp` 정적 라이브러리. `.cpp`가 없으면 헤더 전용 INTERFACE 라이브러리 |
| `<id>_correctness_test` | 실행 파일 `correctness_test` |
| `<id>_performance_test` | 실행 파일 `performance_test` |

- Windows(MSVC) 전용. C++14(`/std:c++14`), 경고=에러(`/W4 /WX /permissive-`), GoogleTest 링크가 자동 적용된다.
- `include/`와 `src/`가 모두 include 경로에 들어간다.

## 3. 언어 수준 — C++11/14만 쓴다

학습자는 C++11/14 문법으로 공부한다. AI가 작성하는 헤더·스텁·테스트·PROBLEM.md·힌트·리뷰 모두
C++14까지의 기능만 쓰고, 리뷰에서도 C++17 이상 기능을 권하지 않는다.

- 쓰지 않는 것 (C++17 이상): `[[nodiscard]]`, `[[maybe_unused]]`, `[[fallthrough]]`, `std::span`,
  `std::string_view`, `std::optional`, `std::variant`, `std::any`, `std::byte`, `std::filesystem`,
  `if constexpr`, `if (init; cond)`, 구조적 바인딩(`auto [a, b]`), `inline` 변수, 폴드 표현식,
  클래스 템플릿 인자 추론(CTAD), `std::size`/`std::clamp`, 중첩 namespace 정의, concepts, ranges,
  지정 초기화(`{.x = 1}`), `<=>`, `std::make_unique_for_overwrite` 등
- 써도 되는 것: C++11(`auto`, 범위 for, 람다, move, 스마트 포인터, `constexpr`, `noexcept`, `override`,
  `enum class`, `std::thread`, `std::atomic` …)과 C++14(`std::make_unique`, 제네릭 람다, 반환형 `auto`,
  숫자 구분자 `10'000'000`, 완화된 `constexpr` 함수 …)
- 배열은 `span` 대신 `const vector<T>&` 또는 `const T* data, size_t size`로 받는다.
- 빌드가 `/std:c++14`라서 대부분의 C++17 기능은 컴파일 에러로 막힌다.

## 4. 이름·스타일

- **공용 헤더 `support/include/cppgym/common.hpp`가 모든 소스에 자동으로 포함된다** (CMake의 `/FI` 옵션).
  자주 쓰는 C++11/14 표준 헤더 전체와 `using namespace std;`가 들어 있다.
  - 표준 헤더(`<vector>`, `<string>` …)는 따로 include 하지 않는다. 문제 헤더(`"<주제>.hpp"`),
    `<gtest/gtest.h>`, `"cppgym/perf.hpp"`만 include 한다.
  - 표준 라이브러리는 `std::` 없이 쓴다 (`vector<int>`, `size_t`, `out_of_range`, `chrono::milliseconds`).
  - common.hpp에 없는 표준 헤더가 필요하면 파일에서 직접 include 하지 말고 common.hpp에 추가한다.
- **사용자 정의 namespace를 만들지 않는다** (이름 있는 namespace, 익명 namespace 모두).
  인터페이스는 전역에 선언하고, 파일 안에서만 쓰는 함수는 `static`으로 둔다.
- `using namespace std;` 때문에 전역 함수·클래스 이름을 표준 이름(`count`, `distance`, `size`, `data`,
  `swap`, `min`, `max`, `next`, `hash`, `list`, `array`, `function` …)과 같게 지으면 모호한 호출 오류가 난다.
  문제의 인터페이스 이름을 정할 때 피한다 (STL 재구현 문제는 `MyVector`처럼 클래스 이름을 다르게 하고,
  멤버 함수 이름은 표준과 같게 해도 된다).
- 헤더 확장자 `.hpp`, `#pragma once`
- 타입 `CamelCase`, 함수·변수 `snake_case`, private/protected 멤버 `_camelCase` (예: `_buffer`, `_hasValue`), `constexpr` 상수 `kName`
  (`.clang-tidy`의 readability-identifier-naming과 같다)
- STL을 재구현하는 문제는 표준과 같은 멤버 이름을 쓴다 (`push_back`, `size`, `begin` …)
- bool 비교는 `x == false`처럼 명시적으로 써도 된다 (`!x`를 강요하지 않는다).
- 주석은 한국어. `.clang-format`으로 정리한다.

## 5. 헤더 (include/)

헤더가 과제지다. 학습자는 헤더와 테스트만 보고 푼다. 형식은 `keywords/01-function-bind/include/`를 따른다.

- 맨 위에 **공통 조건**: 바꾸면 안 되는 것(선언·데이터 멤버·inline 구현), 금지 사항, 성능 요구 여부.
- 함수마다 **계약**(하는 일, 전제 조건, 예외, 복잡도, 소유권·수명)을 지시문으로 짧게 적는다. 이유·푸는 방법은 적지 않는다.
- 과제 번호를 붙인다: 키워드는 `A1`, `A2` … / `B1` … / `C1` …, 문제는 `1`, `2` ….
- **데이터 멤버는 AI가 선언한다.** 보조 코드가 쓰려면 있어야 하고, 학습자가 무엇을 다뤄야 하는지 분명해진다.
  데이터 표현 자체가 학습 대상(C부 직접 구현 등)이면 필요한 멤버와 불변 조건을 헤더에 적는다.
- **보조 코드는 헤더에 `inline`으로 구현해 둔다**: 접근자, 키워드와 무관한 생성자·입력 검사, 출력·문자열 변환,
  주어진 도구 함수. 학습자가 구현할 함수는 선언만 둔다.
- 템플릿 문제는 구현이 헤더에 있어야 하므로 `src/<주제>_impl.hpp`에 학습자 스텁을 두고,
  `include/<주제>.hpp` 맨 끝에서 `#include "<주제>_impl.hpp"` 한다.

## 5-1. 파일을 만든 뒤 CMake 재구성
Visual Studio는 CMake 입력 파일(CMakeLists.txt 등)이 바뀔 때만 다시 구성하므로, 새 폴더나 새 src/*.cpp를
알아채지 못한다. 파일을 다 만든 뒤에는 루트 CMakeLists.txt의 수정 시각만 갱신한다 (내용은 바꾸지 않는다).
VS가 이를 보고 자동으로 다시 구성한다. new-problem·new-keyword 스크립트도 폴더를 만든 뒤 같은 일을 한다.
```powershell
(Get-Item CMakeLists.txt).LastWriteTime = Get-Date
```

## 6. 스텁 (src/)

경고=에러에서도 **빌드는 통과하고 테스트는 실패하는** 상태로 둔다.
src/에는 **학습자가 구현할 함수만** 둔다 (보조 코드는 헤더의 inline 구현, 5절).

```cpp
long long total(const vector<int>& values)
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값
}

function<int(int)> make_adder(int amount)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}

void reset()
{
    // TODO: 구현하세요
}
```

- **매개변수 이름은 그대로 둔다** (주석으로 감싸지 않는다). 쓰지 않는 매개변수 경고 C4100은 CMake에서 꺼 두었다.
- **예외를 던지지 않는다.** 반환값이 있으면 임시 반환값(`return {};`, `return 0;`, `return false;`)을 두고,
  `void`면 본문을 비운다. 기본 생성할 수 없는 타입은 `return Meters(0.0);`처럼 아무 값이나 만들어 반환한다.
  `terminate()`로 끝내지 않는다 (테스트 실행 파일 전체가 죽어서 다른 테스트 결과를 볼 수 없다).
- 임시 반환값이 한 줄로 끝나지 않으면(참조 반환용 static 객체 등) **왜 그렇게 뒀는지와 구현할 때 지울 것을 주석으로 적는다.**
- 그래서 테스트는 스텁 상태에서도 **끝나야** 한다: 다른 스레드나 조건을 기다리는 루프에는 반드시 시간·횟수
  상한을 두고, 넘으면 실패로 처리한다 (7절).
- 다 만든 뒤 `scripts\submit.cmd <id> -NoRecord`로 1단계(빌드)가 통과하고 2단계에서 실패하는지 확인한다.

## 7. 정답 테스트 (tests/correctness_test.cpp)

- `TEST(Suite, Name)` 형식. `main`은 공용(`support/src/test_main.cpp`)이므로 쓰지 않는다.
- 반드시 포함: **경계값, 빈 입력, 최대 크기, 예외 상황**(`EXPECT_THROW`), 그리고 그 기능 특유의 함정
  (자기 대입, 이동 후 상태, 복사 vs 참조, 수명, 예외 안전성 등). 기능을 잘못 쓰면 실패하는 테스트를 하나 이상 둔다.
- 키워드와 무관한 입력 검증·극값 테스트로 개수를 늘리지 않는다.
- 테스트 이름은 과제 번호 순서로 묶는다 (`// ---- A1. call_or ----`).
- PROBLEM.md의 수치는 상수로 둔다: `constexpr size_t kMaxN = 10'000'000;  // PROBLEM.md 입력 조건`
- 기대값은 손으로 계산한 값, 수식, 표준 라이브러리 결과(`vector`, `sort` 등과 비교)로 정한다.
  학습자가 구현할 알고리즘을 그대로 담은 참고 구현은 넣지 않는다 (정답 유출).

공용 main이 자동으로 해 주는 것 (따로 작성하지 않는다):

- **메모리 누수 검사** (Debug 빌드): 테스트마다 시작·끝의 `operator new` 할당 수를 비교한다.
  테스트 안에서 만든 객체는 테스트가 끝나기 전에 모두 해제되어야 한다.
- **테스트별 시간 제한** (기본 60초): 넘으면 테스트 이름을 출력하고 중단한다.
  Debug 빌드에서 테스트 하나가 수 초 안에 끝나도록 작성한다.
- 테스트가 하나도 없으면 실패 처리.

스텁 상태에서도 끝나는 테스트를 만든다:

- 조건을 기다리는 루프(`while (!received)`, CAS 재시도 등)에는 시간 또는 횟수 상한을 두고, 넘으면 `FAIL()`/`ADD_FAILURE()`.
- 스레드를 쓰는 테스트는 실패하더라도 모든 스레드를 join 한 뒤 끝낸다.

## 8. 성능 테스트 (tests/performance_test.cpp)

성능 요구가 없는 과제(사용법 위주 키워드 등)는 이 파일을 만들지 않는다. submit 4단계는 SKIP으로 처리된다.

Release 빌드에서만 실행된다. `cppgym/perf.hpp`의 `expect_within_time_limit`로 잰다.

```cpp
#include "cppgym/perf.hpp"

constexpr size_t kMaxN = 10'000'000;              // PROBLEM.md 입력 조건
constexpr chrono::milliseconds kTimeLimit{100};  // PROBLEM.md 시간 제한

static vector<int> make_input() { /* ... */ }

TEST(Performance, Sum) {
    const vector<int> values = make_input();      // 데이터 준비는 측정 밖에서

    long long result = 0;
    expect_within_time_limit(kTimeLimit, [&] { result = sum(values); });
    EXPECT_EQ(result, kExpectedTotal);                 // 결과를 검증해야 최적화로 호출이 사라지지 않는다
}
```

- 측정 대상 람다는 **여러 번 실행될 수 있다** (제한을 넘으면 최대 3회 재측정, 가장 빠른 값 사용).
  상태를 바꾸는 작업(컨테이너에 삽입 등)은 람다 안에서 객체를 새로 만들거나
  `expect_within_time_limit_once(kTimeLimit, fn)`으로 한 번만 잰다.
- 한 번의 실행이 제한의 10배(최소 제한 + 1초)를 넘으면 즉시 중단되므로 느린 풀이도 오래 기다리지 않는다.
- 제한 시간 정하기: 요구 복잡도 풀이의 Release 실행 시간보다 넉넉히(5~10배) 크게 잡고,
  한 단계 느린 복잡도(예: O(N²))나 불필요한 자료구조를 쓴 풀이는 확실히 넘도록 N을 정한다.
  제한은 수 초 이하로 한다 (테스트별 시간 제한 60초 안에 끝나야 한다).
- 출력 형식 `[PERF] <테스트> measured=..ms limit=..ms result=..`는 submit이 읽으므로 바꾸지 않는다.
- 메모리 제한은 자동 측정하지 않는다. 리뷰에서 공간 복잡도를 확인한다.

## 9. 알려진 함정

- MSVC 2019는 `printf` 형식 문자열 안의 한글에 C4819 경고(=에러)를 낸다.
  한글을 출력할 때는 `cout`을 쓰거나 한글을 `%s` 인자로 넘긴다.
- MSVC는 UBSan이 없다. 부호 있는 정수 오버플로 같은 UB는 Windows에서 오답으로만 드러나므로,
  정답 테스트에 UB를 유발하는 입력(최댓값 근처 등)을 꼭 넣는다.
