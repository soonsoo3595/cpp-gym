#pragma once

// [08] move semantics — 과제 (src/move_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 테스트는 data() 주소로 이동인지 복사인지 확인한다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. source 의 문자열을 순서대로 dest 끝으로 이동하고 source 를 비운다
// - dest.insert 와 make_move_iterator 로 한 번에 넣는다. 원소별 반복문 금지
// - dest 와 source 가 같은 객체면 아무것도 하지 않는다
void append_moved(vector<string>& dest, vector<string>& source);

class NameTag
{
public:
    // A2. name 을 _name 으로 이동한다 (값으로 받아 이동하는 sink 매개변수)
    void set_name(string name);

    // A2. _name 을 이동해서 돌려준다. 돌려준 뒤 name() == ""
    string release_name();

    const string& name() const
    {
        return _name;
    }

private:
    string _name;
};

// A3. 가장 긴 문자열을 이동해서 돌려주고 words 에서 지운다
// - 길이가 같으면 가장 앞의 것. 나머지 순서 유지
// - words 가 비었으면 out_of_range
string pop_longest(vector<string>& words);

// ---- B. 응용: 송신 버퍼와 송신 큐 ----

// new[] / delete[] 로 직접 관리하는 바이트 버퍼
// - 빈 버퍼: _data == nullptr, _size == 0
class ByteBuffer
{
public:
    ByteBuffer() = default;

    // 0으로 채운 size 바이트
    explicit ByteBuffer(size_t size) : _data(size > 0 ? new unsigned char[size]() : nullptr), _size(size)
    {
    }

    // bytes 의 size 바이트를 복사한다
    ByteBuffer(const unsigned char* bytes, size_t size) : ByteBuffer(size)
    {
        if (size > 0)
        {
            memcpy(_data, bytes, size);
        }
    }

    ByteBuffer(const ByteBuffer& other) : ByteBuffer(other._data, other._size)
    {
    }

    ~ByteBuffer()
    {
        delete[] _data;
    }

    // B1. 할당·복사 없이 other 의 포인터를 넘겨받는다. other 는 빈 버퍼가 된다
    ByteBuffer(ByteBuffer&& other) noexcept;

    // B2. 할당·복사 없이 other 의 포인터를 넘겨받고 원래 버퍼는 해제한다. other 는 빈 버퍼가 된다
    // - a = move(a) 는 a 를 바꾸지 않는다
    ByteBuffer& operator=(ByteBuffer&& other) noexcept;

    // B3. 할당·복사 없이 내용을 맞바꾼다
    void swap(ByteBuffer& other) noexcept;

    // B4. 복사 대입. 강한 예외 보장: 할당이 실패하면 *this 는 그대로
    // - 복사 생성자로 사본을 만든 뒤 swap 한다 (copy-and-swap)
    // - a = a 는 a 를 바꾸지 않는다 (내용)
    ByteBuffer& operator=(const ByteBuffer& other);

    size_t size() const
    {
        return _size;
    }

    unsigned char* data()
    {
        return _data;
    }

    const unsigned char* data() const
    {
        return _data;
    }

private:
    unsigned char* _data = nullptr;
    size_t _size = 0;
};

// 보낼 버퍼를 순서대로 모아 둔다
class SendQueue
{
public:
    // B5. buffer 를 끝에 이동해서 넣는다 (바이트를 복사하지 않는다)
    void push(ByteBuffer&& buffer);

    // B5. 맨 앞 버퍼를 이동해서 꺼낸다 (바이트를 복사하지 않는다). 비었으면 out_of_range
    ByteBuffer pop_front();

    size_t size() const
    {
        return _buffers.size();
    }

private:
    vector<ByteBuffer> _buffers;
};
