// [33] regex — 정답 테스트

#include <gtest/gtest.h>

#include "regex_usage.hpp"

// ---- A1. is_valid_nickname ----

TEST(IsValidNickname, WholeMatch)
{
    EXPECT_TRUE(is_valid_nickname("bob"));
    EXPECT_TRUE(is_valid_nickname("Hero_2026"));
    EXPECT_TRUE(is_valid_nickname("abcdefghijkl"));
    EXPECT_FALSE(is_valid_nickname("ab"));
    EXPECT_FALSE(is_valid_nickname("abcdefghijklm"));
    EXPECT_FALSE(is_valid_nickname("1abc"));
    EXPECT_FALSE(is_valid_nickname("_abc"));
    EXPECT_FALSE(is_valid_nickname("bad name"));
    EXPECT_FALSE(is_valid_nickname("ok!"));  // regex_search 로 하면 "ok" 부분만 보고 통과할 수 있다
    EXPECT_FALSE(is_valid_nickname(""));
}

// ---- A2. extract_numbers ----

TEST(ExtractNumbers, AllMatches)
{
    EXPECT_EQ(extract_numbers("hp -20, mp 15 / exp 300"), (vector<int>{-20, 15, 300}));
    EXPECT_EQ(extract_numbers("x1y22z333"), (vector<int>{1, 22, 333}));
    EXPECT_TRUE(extract_numbers("no digits").empty());
    EXPECT_TRUE(extract_numbers("").empty());
}

// ---- A3. hide_links ----

TEST(HideLinks, ReplaceAll)
{
    EXPECT_EQ(hide_links("go https://evil.example/x?a=1 now"), "go [link] now");
    EXPECT_EQ(hide_links("http://a.b and https://c.d"), "[link] and [link]");
    EXPECT_EQ(hide_links("ftp://x http:/broken"), "ftp://x http:/broken");
    EXPECT_EQ(hide_links(""), "");
}

// ---- A4. reformat_dates ----

TEST(ReformatDates, CaptureGroups)
{
    EXPECT_EQ(reformat_dates("from 2026-12-17 to 2027-01-05"), "from 17/12/2026 to 05/01/2027");
    EXPECT_EQ(reformat_dates("no date 26-12-17"), "no date 26-12-17");
}

// ---- B1. parse_log_line ----

TEST(ParseLogLine, Fields)
{
    LogEntry entry;
    ASSERT_TRUE(parse_log_line("[10:00:01] ERROR (db) query timeout user=kim", entry));
    EXPECT_EQ(entry.time, "10:00:01");
    EXPECT_EQ(entry.level, "ERROR");
    EXPECT_EQ(entry.module, "db");
    EXPECT_EQ(entry.message, "query timeout user=kim");

    ASSERT_TRUE(parse_log_line("[23:59:59]  INFO   (match_maker)", entry));
    EXPECT_EQ(entry.level, "INFO");
    EXPECT_EQ(entry.module, "match_maker");
    EXPECT_EQ(entry.message, "");
}

TEST(ParseLogLine, RejectsBadLines)
{
    LogEntry entry{"keep", "keep", "keep", "keep"};
    EXPECT_FALSE(parse_log_line("[10:00] ERROR (db) x", entry));
    EXPECT_FALSE(parse_log_line("[10:00:01] FATAL (db) x", entry));
    EXPECT_FALSE(parse_log_line("[10:00:01] ERROR db x", entry));
    EXPECT_FALSE(parse_log_line("garbage [10:00:01] ERROR (db) x", entry));
    EXPECT_FALSE(parse_log_line("", entry));
    EXPECT_EQ(entry.time, "keep");
    EXPECT_EQ(entry.message, "keep");
}

// ---- B2. count_errors_by_module ----

TEST(CountErrorsByModule, Aggregates)
{
    const string log = "[10:00:01] ERROR (db) timeout\n"
                       "[10:00:02] INFO (net) accepted\n"
                       "broken line\n"
                       "[10:00:03] ERROR (net) reset\n"
                       "[10:00:04] ERROR (db) deadlock\n"
                       "[10:00:05] WARN (db) slow\n"
                       "[10:00:06] ERROR (db) timeout";
    const map<string, int> expected = {{"db", 3}, {"net", 1}};
    EXPECT_EQ(count_errors_by_module(log), expected);
    EXPECT_TRUE(count_errors_by_module("").empty());
}

// ---- B3. mask_users ----

TEST(MaskUsers, PersonalData)
{
    EXPECT_EQ(mask_users("login failed user=kim, retry"), "login failed user=***, retry");
    EXPECT_EQ(mask_users("user=a;user=bb user=ccc"), "user=***;user=*** user=***");
    EXPECT_EQ(mask_users("username=kim"), "username=kim");
    EXPECT_EQ(mask_users("no users"), "no users");
}
