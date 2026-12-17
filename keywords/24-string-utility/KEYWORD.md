# [24] string-utility

- 난이도: ★★☆☆☆
- 예상 소요 시간: 60분
- 관련 표준 기능: `string::find`/`substr`/`compare`/`find_first_not_of`, `istringstream`, `ostringstream`, `getline`, `stoi`, `iomanip`

> 과제를 다 푼 뒤에 읽는 문서다. 과제 조건은 모두 `include/string_utility.hpp`에 있다.

## 키워드 개요
C++14 string에는 `split`, `trim`, `starts_with`가 없다 (starts_with는 C++20). 서버 코드는 이런 도구를 직접 만들어 둔다.
재료는 string 멤버 함수(위치 기반), 문자열 스트림(토큰 기반), 숫자 변환 함수다.

## 핵심 개념
- `find`는 못 찾으면 `string::npos`(size_t 최댓값)를 돌려준다. `substr(pos, n)`의 n이 남은 길이보다 길면 끝까지.
- `compare(pos, len, other)`: 부분 비교. 0이면 같다.
- `istringstream >> word`는 공백을 건너뛰며 토큰을 읽는다. `getline(stream, s, delim)`은 구분자 기준.
- `stoi(text, &pos)`: 앞 공백을 건너뛰고 숫자를 읽고, 읽은 글자 수를 pos에 준다. 숫자가 없으면 `invalid_argument`, 범위 밖이면 `out_of_range`.
- `ostringstream << fixed << setprecision(1) << x`: 소수점 아래 자리 수 고정.

## 실무에서는
- **설정 파일·명령줄 파싱**: 서버 시작 시 `key = value` 설정 (B1), 운영자 채팅 명령 `/kick name` (B2).
- **클라이언트 버전 확인**: 접속 시 최소 버전 비교 (B3). 문자열 비교로 하면 "1.10" < "1.9"가 된다.
- **CSV 데이터 테이블**: 기획 데이터(아이템 표, 드롭 표)를 CSV로 읽는다. 빈 칸을 지키는 split이 필요하다 (A1).
- **로그·UI 문자열 포맷**: 비율, 소수점 고정 (A5).

## 과제 요약
| 부 | 대상 | 하는 일 | 익히는 것 |
|---|---|---|---|
| A | `split` | 구분자로 나누기 | find/substr, 빈 필드 |
| A | `trim` | 공백 제거 | find_first_not_of, npos |
| A | `parse_int_or` | 안전한 정수 변환 | stoi의 pos와 예외 |
| A | `starts_with`, `ends_with` | 접두·접미 | compare, 길이 확인 |
| A | `format_percent` | 소수 포맷 | ostringstream, fixed |
| B | `parse_config` | 설정 파일 | getline 줄 읽기, 오류 줄 번호 |
| B | `parse_chat_command` | 채팅 명령 | istringstream 토큰 |
| B | `compare_versions` | 버전 비교 | split + stoi |

## 헷갈리는 포인트
1. **A1을 `getline(ss, field, ',')`로 하면?**
   "a,"에서 마지막 빈 필드가 나오지 않는다 (스트림이 끝나 getline이 실패). ""는 필드 0개가 된다.
   CSV에서 마지막 칸이 빈 줄을 잃어버리는 흔한 버그다. find로 구분자 위치를 직접 찾으면 개수가 정확하다.
2. **A2에서 `find_last_not_of`가 npos면?**
   전부 공백이라는 뜻이다. `find_first_not_of`가 npos인지 먼저 확인하고 ""를 돌려준다. 확인하지 않고 `npos + 1`을 계산하면 0이 되어 이상한 결과가 나온다.
3. **A3에서 `stoi("42abc")`는?**
   예외 없이 42를 돌려준다. 전체가 숫자인지 확인하려면 pos 뒤에 공백 말고 다른 글자가 없는지 본다.
   `atoi`는 실패해도 0을 돌려줘 "0"과 구분할 수 없으므로 쓰지 않는다.
4. **A4에서 `text.compare(text.size() - suffix.size(), ...)`의 함정은?**
   suffix가 더 길면 size_t 뺄셈이 넘어가 아주 큰 수가 되고, compare가 out_of_range를 던진다. 길이를 먼저 비교한다.
5. **B1에서 Windows 줄 끝 `\r\n`은?**
   getline은 `\n`만 없애므로 `\r`이 값 끝에 남는다. trim에 `\r`이 들어 있는 이유다.
6. **B2를 split(' ')으로 하면?**
   연속 공백이 빈 인자가 된다. `istringstream >>`는 연속 공백을 하나로 본다.
7. **C++17이면 무엇이 달라지나?**
   `string_view`로 복사 없이 자르고, `from_chars`로 예외·로캘 없는 빠른 숫자 변환을 한다. 서버 파서에서 많이 쓴다.

## 힌트 (요청 시 단계별로 공개)
<details><summary>힌트 1 — 개념</summary>

A1: 시작 위치를 들고 `find(delimiter, start)`를 반복한다. npos가 나오면 남은 전체가 마지막 필드다.
</details>

<details><summary>힌트 2 — 방향</summary>

B1: istringstream에서 getline으로 한 줄씩 읽고 줄 번호를 센다. trim 후 비었거나 '#'로 시작하면 건너뛰고, 첫 '='의 위치로 key와 value를 나눈다.
</details>
