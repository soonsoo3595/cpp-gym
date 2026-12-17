// [08] move semantics — 정답 테스트

#include <gtest/gtest.h>

#include "move_usage.hpp"

static ByteBuffer make_buffer(initializer_list<unsigned char> bytes)
{
    const vector<unsigned char> raw(bytes);
    return ByteBuffer(raw.data(), raw.size());
}

static vector<unsigned char> bytes_of(const ByteBuffer& buffer)
{
    return vector<unsigned char>(buffer.data(), buffer.data() + buffer.size());
}

// SSO 에 들어가지 않을 만큼 긴 문자열 (이동이면 버퍼 주소가 그대로다)
static string long_text(char c)
{
    return string(64, c);
}

// ---- A1. append_moved ----

TEST(AppendMoved, MovesAllInOrder)
{
    vector<string> dest = {long_text('a')};
    vector<string> source = {long_text('b'), long_text('c')};
    const char* bufferB = source[0].data();
    const char* bufferC = source[1].data();

    append_moved(dest, source);

    ASSERT_EQ(dest.size(), 3u);
    EXPECT_EQ(dest[1], long_text('b'));
    EXPECT_EQ(dest[2], long_text('c'));
    EXPECT_EQ(dest[1].data(), bufferB);
    EXPECT_EQ(dest[2].data(), bufferC);
    EXPECT_TRUE(source.empty());
}

TEST(AppendMoved, EmptySourceAndSelf)
{
    vector<string> dest = {"x"};
    vector<string> source;
    append_moved(dest, source);
    EXPECT_EQ(dest, vector<string>{"x"});

    append_moved(dest, dest);
    EXPECT_EQ(dest, vector<string>{"x"});
}

// ---- A2. NameTag ----

TEST(NameTag, SetNameMovesArgument)
{
    NameTag tag;
    string name = long_text('n');
    const char* buffer = name.data();
    tag.set_name(move(name));
    EXPECT_EQ(tag.name(), long_text('n'));
    EXPECT_EQ(tag.name().data(), buffer);
}

TEST(NameTag, ReleaseNameMovesOutAndClears)
{
    NameTag tag;
    tag.set_name(long_text('r'));
    const char* buffer = tag.name().data();

    const string released = tag.release_name();
    EXPECT_EQ(released, long_text('r'));
    EXPECT_EQ(released.data(), buffer);
    EXPECT_EQ(tag.name(), "");
}

// ---- A3. pop_longest ----

TEST(PopLongest, MovesOutFirstLongest)
{
    vector<string> words = {"ab", long_text('x'), "c", long_text('y')};
    const char* buffer = words[1].data();

    const string longest = pop_longest(words);
    EXPECT_EQ(longest, long_text('x'));
    EXPECT_EQ(longest.data(), buffer);
    EXPECT_EQ(words, (vector<string>{"ab", "c", long_text('y')}));
}

TEST(PopLongest, EmptyThrows)
{
    vector<string> words;
    EXPECT_THROW(pop_longest(words), out_of_range);

    vector<string> one = {""};
    EXPECT_EQ(pop_longest(one), "");
    EXPECT_TRUE(one.empty());
}

// ---- B1. 이동 생성자 ----

TEST(ByteBuffer, MoveConstructorStealsPointer)
{
    ByteBuffer source = make_buffer({1, 2, 3});
    const unsigned char* address = source.data();

    const ByteBuffer moved(move(source));
    EXPECT_EQ(moved.data(), address);
    EXPECT_EQ(bytes_of(moved), (vector<unsigned char>{1, 2, 3}));
    EXPECT_EQ(source.data(), nullptr);
    EXPECT_EQ(source.size(), 0u);
}

TEST(ByteBuffer, MoveIsNoexcept)
{
    EXPECT_TRUE(is_nothrow_move_constructible<ByteBuffer>::value);
    EXPECT_TRUE(is_nothrow_move_assignable<ByteBuffer>::value);
}

// ---- B2. 이동 대입 ----

TEST(ByteBuffer, MoveAssignmentStealsAndReleasesOld)
{
    ByteBuffer target = make_buffer({9, 9});
    ByteBuffer source = make_buffer({4, 5, 6});
    const unsigned char* address = source.data();

    target = move(source);
    EXPECT_EQ(target.data(), address);
    EXPECT_EQ(bytes_of(target), (vector<unsigned char>{4, 5, 6}));
    EXPECT_EQ(source.data(), nullptr);
    EXPECT_EQ(source.size(), 0u);
}  // 원래 {9, 9} 를 해제하지 않으면 누수 검사가 실패한다

TEST(ByteBuffer, SelfMoveAssignmentKeepsContent)
{
    ByteBuffer buffer = make_buffer({7, 8});
    const unsigned char* address = buffer.data();
    ByteBuffer& alias = buffer;
    buffer = move(alias);
    EXPECT_EQ(buffer.data(), address);
    EXPECT_EQ(bytes_of(buffer), (vector<unsigned char>{7, 8}));
}

// ---- B3. swap ----

TEST(ByteBuffer, SwapExchangesPointers)
{
    ByteBuffer a = make_buffer({1});
    ByteBuffer b = make_buffer({2, 3});
    const unsigned char* addressA = a.data();
    const unsigned char* addressB = b.data();

    a.swap(b);
    EXPECT_EQ(a.data(), addressB);
    EXPECT_EQ(b.data(), addressA);
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(b.size(), 1u);
}

// ---- B4. 복사 대입 ----

TEST(ByteBuffer, CopyAssignmentMakesIndependentCopy)
{
    ByteBuffer target = make_buffer({0});
    const ByteBuffer source = make_buffer({1, 2, 3});

    target = source;
    EXPECT_EQ(bytes_of(target), bytes_of(source));
    EXPECT_NE(target.data(), source.data());

    target.data()[0] = 42;
    EXPECT_EQ(source.data()[0], 1);
}

TEST(ByteBuffer, CopyAssignmentFromEmptyAndSelf)
{
    ByteBuffer target = make_buffer({1, 2});
    target = ByteBuffer();
    EXPECT_EQ(target.size(), 0u);
    EXPECT_EQ(target.data(), nullptr);

    ByteBuffer buffer = make_buffer({5, 6});
    const ByteBuffer& alias = buffer;
    buffer = alias;
    EXPECT_EQ(bytes_of(buffer), (vector<unsigned char>{5, 6}));
}

// ---- B5. SendQueue ----

TEST(SendQueue, PushAndPopWithoutCopy)
{
    SendQueue queue;
    ByteBuffer first = make_buffer({1});
    ByteBuffer second = make_buffer({2, 2});
    const unsigned char* firstAddress = first.data();
    const unsigned char* secondAddress = second.data();

    queue.push(move(first));
    queue.push(move(second));
    EXPECT_EQ(queue.size(), 2u);
    EXPECT_EQ(first.data(), nullptr);

    const ByteBuffer out1 = queue.pop_front();
    const ByteBuffer out2 = queue.pop_front();
    EXPECT_EQ(out1.data(), firstAddress);
    EXPECT_EQ(out2.data(), secondAddress);
    EXPECT_EQ(queue.size(), 0u);
}

TEST(SendQueue, GrowthKeepsBuffers)
{
    SendQueue queue;
    vector<const unsigned char*> addresses;
    for (int i = 0; i < 100; ++i)
    {
        ByteBuffer buffer(16);
        buffer.data()[0] = static_cast<unsigned char>(i);
        addresses.push_back(buffer.data());
        queue.push(move(buffer));
    }
    for (int i = 0; i < 100; ++i)
    {
        const ByteBuffer out = queue.pop_front();
        ASSERT_EQ(out.data(), addresses[static_cast<size_t>(i)]) << i;  // 재할당 때 복사되면 주소가 바뀐다
        EXPECT_EQ(out.data()[0], i);
    }
}

TEST(SendQueue, PopEmptyThrows)
{
    SendQueue queue;
    EXPECT_THROW(queue.pop_front(), out_of_range);
}
