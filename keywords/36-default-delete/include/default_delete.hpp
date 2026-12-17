#pragma once

// [36] default-delete — 과제
// 이 키워드는 대부분 이 헤더의 선언에 = default / = delete 를 붙이는 것이 과제다. "// Ax:" 표시가 있는 곳만 고친다
// 본문이 필요한 것은 src/default_delete.cpp 의 TODO 를 구현한다
// 공통 조건
// - 표시가 없는 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 막을 것은 = delete 로 막는다 (private 에 선언만 두는 C++03 방식 금지)
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. 소켓 핸들 하나를 소유한다. 복사는 막고 이동은 허용한다
// - 이동하면 other 는 빈 핸들(-1)이 된다. 이동 대입은 원래 핸들을 먼저 닫는다
class SocketHandle
{
public:
    explicit SocketHandle(int id) : _id(id)
    {
    }

    ~SocketHandle()
    {
        close();
    }

    SocketHandle(const SocketHandle& other) : _id(other._id)  // A1: 복사를 막는다
    {
    }

    SocketHandle& operator=(const SocketHandle& other)  // A1: 복사를 막는다
    {
        _id = other._id;
        return *this;
    }

    // A1. 이동 생성자와 이동 대입 (src 에 구현)
    SocketHandle(SocketHandle&& other) noexcept;
    SocketHandle& operator=(SocketHandle&& other) noexcept;

    int id() const
    {
        return _id;
    }

    // 닫은 핸들 id 기록 (테스트용)
    static vector<int>& closed_ids()
    {
        static vector<int> ids;
        return ids;
    }

private:
    void close()
    {
        if (_id >= 0)
        {
            closed_ids().push_back(_id);
            _id = -1;
        }
    }

    int _id;
};

// A2. 기본 생성자를 = default 로 바꾼다. 그러면 Vec3{} 의 x, y, z 가 0 이 된다 (값 초기화)
struct Vec3
{
    Vec3()  // A2: = default 로 바꾼다
    {
    }

    Vec3(float vx, float vy, float vz) : x(vx), y(vy), z(vz)
    {
    }

    float x;
    float y;
    float z;
};

// A3. 음량은 int 로만 받는다. double, bool, char 로 부르면 컴파일 에러가 나게 막는다
class AudioMixer
{
public:
    void set_volume(int volume)
    {
        _volume = volume;
    }

    // A3: 여기에 막는 선언을 추가한다

    int volume() const
    {
        return _volume;
    }

private:
    int _volume = 0;
};

// A4. 소멸자를 직접 선언했기 때문에 이동 연산이 자동으로 생기지 않는다. 이동·복사 네 가지를 = default 로 되살린다
class CombatLog
{
public:
    CombatLog() = default;

    ~CombatLog()
    {
    }

    // A4: 여기에 네 가지를 추가한다

    void add(const string& line)
    {
        _lines.push_back(line);
    }

    const vector<string>& lines() const
    {
        return _lines;
    }

private:
    vector<string> _lines;
};

// A5. 바깥 string 을 가리키기만 하는 이름 참조. 임시 string 을 받으면 매달린 참조가 되므로 막는다
class NameRef
{
public:
    explicit NameRef(const string& name) : _name(&name)
    {
    }

    // A5: 임시를 받는 생성자를 막는다

    const string& get() const
    {
        return *_name;
    }

private:
    const string* _name;
};

// ---- B. 응용: 스택 전용 가드와 패킷 id ----

// B1. 범위 동안 프로파일 구간을 기록하는 가드. 범위에 묶여야 의미가 있으므로
// - 복사·이동을 모두 막는다
// - new 로 힙에 만들 수 없게 operator new / operator new[] 를 막는다
class ProfileScope
{
public:
    explicit ProfileScope(const string& name) : _name(name)
    {
        log().push_back("enter " + _name);
    }

    ~ProfileScope()
    {
        log().push_back("leave " + _name);
    }

    // B1: 여기에 막는 선언을 추가한다

    static vector<string>& log()
    {
        static vector<string> lines;
        return lines;
    }

private:
    string _name;
};

// B2. 패킷 id 는 uint16_t 만 받는다. int, size_t, char 등 다른 타입으로 부르면 컴파일 에러
// - 함수 템플릿을 = delete 로 선언해서 uint16_t 가 아닌 모든 타입을 막는다
// - 결과: 보낸 id 를 sent_ids() 에 기록한다 (src 에 구현)
void send_packet(uint16_t id);
// B2: 여기에 막는 선언을 추가한다

vector<uint16_t>& sent_ids();
