// [24] string-utility — 정답 테스트

#include <gtest/gtest.h>

#include "string_utility.hpp"

// ---- A1. split ----

TEST(Split, KeepsEmptyFields)
{
    EXPECT_EQ(split("a,b,c", ','), (vector<string>{"a", "b", "c"}));
    EXPECT_EQ(split("a,,b", ','), (vector<string>{"a", "", "b"}));
    EXPECT_EQ(split("a,", ','), (vector<string>{"a", ""}));  // getline 으로 나누면 끝의 빈 필드가 사라진다
    EXPECT_EQ(split(",", ','), (vector<string>{"", ""}));
    EXPECT_EQ(split("", ','), (vector<string>{""}));
    EXPECT_EQ(split("one", ','), (vector<string>{"one"}));
}

// ---- A2. trim ----

TEST(Trim, Whitespace)
{
    EXPECT_EQ(trim("  hi there \t\r\n"), "hi there");
    EXPECT_EQ(trim("x"), "x");
    EXPECT_EQ(trim("   "), "");
    EXPECT_EQ(trim(""), "");
}

// ---- A3. parse_int_or ----

TEST(ParseIntOr, WholeTextOnly)
{
    EXPECT_EQ(parse_int_or("42", -1), 42);
    EXPECT_EQ(parse_int_or("  -7 ", 0), -7);
    EXPECT_EQ(parse_int_or("42abc", -1), -1);
    EXPECT_EQ(parse_int_or("abc", -1), -1);
    EXPECT_EQ(parse_int_or("", -1), -1);
    EXPECT_EQ(parse_int_or("   ", -1), -1);
    EXPECT_EQ(parse_int_or("99999999999", -1), -1);
    EXPECT_EQ(parse_int_or("2147483647", 0), 2147483647);
}

// ---- A4. starts_with / ends_with ----

TEST(StartsEndsWith, Compare)
{
    EXPECT_TRUE(starts_with("/kick bob", "/"));
    EXPECT_TRUE(starts_with("abc", ""));
    EXPECT_FALSE(starts_with("ab", "abc"));
    EXPECT_TRUE(ends_with("map01.json", ".json"));
    EXPECT_FALSE(ends_with("map01.jsonx", ".json"));
    EXPECT_FALSE(ends_with("on", "json"));
    EXPECT_TRUE(ends_with("", ""));
}

// ---- A5. format_percent ----

TEST(FormatPercent, Fixed)
{
    EXPECT_EQ(format_percent(0.125), "12.5%");
    EXPECT_EQ(format_percent(1.0), "100.0%");
    EXPECT_EQ(format_percent(0.0), "0.0%");
    EXPECT_EQ(format_percent(0.3333), "33.3%");
}

// ---- B1. parse_config ----

TEST(ParseConfig, KeyValues)
{
    const string text = "# 서버 설정\n"
                        "port = 7777\n"
                        "\n"
                        "   name=  Asia-1  \n"
                        "  # 주석\n"
                        "motd = a=b\r\n"
                        "port = 8888\n";
    const map<string, string> config = parse_config(text);
    const map<string, string> expected = {{"port", "8888"}, {"name", "Asia-1"}, {"motd", "a=b"}};
    EXPECT_EQ(config, expected);
    EXPECT_TRUE(parse_config("").empty());
}

TEST(ParseConfig, ReportsBadLine)
{
    try
    {
        parse_config("a = 1\n\nbroken line\n");
        FAIL() << "invalid_argument 를 던져야 한다";
    }
    catch (const invalid_argument& e)
    {
        EXPECT_STREQ(e.what(), "line 3");
    }
    EXPECT_THROW(parse_config(" = value"), invalid_argument);
}

// ---- B2. parse_chat_command ----

TEST(ParseChatCommand, NameAndArgs)
{
    const ChatCommand give = parse_chat_command("  /give   bob  10 ");
    EXPECT_EQ(give.name, "give");
    EXPECT_EQ(give.args, (vector<string>{"bob", "10"}));

    const ChatCommand who = parse_chat_command("/who");
    EXPECT_EQ(who.name, "who");
    EXPECT_TRUE(who.args.empty());
}

TEST(ParseChatCommand, NotCommand)
{
    EXPECT_EQ(parse_chat_command("hello /give").name, "");
    EXPECT_EQ(parse_chat_command("/").name, "");
    EXPECT_EQ(parse_chat_command("/ give").name, "");
    EXPECT_EQ(parse_chat_command("").name, "");
}

// ---- B3. compare_versions ----

TEST(CompareVersions, NumericParts)
{
    EXPECT_EQ(compare_versions("1.10.2", "1.9"), 1);
    EXPECT_EQ(compare_versions("1.2", "1.2.0"), 0);
    EXPECT_EQ(compare_versions("1.2", "1.2.1"), -1);
    EXPECT_EQ(compare_versions("2", "10"), -1);
    EXPECT_EQ(compare_versions("3.0.0", "3"), 0);
}
