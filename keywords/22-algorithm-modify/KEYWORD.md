# [22] algorithm-modify

- 난이도: ★★☆☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: `transform`, `copy_if`, `back_inserter`, `remove_if`, `unique`, `rotate`, `stable_partition`, `fill_n`, `search`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/algorithm_modify.hpp`에 있다.

## 키워드 개요
바꾸는 알고리즘은 범위의 원소를 고치거나 다른 범위로 옮긴다. 알고리즘은 반복자만 받으므로 **컨테이너의 크기를 바꾸지 못한다**.
그래서 "지우기"는 남길 것을 앞으로 모으고 새 끝을 돌려줄 뿐이고, 실제로 줄이는 것은 `erase`가 한다 (erase-remove 관용구).

## 핵심 개념
- 출력 반복자: `transform(in.begin(), in.end(), out.begin(), f)`는 out에 공간이 있어야 한다. 없으면 `back_inserter(out)`.
- `remove_if` / `unique`는 새 논리적 끝을 돌려준다. 그 뒤의 원소는 "유효하지만 지정되지 않은 값"이다.
- `unique`는 **연속된** 중복만 없앤다. 전체 중복을 없애려면 먼저 정렬한다.
- `partition`은 순서를 섞고 `stable_partition`은 그룹 안 순서를 지킨다 (추가 메모리를 쓸 수 있다).
- `rotate(first, middle, last)`는 middle이 맨 앞이 되도록 돌린다.

## 실무에서는
- **엔티티 정리**: 매 틱 죽은 몬스터·끊긴 세션을 erase-remove로 지운다 (A3). 지운 것들의 id를 모아 디스폰 패킷을 보낸다 (B1).
- **버프·난이도 배율 일괄 적용**: transform (A1).
- **턴 순서·라운드 로빈 시작점 회전**: rotate (A5).
- **채팅 필터**: 금칙어를 별표로 덮는다 (B2). 실서비스는 Aho-Corasick 같은 다중 패턴 알고리즘을 쓰지만 동작은 같다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `scaled_damage` | 배율 적용 | transform, 출력 공간 |
| A | `online_entities` | 걸러 복사 | copy_if + back_inserter |
| A | `erase_dead` | 지우기 | erase-remove |
| A | `dedupe_ids` | 중복 제거 | sort + unique + erase |
| A | `rotate_turns` | 턴 회전 | rotate, k % size |
| A | `online_first` | 그룹 나누기 | stable_partition |
| B | `despawn_dead` | 지우고 id 알림 | partition + transform + erase |
| B | `censor` | 금칙어 덮기 | search + 비교 람다 + fill_n |

## 헷갈리는 포인트
1. **`remove_if`만 부르면 왜 크기가 그대로인가?**
   알고리즘은 컨테이너를 모른다. 남길 원소를 앞으로 옮기고 새 끝 반복자를 돌려줄 뿐이다. `v.erase(new_end, v.end())`까지 해야 줄어든다.
2. **B1에서 remove_if를 쓰면 죽은 엔티티의 id를 읽을 수 있나?**
   없다. remove_if 뒤 [new_end, end)의 값은 지정되지 않는다 (이동된 껍데기일 수 있다). 그래서 지우기 전에 볼 원소는 partition으로 **보존하며** 나눈다.
3. **A5에서 k가 size보다 크면?**
   `begin() + k`가 범위를 벗어나 UB다. `k % size`를 쓰고, size가 0이면 나누기 전에 돌아간다.
4. **`transform(v.begin(), v.end(), out.begin(), f)`에서 out이 비어 있으면?**
   빈 vector의 begin에 쓰는 것이라 범위 밖 쓰기(UB)다. `reserve`는 크기를 늘리지 않으므로 이것도 안 된다. `resize`하거나 back_inserter를 쓴다.
5. **B2에서 `tolower(c)`를 바로 쓰면?**
   char가 음수(한글 바이트 등)면 UB다. `tolower(static_cast<unsigned char>(c))`로 넘긴다.
6. **B2에서 덮은 뒤 "다음 글자"가 아니라 "다음 위치+1"부터 찾으면?**
   "aaaa"에서 "aa"를 찾을 때 겹치는 매치를 어떻게 다룰지가 달라진다. 이 과제는 덮은 구간 바로 뒤부터 찾아서 겹치지 않게 덮는다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B1: `auto mid = stable_partition(...alive...)`; `[mid, end)`가 죽은 것들. 그 구간을 transform해서 id를 뽑고 `erase(mid, end)`.
</details>

<details><summary>힌트 2 — 방향</summary>

B2: 찾기 시작 위치를 반복자로 들고, search가 끝을 돌려줄 때까지 "찾기 → 그 자리부터 banned 길이만큼 fill_n → 시작 위치를 덮은 구간 뒤로"를 되풀이한다.
</details>
