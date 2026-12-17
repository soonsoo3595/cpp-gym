#pragma once

// [24] string-utility — 과제 (src/string_utility.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - string 멤버 함수(find, substr, compare, find_first_not_of …), 문자열 스트림, stoi·to_string 계열로 푼다
// - 공백 문자는 ' ', '\t', '\r', '\n'
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. delimiter 로 나눈다. 빈 필드도 남긴다: 결과 개수는 항상 (구분자 수 + 1)
// - 예: "a,,b" → {"a", "", "b"}, "a," → {"a", ""}, "" → {""}
vector<string> split(const string& text, char delimiter);

// A2. 앞뒤 공백을 없앤다
string trim(const string& text);

// A3. text 전체가 int 로 읽히면 그 값, 아니면 fallback
// - 앞뒤 공백은 허용한다 ("  42 "). 숫자 뒤 다른 글자("42abc"), 빈 문자열, int 범위 밖은 fallback
int parse_int_or(const string& text, int fallback);

// A4. text 가 prefix 로 시작하는가 / suffix 로 끝나는가 (compare 로)
bool starts_with(const string& text, const string& prefix);
bool ends_with(const string& text, const string& suffix);

// A5. 비율을 소수점 한 자리 백분율로. 0.125 → "12.5%", 1 → "100.0%" (ostringstream, fixed, setprecision)
string format_percent(double ratio);

// ---- B. 응용: 설정 파일과 채팅 명령 ----

// B1. 설정 파일을 읽는다
// - 한 줄에 "key = value". key 와 value 의 앞뒤 공백은 없앤다. value 안의 '=' 는 value 의 일부
// - 빈 줄(공백만 있는 줄 포함)과 '#' 으로 시작하는 줄(앞 공백 무시)은 건너뛴다
// - '=' 가 없거나 key 가 비었으면 invalid_argument. 메시지는 "line N" (N 은 1 부터)
// - 같은 key 가 다시 나오면 나중 값
map<string, string> parse_config(const string& text);

struct ChatCommand
{
    string name;          // '/' 를 뺀 명령 이름. 명령이 아니면 ""
    vector<string> args;  // 공백으로 나뉜 인자 (연속 공백은 하나로 본다)
};

// B2. "/명령 인자..." 를 나눈다. 앞 공백은 무시한다. '/' 로 시작하지 않거나 '/' 뒤에 이름이 없으면 name 이 ""
ChatCommand parse_chat_command(const string& line);

// B3. "1.10.2" 같은 버전을 비교한다. a < b 면 -1, 같으면 0, a > b 면 1
// - 각 부분은 숫자로 비교한다 (1.10 > 1.9). 빠진 부분은 0 ("1.2" == "1.2.0")
// - 전제: 모든 부분이 0 이상의 정수
int compare_versions(const string& a, const string& b);
