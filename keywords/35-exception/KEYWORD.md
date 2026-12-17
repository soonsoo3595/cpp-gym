# [35] exception

- 난이도: ★★★☆☆
- 예상 소요 시간: 60분
- 관련 표준 기능: `throw`, `try`/`catch`, 표준 예외 계층, `noexcept`, 예외 안전성 보장, RAII 롤백

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/exception_usage.hpp`에 있다.

## 키워드 개요
예외는 실패를 **호출 스택 위로** 던져, 처리할 수 있는 곳에서 잡게 한다. 그 사이의 지역 객체는 소멸자가 불리며 정리된다 (스택 풀기).
그래서 예외를 쓰는 코드는 "예외가 지나가도 상태가 망가지지 않는가"(예외 안전성)를 함께 생각해야 한다.

## 핵심 개념
- 표준 계층: `exception` ← `logic_error`(invalid_argument, out_of_range, length_error …), `runtime_error`(overflow_error …).
- catch는 **위에서부터** 처음 맞는 것을 고른다. 파생 타입을 먼저 쓴다. `catch (const T&)`로 참조로 받는다 (복사·잘림 방지).
- 안전성 보장: **기본**(누수 없음, 상태는 유효하지만 바뀔 수 있음), **강한**(실패하면 호출 전과 같음), **noexcept**(실패하지 않음).
- `noexcept`는 "던지지 않는다"는 약속이다. 어기고 던지면 `terminate()`. 소멸자는 기본으로 noexcept다.

## 실무에서는
- **트랜잭션**: 아이템 여러 개 넣기, 거래, 강화처럼 여러 단계가 모두 성공해야 하는 작업은 강한 보장이 필요하다 (B1·B3).
  "복사본에서 작업 → 성공하면 교체" 또는 "되돌리기 등록 → 성공하면 해제" 두 방법이 있다.
- **ScopeGuard**: DB 트랜잭션 롤백, 임시 파일 지우기, 잠금 상태 복구에 쓰는 RAII 도구 (B2).
- **noexcept 이동**: vector·deque가 재할당할 때 noexcept 이동만 쓴다. 이동 생성자에 noexcept가 없으면 대량 복사가 일어난다 (A4).
- 게임 서버는 패킷 처리 루프에서 예외를 잡아 해당 세션만 끊고 서버는 계속 돌게 하는 경우가 많다. 반대로 예외를 끄고(-fno-exceptions) 오류 코드를 쓰는 엔진도 있다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `parse_positive` | 변환과 예외 | 예외 종류 고르기, 다시 던지기 |
| A | `ConfigError` | 사용자 예외 | runtime_error 상속, what |
| A | `classify` | 잡는 순서 | catch 순서, `catch (...)` |
| A | `Packet` | noexcept 이동 | move_if_noexcept |
| B | `add_all` | 여러 개 넣기 | 강한 보장 |
| B | `ScopeGuard` | 롤백 장치 | 소멸자에서 예외 삼키기 |
| B | `trade` | 거래 | RAII 롤백, dismiss |

## 헷갈리는 포인트
1. **A1에서 stoi의 예외를 그대로 내보내면?**
   종류는 맞지만 메시지가 "invalid stoi argument"라 어떤 입력이 틀렸는지 모른다. 잡아서 text를 넣은 메시지로 **다시 던진다**.
2. **A2에서 what()을 오버라이드해야 하나?**
   필요 없다. runtime_error 생성자에 완성된 메시지를 넘기면 된다. 생성자 초기화 목록에서 `runtime_error("line " + to_string(line) + ": " + message)`.
   what()이 돌려주는 포인터가 임시 문자열을 가리키면 안 되므로 직접 오버라이드할 때는 멤버에 저장해야 한다.
3. **A3에서 `catch (const exception& e)`를 `catch (const invalid_argument& e)`보다 먼저 쓰면?**
   모든 표준 예외가 첫 catch에 잡혀 invalid가 나오지 않는다. MSVC는 경고(C4286)를 낸다.
4. **A4에서 이동 생성자가 실제로 안 던지는데 noexcept가 왜 필요한가?**
   vector는 **선언**만 본다. 재할당 도중 이동이 던지면 원본을 되돌릴 수 없으므로 noexcept가 아닌 이동은 쓰지 않고 복사한다 (강한 보장 유지).
5. **B1을 하나씩 add하다 실패하면 앞에서 넣은 것을 지우면 되지 않나?**
   그것도 강한 보장이지만 지우는 코드가 또 실패할 수 있는지 따져야 한다. 더 간단한 방법: 무게 합을 먼저 확인하거나, 복사본에 넣고 성공하면 swap한다.
6. **B2 소멸자에서 action의 예외를 삼키는 이유는?**
   소멸자는 noexcept라 던지면 terminate다. 특히 예외로 스택을 푸는 중에 또 던지면 무조건 terminate다. 그래서 `try { _action(); } catch (...) {}`.
7. **B3에서 ScopeGuard를 언제 만들고 언제 dismiss하나?**
   from에서 take에 **성공한 직후** "from에 되돌리기"를 등록하고, to.add가 성공하면 dismiss한다. take가 실패하면 가드가 아직 없으므로 아무것도 되돌리지 않는다.
   롤백 add(from.add)는 방금 꺼낸 자리라 실패하지 않는다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A1: `stoi(text, &pos)`를 try로 감싸 invalid_argument와 out_of_range를 각각 잡아 다시 던진다. pos가 text 길이와 다르면 invalid_argument.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: `vector<Item> backup = _items; int backupWeight = _weight;`를 두고 실패 시 복원하거나, 아예 `Inventory copy = *this;`에 넣고 성공하면 `*this = move(copy)`.
</details>
