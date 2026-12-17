#pragma once

// [16] stack — 과제 (A·B: src/stack_usage.cpp, C: src/my_stack.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 stack 으로 푼다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. (), [], {} 가 올바르게 짝지어졌으면 true. 괄호가 아닌 문자는 무시한다
bool is_balanced(const string& text);

// A2. 공백으로 나뉜 후위 표기식을 계산한다. 토큰: 정수(음수 포함), + - * /
// - 잘못된 식(피연산자 부족, 남는 피연산자, 모르는 토큰, 빈 식): invalid_argument
// - 0 으로 나누기: domain_error. 나눗셈은 C++ 정수 나눗셈
long long eval_postfix(const string& expression);

// A3. 각 날에 대해 더 따뜻한 날까지 며칠을 기다려야 하는지. 없으면 0. 단조 스택으로 O(N)
vector<int> days_until_warmer(const vector<int>& temperatures);

// ---- B. 응용: 되돌리기·다시 하기 ----

// 채팅 입력창처럼 끝에 쓰고 끝에서 지우는 편집기
// - 편집(type, erase) 은 _undo 에 쌓인다. 새 편집을 하면 _redo 는 비워진다
class TextEditor
{
public:
    // B1. text 를 끝에 붙인다. text 가 비었으면 아무것도 하지 않는다 (기록도 남기지 않는다)
    void type(const string& text);

    // B1. 끝에서 count 글자를 지운다 (남은 글자보다 많으면 전부). 지운 글자가 없으면 기록하지 않는다
    void erase(size_t count);

    // B2. 마지막 편집을 되돌리고 true. 되돌릴 것이 없으면 false
    bool undo();

    // B2. 마지막으로 되돌린 편집을 다시 하고 true. 없으면 false
    bool redo();

    const string& text() const
    {
        return _text;
    }

private:
    struct Edit
    {
        bool inserted;  // true: text 를 붙였다, false: text 를 지웠다
        string text;
    };

    string _text;
    stack<Edit> _undo;
    stack<Edit> _redo;
};

// ---- C. 직접 구현: MyStack ----

// 연결 노드 스택. _head 가 맨 위
template <typename T>
class MyStack
{
    struct Node
    {
        T value;
        unique_ptr<Node> next;
    };

public:
    MyStack() = default;

    // C1. 노드를 재귀 없이 하나씩 지운다 (원소가 백만 개여도 스택이 넘치지 않는다)
    ~MyStack();

    // C2. 위에 넣고, 위에서 뺀다. pop·top 의 전제: 비어 있지 않다
    void push(T value);
    void pop();
    T& top();
    const T& top() const;

    // C3. 복사는 같은 순서의 새 노드들. 복사 대입은 강한 예외 보장, a = a 는 바뀌지 않는다
    MyStack(const MyStack& other);
    MyStack& operator=(const MyStack& other);

    // C3. 이동은 노드를 넘겨받는다. other 는 빈 스택
    MyStack(MyStack&& other) noexcept;
    MyStack& operator=(MyStack&& other) noexcept;

    size_t size() const
    {
        return _size;
    }

    bool empty() const
    {
        return _size == 0;
    }

private:
    unique_ptr<Node> _head;
    size_t _size = 0;
};

#include "my_stack.hpp"
