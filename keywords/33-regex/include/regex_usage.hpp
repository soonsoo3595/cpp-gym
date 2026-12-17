#pragma once

// [33] regex — 과제 (src/regex_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - <regex> 로 푼다 (regex_match, regex_search, sregex_iterator, regex_replace, 캡처 그룹)
// - 같은 패턴을 부를 때마다 다시 만들지 않는다 (함수 안 static const regex)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. regex_match. 닉네임 규칙: 영문자로 시작, 영문자·숫자·'_' 만, 전체 3~12 글자
bool is_valid_nickname(const string& name);

// A2. sregex_iterator. text 안의 정수를 모두 순서대로. 정수 = 선택적 '-' + 숫자 1개 이상
vector<int> extract_numbers(const string& text);

// A3. regex_replace. 채팅의 URL 을 "[link]" 로 바꾼다. URL = "http://" 또는 "https://" 뒤 공백이 아닌 글자 1개 이상
string hide_links(const string& text);

// A4. regex_replace + $1 형식. "YYYY-MM-DD" 날짜를 모두 "DD/MM/YYYY" 로 (숫자 자리 수만 본다)
string reformat_dates(const string& text);

// ---- B. 응용: 서버 로그 분석 ----

struct LogEntry
{
    string time;     // "HH:MM:SS"
    string level;    // "INFO", "WARN", "ERROR"
    string module;   // 괄호 안 이름 (영문자·숫자·'_')
    string message;  // 나머지 (앞 공백 제외, 비어 있을 수 있다)
};

// B1. 한 줄을 읽는다. 형식: "[HH:MM:SS] LEVEL (module) message"
// - 형식이 맞으면 out 을 채우고 true, 아니면 false (out 은 그대로)
// - LEVEL 은 INFO, WARN, ERROR 중 하나. 각 부분 사이 공백은 1 개 이상
bool parse_log_line(const string& line, LogEntry& out);

// B2. 여러 줄 로그에서 ERROR 줄의 module 별 개수. 형식이 틀린 줄은 건너뛴다
map<string, int> count_errors_by_module(const string& log);

// B3. 메시지 안의 "user=이름" 을 모두 "user=***" 로 가린다 (개인정보 마스킹). 이름은 공백·','·';' 가 아닌 글자들
string mask_users(const string& message);
