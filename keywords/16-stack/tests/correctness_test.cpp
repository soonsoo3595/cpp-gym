// [16] stack — 정답 테스트

#include <gtest/gtest.h>

#include "stack_usage.hpp"

template <typename T>
static vector<T> drain(MyStack<T>& stack)
{
    vector<T> out;
    while (stack.empty() == false)
    {
        out.push_back(stack.top());
        stack.pop();
    }
    return out;
}

// ---- A1. is_balanced ----

TEST(IsBalanced, Cases)
{
    EXPECT_TRUE(is_balanced(""));
    EXPECT_TRUE(is_balanced("a(b[c]{d})e"));
    EXPECT_TRUE(is_balanced("{[()()]}"));
    EXPECT_FALSE(is_balanced("(]"));
    EXPECT_FALSE(is_balanced("(()"));
    EXPECT_FALSE(is_balanced("())"));
    EXPECT_FALSE(is_balanced("}{"));
    EXPECT_FALSE(is_balanced("([)]"));
}

// ---- A2. eval_postfix ----

TEST(EvalPostfix, Computes)
{
    EXPECT_EQ(eval_postfix("3 4 +"), 7);
    EXPECT_EQ(eval_postfix("5 1 2 + 4 * + 3 -"), 14);
    EXPECT_EQ(eval_postfix("-6 4 /"), -1);
    EXPECT_EQ(eval_postfix("2 -3 *"), -6);
    EXPECT_EQ(eval_postfix("42"), 42);
    EXPECT_EQ(eval_postfix("  1   2 -  "), -1);
}

TEST(EvalPostfix, Errors)
{
    EXPECT_THROW(eval_postfix(""), invalid_argument);
    EXPECT_THROW(eval_postfix("+"), invalid_argument);
    EXPECT_THROW(eval_postfix("1 +"), invalid_argument);
    EXPECT_THROW(eval_postfix("1 2"), invalid_argument);
    EXPECT_THROW(eval_postfix("1 2 ^"), invalid_argument);
    EXPECT_THROW(eval_postfix("1 0 /"), domain_error);
}

// ---- A3. days_until_warmer ----

TEST(DaysUntilWarmer, MonotonicStack)
{
    EXPECT_EQ(days_until_warmer({73, 74, 75, 71, 69, 72, 76, 73}), (vector<int>{1, 1, 4, 2, 1, 1, 0, 0}));
    EXPECT_EQ(days_until_warmer({30, 30, 30}), (vector<int>{0, 0, 0}));
    EXPECT_TRUE(days_until_warmer({}).empty());
}

TEST(DaysUntilWarmer, LargeDescendingThenPeak)
{
    vector<int> temps;
    for (int i = 100000; i > 0; --i)
    {
        temps.push_back(i);
    }
    temps.push_back(200000);
    const vector<int> days = days_until_warmer(temps);
    ASSERT_EQ(days.size(), temps.size());
    EXPECT_EQ(days[0], 100000);
    EXPECT_EQ(days[99999], 1);
    EXPECT_EQ(days.back(), 0);
}

// ---- B. TextEditor ----

TEST(TextEditor, UndoRedo)
{
    TextEditor editor;
    editor.type("hello");
    editor.type(" world");
    editor.erase(3);
    EXPECT_EQ(editor.text(), "hello wo");

    EXPECT_TRUE(editor.undo());
    EXPECT_EQ(editor.text(), "hello world");
    EXPECT_TRUE(editor.undo());
    EXPECT_EQ(editor.text(), "hello");
    EXPECT_TRUE(editor.redo());
    EXPECT_EQ(editor.text(), "hello world");
    EXPECT_TRUE(editor.redo());
    EXPECT_EQ(editor.text(), "hello wo");
    EXPECT_FALSE(editor.redo());
}

TEST(TextEditor, NewEditClearsRedo)
{
    TextEditor editor;
    editor.type("ab");
    editor.type("cd");
    EXPECT_TRUE(editor.undo());
    editor.type("X");
    EXPECT_EQ(editor.text(), "abX");
    EXPECT_FALSE(editor.redo());
    EXPECT_TRUE(editor.undo());
    EXPECT_TRUE(editor.undo());
    EXPECT_EQ(editor.text(), "");
    EXPECT_FALSE(editor.undo());
}

TEST(TextEditor, EraseMoreThanTextAndNoOps)
{
    TextEditor editor;
    editor.erase(5);  // 지울 것이 없다: 기록 없음
    editor.type("");  // 기록 없음
    EXPECT_FALSE(editor.undo());

    editor.type("abc");
    editor.erase(10);
    EXPECT_EQ(editor.text(), "");
    EXPECT_TRUE(editor.undo());
    EXPECT_EQ(editor.text(), "abc");
}

// ---- C. MyStack ----

TEST(MyStack, PushPopTop)
{
    MyStack<int> stack;
    EXPECT_TRUE(stack.empty());
    stack.push(1);
    stack.push(2);
    stack.push(3);
    ASSERT_EQ(stack.size(), 3u);
    EXPECT_EQ(stack.top(), 3);
    stack.top() = 30;
    EXPECT_EQ(drain(stack), (vector<int>{30, 2, 1}));
}

TEST(MyStack, MillionNodesDestroyWithoutRecursion)
{
    MyStack<int> stack;
    for (int i = 0; i < 1000000; ++i)
    {
        stack.push(i);
    }
    ASSERT_EQ(stack.size(), 1000000u);
    EXPECT_EQ(stack.top(), 999999);
}  // 재귀로 지우면 스택 오버플로로 죽는다

TEST(MyStack, CopyKeepsOrderAndIsIndependent)
{
    MyStack<string> a;
    a.push("bottom");
    a.push("middle");
    a.push("top");

    MyStack<string> b(a);
    ASSERT_EQ(b.size(), 3u);
    b.pop();
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(drain(b), (vector<string>{"middle", "bottom"}));

    MyStack<string> c;
    c.push("old");
    c = a;
    const MyStack<string>& alias = c;
    c = alias;
    EXPECT_EQ(drain(c), (vector<string>{"top", "middle", "bottom"}));
    EXPECT_EQ(drain(a), (vector<string>{"top", "middle", "bottom"}));
}

TEST(MyStack, MoveTransfersNodes)
{
    MyStack<int> a;
    a.push(1);
    a.push(2);
    ASSERT_EQ(a.size(), 2u);
    const int* top = &a.top();

    MyStack<int> b(move(a));
    EXPECT_TRUE(a.empty());
    ASSERT_EQ(b.size(), 2u);
    EXPECT_EQ(&b.top(), top);

    MyStack<int> c;
    c.push(9);
    c = move(b);
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(drain(c), (vector<int>{2, 1}));
}
