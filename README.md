# cpp-gym

C++ 심화 학습을 위한 개인 훈련 레포입니다.

- 코딩 테스트처럼 **조건이 명확한 문제**를 받고, **핵심 구현은 학습자가 직접** 작성합니다.
- 제출하면 **자동 채점**(빌드 → 정답 테스트 → Sanitizer → 성능 테스트)을 먼저 거칩니다.
- 채점을 통과하면 **AI(Codex)가 코드 리뷰**를 하고, 학습자가 직접 고쳐서 **재제출**합니다.
- 모든 문제, 리뷰, 재제출 이력이 레포에 남아 **학습 기록이자 포트폴리오**가 됩니다.

**목표**: C++11/14 문법과 관용구 익히기 (C++17 이상 기능은 쓰지 않음) · 메모리/소유권/RAII/동시성/성능을 의식하는 코드 작성 ·
C++ 게임 서버(IOCP) 개발로 이어지는 기초 체력 쌓기

> AI는 학습자가 구현해야 할 핵심 코드를 작성하지 않습니다. AI 행동 규칙은 [AGENTS.md](AGENTS.md),
> 문제 작성 기술 규약은 [problems/AGENTS.md](problems/AGENTS.md)에 있습니다.

## 학습 워크플로우

```
① 주제 선택     학습자가 직접 고르거나 AI에게 추천 요청
      ↓
② 문제 생성     AI가 PROBLEM.md 작성 (조건, 데이터 크기, 시간·메모리 제한, 학습 포인트)
      ↓
③ 베이스 코드   AI가 빌드 설정, 인터페이스(헤더), 테스트, 벤치마크 작성
                → 구현부는 비워 둠 (TODO + 임시 반환값)
      ↓
④ 구현          학습자가 src/ 의 TODO 부분을 직접 작성
      ↓
⑤ 제출          scripts/submit 실행 → 자동 채점
                (빌드 → 정답 테스트 → Sanitizer → 성능 테스트)
      ↓  (전부 통과 시에만)
⑥ AI 리뷰       고정된 체크리스트로 리뷰 → REVIEW.md에 기록
      ↓
⑦ 재제출        학습자가 직접 수정 → ⑤부터 반복
      ↓
⑧ 완료          KEYWORD.md·PROBLEM.md의 "헷갈리는 포인트"를 읽고 상태를 '완료'로 변경
```

## 두 가지 트랙

| 트랙 | 폴더 | 내용 |
|---|---|---|
| 문제 | `problems/<3자리 번호>-<주제>` | 조건·제한이 있는 과제를 풀이 (예: `001-dynamic-array`) |
| 키워드 | `keywords/<2자리 번호>-<키워드>` | C++ 키워드·표준 기능 하나를 A 동작 익히기 + B 실무 응용 (+ C 직접 구현, 요청할 때만) (예: `01-function-bind`) |

두 트랙 모두 같은 워크플로우(AI가 문서·베이스 코드·테스트 작성 → 직접 구현 → `submit` 자동 채점 → AI 리뷰)를 따릅니다.
과제 조건은 모두 **헤더 주석**에 있어서, 헤더와 테스트만 보고 풉니다. 학습자는 키워드·주제의 **핵심 함수만** 작성하고,
접근자·입력 검사 같은 보조 코드는 헤더에 미리 구현되어 있습니다.
키워드 과제는 **A 동작 익히기**(기능 하나씩 작은 함수)와 **B 응용**(실무 사례를 줄인 부품, 게임 서버 소재 우선)으로 나뉘고,
**C 직접 구현**(표준 기능의 축소판 만들기)은 요청할 때만 만듭니다.
KEYWORD.md(개념, 실무 사례, **헷갈리는 포인트와 답**)는 과제를 다 푼 뒤에 읽습니다.

## 코드 작성 기준

- **C++11/14**만 씁니다. 빌드가 `/std:c++14`라서 C++17 이상 기능(`std::optional`, 구조적 바인딩 등)은 컴파일되지 않습니다.
- 모든 소스 파일에 공용 헤더 [`support/include/cppgym/common.hpp`](support/include/cppgym/common.hpp)가
  자동으로 포함됩니다. 자주 쓰는 표준 헤더 전체와 `using namespace std;`가 들어 있어서,
  표준 헤더를 include 하지 않고 `vector<int>`처럼 `std::` 없이 쓰면 됩니다.
- 사용자 정의 namespace는 만들지 않습니다.

## 빠른 시작

### 필요 도구

Windows 전용입니다. Visual Studio 설치 관리자에서 아래 항목을 설치하세요.

| 용도 | 구성 요소 |
|---|---|
| 컴파일러 | Visual Studio 2019(16.11) 이상, **C++를 사용한 데스크톱 개발** 워크로드 |
| 빌드 | 같은 워크로드의 **Windows용 C++ CMake 도구** (CMake 3.20+, Ninja 포함) |
| Sanitizer | **C++ AddressSanitizer** |
| 정적 분석 (선택) | **Windows용 C++ Clang 도구** (clang-tidy) |

GoogleTest는 처음 빌드할 때 CMake가 자동으로 내려받습니다 (인터넷 연결 필요).

### 제출 (자동 채점)

```powershell
# PowerShell 또는 cmd — Visual Studio 개발 환경을 자동으로 불러온다
scripts\submit.cmd 000-example
```

- `submit.cmd`는 PowerShell 실행 정책과 관계없이 `submit.ps1`을 실행합니다.
  실행 정책을 `RemoteSigned`로 바꿨다면 `.\scripts\submit.ps1 000-example`도 됩니다.
- 문제 번호만 써도 됩니다: `scripts\submit.cmd 1`
- 키워드는 `k` + 번호 또는 폴더 이름으로: `scripts\submit.cmd k1`, `scripts\submit.cmd 01-atomic`
- 제출 이력에 남기지 않고 확인만: `-NoRecord`
- 정적 분석 생략: `-NoTidy`

### 새 문제 만들기

```powershell
scripts\new-problem.cmd 001 dynamic-array
```

`problems/001-dynamic-array/`에 PROBLEM.md, REVIEW.md(템플릿), CMakeLists.txt, 빈 테스트 파일이 생기고
빌드에 자동으로 포함됩니다. 이후 AI에게 문제 생성을 요청하세요.

### 새 키워드 만들기

```powershell
scripts\new-keyword.cmd 01 atomic
```

`keywords/01-atomic/`에 KEYWORD.md, REVIEW.md, CMakeLists.txt, 빈 테스트 파일이 생깁니다.
이후 AI에게 "01-atomic 키워드 만들어줘"처럼 요청하세요.

### 직접 빌드하기 (IDE / 디버깅)

Visual Studio에서는 **폴더 열기**로 레포를 열면 `CMakePresets.json`의 프리셋
(`windows-debug` / `windows-release` / `windows-asan`)이 나타납니다.
명령줄로 직접 빌드할 때는 **Developer PowerShell for VS**에서 실행하세요.

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --test-dir build/windows-debug -L correctness --output-on-failure
```

## 자동 채점 단계

| 단계 | 내용 | 빌드 구성 |
|---|---|---|
| 1. 빌드 | 경고=에러 (`/W4 /WX`) | Debug |
| 2. 정답 테스트 | `correctness_test` 실행 + 테스트별 메모리 누수 검사 | Debug |
| 3. Sanitizer | 정답 테스트를 ASan(`/fsanitize=address`) 빌드로 재실행 | ASan |
| 4. 성능 테스트 | `performance_test` 실행, 제한 시간 초과 시 실패 | Release |
| 5. 정적 분석 (선택) | clang-tidy, 실패로 처리하지 않고 경고만 출력 | - |

- 하나라도 실패하면 즉시 중단하고 실패 단계와 원인(실패한 테스트, 누수 테스트, Sanitizer 오류 위치, 측정 시간)을 출력합니다.
- 결과는 `problems/<id>/REVIEW.md`의 **제출 이력** 표에 한 줄씩 자동으로 추가됩니다.
- 전부 통과하면 `✅ 자동 채점 통과 — AI 리뷰를 요청하세요`가 출력됩니다.
- 테스트 하나가 60초를 넘으면(무한 루프, 교착 상태, 너무 느린 풀이) 그 테스트 이름과 함께 중단합니다.

**MSVC 관련 참고**

- MSVC는 **UBSan을 지원하지 않아** 3단계는 ASan만 실행합니다. 부호 있는 정수 오버플로 같은 UB는 오답으로만 드러납니다.
- MSVC ASan에는 LeakSanitizer가 없어서, 누수는 2단계의 테스트별 누수 검사(공용 테스트 main)가 잡습니다.
- ASan 빌드는 정적 CRT(`/MTd`)를 씁니다. 동적 ASan 런타임이 최신 Windows 11에서 초기화에 실패하기 때문입니다.

## 레포 구조

```
cpp-gym/
├── AGENTS.md               AI(Codex) 행동 규칙
├── CMakeLists.txt          공통 옵션, GoogleTest, problems/* · keywords/* 자동 등록
├── CMakePresets.json       windows-debug / windows-release / windows-asan
├── .clang-format / .clang-tidy
├── cmake/CppGym.cmake      cppgym_add_problem(), cppgym_add_keyword(), 공통 컴파일 옵션
├── support/                공용 헤더(cppgym/common.hpp), 공용 테스트 지원: gtest main, 누수 검사, 테스트 시간 제한, 성능 측정(cppgym/perf.hpp)
├── scripts/
│   ├── submit.ps1 / submit.cmd
│   ├── new-problem.ps1 / new-problem.cmd
│   └── new-keyword.cmd     (new-problem.ps1 -Keyword)
├── templates/              PROBLEM.md, KEYWORD.md, REVIEW.md
├── problems/
│   ├── AGENTS.md           문제·키워드 공통 작성 기술 규약 (AI용)
│   └── 000-example/        파이프라인 검증용 예제 (유일하게 구현 완성)
└── keywords/               키워드 트랙 (scripts\new-keyword.cmd 로 만든다)
```

## 진행 현황

| 번호 | 주제 | 난이도 | 핵심 개념 | 제출 횟수 | 상태 |
|---|---|---|---|---|---|
| 000 | [example](problems/000-example) | ★ | 파이프라인 검증 | - | 예제 |
| 001 | [union-find](problems/001-union-find) | ★★★ | 경로 압축·크기 기준 합치기, 강한 예외 보장, 존 그룹 | 0 | 시작 전 |
| 002 | [lis](problems/002-lis) | ★★★★ | DP·이분 탐색·펜윅 트리, 좌표 압축, 수열 복원 | 0 | 시작 전 |
| 003 | [graph](problems/003-graph) | ★★★★ | 추상 클래스, 인접 행렬/리스트, BFS·반복 DFS·최단 경로 | 0 | 시작 전 |

### 키워드 진행 현황

| 번호 | 키워드 | 난이도 | 과제 (A 동작 / B 응용) | 제출 횟수 | 상태 |
|---|---|---|---|---|---|
| 01 | [function-bind](keywords/01-function-bind) | ★★ | call_or·bind 인자 고정·자리표시자·ref / PacketDispatcher, 멤버 함수 bind로 ChatRoom 등록 | 0 | 진행 중 |
| 02 | [explicit](keywords/02-explicit) | ★ | PlayerLevel, PlayerName, Packet::operator bool / UserId, SessionId, SessionHandle::operator bool | 0 | 시작 전 |
| 03 | [casting](keywords/03-casting) | ★★ | hit_rate, count_monsters, as_monster, checksum / damage_all, write_header, read_header | 0 | 시작 전 |
| 04 | [constexpr](keywords/04-constexpr) | ★★ | kibibytes, count_bits, next_power_of_two, Vec2::plus, dot / fnv1a, parse_command | 0 | 시작 전 |
| 05 | [auto-decltype](keywords/05-auto-decltype) | ★★★ | level_up_all, element_at, add / profiled_call, find_or_null | 0 | 시작 전 |
| 06 | [smart-pointer](keywords/06-smart-pointer) | ★★★ | make_item, transfer_item, open_connection / TextureCache::get, purge, Party::add, Member::party_name | 0 | 시작 전 |
| 07 | [static](keywords/07-static) | ★★ | next_request_id, default_config, Temperature::from_* / Session, component_type_id<T> | 0 | 시작 전 |
| 08 | [move-semantics](keywords/08-move-semantics) | ★★★ | append_moved, NameTag, pop_longest / ByteBuffer, SendQueue | 0 | 시작 전 |
| 09 | [lambda](keywords/09-lambda) | ★★★ | count_greater, make_counter, sort_by_level, remove_short_names / Room::schedule_message, schedule_close | 0 | 시작 전 |
| 10 | [enum-class](keywords/10-enum-class) | ★★ | grade_name, parse_grade, next_grade / role_permissions | 0 | 시작 전 |
| 11 | [override-final](keywords/11-override-final) | ★★ | Goblin, Slime, clone 3개, Goblin::heal / Spawner::spawn, damage_report | 0 | 시작 전 |
| 12 | [vector](keywords/12-vector) | ★★★★ | make_ids, remove_dead, insert_sorted, swap_remove / split_strong / C: MyVector<T> | 0 | 시작 전 |
| 13 | [list](keywords/13-list) | ★★★★ | move_to_front, remove_expired, merge_sorted / LruCache::get, put / C: MyList<T> | 0 | 시작 전 |
| 14 | [unordered-map](keywords/14-unordered-map) | ★★★★ | count_words, value_or, try_register / PlayerRegistry, GridCellHash, count_by_cell / C: MyHashMap | 0 | 시작 전 |
| 15 | [priority-queue](keywords/15-priority-queue) | ★★★★ | top_k, order_by_deadline, merge_sorted_lists / TimerQueue / C: MyPriorityQueue | 0 | 시작 전 |
| 16 | [stack](keywords/16-stack) | ★★★ | is_balanced, eval_postfix, days_until_warmer / TextEditor / C: MyStack<T> | 0 | 시작 전 |
| 17 | [queue](keywords/17-queue) | ★★★ | shortest_path, round_robin / RateLimiter, distance_to_nearest / C: MyQueue<T> | 0 | 시작 전 |
| 18 | [map](keywords/18-map) | ★★★★ | guild_totals, count_in_range, closest_value / RaidCalendar / C: MyBinarySearchTree | 0 | 시작 전 |
| 19 | [pointer](keywords/19-pointer) | ★★★ | sum_range, find_value, count_words, remove_all / find_op, find_action, run_command | 0 | 시작 전 |
| 20 | [sort](keywords/20-sort) | ★★★★ | sort_by_length, sort_by_guild, top_scores, median / rank_indices, sort_inventory / C: 삽입·병합·퀵·힙 정렬 | 0 | 시작 전 |
| 21 | [algorithm-search](keywords/21-algorithm-search) | ★★ | first_low_hp, check_party, count_level, first_repeated_packet, level_spread / level_for_exp, pick_drop, find_combo | 0 | 시작 전 |
| 22 | [algorithm-modify](keywords/22-algorithm-modify) | ★★ | scaled_damage, online_entities, erase_dead, dedupe_ids, rotate_turns, online_first / despawn_dead, censor | 0 | 시작 전 |
| 23 | [numeric-set](keywords/23-numeric-set) | ★★ | total_gold, inventory_value, cumulative_exp, per_interval, slot_ids, join_names / 친구·업적·동기화 | 0 | 시작 전 |
| 24 | [string-utility](keywords/24-string-utility) | ★★ | split, trim, parse_int_or, starts_with, ends_with, format_percent / parse_config, parse_chat_command, compare_versions | 0 | 시작 전 |
| 25 | [bitmask](keywords/25-bitmask) | ★★★ | has_bit 외 3개, count_bits, lowest_bit, to_binary / SlotAllocator, min_party_size | 0 | 시작 전 |
| 26 | [thread](keywords/26-thread) | ★★★★ | parallel_sum, gather_ids, checksum_async, load_level_async / TaskQueue, WorkerPool | 0 | 시작 전 |
| 27 | [variadic-template](keywords/27-variadic-template) | ★★★★ | count_args, sum_all, make_object, call_for_each / format_log, World::spawn, Signal::emit | 0 | 시작 전 |
| 28 | [type-traits](keywords/28-type-traits) | ★★★★ | describe_type, BareType, max_of, to_underlying / serialize, HasSerialize, read_pod | 0 | 시작 전 |
| 29 | [template-specialization](keywords/29-template-specialization) | ★★★ | TypeName, TypeName<T*>, TypeName<vector<T>>, Fibonacci, RemoveAllPointers / hash<ItemKey>, PacketTraits, parse_value | 0 | 시작 전 |
| 30 | [initializer-list](keywords/30-initializer-list) | ★★ | total, highest, IdList / TileMap, DropTable | 0 | 시작 전 |
| 31 | [chrono](keywords/31-chrono) | ★★★ | format_hms, average_ms, round_to_seconds, measure / Cooldown, advance_fixed_step | 0 | 시작 전 |
| 32 | [random](keywords/32-random) | ★★ | raw_sequence, roll_dice, count_crits, shuffled / LootRoller, daily_quests | 0 | 시작 전 |
| 33 | [regex](keywords/33-regex) | ★★★ | is_valid_nickname, extract_numbers, hide_links, reformat_dates / parse_log_line, count_errors_by_module, mask_users | 0 | 시작 전 |
| 34 | [tuple-pair](keywords/34-tuple-pair) | ★★★★ | damage_stats, describe_damage, sort_ranking, rotate3 / ObjectGrid, DeferredCall::invoke, tuple_to_string | 0 | 시작 전 |
| 35 | [exception](keywords/35-exception) | ★★★ | parse_positive, ConfigError, classify, Packet / add_all, ScopeGuard, trade | 0 | 시작 전 |
| 36 | [default-delete](keywords/36-default-delete) | ★★★ | SocketHandle, Vec3, AudioMixer, CombatLog, NameRef / ProfileScope, send_packet | 0 | 시작 전 |
| 37 | [operator-overloading](keywords/37-operator-overloading) | ★★★ | Vec2 복합 대입, Vec2 이항·단항, Vec2 비교·출력 / Fraction, Fraction 변환·출력, ResourceBag | 0 | 시작 전 |
| 38 | [user-defined-literal](keywords/38-user-defined-literal) | ★★★ | _m, _km, _cm, _kib, _mib, _deg, _upper / _rgb, _sid, _bin | 0 | 시작 전 |
| 39 | [array-deque](keywords/39-array-deque) | ★★★ | letter_counts, sum_array, winner, run_deque_commands / ChatHistory, sliding_window_max | 0 | 시작 전 |
| 40 | [iterator](keywords/40-iterator) | ★★★★ | middle_value, iterator_kind, read_ints, join_ints, reversed_list / AliveView | 0 | 시작 전 |
| 41 | [atomic](keywords/41-atomic) | ★★★★ | HitCounter, IdGenerator, update_max, SpinLock / SpscQueue, RefCount | 0 | 시작 전 |
| 42 | [mutex-advanced](keywords/42-mutex-advanced) | ★★★★ | transfer, NameRegistry, LazyValue, try_run_for / CountdownLatch, ResourceCache | 0 | 시작 전 |

## 학습 로드맵 (참고용)

AI 추천 시 참고할 기본 순서입니다. 언제든 바꿀 수 있습니다.

| 단계 | 주제 예시 | 핵심 개념 |
|---|---|---|
| 1. 기초 체력 | 동적 배열(vector 재구현), 문자열 클래스 | 메모리 관리, Rule of 5, move semantics |
| 2. 소유권 | unique_ptr / shared_ptr 재구현 | RAII, 참조 카운팅, 커스텀 deleter |
| 3. 템플릿 | 제네릭 컨테이너, 해시맵 | 템플릿, iterator, 타입 특성(type traits) |
| 4. 메모리 | 메모리 풀, 객체 풀 | 할당자, placement new, 정렬(alignment) |
| 5. 동시성 | 스레드 풀, 생산자-소비자 큐 | mutex, condition_variable, atomic |
| 6. 고급 동시성 | lock-free 큐 | 메모리 오더, ABA 문제 |
| 7. 서버 기초 | 패킷 직렬화기, 링 버퍼, 간단한 TCP 에코 서버 | 바이트 순서, 버퍼 관리, 소켓 |

4~7단계의 결과물은 이후 게임 서버(IOCP) 프로젝트의 부품으로 재사용할 수 있도록 설계합니다
(`cppgym_add_problem(LIBRARIES <이전 문제>_impl)`로 이전 문제의 구현을 링크할 수 있습니다).

## 문제 해결

- **`running scripts is disabled on this system` (PowerShell 실행 정책)**: `.ps1` 대신 `scripts\submit.cmd`,
  `scripts\new-problem.cmd`를 쓰거나, 한 번만 `Set-ExecutionPolicy -Scope CurrentUser RemoteSigned`를 실행하세요.
- **테스트를 디버깅하는데 60초 뒤 종료됨**: 디버거가 붙어 있으면 시간 제한이 꺼집니다.
  직접 실행할 때 바꾸려면 환경 변수 `CPPGYM_TEST_TIMEOUT=<초>`(0이면 끔)를 쓰세요.
