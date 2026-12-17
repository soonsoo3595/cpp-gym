# [003] 그래프 — 인접 행렬과 인접 리스트

- 난이도: ★★★★☆
- 예상 소요 시간: 2~3시간

> 과제 조건(인터페이스, 계약, 금지 사항)은 `include/graph.hpp`, `include/graph_algorithms.hpp`에 모두 있다. 이 문서는 배경과 제한을 정리한다.

## 실무에서는
- **월드 이동 그래프**: 존·방·웨이포인트를 정점, 통로·포털을 간선으로 둔다. "몇 번 이동해야 하나"(BFS 거리), "이동 경로"(최단 경로), "고립된 구역"(연결 요소).
- **소셜 그래프**: 친구 관계, "친구의 친구" 추천 (거리 2).
- **표현 고르기**: 정점이 적고 간선이 빽빽하면(타일 맵 인접, 작은 던전) 행렬, 정점이 많고 간선이 드문 경우(대규모 월드, 소셜) 리스트.
- **인터페이스로 알고리즘 분리**: 알고리즘을 `const Graph&`에 대해 한 번만 쓰면 표현을 바꿔도 다시 쓸 필요가 없다.

## 학습 포인트
- 같은 그래프를 인접 행렬과 인접 리스트로 표현하고 연산별 비용(시간·메모리)을 비교하기
- 추상 클래스(순수 가상 함수)로 인터페이스를 정하고, 알고리즘을 한 번만 써서 두 표현 모두에 쓰기 (다형성)
- BFS(최단 거리, 경로 복원), 재귀 없는 DFS(재귀와 같은 방문 순서), 연결 요소
- 상태를 바꾸기 전에 검사하기 (강한 예외 보장), `override`/`final`

## 문제 설명
무방향 단순 그래프(자기 루프 없음, 중복 간선 없음)를 두 가지 방식으로 구현한다.

- `AdjacencyMatrixGraph`: V×V 칸에 간선 여부를 기록한다.
- `AdjacencyListGraph`: 정점마다 이웃 목록을 둔다.

둘 다 추상 클래스 `Graph`를 상속한다. 그다음 `const Graph&`만 받는 알고리즘 네 개(BFS 거리, DFS 순서, 연결 요소 수, 최단 경로)를 구현한다.

## 구현할 인터페이스
`include/graph.hpp` (클래스), `include/graph_algorithms.hpp` (알고리즘). `Graph`, `check_vertex`, 두 클래스의 데이터 멤버·생성자·`vertex_count`·`edge_count`는 주어진다.

| `Graph`의 함수 | 동작 |
|---|---|
| `vertex_count()` / `edge_count()` | 정점 수 / 간선 수 (무방향 간선 하나는 1개로 센다) |
| `add_edge(u, v)` | 간선 `{u, v}` 추가. 새로 추가했으면 `true`, 이미 있으면 `false`. `u == v`면 `invalid_argument` |
| `remove_edge(u, v)` | 지웠으면 `true`, 없으면 `false` (`u == v`면 `false`) |
| `has_edge(u, v)` | 간선이 있는가 (`u == v`면 `false`) |
| `degree(v)` | 이웃 수 |
| `neighbors(v)` | 이웃 목록. 행렬은 **오름차순**, 리스트는 **추가한 순서** (지운 뒤 남은 이웃의 순서는 정하지 않는다) |

| 알고리즘 | 동작 |
|---|---|
| `bfs_distances(graph, start)` | 정점마다 `start`에서의 최단 거리(간선 수). 갈 수 없으면 -1 |
| `dfs_order(graph, start)` | 깊이 우선 탐색의 방문 순서. 이웃은 `neighbors()` 순서대로 시도한다 — **재귀 DFS와 같은 순서**이되 재귀 없이 |
| `count_components(graph)` | 연결 요소 수 (정점이 없으면 0) |
| `shortest_path(graph, from, to)` | 간선 수가 가장 적은 경로 (양 끝 포함). 갈 수 없으면 빈 `vector`, `from == to`면 `{from}` |

- 정점 번호가 범위 밖이면 모든 함수가 `out_of_range`를 던지고, 상태는 바뀌지 않는다. 범위 검사가 `u == v` 검사보다 먼저다.
- 알고리즘은 `Graph`의 공개 함수만 쓴다 (`dynamic_cast`로 실제 타입을 알아내지 않는다).

## 입력 조건
- 데이터 개수: 인접 행렬 0 ≤ V ≤ 2,000 / 인접 리스트 0 ≤ V ≤ 100,000, 0 ≤ E ≤ 1,000,000
- 값의 범위: 정점 번호 `0 ≤ v < V` (`size_t`)
- 예외 상황: 범위 밖 정점 → `out_of_range`, 자기 루프 추가 → `invalid_argument`

## 제한
- 시간 제한: 성능 테스트 하나당 1000 ms (Release). 그래프 만들기 + 알고리즘 실행을 함께 잰다
  - 인접 리스트: V = 10^5, E ≈ 10^6
  - 인접 행렬: V ≈ 2,000, E ≈ 5.5×10^5, `has_edge` 10^6번
- 메모리 제한: 행렬 O(V²) (칸당 1바이트 이하), 리스트 O(V + E)
- 요구 시간 복잡도
  - 행렬: `add_edge`·`remove_edge`·`has_edge`·`degree` O(1), `neighbors` O(V)
  - 리스트: `add_edge`·`remove_edge`·`has_edge` O(degree), `degree` O(1), `neighbors` O(degree)
  - 알고리즘: `neighbors`를 정점마다 한 번씩만 불러 O(V + E) (리스트 기준. 행렬에서는 O(V²))
- 요구 공간 복잡도: 알고리즘의 추가 메모리 O(V + E)

## 금지 사항
- `map`, `set`, `unordered_map`, `unordered_set` 사용 금지 (`vector`, `queue`, `stack`은 된다)
- 모든 탐색(BFS, DFS, 연결 요소)에서 재귀 금지 — 성능 테스트에 정점 10^5개짜리 경로 그래프가 있다
- 알고리즘에서 모든 정점 쌍에 `has_edge`를 묻는 방식 금지 (리스트에서 O(V²)이 된다)

## 예시
```cpp
AdjacencyListGraph graph(6);
graph.add_edge(0, 1);   // true
graph.add_edge(1, 0);   // false (이미 있다)
graph.add_edge(1, 2);
graph.add_edge(0, 3);
graph.add_edge(3, 2);
graph.add_edge(4, 5);
graph.add_edge(2, 2);   // invalid_argument

bfs_distances(graph, 0);       // {0, 1, 2, 1, -1, -1}
dfs_order(graph, 0);           // {0, 1, 2, 3}   (0의 이웃 1, 3 → 1의 이웃 0, 2 → 2의 이웃 1, 3)
count_components(graph);       // 2
shortest_path(graph, 1, 3);    // {1, 0, 3} 또는 {1, 2, 3}
shortest_path(graph, 0, 4);    // {}
```

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

- 행렬은 `V * V` 크기의 1차원 `vector`(행 우선, 19번 키워드의 `element_at`)나 `vector<vector<char>>`로 둔다. 무방향이므로 `[u][v]`와 `[v][u]`를 함께 바꾼다.
- 리스트는 `vector<vector<size_t>>`. 간선 하나가 양쪽 목록에 한 번씩 들어간다.
- BFS는 큐, DFS는 스택. "한 번 방문한 정점은 다시 넣지 않는다"를 배열로 기록한다.
</details>

<details><summary>힌트 2 — 방향</summary>

- 리스트의 `remove_edge`: 목록에서 찾은 칸을 마지막 칸과 바꾸고 `pop_back`하면 O(degree)다 (그래서 지운 뒤 순서는 정하지 않았다).
- 재귀와 같은 순서의 DFS: 스택에 "정점 + 그 정점의 이웃 목록 + 다음에 볼 위치"를 쌓는다. 맨 위에서 아직 방문하지 않은 다음 이웃을 찾으면
  방문하고 그 정점을 쌓고, 이웃을 다 봤으면 꺼낸다. (이웃을 한꺼번에 거꾸로 넣는 방식도 순서는 같지만, 넣을 때 방문 표시를 하면 순서가 달라진다.)
- 최단 경로: BFS에서 정점을 처음 발견할 때 "어디서 왔는지(부모)"를 기록하고, `to`에서 부모를 따라 `from`까지 간 뒤 뒤집는다.
- 연결 요소: 아직 방문하지 않은 정점마다 탐색을 한 번 시작하고 그 횟수를 센다.
</details>

<details><summary>힌트 3 — 의사코드</summary>

```
bfs_distances(start):
    dist = 모두 -1, dist[start] = 0, 큐 = [start]
    큐가 빌 때까지: u = 꺼내기
        u 의 이웃 v 마다: dist[v] == -1 이면 dist[v] = dist[u] + 1, v 넣기

dfs_order(start):
    visited[start] = true, order = [start], 스택 = [(start, neighbors(start), 0)]
    스택이 빌 때까지: (u, list, next) = 맨 위
        next < list 길이 이면: v = list[next], next += 1
            v 를 방문하지 않았으면 visited[v] = true, order 에 v 추가, (v, neighbors(v), 0) 쌓기
        아니면 꺼내기

shortest_path(from, to):
    BFS 를 하며 parent[v] = u 기록 (from 의 parent 는 없음)
    to 를 발견하지 못했으면 []
    to 에서 parent 를 따라 from 까지 모은 뒤 뒤집는다
```
</details>

## 헷갈리는 포인트 (풀이 후에 펼쳐 보기)
<details><summary>펼치기</summary>

1. **행렬에서 `vector<bool>`을 쓰지 않고 `vector<char>`를 쓴 이유는?**
   `vector<bool>`은 비트로 압축되어 메모리는 1/8이지만, 원소 참조가 프록시 객체라 접근이 느리고 일반 컨테이너처럼 동작하지 않는다. 이 크기(V ≤ 2000, 4MB)에서는 char가 단순하고 빠르다.
2. **add_edge에서 범위 검사를 `u == v` 검사보다 먼저 하는 이유는?**
   `add_edge(5, 5)`가 정점 5가 없는 그래프에서 invalid_argument인지 out_of_range인지 정해야 한다. 계약은 out_of_range가 먼저다. 두 정점 모두 검사한 뒤에 상태를 바꾼다.
3. **리스트의 remove_edge는 어떻게 O(degree)로 지우나?**
   목록에서 찾은 뒤 마지막 원소와 바꾸고 pop_back한다 (12번 키워드의 swap_remove). 그래서 "지운 뒤 남은 이웃의 순서는 정하지 않는다".
   erase로 지워도 O(degree)라 조건은 지키지만, 순서를 유지할 필요가 없으니 더 싼 쪽을 고른다.
4. **재귀 없는 DFS를 스택으로 쓰면 왜 순서가 달라지기 쉬운가?**
   이웃을 모두 스택에 넣으면 **마지막 이웃부터** 꺼내진다. 재귀와 같은 순서가 되려면 이웃을 거꾸로 넣거나, "정점 + 다음에 볼 이웃 위치"를 스택에 두고 하나씩 진행한다.
   또 "넣을 때"가 아니라 "꺼내서 방문할 때" 방문 표시를 해야 재귀와 같다.
5. **neighbors를 정점마다 한 번만 부르라는 조건은 왜 있나?**
   neighbors는 vector를 **새로 만들어** 돌려준다. 같은 정점에 여러 번 부르면 그만큼 복사 비용이 든다. 4번의 "다음에 볼 이웃 위치" 방식은 이웃 목록을 스택 항목에 들고 있어야 한다.
6. **BFS 최단 경로 복원은?**
   BFS 중에 각 정점의 "어디서 왔나"(parent)를 기록하고, to에서 from까지 거꾸로 따라간 뒤 뒤집는다. to에 도달하면 일찍 멈춰도 된다.
7. **Graph의 복사 생성자를 protected로 둔 이유는?**
   `Graph g = list_graph;` 같은 코드는 파생 부분이 잘려 나간다 (슬라이싱). Graph는 추상 클래스라 어차피 만들 수 없지만, 파생 클래스의 복사는 그대로 쓸 수 있게 protected로 둔다.
</details>
