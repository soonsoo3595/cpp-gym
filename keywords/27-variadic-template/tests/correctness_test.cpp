// [27] variadic-template — 정답 테스트

#include <gtest/gtest.h>

#include "variadic_template.hpp"

// 어떤 생성자로 만들어졌는지 기록한다
struct Widget
{
    Widget() : how("default")
    {
    }

    Widget(const string& name) : how("lvalue " + name)
    {
    }

    Widget(string&& name) : how("rvalue " + name)
    {
    }

    Widget(const string& name, unique_ptr<int> payload) : how("pair " + name + " " + to_string(*payload))
    {
    }

    string how;
};

class Monster : public Entity
{
public:
    Monster(string name, unique_ptr<int> loot) : _name(move(name)), _loot(move(loot))
    {
    }

    string kind() const override
    {
        return "monster " + _name;
    }

    int loot() const
    {
        return *_loot;
    }

private:
    string _name;
    unique_ptr<int> _loot;
};

class Npc : public Entity
{
public:
    explicit Npc(const string& line) : _line(line)
    {
    }

    string kind() const override
    {
        return "npc";
    }

private:
    string _line;
};

// ---- A1. count_args ----

TEST(CountArgs, Sizeof)
{
    EXPECT_EQ(count_args(), 0u);
    EXPECT_EQ(count_args(1, "two", 3.0), 3u);
    EXPECT_EQ((integral_constant<size_t, count_args(1, 2)>::value), 2u);
}

// ---- A2. sum_all ----

TEST(SumAll, LeftToRightType)
{
    EXPECT_EQ(sum_all(5), 5);
    EXPECT_EQ(sum_all(1, 2, 3, 4), 10);
    EXPECT_DOUBLE_EQ(sum_all(1, 2.5), 3.5);
    EXPECT_TRUE((is_same<decltype(sum_all(1, 2.5)), double>::value));
    EXPECT_TRUE((is_same<decltype(sum_all(1, 2LL)), long long>::value));
    EXPECT_EQ(sum_all(string("a"), "b", "c"), "abc");
}

// ---- A3. make_object ----

TEST(MakeObject, PerfectForwarding)
{
    string name = "orc";
    EXPECT_EQ(make_object<Widget>()->how, "default");
    EXPECT_EQ(make_object<Widget>(name)->how, "lvalue orc");
    EXPECT_EQ(make_object<Widget>(string("elf"))->how, "rvalue elf");
    EXPECT_EQ(make_object<Widget>(name, make_unique<int>(7))->how, "pair orc 7");
    EXPECT_EQ(name, "orc");
}

// ---- A4. call_for_each ----

TEST(CallForEach, InOrderWithValueCategory)
{
    vector<string> log;
    const auto record = [&log](const string& s) { log.push_back("L:" + s); };
    EXPECT_EQ(call_for_each(record, string("a"), "b", string("c")), 3u);
    EXPECT_EQ(log, (vector<string>{"L:a", "L:b", "L:c"}));
    EXPECT_EQ(call_for_each(record), 0u);

    struct Sink
    {
        vector<string>* out;
        void operator()(const string& s) const
        {
            out->push_back("copy " + s);
        }
        void operator()(string&& s) const
        {
            out->push_back("move " + s);
        }
    };
    vector<string> sinkLog;
    string kept = "x";
    call_for_each(Sink{&sinkLog}, kept, string("y"));
    EXPECT_EQ(sinkLog, (vector<string>{"copy x", "move y"}));
}

// ---- B1. format_log ----

TEST(FormatLog, ReplacesPlaceholders)
{
    EXPECT_EQ(format_log("{} hit {} for {}", "orc", "bob", 12), "orc hit bob for 12");
    EXPECT_EQ(format_log("dead={} hp={}", true, 0.5), "dead=true hp=0.5");
    EXPECT_EQ(format_log("no args"), "no args");
    EXPECT_EQ(format_log("{}{}", 1, 2), "12");
}

TEST(FormatLog, CountMismatch)
{
    EXPECT_THROW(format_log("{} {}", 1), invalid_argument);
    EXPECT_THROW(format_log("{}", 1, 2), invalid_argument);
    EXPECT_THROW(format_log("none", 1), invalid_argument);
}

// ---- B2. World::spawn ----

TEST(WorldSpawn, ForwardsAndOwns)
{
    World world;
    Monster* orc = world.spawn<Monster>("orc", make_unique<int>(50));
    ASSERT_NE(orc, nullptr);
    EXPECT_EQ(orc->loot(), 50);

    const string line = "hello";
    Npc* npc = world.spawn<Npc>(line);
    ASSERT_NE(npc, nullptr);

    ASSERT_EQ(world.size(), 2u);
    EXPECT_EQ(world.at(0).kind(), "monster orc");
    EXPECT_EQ(world.at(1).kind(), "npc");
    EXPECT_EQ(&world.at(0), orc);
}

// ---- B3. Signal::emit ----

TEST(Signal, AllSlotsGetSameValue)
{
    Signal<string> onChat;
    vector<string> received;
    onChat.connect([&received](string text) { received.push_back(text); });
    onChat.connect([&received](string text) { received.push_back(text); });
    EXPECT_EQ(onChat.emit(string("hello")), 2u);  // rvalue 를 넘겨도 둘 다 "hello"
    EXPECT_EQ(received, (vector<string>{"hello", "hello"}));
}

TEST(Signal, MultipleArgsAndNoSlots)
{
    Signal<int, const string&> onDamaged;
    EXPECT_EQ(onDamaged.emit(10, "orc"), 0u);
    int total = 0;
    string last;
    onDamaged.connect([&](int amount, const string& who) {
        total += amount;
        last = who;
    });
    EXPECT_EQ(onDamaged.emit(10, "orc"), 1u);
    EXPECT_EQ(onDamaged.emit(5, string("elf")), 1u);
    EXPECT_EQ(total, 15);
    EXPECT_EQ(last, "elf");
}
