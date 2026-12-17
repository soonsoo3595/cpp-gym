#pragma once

// [12] vector — 과제 (A·B: src/vector_usage.cpp, C: src/my_vector.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 vector 와 <algorithm> 으로 푼다
// - 성능 요구 없음

struct Monster
{
    int id;
    int hp;
};

// ---- A. 동작 익히기 ----

// A1. 0, 1, ..., n-1 을 담은 벡터. 처음에 reserve(n) 을 한 번 해서 재할당 없이 채운다 (결과의 capacity() == n)
vector<int> make_ids(size_t n);

// A2. hp <= 0 인 몬스터를 지운다 (나머지 순서 유지). erase + remove_if 한 번
void remove_dead(vector<Monster>& monsters);

// A3. 정렬된 values 에 value 를 정렬 순서를 지키며 넣는다. 같은 값이 있으면 그 뒤에. upper_bound + insert
void insert_sorted(vector<int>& values, int value);

// A4. index 의 원소를 O(1) 로 지운다. 마지막 원소를 그 자리로 옮기고 pop_back (순서는 바뀌어도 된다)
// - index >= size() 이면 out_of_range
void swap_remove(vector<int>& values, size_t index);

// ---- B. 응용: 순회 중 추가 ----

// B1. hp > 50 인 몬스터마다 {id + 1000, hp / 2} 인 분열체를 끝에 추가한다
// - 처음에 있던 몬스터만 검사한다 (새로 추가한 분열체는 다시 분열하지 않는다)
// - 순회하면서 push_back 한다. 반복자·참조가 무효화되지 않게 쓴다
// - 결과 순서: 원래 몬스터들, 그 뒤에 원래 순서대로 분열체
void split_strong(vector<Monster>& monsters);

// ---- C. 직접 구현: MyVector ----

// 동적 배열. 메모리는 operator new / operator delete 로 받고, 원소는 placement new 로 만들고 소멸자를 직접 부른다
// - 빈 벡터: _data == nullptr, _size == 0, _capacity == 0
// - 크기를 늘릴 때: 용량이 0 이면 1, 아니면 2배
// - 원소를 옮길 때 이동 생성자가 noexcept 면 이동, 아니면 복사 (move_if_noexcept)
template <typename T>
class MyVector
{
public:
    MyVector() = default;

    // C1. 원소를 모두 소멸시키고 메모리를 돌려준다
    ~MyVector();

    // C2. 복사: 원소를 하나씩 복사한다. 결과의 capacity() == size()
    MyVector(const MyVector& other);
    // C2. 복사 대입: 강한 예외 보장. a = a 는 바뀌지 않는다
    MyVector& operator=(const MyVector& other);
    // C2. 이동: 메모리를 넘겨받는다. other 는 빈 벡터
    MyVector(MyVector&& other) noexcept;
    MyVector& operator=(MyVector&& other) noexcept;

    // C3. new_capacity <= capacity() 면 아무것도 하지 않는다. 아니면 정확히 new_capacity 만큼 다시 잡는다
    void reserve(size_t new_capacity);

    // C4. 끝에 추가한다. value 가 이 벡터의 원소여도 맞게 동작한다 (v.push_back(v[0]))
    void push_back(const T& value);
    void push_back(T&& value);

    // C4. args 로 끝에 원소를 직접 만들고 그 참조를 돌려준다
    template <typename... Args>
    T& emplace_back(Args&&... args);

    // C5. 마지막 원소를 소멸시킨다. 전제: 비어 있지 않다
    void pop_back();

    // C5. 원소를 모두 소멸시킨다. 용량은 그대로
    void clear() noexcept;

    // C5. 범위 검사. index >= size() 면 out_of_range
    T& at(size_t index);
    const T& at(size_t index) const;

    size_t size() const noexcept
    {
        return _size;
    }

    size_t capacity() const noexcept
    {
        return _capacity;
    }

    bool empty() const noexcept
    {
        return _size == 0;
    }

    T* data() noexcept
    {
        return _data;
    }

    const T* data() const noexcept
    {
        return _data;
    }

    T& operator[](size_t index)
    {
        return _data[index];
    }

    const T& operator[](size_t index) const
    {
        return _data[index];
    }

    T* begin() noexcept
    {
        return _data;
    }

    T* end() noexcept
    {
        return _data + _size;
    }

    const T* begin() const noexcept
    {
        return _data;
    }

    const T* end() const noexcept
    {
        return _data + _size;
    }

private:
    T* _data = nullptr;
    size_t _size = 0;
    size_t _capacity = 0;
};

#include "my_vector.hpp"
