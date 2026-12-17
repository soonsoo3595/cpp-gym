# [42] mutex-advanced

- 난이도: ★★★★☆
- 예상 소요 시간: 90분
- 관련 표준 기능: `lock()`, `adopt_lock`/`defer_lock`, `shared_timed_mutex`, `shared_lock`, `call_once`, `timed_mutex`, `condition_variable::wait_for`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/mutex_advanced.hpp`에 있다.

## 키워드 개요
mutex 하나와 lock_guard로 풀리지 않는 상황을 위한 도구들이다.
- 잠금 **여러 개**를 교착 없이: `lock(m1, m2)`.
- 읽기는 여럿, 쓰기는 하나: `shared_timed_mutex` + `shared_lock` (C++17의 shared_mutex).
- **한 번만** 초기화: `call_once`.
- **시간 제한** 잠금·대기: `try_lock_for`, `wait_for`.

## 핵심 개념
- 교착(deadlock): 스레드 1이 A→B, 스레드 2가 B→A 순서로 잡으면 서로 기다린다. `lock(a, b)`는 순서와 상관없이 둘 다 잡는다 (실패하면 풀고 다시). 잡은 뒤 `lock_guard(m, adopt_lock)`로 소유를 넘긴다.
- `unique_lock(m, defer_lock)`: 잡지 않고 만든 뒤 `lock(l1, l2)`에 넘기는 방법도 있다.
- `call_once(flag, f)`: 여러 스레드가 동시에 불러도 f는 한 번. f가 예외를 던지면 "아직 안 됨"으로 남아 다음 호출이 다시 시도한다.
- 잠금을 잡은 채로 오래 걸리는 일(IO, 다른 잠금)을 하지 않는다. 필요한 것만 잡고, 잡은 범위를 짧게.

## 실무에서는
- **아이템 거래·송금**: 두 플레이어(계좌)를 동시에 잠근다 (A1). 실서비스는 id 순서로 잠그는 규칙을 쓰기도 한다.
- **읽기 위주 표**: 설정·이름표·랭킹은 읽기가 압도적으로 많다 (A2).
- **지연 초기화**: 설정 파일, 리소스, 싱글턴 (A3). 함수 안 static 지역 변수도 C++11부터 스레드 안전하게 한 번만 초기화된다.
- **서버 시작 동기화**: 존·DB·네트워크 모듈이 모두 준비된 뒤 접속을 받는다 (B1).
- **리소스 캐시**: 같은 맵·텍스처를 여러 스레드가 동시에 요청해도 한 번만 읽고, 다른 리소스는 병렬로 읽는다 (B2).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `transfer` | 두 계좌 송금 | lock + adopt_lock, 자기 자신 |
| A | `NameRegistry` | 읽기 공유 표 | shared_lock / unique_lock |
| A | `LazyValue` | 지연 초기화 | call_once, 예외 후 재시도 |
| A | `try_run_for` | 시간 제한 잠금 | try_lock_for, 잡은 것만 풀기 |
| B | `CountdownLatch` | 준비 대기 | condition_variable, wait_for의 predicate |
| B | `ResourceCache` | 이름별 한 번 로딩 | 항목별 once_flag, 잠금 범위 줄이기 |

## 헷갈리는 포인트
1. **A1에서 `lock_guard<mutex> la(from._mutex); lock_guard<mutex> lb(to._mutex);`는?**
   반대 방향 송금이 동시에 일어나면 교착이다 (OppositeDirectionsNoDeadlock 테스트가 멈춘다). `lock(from._mutex, to._mutex)` 후 두 lock_guard에 adopt_lock.
2. **A1에서 from과 to가 같은 계좌면?**
   같은 mutex를 두 번 잡는 것은 UB다 (보통 교착이나 예외). 잠그기 전에 `&from == &to`를 확인한다.
3. **A2에서 shared_lock을 잡은 채 쓰기로 "올릴" 수 있나?**
   없다. 공유 잠금을 풀고 배타 잠금을 새로 잡아야 하고, 그 사이 상태가 바뀔 수 있으니 다시 확인한다.
4. **A3에서 `if (!_loaded) { _value = _loader(); _loaded = true; }`는?**
   두 스레드가 동시에 false를 보고 둘 다 loader를 부른다. 데이터 경쟁이다. call_once가 이것을 해결한다.
5. **A4에서 try_lock_for가 실패했는데 unlock하면?**
   잡지 않은 mutex를 푸는 것은 UB다. `unique_lock<timed_mutex> lock(guard, timeout);` 생성자를 쓰고 `owns_lock()`을 확인하면 잡았을 때만 풀린다.
6. **B1에서 `count_down`이 notify를 잠금 안에서 해야 하나?**
   잠금 안에서 count를 바꾸는 것이 중요하다. notify는 안이든 밖이든 괜찮다. wait 쪽은 반드시 predicate(`_count == 0`)를 넘긴다.
7. **B2에서 `_mutex`를 잡은 채 loader를 부르면?**
   결과는 맞지만 모든 리소스 로딩이 한 줄로 선다 (DifferentNamesLoadConcurrently 테스트). 항목을 찾거나 만드는 동안만 잡고, 풀고 나서 항목의 once_flag로 call_once한다.
   항목을 `unique_ptr`로 두는 이유: unordered_map이 재해시해도 Entry의 주소(once_flag는 이동할 수 없다)가 바뀌지 않는다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A3: `call_once(_once, [this]() { _value = _loader(); }); return _value;`의 흐름.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: `Entry* entry;` { lock_guard로 잡고 없으면 make_unique로 만들어 넣고 포인터를 꺼낸다 } → 잠금 밖에서 `call_once(entry->once, ...)` → `entry->value` 반환.
</details>
