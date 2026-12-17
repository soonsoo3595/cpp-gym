# [14] unordered-map

- 난이도: ★★★★☆ (C부 포함)
- 예상 소요 시간: A·B 60분, C 2시간
- 관련 표준 기능: `unordered_map`, `operator[]`, `find`, `insert`/`emplace`, 사용자 정의 해시, `reserve`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/unordered_map_usage.hpp`에 있다.

## 키워드 개요
`unordered_map`은 해시 테이블이다. 키의 해시로 버킷을 골라 평균 O(1)에 찾고 넣고 지운다. 순서는 없다.
원소가 늘어 load factor(원소 수 / 버킷 수)가 `max_load_factor`(기본 1.0)를 넘으면 버킷을 늘리고 모두 다시 나눈다(rehash).

## 핵심 개념
- `m[key]`: 없으면 **기본값으로 넣고** 참조를 돌려준다. const 맵에는 쓸 수 없다.
- `m.find(key)`: 넣지 않고 찾는다. 없으면 `end()`.
- `insert`/`emplace`: `pair<iterator, bool>`을 돌려준다. bool이 false면 이미 있던 원소의 반복자다.
- 사용자 정의 키: 해시 함수 객체와 `operator==`가 필요하다. `unordered_map<K, V, MyHash>`처럼 넘기거나 `hash<K>`를 특수화한다.
- rehash는 **반복자를 무효화**하지만 원소의 참조·포인터는 유지된다 (노드 기반).

## 실무에서는
- **세션·플레이어 테이블**: id → 객체. 이름처럼 두 번째 키가 있으면 보조 인덱스 맵을 함께 두고 항상 같이 바꾼다 (B1·B2).
- **공간 해시**: 오픈 월드에서 근처 유저 찾기(AOI). 좌표를 칸으로 나눠 칸 → 유저 목록 (B3).
- **중복 검사·카운팅**: 닉네임 중복, 패킷 재전송 감지, 통계 집계 (A부).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `count_words` | 개수 세기 | operator[]의 기본값 삽입 |
| A | `value_or` | 넣지 않고 찾기 | find, const 맵 |
| A | `try_register` | 한 번에 확인+삽입 | insert의 반환값 |
| B | `PlayerRegistry` | 두 인덱스 동기화 | 보조 인덱스 |
| B | `GridCellHash`, `count_by_cell` | 공간 해시 | 사용자 정의 해시 |
| C | `MyHashMap` | 체이닝 해시 맵 직접 구현 | 버킷, load factor, rehash |

## 헷갈리는 포인트
1. **`if (m[key] == 0)`로 존재를 확인하면?**
   없는 키를 0으로 **넣어 버린다**. 맵이 조용히 커지고, "있는데 0"과 "없음"을 구분할 수 없다. 존재 확인은 `find`나 `count`.
2. **A3에서 `if (m.count(name) == 0) m[name] = id;`의 문제는?**
   해시를 두 번 계산하고 버킷을 두 번 찾는다. `insert({name, id}).second` 한 번이면 된다.
   멀티스레드에서 락 없이 이렇게 나누면 둘 사이에 다른 스레드가 끼어드는 경쟁 조건(check-then-act)도 생긴다.
3. **B2 rename에서 순서는?**
   새 이름이 다른 사람 것인지 **먼저 검사**하고, 그다음 옛 이름을 지우고 새 이름을 넣고 PlayerInfo의 이름을 바꾼다.
   중간에 실패할 수 있는 단계를 앞에 두어야 "일부만 바뀐 상태"가 남지 않는다.
4. **해시를 `x ^ y`로 하면?**
   (1, 2)와 (2, 1), (x, x)가 모두 같은 값(또는 0)이 되어 충돌이 몰린다. 한쪽을 곱하거나 시프트해서 섞는다
   (예: `hash<int>()(x) * 31 + hash<int>()(y)`, 또는 boost의 `hash_combine` 방식).
5. **B3에서 `-1 / 10`은?**
   C++의 정수 나눗셈은 0 쪽으로 버려서 0이다. 격자 좌표는 내림이어야 하므로 -1 → -1 칸이 되게 따로 처리한다.
6. **find로 얻은 포인터·참조를 들고 있다가 원소를 더 넣으면?**
   unordered_map은 rehash해도 노드가 움직이지 않아 **참조·포인터는 유효**하고, **반복자는 무효화**된다.
   C부의 MyHashMap은 `vector<vector<pair>>`라서 rehash하면 포인터까지 무효화된다. 표준이 노드 기반인 이유다.
7. **C3 reserve와 C1 rehash가 같은 코드를 쓰나?**
   그렇다. "버킷 수를 n으로 바꾸고 모든 원소를 다시 나누는" 도우미 하나를 두고 둘 다 그것을 부른다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

C부: 키의 버킷 인덱스를 계산하는 도우미, 버킷 안에서 키를 찾는 도우미, rehash 도우미 세 개를 먼저 만든다.
</details>

<details><summary>힌트 2 — 방향</summary>

insert_or_assign: 찾으면 값 대입 후 false. 없으면 넣고 size를 늘린 뒤, size > bucket_count면 rehash(2배). erase는 찾은 원소를 버킷의 마지막과 바꿔 pop_back.
</details>
