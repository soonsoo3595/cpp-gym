#pragma once

// [02] explicit — 과제
// 공통 조건
// - TODO 는 두 종류다: 헤더 선언에 explicit 을 붙일지 정하기(이 헤더에서 고친다), src/ 의 함수 본문
// - explicit 을 붙이는 것 외에는 선언·데이터 멤버·inline 구현을 바꾸지 않는다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. TODO(선언): int 에서 암묵 변환되지 않는다. PlayerLevel(5) 같은 직접 초기화는 된다
class PlayerLevel
{
public:
    PlayerLevel(int value) : _value(value)
    {
    }

    int value() const
    {
        return _value;
    }

private:
    int _value;
};

// A2. TODO(선언): 문자열 리터럴과 string 에서 암묵 변환된다 (greet("Kim") 이 컴파일된다)
class PlayerName
{
public:
    PlayerName(const char* text) : _text(text)
    {
    }

    PlayerName(string text) : _text(move(text))
    {
    }

    const string& text() const
    {
        return _text;
    }

private:
    string _text;
};

inline string greet(const PlayerName& name)
{
    return "Hello, " + name.text();
}

// 바이트가 하나 이상이면 유효한 패킷
class Packet
{
public:
    Packet() = default;

    explicit Packet(vector<unsigned char> bytes) : _bytes(move(bytes))
    {
    }

    // A3. TODO(선언 + src): 유효하면 true
    // - if (packet), !packet, static_cast<bool>(packet) 로 쓸 수 있다
    // - bool 이나 int 변수에 암묵 변환되지 않는다 (bool b = packet; int n = packet; 은 컴파일되지 않는다)
    operator bool() const;

    size_t size() const
    {
        return _bytes.size();
    }

private:
    vector<unsigned char> _bytes;
};

// ---- B. 응용: 강한 타입 ID ----

// B1. TODO(선언): long long·int 에서 암묵 변환되지 않는다
class UserId
{
public:
    UserId(long long value) : _value(value)
    {
    }

    long long value() const
    {
        return _value;
    }

private:
    long long _value;
};

// B1. TODO(선언): long long·int 에서 암묵 변환되지 않는다. UserId 와도 서로 변환되지 않는다
class SessionId
{
public:
    SessionId(long long value) : _value(value)
    {
    }

    long long value() const
    {
        return _value;
    }

private:
    long long _value;
};

// 유저와 세션의 연결. 유저 번호가 0 이면 빈 핸들
class SessionHandle
{
public:
    SessionHandle() = default;

    SessionHandle(UserId user, SessionId session) : _user(user), _session(session)
    {
    }

    // B2. TODO(선언 + src): 유저 번호가 0 이 아니면 true. 조건은 A3 과 같다
    operator bool() const;

    UserId user() const
    {
        return _user;
    }

    SessionId session() const
    {
        return _session;
    }

private:
    UserId _user{0};
    SessionId _session{0};
};

class SessionTable
{
public:
    void bind(UserId user, SessionId session)
    {
        _sessions[user.value()] = session.value();
    }

    // 없으면 빈 핸들
    SessionHandle find(UserId user) const
    {
        const auto it = _sessions.find(user.value());
        if (it == _sessions.end())
        {
            return SessionHandle();
        }
        return SessionHandle(user, SessionId(it->second));
    }

private:
    map<long long, long long> _sessions;
};
