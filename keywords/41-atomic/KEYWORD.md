# [41] atomic

- 난이도: ★★★★☆
- 예상 소요 시간: 90분
- 관련 표준 기능: `atomic<T>`, `fetch_add`, `compare_exchange_weak`, `atomic_flag`, `memory_order` (relaxed, acquire, release, acq_rel, seq_cst)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/atomic_usage.hpp`에 있다.

## 키워드 개요
`atomic<T>`의 연산은 **나눌 수 없다**: 다른 스레드가 중간 상태를 보지 못한다. `++counter`가 읽기-더하기-쓰기 세 단계로 쪼개져 값을 잃는 문제를 잠금 없이 막는다.
또한 메모리 순서를 지정해 "이 쓰기 전의 쓰기들이 다른 스레드에 먼저 보인다" 같은 **순서**를 보장한다.

## 핵심 개념
- `fetch_add(n)`: 더하고 **이전 값**을 돌려준다. `++a`도 원자적이다 (`a = a + 1`은 아니다).
- `compare_exchange_weak(expected, desired)`: 값이 expected면 desired로 바꾸고 true, 아니면 **expected에 현재 값을 넣고** false. weak는 가끔 이유 없이 실패할 수 있어 반복문에서 쓴다.
- 메모리 순서:
  - `relaxed`: 원자성만. 순서 보장 없음 (통계 카운터).
  - `release`(쓰기) / `acquire`(읽기): release 전의 모든 쓰기가, 그 값을 acquire로 읽은 스레드에 보인다 (데이터 넘겨주기).
  - `acq_rel`: 읽고 쓰는 연산(fetch_sub 등)에 둘 다.
  - `seq_cst`: 기본값. 모든 스레드가 같은 전체 순서를 본다. 가장 이해하기 쉽고 조금 느리다.
- `atomic_flag`: 유일하게 lock-free가 보장되는 타입. `test_and_set`, `clear`.

## 실무에서는
- **통계·지표**: 초당 패킷 수, 적중률을 relaxed 카운터로 (A1).
- **id 발급**: 세션·아이템 고유 번호 (A2).
- **최고 기록 갱신**: 최대 동접, 최대 지연 시간 (A3).
- **스레드 간 큐**: 네트워크 스레드 → 로직 스레드의 SPSC 링 버퍼는 서버·오디오 엔진의 기본 부품이다 (B1·B2).
- **참조 횟수**: shared_ptr, 리소스 핸들, COM의 AddRef/Release (B3).
- **스핀락**: 아주 짧은 임계 구역에만. 오래 잡으면 CPU를 태운다. 보통은 mutex가 낫다 (A4).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `HitCounter` | 동시 카운터 | fetch_add relaxed |
| A | `IdGenerator` | 고유 번호 | fetch_add 반환값 |
| A | `update_max` | 최댓값 갱신 | CAS 반복문 |
| A | `SpinLock` | 스핀락 | atomic_flag, acquire/release, Lockable |
| B | `SpscQueue` | 단일 생산자·소비자 큐 | acquire/release로 데이터 넘기기 |
| B | `RefCount` | 참조 횟수 | fetch_sub acq_rel, "0이 된 스레드 하나" |

## 헷갈리는 포인트
1. **A2에서 `long long id = _next; _next = id + 1; return id;`는?**
   읽기와 쓰기가 따로라 두 스레드가 같은 id를 받는다. `return _next.fetch_add(1);` 한 번이어야 한다.
2. **A3에서 `if (target < value) target = value;`는?**
   비교와 대입 사이에 다른 스레드가 더 큰 값을 넣으면 덮어써서 줄어든다. CAS 반복문: 현재 값을 읽고, value가 더 크면 바꾸기를 시도하고, 실패하면 갱신된 현재 값으로 다시 비교한다.
3. **compare_exchange가 실패하면 expected는?**
   **현재 값으로 바뀐다.** 그래서 반복문에서 다시 load할 필요가 없다. 반대로 expected를 상수로 생각하고 다시 쓰면 틀린다.
4. **B1에서 칸에 값을 쓰기 전에 `_tail`을 옮기면?**
   소비자가 새 tail을 보고 아직 쓰이지 않은 칸을 읽는다. 순서: 칸에 쓰기 → `_tail.store(next, release)`. 소비자는 `_tail.load(acquire)` 후 칸을 읽는다.
5. **B1에서 자기 인덱스(`_tail`)를 읽을 때도 acquire가 필요한가?**
   아니다. 자기만 쓰는 값이라 relaxed로 읽어도 된다. 상대가 쓰는 인덱스(`_head`)만 acquire로 읽는다.
6. **B3에서 `--_count; return _count == 0;`은?**
   두 스레드가 거의 동시에 줄이면 둘 다 0을 보거나 아무도 못 볼 수 있다. `fetch_sub`의 **반환값**(줄이기 전 값)이 1인지로 판단한다.
   acq_rel인 이유: 마지막 스레드가 자원을 지울 때, 다른 스레드들이 release 전에 한 쓰기가 모두 보여야 한다.
7. **x86에서는 acquire/release가 공짜인데 왜 신경 쓰나?**
   x86은 메모리 모델이 강해서 대부분 같은 명령이 되지만, **컴파일러**의 재배치를 막는 의미는 그대로다. ARM(모바일, 일부 서버)에서는 실제 명령이 달라진다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A4: lock은 `while (_flag.test_and_set(memory_order_acquire)) {}`의 흐름. try_lock은 test_and_set의 결과가 false(이전에 비어 있었음)이면 성공이다.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: tail을 relaxed로, head를 acquire로 읽어 가득 찼는지 보고, 칸에 쓴 뒤 다음 tail을 release로 쓴다. B2는 거울처럼 반대로.
</details>
