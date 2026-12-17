// [29] template-specialization — 정답 테스트

#include <gtest/gtest.h>

#include "specialization.hpp"

// ---- A1·A2. TypeName ----

TEST(TypeName, FullSpecialization)
{
    EXPECT_EQ(TypeName<int>::name(), "int");
    EXPECT_EQ(TypeName<double>::name(), "double");
    EXPECT_EQ(TypeName<bool>::name(), "bool");
    EXPECT_EQ(TypeName<string>::name(), "string");
    EXPECT_EQ(TypeName<float>::name(), "unknown");
}

TEST(TypeName, PartialSpecialization)
{
    EXPECT_EQ(TypeName<int*>::name(), "int*");
    EXPECT_EQ(TypeName<double**>::name(), "double**");
    EXPECT_EQ(TypeName<vector<int>>::name(), "vector<int>");
    EXPECT_EQ(TypeName<vector<string*>>::name(), "vector<string*>");
    EXPECT_EQ(TypeName<vector<vector<bool>>*>::name(), "vector<vector<bool>>*");
    EXPECT_EQ(TypeName<vector<float>>::name(), "vector<unknown>");
}

// ---- A3. Fibonacci ----

TEST(Fibonacci, CompileTime)
{
    EXPECT_EQ((integral_constant<unsigned long long, Fibonacci<0>::value>::value), 0u);
    EXPECT_EQ((integral_constant<unsigned long long, Fibonacci<1>::value>::value), 1u);
    EXPECT_EQ((integral_constant<unsigned long long, Fibonacci<10>::value>::value), 55u);
    EXPECT_EQ((integral_constant<unsigned long long, Fibonacci<90>::value>::value), 2880067194370816120ULL);
}

// ---- A4. RemoveAllPointers ----

TEST(RemoveAllPointers, Recursive)
{
    EXPECT_TRUE((is_same<RemoveAllPointers<int>::type, int>::value));
    EXPECT_TRUE((is_same<RemoveAllPointers<int***>::type, int>::value));
    EXPECT_TRUE((is_same<RemoveAllPointers<const char* const*>::type, const char>::value));
    EXPECT_TRUE((is_same<RemoveAllPointers<int* volatile>::type, int>::value));
}

// ---- B1. hash<ItemKey> ----

TEST(ItemKeyHash, WorksInUnorderedMap)
{
    unordered_map<ItemKey, int> stock;
    stock[{100, 0}] = 5;
    stock[{100, 1}] = 2;
    stock[{200, 0}] = 9;
    EXPECT_EQ(stock.size(), 3u);
    EXPECT_EQ((stock[{100, 1}]), 2);
}

TEST(ItemKeyHash, MixesBothFields)
{
    const hash<ItemKey> hasher;
    set<size_t> hashes;
    for (int item = 0; item < 100; ++item)
    {
        for (int enhance = 0; enhance < 10; ++enhance)
        {
            hashes.insert(hasher(ItemKey{item, enhance}));
        }
    }
    EXPECT_GE(hashes.size(), 990u);  // 1000 개 중 거의 모두 달라야 한다
    EXPECT_NE(hasher(ItemKey{1, 2}), hasher(ItemKey{2, 1}));
}

// ---- B2. PacketTraits ----

TEST(PacketTraits, CompileTimeIds)
{
    EXPECT_EQ((integral_constant<uint16_t, PacketTraits<LoginPacket>::id>::value), 1);
    EXPECT_EQ((integral_constant<uint16_t, PacketTraits<MovePacket>::id>::value), 2);
    EXPECT_EQ((integral_constant<uint16_t, PacketTraits<ChatPacket>::id>::value), 3);

    const PacketHeader header = make_header(MovePacket{1, 2});
    EXPECT_EQ(header.id, 2);
    EXPECT_EQ(header.name, "Move");
    EXPECT_EQ(make_header(ChatPacket{"hi"}).name, "Chat");
    EXPECT_EQ(make_header(LoginPacket{"kim"}).name, "Login");
}

// ---- B3. parse_value ----

TEST(ParseValue, Specializations)
{
    EXPECT_EQ(parse_value<int>("42"), 42);
    EXPECT_EQ(parse_value<int>("-7"), -7);
    EXPECT_DOUBLE_EQ(parse_value<double>("0.25"), 0.25);
    EXPECT_TRUE(parse_value<bool>("true"));
    EXPECT_FALSE(parse_value<bool>("false"));
    EXPECT_EQ(parse_value<string>("Asia-1 server"), "Asia-1 server");
}

TEST(ParseValue, Errors)
{
    EXPECT_THROW(parse_value<int>("42x"), invalid_argument);
    EXPECT_THROW(parse_value<int>(""), invalid_argument);
    EXPECT_THROW(parse_value<double>("fast"), invalid_argument);
    EXPECT_THROW(parse_value<bool>("yes"), invalid_argument);
    EXPECT_THROW(parse_value<bool>("True"), invalid_argument);
}
