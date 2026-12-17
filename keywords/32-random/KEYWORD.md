# [32] random

- 난이도: ★★☆☆☆
- 예상 소요 시간: 50분
- 관련 표준 기능: `mt19937`, `random_device`, `uniform_int_distribution`, `bernoulli_distribution`, `discrete_distribution`, `shuffle`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/random_usage.hpp`에 있다.

## 키워드 개요
`<random>`은 **엔진**(난수 비트를 만드는 것)과 **분포**(그 비트를 원하는 범위·확률로 바꾸는 것)를 나눈다.
`mt19937 engine(seed); uniform_int_distribution<int> die(1, 6); die(engine);`처럼 쓴다.

## 핵심 개념
- 엔진: `mt19937`(32비트 메르센 트위스터)이 기본 선택이다. 같은 seed면 **모든 구현에서** 같은 수열을 낸다 (표준이 정한 알고리즘).
- 분포: 구현마다 결과가 다를 수 있다 (MSVC와 GCC의 `uniform_int_distribution` 출력은 다르다). 같은 컴파일러·같은 seed에서만 재현된다.
- `random_device`: 하드웨어·OS 엔트로피. 느리므로 seed를 만들 때만 쓴다.
- 분포 객체는 가볍지만 상태를 가질 수 있어(normal_distribution 등) 엔진과 함께 멤버로 두는 편이 낫다.

## 실무에서는
- **드롭·가챠·치명타**: discrete_distribution(가중치), bernoulli_distribution(확률) (A3·B1).
- **재현 가능한 랜덤**: 버그 재현, 리플레이, 서버 간 동기화를 위해 seed를 기록·공유한다. 일일 퀘스트를 날짜 seed로 고르면 모든 서버가 같은 결과를 낸다 (B2).
- **보안과 무관한 곳에만**: mt19937은 출력 624개로 내부 상태를 복원할 수 있다. 세션 토큰·쿠폰 코드에는 OS의 암호학적 난수(BCryptGenRandom)를 쓴다.

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `raw_sequence` | 엔진 출력 | mt19937, seed |
| A | `roll_dice` | 주사위 | uniform_int_distribution (닫힌 구간) |
| A | `count_crits` | 확률 판정 | bernoulli_distribution |
| A | `shuffled` | 섞기 | shuffle + 엔진 |
| B | `LootRoller` | 가중치 드롭 | 멤버 엔진, discrete_distribution |
| B | `daily_quests` | 중복 없는 고르기 | 부분 섞기 또는 선택 표본 |

## 헷갈리는 포인트
1. **`rand() % 6 + 1`의 문제는?**
   rand의 범위(MSVC는 0~32767)가 6의 배수가 아니라 작은 수가 조금 더 자주 나온다 (모듈로 편향). 품질도 낮고 전역 상태라 스레드에 안전하지 않다.
2. **`uniform_int_distribution<int>(1, 6)`은 6을 포함하나?**
   포함한다 (닫힌 구간 [a, b]). `uniform_real_distribution`은 [a, b)다.
3. **B1에서 roll마다 `mt19937 engine(seed)`를 새로 만들면?**
   매번 같은 첫 값이 나온다. 엔진은 상태를 이어 가야 한다 (EngineKeepsAdvancing 테스트).
4. **`mt19937 engine(random_device{}())`로 시드하면 충분한가?**
   32비트 seed 하나로는 mt19937의 상태(19937비트) 중 2^32가지만 쓸 수 있다. 게임 드롭에는 충분하지만, `seed_seq`로 여러 값을 넣는 방법도 있다.
5. **B2를 "랜덤 인덱스를 k번 뽑고 중복이면 다시"로 하면?**
   k가 pool 크기에 가까우면 재시도가 많아진다. 인덱스 배열을 섞어 앞 k개를 쓰거나 (부분 Fisher-Yates), "남은 자리 수 / 남은 후보 수" 확률로 차례로 고르는 선택 표본(selection sampling)을 쓴다.
   원래 순서대로 내라는 조건에는 선택 표본이 자연스럽고, 섞기를 썼다면 고른 인덱스를 정렬한다.
6. **분포 객체를 const 멤버로 둘 수 있나?**
   `operator()`가 const가 아니라 안 된다. 분포는 내부 상태를 바꿀 수 있다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

B1: 생성자 초기화 목록에서 `_engine(seed)`, `_pick(weights.begin(), weights.end())`. 크기 검사는 생성자 본문에서 한다 (그 전에 _pick이 만들어져도 문제없다).
</details>

<details><summary>힌트 2 — 방향</summary>

B2: 0 ~ n-1 인덱스 vector를 만들어 shuffle하고 앞 k개를 정렬해 pool에서 꺼낸다.
</details>
