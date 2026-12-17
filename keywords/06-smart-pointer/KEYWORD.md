# [06] smart-pointer

- 난이도: ★★★☆☆
- 예상 소요 시간: 60분
- 관련 표준 기능: `unique_ptr`, `make_unique`, `shared_ptr`, `make_shared`, `weak_ptr`, `enable_shared_from_this` (`<memory>`)

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/smart_pointer_usage.hpp`에 있다.

## 키워드 개요
- `unique_ptr`: 혼자 소유한다. 복사할 수 없고 이동만 된다. 크기와 비용이 생 포인터와 거의 같다.
- `shared_ptr`: 여럿이 함께 소유한다. 참조 횟수(제어 블록)로 마지막 소유자가 사라질 때 해제한다.
- `weak_ptr`: shared_ptr이 관리하는 객체를 **소유하지 않고** 가리킨다. `lock()`으로 잠깐 shared_ptr을 얻어 쓴다.

## 핵심 개념
- 소유권 이동: `unique_ptr<T> b = move(a);` 뒤에 `a`는 nullptr.
- 사용자 정의 deleter: `unique_ptr<T, D>`는 소멸할 때 `delete` 대신 `D`를 부른다. C API 자원(파일, 소켓, 핸들)에 쓴다.
- `make_shared`는 객체와 제어 블록을 한 번에 할당한다.
- 순환 참조: A가 B를, B가 A를 shared_ptr로 가지면 참조 횟수가 0이 되지 않아 둘 다 새어 나간다. 한쪽을 weak_ptr로 끊는다.
- `enable_shared_from_this<T>`: 멤버 함수 안에서 자신을 가리키는 shared_ptr(`shared_from_this()`)이나 weak_ptr(`weak_from_this()`는 C++17)을 얻는다.

## 실무에서는
- **unique_ptr + deleter**: OS·C 라이브러리 핸들(소켓, 파일, DB 연결)을 RAII로 감싼다 (A3). 예외가 나도 닫힌다.
- **소유권이 분명한 컨테이너**: 인벤토리, 오브젝트 목록은 `vector<unique_ptr<T>>`. 옮길 때 move (A2).
- **리소스 캐시**: 텍스처·사운드·맵 데이터를 이름으로 공유하되, 아무도 안 쓰면 해제되게 캐시는 weak_ptr만 들고 있다 (B1·B2).
- **역참조(back reference)**: 파티 ↔ 멤버, 세션 ↔ 유저, 부모 ↔ 자식 노드. 소유하는 쪽은 shared_ptr, 거꾸로 가리키는 쪽은 weak_ptr (B3·B4).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `make_item` | 객체 만들기 | make_unique |
| A | `transfer_item` | 인벤토리 간 이동 | unique_ptr 소유권 이동 |
| A | `open_connection` | C API 연결 자동 해제 | 사용자 정의 deleter |
| B | `TextureCache::get`, `purge` | 이름별 공유 캐시 | weak_ptr::lock, expired |
| B | `Party::add`, `Member::party_name` | 순환 없는 역참조 | weak_ptr, enable_shared_from_this |

## 헷갈리는 포인트
1. **`make_unique<T>(...)`와 `unique_ptr<T>(new T(...))`의 차이는?**
   결과는 같지만 make_unique는 `new`를 코드에 드러내지 않고, 함수 인자 여러 개를 평가하다 예외가 났을 때 누수가 생길 틈이 없다 (C++14 기준).
2. **A2에서 `to.push_back(from[index])`는 왜 안 되나?**
   unique_ptr은 복사할 수 없어서 컴파일되지 않는다. `move(from[index])`로 옮긴 뒤 비어 있는 원소를 `erase`한다.
   범위 검사는 **옮기기 전에** 해야 실패해도 둘 다 그대로다.
3. **deleter를 함수 포인터로 쓰면 무엇이 다른가?**
   `unique_ptr<T, void(*)(T*)>`는 포인터 하나 크기만큼 더 커지고, 생성할 때 deleter를 꼭 넘겨야 한다.
   빈 함수 객체(상태 없는 struct)를 deleter로 쓰면 크기가 늘지 않는다. 또 unique_ptr은 nullptr이면 deleter를 부르지 않는다.
4. **B1에서 캐시가 shared_ptr을 들고 있으면?**
   동작은 하지만 아무도 안 쓰는 텍스처가 영원히 남는다 (메모리 누수처럼 보이는 캐시). weak_ptr이면 쓰는 곳이 없을 때 해제된다.
5. **`weak.expired()`를 확인하고 `weak.lock()`을 따로 부르면?**
   멀티스레드에서는 두 호출 사이에 해제될 수 있다. `if (auto p = weak.lock())`처럼 **lock 결과로 판단**하는 것이 맞는 패턴이다.
6. **`Party::add` 안에서 `shared_ptr<Party>(this)`를 만들면?**
   제어 블록이 하나 더 생겨서 같은 객체를 두 번 delete한다. 이미 shared_ptr이 관리하는 객체는 `shared_from_this()`로 얻는다.
   생성자 안에서는 아직 shared_ptr이 없어서 shared_from_this()가 실패한다 (`bad_weak_ptr`).
7. **`use_count()`를 로직에 써도 되나?**
   디버깅·테스트용이다. 멀티스레드에서는 읽는 순간 값이 바뀔 수 있다.
8. **unique_ptr과 shared_ptr 중 기본은?**
   unique_ptr이다. 공유가 실제로 필요할 때만 shared_ptr로 바꾼다 (unique_ptr은 shared_ptr로 이동 변환된다).

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B1: 항목이 있으면 `lock()`해 본다. 결과가 비어 있지 않으면 그걸 돌려주고, 비어 있으면 새로 만든다.
</details>

<details><summary>힌트 2 — 방향</summary>

B2는 반복자로 돌며 `expired()`인 항목을 `erase(it)`의 반환값으로 이어 간다. B3에서 `member->_party`에 `shared_from_this()`를 대입한다.
</details>
