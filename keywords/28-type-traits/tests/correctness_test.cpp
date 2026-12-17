// [28] type-traits — 정답 테스트

#include <gtest/gtest.h>

#include "type_traits_usage.hpp"

enum class Opcode : uint16_t
{
    Login = 0x0102,
    Move = 0x0A0B,
};

enum Color
{
    Red,
    Green
};

struct Position
{
    int32_t x;
    int32_t y;

    void serialize(Buffer& buffer) const
    {
        ::serialize(buffer, x);
        ::serialize(buffer, y);
    }
};

struct NoSerialize
{
    int value;
};

struct WrongSignature
{
    void serialize(int) const
    {
    }
};

// ---- A1. describe_type ----

TEST(DescribeType, Categories)
{
    EXPECT_EQ(describe_type<bool>(), "bool");
    EXPECT_EQ(describe_type<const bool&>(), "bool");
    EXPECT_EQ(describe_type<int>(), "integral");
    EXPECT_EQ(describe_type<const unsigned char>(), "integral");
    EXPECT_EQ(describe_type<double&&>(), "floating");
    EXPECT_EQ(describe_type<Opcode>(), "enum");
    EXPECT_EQ(describe_type<int*>(), "pointer");
    EXPECT_EQ(describe_type<const char* const&>(), "pointer");
    EXPECT_EQ(describe_type<string>(), "class");
    EXPECT_EQ(describe_type<int[3]>(), "other");
    EXPECT_EQ(describe_type<void>(), "other");
}

// ---- A2. BareType ----

TEST(BareType, StripsRefAndCv)
{
    EXPECT_TRUE((is_same<BareType<const int&>, int>::value));
    EXPECT_TRUE((is_same<BareType<volatile double&&>, double>::value));
    EXPECT_TRUE((is_same<BareType<const char*>, const char*>::value));  // 가리키는 쪽 const 는 최상위가 아니다
    EXPECT_TRUE((is_same<BareType<int* const>, int*>::value));
}

// ---- A3. max_of ----

TEST(MaxOf, CommonType)
{
    EXPECT_TRUE((is_same<decltype(max_of(3, 2.5)), double>::value));
    EXPECT_DOUBLE_EQ(max_of(3, 2.5), 3.0);
    EXPECT_DOUBLE_EQ(max_of(2, 2.5), 2.5);
    EXPECT_TRUE((is_same<decltype(max_of(1, 2LL)), long long>::value));
    EXPECT_EQ(max_of(7, 9LL), 9LL);
}

// ---- A4. to_underlying ----

TEST(ToUnderlying, EnumToValue)
{
    EXPECT_TRUE((is_same<decltype(to_underlying(Opcode::Login)), uint16_t>::value));
    EXPECT_EQ(to_underlying(Opcode::Move), 0x0A0B);
    EXPECT_TRUE((is_same<decltype(to_underlying(Green)), underlying_type<Color>::type>::value));
    EXPECT_EQ(to_underlying(Green), 1);
}

// ---- B2. HasSerialize ----

TEST(HasSerialize, Detection)
{
    EXPECT_TRUE(HasSerialize<Position>::value);
    EXPECT_FALSE(HasSerialize<NoSerialize>::value);
    EXPECT_FALSE(HasSerialize<WrongSignature>::value);
    EXPECT_FALSE(HasSerialize<int>::value);
    EXPECT_FALSE(HasSerialize<string>::value);
}

// ---- B1. serialize ----

TEST(Serialize, Arithmetic)
{
    Buffer buffer;
    serialize(buffer, int32_t{0x01020304});
    serialize(buffer, uint8_t{0xFF});
    serialize(buffer, true);
    EXPECT_EQ(buffer, (Buffer{0x04, 0x03, 0x02, 0x01, 0xFF, 0x01}));

    Buffer floating;
    serialize(floating, 1.0f);
    EXPECT_EQ(floating, (Buffer{0x00, 0x00, 0x80, 0x3F}));
}

TEST(Serialize, EnumUsesUnderlying)
{
    Buffer buffer;
    serialize(buffer, Opcode::Login);
    EXPECT_EQ(buffer, (Buffer{0x02, 0x01}));
}

TEST(Serialize, StringAndVector)
{
    Buffer buffer;
    serialize(buffer, string("hi"));
    serialize(buffer, vector<int16_t>{1, -1});
    EXPECT_EQ(buffer, (Buffer{0x02, 0x00, 'h', 'i', 0x02, 0x00, 0x01, 0x00, 0xFF, 0xFF}));
}

TEST(Serialize, MemberAndNested)
{
    Buffer buffer;
    serialize(buffer, vector<Position>{{1, 2}, {3, 4}});
    EXPECT_EQ(buffer, (Buffer{0x02, 0x00, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0}));

    Buffer names;
    serialize(names, vector<string>{"a", ""});
    EXPECT_EQ(names, (Buffer{0x02, 0x00, 0x01, 0x00, 'a', 0x00, 0x00}));
}

TEST(Serialize, LengthLimit)
{
    Buffer buffer;
    EXPECT_THROW(serialize(buffer, string(70000, 'x')), length_error);
    EXPECT_NO_THROW(serialize(buffer, string(65535, 'x')));
}

// ---- B3. read_pod ----

TEST(ReadPod, ReadsAndAdvances)
{
    const Buffer buffer = {0x04, 0x03, 0x02, 0x01, 0x0B, 0x0A, 0x07};
    size_t offset = 0;
    EXPECT_EQ(read_pod<int32_t>(buffer, offset), 0x01020304);
    EXPECT_EQ(offset, 4u);
    EXPECT_EQ(read_pod<Opcode>(buffer, offset), Opcode::Move);
    EXPECT_EQ(offset, 6u);
    EXPECT_THROW(read_pod<int16_t>(buffer, offset), out_of_range);
    EXPECT_EQ(offset, 6u);
    EXPECT_EQ(read_pod<uint8_t>(buffer, offset), 7);
    EXPECT_EQ(offset, 7u);
}

TEST(ReadPod, StructRoundTrip)
{
    Buffer buffer;
    serialize(buffer, Position{-5, 9});
    size_t offset = 0;
    ASSERT_EQ(buffer.size(), 8u);
    const Position read = read_pod<Position>(buffer, offset);
    EXPECT_EQ(read.x, -5);
    EXPECT_EQ(read.y, 9);
}
