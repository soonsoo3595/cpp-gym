# [40] iterator

- 난이도: ★★★★☆
- 예상 소요 시간: 80분
- 관련 표준 기능: 반복자 범주, `iterator_traits`, 태그 디스패치, `advance`/`distance`, `istream_iterator`, `ostream_iterator`, `front_inserter`, 사용자 반복자

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/iterator_usage.hpp`에 있다.

## 키워드 개요
반복자는 컨테이너와 알고리즘을 잇는 약속이다. 알고리즘은 반복자의 **범주**(무엇을 할 수 있는가)만 요구하고, 컨테이너가 어떻게 생겼는지는 모른다.
그래서 직접 만든 반복자도 약속만 지키면 `find_if`, `count_if`, 범위 기반 for에 그대로 쓸 수 있다.

## 핵심 개념
- 범주: input(한 번 읽기) ⊂ forward(여러 번) ⊂ bidirectional(`--`) ⊂ random_access(`+n`, `<`). output은 쓰기만.
- `iterator_traits<It>::iterator_category`는 범주 **태그 타입**이다. 태그는 서로 상속 관계라 `f(it, bidirectional_iterator_tag)`는 random_access 태그도 받는다.
- `advance(it, n)`, `distance(a, b)`는 범주에 맞게 O(1) 또는 O(n)으로 동작한다.
- 사용자 반복자는 다섯 가지 타입 별칭(iterator_category, value_type, difference_type, pointer, reference)과 연산자를 제공한다. C++14에서는 `std::iterator` 상속 대신 직접 적는다 (C++17에서 폐기).

## 실무에서는
- **필터 보기**: 죽은 유닛, 비활성 세션, 빈 슬롯을 건너뛰며 순회하는 보기. 지우지 않고 표시만 하는 구조(풀, 슬롯맵)와 짝을 이룬다 (B부). C++20의 `views::filter`가 같은 것이다.
- **스트림 파싱**: 공백으로 구분된 숫자 목록을 바로 읽기 (A3), 로그·CSV 출력 (A4).
- **범주에 맞는 최적화**: 라이브러리는 태그 디스패치로 random_access면 빠른 길을 고른다 (A2).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `middle_value` | 가운데 원소 | distance/advance, 입력 반복자의 한계 |
| A | `iterator_kind` | 범주 이름 | 태그 디스패치, 태그 상속 |
| A | `read_ints` | 스트림 읽기 | istream_iterator |
| A | `join_ints` | 구분자 출력 | ostream_iterator |
| A | `reversed_list` | 거꾸로 담기 | front_inserter |
| B | `AliveView` | 살아 있는 유닛 보기 | 사용자 정방향 반복자 |

## 헷갈리는 포인트
1. **A1에서 `distance(first, last)` 후 `advance(first, n / 2)`를 하면 입력 반복자에서 문제가 되나?**
   된다. 입력 반복자는 한 번 지나가면 되돌아갈 수 없다. distance가 스트림을 끝까지 읽어 버려 first가 무효가 된다.
   입력 반복자는 값을 모두 읽어 vector에 담은 뒤 가운데를 고르는 등 **다른 길**이 필요하다. 이것을 태그 디스패치로 나눈다.
2. **A2에서 오버로드 순서를 어떻게 정하나?**
   태그는 상속 관계(random_access → bidirectional → forward → input)라, 다섯 태그 각각에 정확히 맞는 오버로드를 두면 가장 특수한 것이 골라진다.
   `output_iterator_tag`는 다른 태그와 상속 관계가 없다.
3. **A4에서 `ostream_iterator<int>(out, ",")`로 copy하면?**
   원소마다 **뒤에** 구분자를 붙여 "1,2,3,"이 된다. 마지막 원소 앞까지만 ostream_iterator로 쓰고 마지막은 따로 쓴다.
4. **B1에서 생성자가 건너뛰기를 하지 않으면?**
   begin()이 죽은 첫 유닛을 가리킨다. "항상 살아 있는 유닛이나 end를 가리킨다"는 불변식을 생성자와 `++`가 함께 지킨다.
5. **B2의 후위 `++`는 무엇을 돌려주나?**
   옮기기 **전** 반복자의 복사본이다. `Iterator old = *this; ++*this; return old;`. 그래서 전위보다 비싸고, 범위 for는 전위만 쓴다.
6. **B3에서 `_current`만 비교해도 되나?**
   같은 보기에서 나온 반복자끼리는 그렇다. 다른 vector의 반복자를 비교하는 것은 표준 반복자와 마찬가지로 정의되지 않는다.
7. **AliveView를 도는 중에 units에 push_back하면?**
   vector가 재할당되어 반복자가 모두 무효가 된다. 표준 컨테이너의 무효화 규칙이 보기에도 그대로 적용된다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A2: `iterator_kind(it)`는 `kind_name(typename iterator_traits<It>::iterator_category{})`를 부르고, kind_name을 태그 다섯 개로 오버로드한다.
</details>

<details><summary>힌트 2 — 방향</summary>

B1·B2: "현재 위치가 end가 아니고 hp <= 0인 동안 앞으로"를 도우미로 두고, 생성자와 `++`(한 칸 간 뒤)에서 부른다.
</details>
