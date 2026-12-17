#pragma once

// [01] function-bind — 과제 (src/function_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - bind 로 만들라고 한 곳에서는 람다를 쓰지 않는다
// - 성능 요구 없음

// ---- 주어진 도구 ----

inline int multiply(int a, int b)
{
    return a * b;
}

inline int subtract(int a, int b)
{
    return a - b;
}

inline void add_to(int& total, int amount)
{
    total += amount;
}

// ---- A. 동작 익히기 ----

// A1. f 가 비어 있으면 fallback, 아니면 f(x)
int call_or(const function<int(int)>& f, int x, int fallback);

// A2. bind 로 만든다. 결과(x) == multiply(x, factor)
function<int(int)> make_multiplier(int factor);

// A3. bind 로 만든다. 결과(a, b) == subtract(b, a)
function<int(int, int)> make_reversed_minus();

// A4. bind 로 만든다. 결과(amount) 는 원본 total 에 add_to(total, amount)
// - total 은 결과를 부르는 동안 살아 있다 (호출자 책임)
function<void(int)> make_accumulator(int& total);

// ---- B. 응용: 패킷 핸들러 표 ----

using PacketHandler = function<void(const string&)>;

// 패킷 번호마다 핸들러 하나를 저장하고, 번호로 찾아 부른다
class PacketDispatcher
{
public:
    // B1. id 의 핸들러를 저장한다. 이미 있으면 바꾼다
    // - handler 가 비어 있으면 invalid_argument, 표는 그대로
    void set_handler(int id, PacketHandler handler);

    // B2. id 의 핸들러에 payload 를 넘겨 부르고 true
    // - id 가 없으면 아무것도 하지 않고 false
    // - 핸들러가 던진 예외는 그대로 밖으로 나간다
    bool dispatch(int id, const string& payload) const;

    size_t handler_count() const
    {
        return _handlers.size();
    }

private:
    unordered_map<int, PacketHandler> _handlers;
};

constexpr int kPacketChatGeneral = 1;  // 채널 0
constexpr int kPacketChatGuild = 2;    // 채널 1

class ChatRoom
{
public:
    // B3. bind 로 on_chat 을 두 번 등록한다
    // - kPacketChatGeneral → on_chat(0, payload), kPacketChatGuild → on_chat(1, payload)
    // - 호출된 on_chat 은 이 객체(복사본 아님)의 로그에 쌓여야 한다
    // - 이 객체는 dispatcher 보다 오래 산다 (호출자 책임)
    void register_to(PacketDispatcher& dispatcher);

    void on_chat(int channel, const string& text)
    {
        _log.push_back(to_string(channel) + ":" + text);
    }

    const vector<string>& log() const
    {
        return _log;
    }

private:
    vector<string> _log;
};
