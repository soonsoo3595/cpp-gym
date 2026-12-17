# [15] priority-queue

- 난이도: ★★★★☆ (C부 포함)
- 예상 소요 시간: A·B 60분, C 90분
- 관련 표준 기능: `priority_queue`, `greater`, 비교 람다, `make_heap`/`push_heap`/`pop_heap`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/priority_queue_usage.hpp`에 있다.

## 키워드 개요
`priority_queue`는 가장 큰(비교 기준으로) 원소를 O(1)에 보고, 넣기·꺼내기를 O(log N)에 하는 컨테이너 어댑터다.
내부는 `vector` 위의 이진 힙이다. 중간 원소를 찾거나 지우는 기능은 없다.

## 핵심 개념
- 기본은 **최대 힙**(`less<T>`). 최소 힙은 `priority_queue<T, vector<T>, greater<T>>`.
- 비교 함수 `cmp(a, b)`가 true면 "a가 b보다 우선순위가 낮다". 그래서 "늦은 것이 크다"고 정의하면 이른 것이 top에 온다.
- 람다 비교: `auto cmp = [](...) {...}; priority_queue<T, vector<T>, decltype(cmp)> q(cmp);` — C++14에서는 람다 객체를 생성자에 넘겨야 한다.
- 힙 배열: 인덱스 i의 자식은 2i+1, 2i+2. 아래에서부터 sift down하면 힙 만들기가 O(N).

## 실무에서는
- **타이머 큐**: 서버의 버프 만료, 재접속 대기, 스킬 쿨다운. 가장 이른 시각을 top에서 확인한다 (B부).
  힙에서 임의 원소를 지울 수 없어서 **취소는 표시만 하고 꺼낼 때 건너뛰는 지연 삭제**를 쓴다.
- **상위 k개**: 랭킹 상위 100명, 데미지 상위 기록 (A1). 전체 정렬 O(N log N) 대신 O(N log k).
- **작업 스케줄링**: 마감·우선순위가 있는 작업 (A2), 길찾기 A*의 열린 목록.
- **k-way merge**: 여러 샤드·파일에서 정렬된 로그를 합칠 때 (A3).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `top_k` | 큰 값 k개 | 크기 k 최소 힙 |
| A | `order_by_deadline` | 두 기준 우선순위 | 비교 람다와 decltype |
| A | `merge_sorted_lists` | k개 목록 병합 | (값, 목록, 위치) 원소 |
| B | `TimerQueue` | 취소 가능한 타이머 | 지연 삭제, 순서 보장 |
| C | `MyPriorityQueue` | 이진 힙 직접 구현 | sift up/down, O(N) heapify |

## 헷갈리는 포인트
1. **`greater<int>`를 쓰면 왜 최소 힙인가?**
   priority_queue는 "비교 기준에서 가장 큰 것"을 top에 둔다. greater 기준에서 가장 큰 것은 실제로 가장 작은 값이다.
   비교 방향이 sort와 반대로 느껴지는 이유다 (`sort`에 greater를 주면 내림차순, priority_queue에 주면 작은 것이 top).
2. **A1에서 최대 힙에 모두 넣고 k번 꺼내면?**
   결과는 맞지만 O(N log N)이고 메모리도 N이다. 크기 k 최소 힙에 넣다가 k를 넘으면 가장 작은 것을 버리면 O(N log k), 메모리 k.
3. **`top()`이 참조를 돌려주는데 `pop()` 뒤에 그 참조를 쓰면?**
   이미 지워진 원소라 댕글링이다. 값이 필요하면 pop 전에 복사한다.
4. **B부에서 같은 시각의 순서를 어떻게 보장하나?**
   힙은 안정적이지 않아서 비교가 같은 원소의 순서는 보장되지 않는다. 추가 순서(sequence)를 두 번째 기준으로 넣는다.
5. **B부 ReuseIdAfterCancel에서 지연 삭제가 틀리기 쉬운 이유는?**
   "살아 있는 id 집합"만 두면, 취소한 id를 다시 등록했을 때 힙에 남은 옛 항목과 새 항목을 구분할 수 없어 옛 타이머가 울린다.
   그래서 `_alive`가 id → sequence를 들고, 꺼낸 항목의 sequence가 같을 때만 살아 있는 것으로 본다.
   실무의 타이머 핸들도 (id, 세대 번호) 쌍으로 같은 문제를 푼다.
6. **C1의 heapify는 왜 O(N)인가?**
   리프(절반)는 내릴 필요가 없고, 높이 h인 노드는 N/2^(h+1)개뿐이라 Σ h·N/2^(h+1) = O(N)이다.
   push를 N번 하면 오름차순 입력에서 매번 루트까지 올라가 O(N log N)이다.
7. **priority_queue의 원소를 바꾸고 싶으면?**
   지원하지 않는다. 우선순위가 바뀌는 원소는 새 값으로 다시 넣고 옛 것은 지연 삭제하거나, 인덱스를 추적하는 힙을 직접 만든다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

C부: sift_up(i)과 sift_down(i) 두 도우미를 먼저 만든다. push는 끝에 넣고 sift_up, pop은 마지막을 0으로 옮기고 sift_down,
heapify는 마지막 부모부터 0까지 sift_down.
</details>

<details><summary>힌트 2 — 방향</summary>

B3: top이 now 이하인 동안 꺼내서, `_alive`에 그 id가 같은 sequence로 있으면 지우고 결과에 넣는다. B2는 `_alive.erase(id) == 1`.
</details>
