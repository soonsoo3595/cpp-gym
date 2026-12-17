#pragma once

// [06] smart-pointer — 과제 (src/smart_pointer_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - new / delete 를 직접 쓰지 않는다 (make_unique, make_shared 를 쓴다)
// - 성능 요구 없음

// ---- 주어진 도구 ----

struct Item
{
    explicit Item(string itemName) : name(move(itemName))
    {
    }

    string name;
};

// 옛 C 라이브러리 연결 API. 열린 연결 수를 센다
struct LegacyConnection
{
    int id;
};

inline int& legacy_open_count()
{
    static int count = 0;
    return count;
}

inline LegacyConnection* legacy_connect(int id)
{
    ++legacy_open_count();
    return new LegacyConnection{id};
}

inline void legacy_disconnect(LegacyConnection* connection)
{
    --legacy_open_count();
    delete connection;
}

// ---- A. 동작 익히기 ----

// A1. make_unique 로 name 을 가진 Item 을 만든다
unique_ptr<Item> make_item(string name);

// A2. from[index] 의 소유권을 to 의 끝으로 옮기고 from 에서 그 자리를 지운다 (나머지 순서 유지)
// - Item 객체는 새로 만들지 않는다 (같은 주소)
// - index >= from.size() 이면 out_of_range, 둘 다 그대로
void transfer_item(vector<unique_ptr<Item>>& from, size_t index, vector<unique_ptr<Item>>& to);

// A3. legacy_connect(id) 의 결과를 소유하고, 소멸할 때 legacy_disconnect 를 부르는 unique_ptr
using ConnectionPtr = unique_ptr<LegacyConnection, void (*)(LegacyConnection*)>;
ConnectionPtr open_connection(int id);

// ---- B. 응용: 리소스 캐시와 파티 ----

struct Texture
{
    explicit Texture(string textureName) : name(move(textureName))
    {
    }

    string name;
};

// 같은 이름의 텍스처를 쓰는 곳이 하나라도 있으면 같은 객체를 나눠 쓴다
// 아무도 쓰지 않으면 캐시가 붙잡지 않아서 해제된다
class TextureCache
{
public:
    // B1. name 의 텍스처를 돌려준다
    // - 살아 있는 텍스처가 있으면 그것 (load_count 그대로)
    // - 없거나 이미 해제됐으면 make_shared 로 새로 만들어 저장하고 _loadCount 를 1 늘린다
    shared_ptr<Texture> get(const string& name);

    // B2. 해제된 텍스처의 항목을 지우고 지운 수를 돌려준다
    size_t purge();

    int load_count() const
    {
        return _loadCount;
    }

    size_t entry_count() const
    {
        return _entries.size();
    }

private:
    unordered_map<string, weak_ptr<Texture>> _entries;
    int _loadCount = 0;
};

class Party;

class Member
{
public:
    explicit Member(string memberName) : _name(move(memberName))
    {
    }

    const string& name() const
    {
        return _name;
    }

    // B4. 속한 파티의 이름. 파티가 없거나 이미 해제됐으면 ""
    string party_name() const;

private:
    friend class Party;
    string _name;
    weak_ptr<Party> _party;
};

// 파티는 멤버를 소유하고, 멤버는 파티를 소유하지 않고 가리킨다
// 파티는 반드시 make_shared<Party> 로 만든다
class Party : public enable_shared_from_this<Party>
{
public:
    explicit Party(string partyName) : _name(move(partyName))
    {
    }

    // B3. member 를 멤버 목록에 넣고 member->_party 가 이 파티를 가리키게 한다
    void add(shared_ptr<Member> member);

    const string& name() const
    {
        return _name;
    }

    size_t size() const
    {
        return _members.size();
    }

private:
    string _name;
    vector<shared_ptr<Member>> _members;
};
