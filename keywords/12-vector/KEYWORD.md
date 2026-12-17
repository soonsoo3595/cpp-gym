# [12] vector

- 난이도: ★★★★☆ (C부 포함)
- 예상 소요 시간: A·B 40분, C 2시간
- 관련 표준 기능: `vector`, `reserve`, `erase`/`remove_if`, `upper_bound`, `move_if_noexcept`, placement new

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/vector_usage.hpp`에 있다.

## 키워드 개요
`vector`는 연속 메모리에 원소를 두는 동적 배열이다. 캐시 친화적이고 끝 추가가 분할 상환 O(1)이라 **기본 컨테이너**다.
용량이 차면 더 큰 메모리를 잡아 원소를 옮기므로, 그때 **반복자·포인터·참조가 모두 무효화**된다.

## 핵심 개념
- `size`와 `capacity`: 원소 수와 다시 할당하지 않고 담을 수 있는 수. `reserve`는 capacity만 늘린다.
- 증가 비율: MSVC는 1.5배, libstdc++는 2배. 분할 상환 O(1)을 위해 일정 비율로 키운다.
- `erase(remove_if(...), end())`: remove_if는 남길 원소를 앞으로 모으고 새 끝을 돌려줄 뿐, 크기를 줄이지 않는다.
- 중간 삽입·삭제는 O(N)이다. 순서가 상관없으면 swap-and-pop으로 O(1).

## 실무에서는
- **크기를 아는 목록은 reserve**: 패킷 직렬화 버퍼, 한 틱에 처리할 이벤트 목록, 결과 수가 정해진 쿼리 (A1).
- **매 틱 죽은 오브젝트 정리**: erase-remove_if (A2).
- **엔티티 목록에서 O(1) 삭제**: 게임 루프의 오브젝트 배열은 순서보다 속도가 중요해서 swap-and-pop을 쓴다 (A4).
- **순회 중 추가**: 몬스터가 분열하거나 투사체가 투사체를 만드는 경우. 반복자 무효화 버그의 단골이다 (B1).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `make_ids` | 재할당 없이 채우기 | reserve |
| A | `remove_dead` | 조건 삭제 | erase-remove_if |
| A | `insert_sorted` | 정렬 유지 삽입 | upper_bound + insert |
| A | `swap_remove` | O(1) 삭제 | swap-and-pop |
| B | `split_strong` | 순회 중 push_back | 반복자 무효화 |
| C | `MyVector<T>` | 동적 배열 직접 구현 | placement new, 2배 증가, move_if_noexcept, 자기 원소 push |

## 헷갈리는 포인트
1. **`reserve(n)`과 `resize(n)`의 차이는?**
   reserve는 용량만 늘리고 size는 그대로(원소를 만들지 않음). resize는 원소를 n개로 만든다.
   `v.reserve(n); v[0] = 1;`은 범위 밖 접근이다.
2. **`remove_if`만 부르면 원소가 지워지나?**
   아니다. 크기는 그대로고 뒤쪽에 "지정되지 않은 값"이 남는다. 반드시 그 반환값부터 끝까지 `erase`한다.
3. **B1에서 `for (Monster& m : monsters) monsters.push_back(...)`은 왜 위험한가?**
   push_back이 재할당하면 `m`과 범위 for의 내부 반복자가 해제된 메모리를 가리킨다. MSVC Debug는 "vector iterators incompatible"로 죽고,
   Release에서는 조용히 이상한 값을 읽는다. **처음 크기를 저장해 두고 인덱스로 돈다.** 미리 reserve해도 되지만 인덱스가 근본 해결이다.
4. **`v.push_back(v[0])`이 왜 C부의 함정인가?**
   `value`는 v의 원소를 가리키는 참조다. 새 메모리를 잡고 **기존 원소를 옮기고 옛 메모리를 해제한 뒤** value를 읽으면 댕글링이다.
   표준 구현은 새 메모리에 **새 원소를 먼저 만들고** 기존 원소를 옮긴다. (또는 value를 먼저 복사해 둔다)
5. **C부에서 `new T[n]`을 쓰면 안 되는 이유는?**
   `new T[n]`은 n개를 기본 생성한다. 용량만큼 원소를 미리 만들면 기본 생성자가 없는 T는 쓸 수 없고, size와 capacity의 구분이 깨진다.
   `operator new(sizeof(T) * n)`으로 메모리만 받고, 원소는 `new (ptr) T(...)`로 하나씩 만들고, `ptr->~T()`로 소멸시킨다.
6. **재할당 때 이동과 복사는 어떻게 고르나?**
   `move_if_noexcept(x)`: 이동 생성자가 noexcept이거나 복사할 수 없으면 이동, 아니면 복사. 이동하다 예외가 나면 원본이 이미 망가져서
   강한 보장을 지킬 수 없기 때문이다. 08 키워드에서 noexcept를 붙인 이유가 여기서 쓰인다.
7. **`vector<bool>`은 왜 특이한가?**
   비트 단위로 묶어 저장하는 특수화라서 `operator[]`가 `bool&`이 아니라 프록시 객체를 돌려준다. `auto& b = v[0];`이 컴파일되지 않는다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

C부는 "새 메모리 받기 → 원소 옮기기(placement new + move_if_noexcept) → 옛 원소 소멸 → 옛 메모리 반환" 도우미 하나를 만들면
reserve와 push_back이 모두 그것을 쓴다.
</details>

<details><summary>힌트 2 — 방향</summary>

push_back: 가득 찼으면 새 메모리의 `_size` 자리에 value로 새 원소를 먼저 만들고, 그다음 기존 원소를 옮긴다. 중간에 예외가 나면 새 메모리를 정리하고 다시 던진다.
</details>
