// [39] array-deque — 정답 테스트

#include <gtest/gtest.h>

#include "array_deque.hpp"

static Board make_board(const char* r0, const char* r1, const char* r2)
{
    Board board{};
    const char* rows[] = {r0, r1, r2};
    for (size_t r = 0; r < 3; ++r)
    {
        for (size_t c = 0; c < 3; ++c)
        {
            board[r][c] = rows[r][c];
        }
    }
    return board;
}

// ---- A1. letter_counts ----

TEST(LetterCounts, LowercaseOnly)
{
    const array<int, 26> counts = letter_counts("Hello, world!");
    EXPECT_EQ(counts['l' - 'a'], 3);
    EXPECT_EQ(counts['o' - 'a'], 2);
    EXPECT_EQ(counts['h' - 'a'], 0);  // 대문자 H 는 세지 않는다
    EXPECT_EQ(accumulate(counts.begin(), counts.end(), 0), 9);
    const array<int, 26> empty = letter_counts("");
    EXPECT_EQ(accumulate(empty.begin(), empty.end(), 0), 0);
    const array<int, 26> korean = letter_counts("\xED\x95\x9C" "a");  // 한글 바이트(음수 char)는 무시
    EXPECT_EQ(korean[0], 1);
}

// ---- A2. sum_array ----

TEST(SumArray, AnySize)
{
    EXPECT_EQ(sum_array(array<int, 3>{{1, 2, 3}}), 6);
    EXPECT_EQ(sum_array(array<int, 0>{}), 0);
    EXPECT_EQ(sum_array(array<int, 2>{{2000000000, 2000000000}}), 4000000000LL);
}

// ---- A3. winner ----

TEST(Winner, Lines)
{
    EXPECT_EQ(winner(make_board("XXX", "OO.", "...")), 'X');
    EXPECT_EQ(winner(make_board("XO.", "XO.", ".O.")), 'O');
    EXPECT_EQ(winner(make_board("X.O", ".XO", "..X")), 'X');
    EXPECT_EQ(winner(make_board("X.O", ".OX", "O..")), 'O');
    EXPECT_EQ(winner(make_board("XOX", "XOO", "OXX")), '.');
    EXPECT_EQ(winner(make_board("...", "...", "...")), '.');
}

// ---- A4. run_deque_commands ----

TEST(RunDequeCommands, BothEnds)
{
    EXPECT_EQ(run_deque_commands({"back 1", "back 2", "front 0", "front -1", "pop_back"}), (vector<int>{-1, 0, 1}));
    EXPECT_EQ(run_deque_commands({"pop_front", "pop_back", "back 5"}), (vector<int>{5}));
    EXPECT_TRUE(run_deque_commands({}).empty());
}

// ---- B1. ChatHistory ----

TEST(ChatHistory, KeepsRecent)
{
    ChatHistory history(3);
    history.push("a");
    history.push("b");
    EXPECT_EQ(history.recent(5), (vector<string>{"a", "b"}));
    history.push("c");
    history.push("d");
    EXPECT_EQ(history.size(), 3u);
    EXPECT_EQ(history.recent(3), (vector<string>{"b", "c", "d"}));
    EXPECT_EQ(history.recent(2), (vector<string>{"c", "d"}));
    EXPECT_TRUE(history.recent(0).empty());
}

TEST(ChatHistory, ZeroCapacity)
{
    ChatHistory history(0);
    history.push("lost");
    EXPECT_EQ(history.size(), 0u);
    EXPECT_TRUE(history.recent(1).empty());
}

// ---- B2. sliding_window_max ----

TEST(SlidingWindowMax, Small)
{
    EXPECT_EQ(sliding_window_max({1, 3, -1, -3, 5, 3, 6, 7}, 3), (vector<int>{3, 3, 5, 5, 6, 7}));
    EXPECT_EQ(sliding_window_max({4, 2}, 1), (vector<int>{4, 2}));
    EXPECT_EQ(sliding_window_max({4, 2, 9}, 3), (vector<int>{9}));
    EXPECT_EQ(sliding_window_max({5, 5, 5, 1}, 2), (vector<int>{5, 5, 5}));
}

TEST(SlidingWindowMax, MatchesBruteForce)
{
    mt19937 engine(7);
    uniform_int_distribution<int> value(-50, 50);
    vector<int> values(500);
    for (int& v : values)
    {
        v = value(engine);
    }
    for (size_t k : {size_t{1}, size_t{2}, size_t{17}, size_t{500}})
    {
        const vector<int> result = sliding_window_max(values, k);
        ASSERT_EQ(result.size(), values.size() - k + 1) << k;
        for (size_t i = 0; i < result.size(); ++i)
        {
            ASSERT_EQ(result[i], *max_element(values.begin() + i, values.begin() + i + k)) << k << " " << i;
        }
    }
}
