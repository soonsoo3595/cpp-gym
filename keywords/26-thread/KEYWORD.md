# [26] thread

- 난이도: ★★★★☆
- 예상 소요 시간: 90분
- 관련 표준 기능: `thread`, `join`, `mutex`, `lock_guard`, `unique_lock`, `condition_variable`, `async`, `future`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/thread_usage.hpp`에 있다.

## 키워드 개요
`thread`는 OS 스레드 하나를 소유하는 RAII 객체다. 만들면 바로 실행되고, 소멸 전에 반드시 `join`(끝날 때까지 기다림)이나 `detach`(놓아줌)를 해야 한다.
여러 스레드가 같은 데이터를 쓰면 `mutex`로 순서를 정하고, 조건을 기다릴 때는 `condition_variable`로 잠든다.
결과 하나를 돌려받는 작업은 `async`와 `future`가 더 간단하다.

## 핵심 개념
- join도 detach도 하지 않은 thread가 소멸하면 `terminate()`가 불린다.
- `lock_guard`: 범위 동안 잠금 (RAII). `unique_lock`: 잠금을 풀었다 다시 잡을 수 있어 condition_variable에 필요하다.
- `cv.wait(lock, pred)`: pred가 거짓이면 잠금을 풀고 잠들었다가, 깨면 잠금을 다시 잡고 pred를 확인한다. 가짜 깨어남(spurious wakeup)에 안전하다.
- `async(launch::async, f)`: 새 스레드에서 f를 실행하고 future를 돌려준다. f의 예외는 `get()`에서 다시 던져진다.

## 실무에서는
- **워커 풀**: 게임 서버는 네트워크 IO 스레드가 받은 패킷을 작업 큐에 넣고, 로직·DB 워커가 꺼내 처리한다 (B부).
  종료 시 "큐 닫기 → 남은 작업 처리 → join"은 서버를 안전하게 내리는 표준 절차다.
- **병렬 계산**: 맵 로딩, 길찾기 사전 계산을 구간으로 나눠 병렬로 (A1).
- **비동기 로딩**: 리소스·레벨 로딩을 async로 돌리고 프레임마다 `wait_for(0)`으로 끝났는지 본다 (A3·A4).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `parallel_sum` | 구간 병렬 합 | thread 만들기·join, 공유 없이 나누기 |
| A | `gather_ids` | 공유 vector에 넣기 | mutex, lock_guard |
| A | `checksum_async` | 비동기 결과 | async, future, 값 옮기기 |
| A | `load_level_async` | 비동기 예외 | 예외 전파 |
| B | `TaskQueue` | 작업 큐 | condition_variable, predicate, close |
| B | `WorkerPool` | 워커 풀 | 스레드 소유, 종료 순서 |

## 헷갈리는 포인트
1. **`thread t(f, values)`는 values를 참조로 넘기나?**
   아니다. 인자를 **복사**해 스레드에 넘긴다. 참조로 넘기려면 `ref(values)`/`cref(values)` 또는 람다 캡처. 이때 스레드보다 원본이 오래 살아야 한다.
2. **A1에서 `partials` vector에 각 스레드가 다른 칸을 쓰면 데이터 경쟁인가?**
   아니다. 서로 다른 원소(다른 메모리 위치)는 동시에 써도 된다. 같은 원소를 쓰거나 vector 크기를 바꾸면 경쟁이다.
   단, 이웃 칸이 같은 캐시 라인에 있어 느려지는 거짓 공유(false sharing)는 생길 수 있다.
3. **A2에서 mutex 없이 push_back하면?**
   데이터 경쟁(UB)이다. 재할당 중 다른 스레드가 쓰면 개수가 모자라거나 죽는다. 테스트를 여러 번 도는 이유다.
4. **A3에서 `async(launch::async, [&data]{ ... })`로 참조 캡처하면?**
   data는 함수의 매개변수라 함수가 끝나면 사라진다. 작업이 아직 돌고 있으면 댕글링이다. `[data = move(data)]`처럼 옮겨 담는다.
5. **`async`의 future를 받지 않으면?**
   async가 돌려준 future는 소멸자에서 작업이 끝날 때까지 **기다린다**. `async(launch::async, f);`처럼 버리면 그 줄에서 동기 실행과 같아진다.
6. **B2에서 `if (_tasks.empty()) _ready.wait(lock);`의 문제는?**
   깨어났을 때 다른 스레드가 먼저 꺼내 갔거나 가짜 깨어남이면 빈 큐에서 front를 읽는다. `wait(lock, [this]{ return _closed || !_tasks.empty(); })`.
7. **B4 소멸자에서 close 없이 join하면?**
   워커가 pop에서 영원히 잠들어 join이 끝나지 않는다 (교착). 닫기 → join 순서가 중요하다.
   작업 실행은 **잠금 밖에서** 해야 한다. 잠근 채 실행하면 워커가 하나만 일하는 것과 같다 (TasksRunInParallel 테스트).
8. **notify는 잠금 안에서 하나 밖에서 하나?**
   둘 다 옳다. 잠금을 푼 뒤 notify하면 깨어난 스레드가 곧바로 잠금을 잡을 수 있어 조금 효율적이다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A1: 구간 크기는 `(N + thread_count - 1) / thread_count`. 각 스레드의 시작·끝을 N으로 자른다. 람다에 i를 값으로 캡처한다.
</details>

<details><summary>힌트 2 — 방향</summary>

B4: 생성자는 워커 스레드를 만들며 "pop이 true인 동안 꺼낸 작업 실행" 람다를 넘긴다 (this 캡처). 소멸자는 큐를 닫은 다음 모든 스레드를 join한다.
</details>
