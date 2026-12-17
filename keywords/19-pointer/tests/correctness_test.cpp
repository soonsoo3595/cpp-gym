// [19] pointer — 정답 테스트

#include <gtest/gtest.h>

#include "pointer_usage.hpp"

static Node* make_list(initializer_list<int> values)
{
    Node* head = nullptr;
    Node** tail = &head;
    for (int v : values)
    {
        *tail = new Node{v, nullptr};
        tail = &(*tail)->next;
    }
    return head;
}

static vector<int> take_values(Node* head)
{
    vector<int> out;
    while (head != nullptr)
    {
        out.push_back(head->value);
        Node* next = head->next;
        delete head;
        head = next;
    }
    return out;
}

// ---- A1. sum_range ----

TEST(SumRange, PointerArithmetic)
{
    const int data[] = {1, 2, 3, 4, 5};
    EXPECT_EQ(sum_range(data, data + 5), 15);
    EXPECT_EQ(sum_range(data + 1, data + 3), 5);
    EXPECT_EQ(sum_range(data, data), 0);
    const int big[] = {2000000000, 2000000000};
    EXPECT_EQ(sum_range(big, big + 2), 4000000000LL);
}

// ---- A2. find_value ----

TEST(FindValue, ReturnsWritablePointer)
{
    int data[] = {5, 7, 7, 9};
    int* found = find_value(data, 4, 7);
    ASSERT_EQ(found, data + 1);
    *found = 70;
    EXPECT_EQ(data[1], 70);
    EXPECT_EQ(find_value(data, 4, 8), nullptr);
    EXPECT_EQ(find_value(data, 0, 5), nullptr);
}

// ---- A3. count_words ----

TEST(CountWords, CString)
{
    EXPECT_EQ(count_words("hello world"), 2u);
    EXPECT_EQ(count_words("  lead and trail  "), 3u);
    EXPECT_EQ(count_words("one"), 1u);
    EXPECT_EQ(count_words(""), 0u);
    EXPECT_EQ(count_words("    "), 0u);
    EXPECT_EQ(count_words(nullptr), 0u);
}

// ---- A4. remove_all ----

TEST(RemoveAll, RemovesHeadMiddleTail)
{
    Node* head = make_list({3, 1, 3, 2, 3});
    remove_all(&head, 3);
    EXPECT_EQ(take_values(head), (vector<int>{1, 2}));
}  // delete 하지 않으면 누수 검사가 실패한다

TEST(RemoveAll, RemovesEverythingOrNothing)
{
    Node* all = make_list({4, 4, 4});
    remove_all(&all, 4);
    EXPECT_EQ(all, nullptr);
    EXPECT_TRUE(take_values(all).empty());

    Node* none = make_list({1, 2});
    remove_all(&none, 9);
    EXPECT_EQ(take_values(none), (vector<int>{1, 2}));

    Node* empty = nullptr;
    remove_all(&empty, 1);
    EXPECT_EQ(empty, nullptr);
}

// ---- B1. find_op ----

TEST(FindOp, FunctionPointers)
{
    EXPECT_EQ(find_op("+"), &add_op);
    EXPECT_EQ(find_op("-"), &sub_op);
    EXPECT_EQ(find_op("*"), &mul_op);
    EXPECT_EQ(find_op("/"), nullptr);
    const BinaryOp op = find_op("-");
    ASSERT_NE(op, nullptr);
    EXPECT_EQ(op(10, 4), 6);
}

// ---- B2. find_action ----

TEST(FindAction, MemberFunctionPointers)
{
    EXPECT_TRUE(find_action("heal") == &Character::heal);
    EXPECT_TRUE(find_action("damage") == &Character::damage);
    EXPECT_TRUE(find_action("exp") == &Character::gain_exp);
    EXPECT_TRUE(find_action("fly") == nullptr);
}

// ---- B3. run_command ----

TEST(RunCommand, Dispatches)
{
    Character hero;
    EXPECT_TRUE(run_command(hero, "damage 30"));
    EXPECT_TRUE(run_command(hero, "heal 5"));
    EXPECT_TRUE(run_command(hero, "exp 120"));
    EXPECT_EQ(hero.hp(), 75);
    EXPECT_EQ(hero.exp(), 120);
}

TEST(RunCommand, RejectsBadCommands)
{
    Character hero;
    EXPECT_FALSE(run_command(hero, "fly 10"));
    EXPECT_FALSE(run_command(hero, "heal"));
    EXPECT_FALSE(run_command(hero, "heal ten"));
    EXPECT_FALSE(run_command(hero, ""));
    EXPECT_EQ(hero.hp(), 100);
}
