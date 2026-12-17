#pragma once

// [13] list — 과제 (A·B: src/list_usage.cpp, C: src/my_list.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - A·B 는 list 의 멤버 함수로 푼다 (list 를 vector 로 옮겨서 처리하지 않는다)
// - 성능 요구 없음

struct Buff
{
    string name;
    int expires_at;
};

// ---- A. 동작 익히기 ----

// A1. it 이 가리키는 원소를 맨 앞으로 옮긴다. 원소를 복사·재할당하지 않는다 (splice)
// - 옮긴 뒤에도 it 은 같은 원소를 가리킨다
void move_to_front(list<int>& values, list<int>::iterator it);

// A2. expires_at <= now 인 버프를 지운다 (remove_if 멤버 함수)
void remove_expired(list<Buff>& buffs, int now);

// A3. 정렬된 두 리스트를 a 로 합친다. b 는 빈다. 같은 값은 a 의 원소가 앞 (merge 멤버 함수)
void merge_sorted(list<int>& a, list<int>& b);

// ---- B. 응용: LRU 캐시 ----

// 최근에 쓴 것부터 capacity 개까지만 보관하는 캐시
// - _items: 앞쪽이 가장 최근에 쓴 항목
// - _index: 키 → _items 안의 위치 (list 의 반복자는 다른 원소를 넣고 빼도 무효화되지 않는다)
class LruCache
{
public:
    explicit LruCache(size_t capacity) : _capacity(capacity)
    {
    }

    // B1. key 가 있으면 out 에 값을 넣고 그 항목을 가장 최근으로 옮긴 뒤 true. 없으면 false (out 그대로)
    // - O(1). 항목을 옮길 때 splice 를 쓴다
    bool get(int key, string& out);

    // B2. key 의 값을 넣거나 바꾸고 가장 최근으로 만든다
    // - 새 키를 넣어 capacity 를 넘으면 가장 오래 쓰지 않은 항목을 지운다
    // - capacity == 0 이면 아무것도 저장하지 않는다
    // - O(1)
    void put(int key, string value);

    size_t size() const
    {
        return _items.size();
    }

    // 가장 최근 것부터의 키 목록 (테스트용)
    vector<int> keys_by_recency() const
    {
        vector<int> keys;
        for (const auto& item : _items)
        {
            keys.push_back(item.first);
        }
        return keys;
    }

private:
    using Item = pair<int, string>;

    size_t _capacity;
    list<Item> _items;
    unordered_map<int, list<Item>::iterator> _index;
};

// ---- C. 직접 구현: MyList ----

// 더미 노드(_sentinel)를 둔 원형 이중 연결 리스트
// - 빈 리스트: _sentinel.prev == _sentinel.next == &_sentinel
// - begin() 은 _sentinel.next, end() 는 &_sentinel
// - 노드는 new ValueNode 로 만들고 delete 로 지운다
template <typename T>
class MyList
{
    struct Node
    {
        Node* prev;
        Node* next;
    };

    struct ValueNode : Node
    {
        template <typename U>
        explicit ValueNode(U&& v) : Node{nullptr, nullptr}, value(forward<U>(v))
        {
        }

        T value;
    };

public:
    template <bool IsConst>
    class Iterator
    {
    public:
        using Reference = typename conditional<IsConst, const T&, T&>::type;

        Iterator() = default;

        explicit Iterator(Node* node) : _node(node)
        {
        }

        // iterator → const_iterator 변환 (IsConst == false 일 때는 복사 생성자)
        Iterator(const Iterator<false>& other) : _node(other.node())  // NOLINT(google-explicit-constructor)
        {
        }

        Reference operator*() const
        {
            return static_cast<ValueNode*>(_node)->value;
        }

        Iterator& operator++()
        {
            _node = _node->next;
            return *this;
        }

        Iterator& operator--()
        {
            _node = _node->prev;
            return *this;
        }

        bool operator==(const Iterator& other) const
        {
            return _node == other._node;
        }

        bool operator!=(const Iterator& other) const
        {
            return _node != other._node;
        }

        Node* node() const
        {
            return _node;
        }

    private:
        Node* _node = nullptr;
    };

    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;

    MyList()
    {
        _sentinel.prev = &_sentinel;
        _sentinel.next = &_sentinel;
    }

    // C1. 모든 노드를 지운다
    ~MyList();
    // C1. 모든 노드를 지우고 빈 리스트가 된다
    void clear() noexcept;

    // C2. 앞·뒤에 넣고 뺀다. pop 의 전제: 비어 있지 않다
    void push_back(const T& value);
    void push_front(const T& value);
    void pop_back();
    void pop_front();

    // C3. pos 앞에 value 를 넣고 새 원소의 반복자를 돌려준다
    iterator insert(const_iterator pos, const T& value);
    // C3. pos 의 원소를 지우고 그다음 원소의 반복자를 돌려준다. 전제: pos != end()
    iterator erase(const_iterator pos);

    // C4. 복사는 원소를 하나씩 복사한다. 복사 대입은 강한 예외 보장, a = a 는 바뀌지 않는다
    MyList(const MyList& other);
    MyList& operator=(const MyList& other);
    // C4. 이동은 노드를 다시 잇는다 (노드를 새로 만들지 않는다). other 는 빈 리스트
    MyList(MyList&& other) noexcept;
    MyList& operator=(MyList&& other) noexcept;

    // C5. other 의 it 원소 노드를 떼어 이 리스트의 pos 앞에 잇는다. O(1), 노드를 새로 만들지 않는다
    // - other 와 *this 가 같은 리스트여도 된다
    void splice(const_iterator pos, MyList& other, const_iterator it);

    size_t size() const noexcept
    {
        return _size;
    }

    bool empty() const noexcept
    {
        return _size == 0;
    }

    iterator begin() noexcept
    {
        return iterator(_sentinel.next);
    }

    iterator end() noexcept
    {
        return iterator(&_sentinel);
    }

    const_iterator begin() const noexcept
    {
        return const_iterator(_sentinel.next);
    }

    const_iterator end() const noexcept
    {
        return const_iterator(const_cast<Node*>(&_sentinel));
    }

    T& front()
    {
        return *begin();
    }

    T& back()
    {
        return *(--end());
    }

private:
    Node _sentinel;
    size_t _size = 0;
};

#include "my_list.hpp"
