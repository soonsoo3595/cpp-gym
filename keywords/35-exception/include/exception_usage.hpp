#pragma once

// [35] exception — 과제 (src/exception_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다. 단 A4 는 이 헤더의 선언을 고친다
// - 실패는 예외로 알린다. 오류 코드·bool 반환으로 바꾸지 않는다
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. text 를 1 이상의 int 로. 숫자가 아니거나 뒤에 다른 글자가 있으면 invalid_argument,
//     int 범위 밖이거나 1 미만이면 out_of_range. 메시지에 text 를 넣는다
int parse_positive(const string& text);

// A2. 설정 파일 오류. what() 은 "line N: message" (N 은 line)
class ConfigError : public runtime_error
{
public:
    ConfigError(int line, const string& message);

    int line() const
    {
        return _line;
    }

private:
    int _line;
};

// A3. work 를 실행하고 무엇이 던져졌는지 문자열로
// - 아무것도 안 던지면 "ok"
// - ConfigError: "config:<line>", invalid_argument: "invalid:<what>",
//   그 밖의 exception: "error:<what>", exception 이 아닌 것: "unknown"
string classify(const function<void()>& work);

// A4. 이동 생성자에 noexcept 를 붙인다 (선언만 고친다. 본문은 그대로)
// - vector 가 늘어날 때 noexcept 가 아닌 이동은 쓰지 않고 복사한다
class Packet
{
public:
    explicit Packet(size_t size) : _bytes(size)
    {
    }

    Packet(const Packet& other) : _bytes(other._bytes)
    {
        ++copies();
    }

    Packet(Packet&& other) : _bytes(move(other._bytes))  // A4: 여기
    {
    }

    Packet& operator=(const Packet&) = default;
    Packet& operator=(Packet&&) = default;

    size_t size() const
    {
        return _bytes.size();
    }

    static int& copies()
    {
        static int count = 0;
        return count;
    }

private:
    vector<uint8_t> _bytes;
};

// ---- B. 응용: 인벤토리 트랜잭션과 거래 롤백 ----

struct Item
{
    string name;
    int weight;
};

class InventoryFull : public runtime_error
{
public:
    InventoryFull() : runtime_error("inventory full")
    {
    }
};

// 무게 한도가 있는 인벤토리 (AI 구현 + B1)
class Inventory
{
public:
    explicit Inventory(int capacity) : _capacity(capacity)
    {
    }

    // 넣는다. 무게 합이 capacity 를 넘으면 InventoryFull (그대로)
    void add(const Item& item)
    {
        if (_weight + item.weight > _capacity)
        {
            throw InventoryFull();
        }
        _items.push_back(item);
        _weight += item.weight;
    }

    // 이름이 같은 첫 아이템을 꺼낸다. 없으면 invalid_argument
    Item take(const string& name)
    {
        const auto it = find_if(_items.begin(), _items.end(), [&name](const Item& i) { return i.name == name; });
        if (it == _items.end())
        {
            throw invalid_argument("no item: " + name);
        }
        Item item = *it;
        _items.erase(it);
        _weight -= item.weight;
        return item;
    }

    // B1. items 를 모두 넣는다. 강한 보장: 하나라도 실패하면 인벤토리는 호출 전과 같다
    void add_all(const vector<Item>& items);

    const vector<Item>& items() const
    {
        return _items;
    }

    int weight() const
    {
        return _weight;
    }

private:
    int _capacity;
    int _weight = 0;
    vector<Item> _items;
};

// 범위를 벗어날 때 action 을 한 번 부르는 RAII 객체 (롤백용)
class ScopeGuard
{
public:
    // B2. action 을 저장한다
    explicit ScopeGuard(function<void()> action);

    // B2. dismiss 하지 않았으면 action 을 부른다. action 의 예외는 밖으로 내보내지 않는다 (삼킨다)
    ~ScopeGuard();

    // B2. 이후 action 을 부르지 않는다 (작업이 성공해 롤백이 필요 없을 때)
    void dismiss();

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

private:
    function<void()> _action;
    bool _active = true;
};

// B3. from 에서 item_name 을 꺼내 to 에 넣는다. to 가 가득 차서 실패하면 꺼낸 아이템을 from 에 되돌리고 예외를 다시 던진다
// - 되돌리기는 ScopeGuard 로 한다 (try/catch 로 직접 되돌리지 않는다)
// - 없는 아이템이면 invalid_argument (양쪽 그대로)
void trade(Inventory& from, Inventory& to, const string& item_name);
