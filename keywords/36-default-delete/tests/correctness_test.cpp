// [36] default-delete — 정답 테스트

#include <gtest/gtest.h>

#include "default_delete.hpp"

// "이 식이 컴파일되는가"를 확인하는 도우미 (삭제된 함수는 후보에서 걸러지지 않고 고른 뒤 에러가 되므로 SFINAE 로 잡힌다)
template <typename... Ts>
struct MakeVoid
{
    using type = void;
};

template <typename T, typename Arg, typename = void>
struct CanSetVolume : false_type
{
};

template <typename T, typename Arg>
struct CanSetVolume<T, Arg, typename MakeVoid<decltype(declval<T&>().set_volume(declval<Arg>()))>::type> : true_type
{
};

template <typename Arg, typename = void>
struct CanSendPacket : false_type
{
};

template <typename Arg>
struct CanSendPacket<Arg, typename MakeVoid<decltype(send_packet(declval<Arg>()))>::type> : true_type
{
};

template <typename T, typename = void>
struct CanNew : false_type
{
};

template <typename T>
struct CanNew<T, typename MakeVoid<decltype(new T(declval<string>()))>::type> : true_type
{
};

// ---- A1. SocketHandle ----

TEST(SocketHandle, CopyDeletedMoveAllowed)
{
    EXPECT_FALSE(is_copy_constructible<SocketHandle>::value);
    EXPECT_FALSE(is_copy_assignable<SocketHandle>::value);
    EXPECT_TRUE(is_nothrow_move_constructible<SocketHandle>::value);
    EXPECT_TRUE(is_nothrow_move_assignable<SocketHandle>::value);
}

TEST(SocketHandle, MoveTransfersOwnership)
{
    SocketHandle::closed_ids().clear();
    {
        SocketHandle a(7);
        SocketHandle b(move(a));
        EXPECT_EQ(a.id(), -1);
        EXPECT_EQ(b.id(), 7);

        SocketHandle c(9);
        c = move(b);
        EXPECT_EQ(b.id(), -1);
        EXPECT_EQ(c.id(), 7);
        EXPECT_EQ(SocketHandle::closed_ids(), (vector<int>{9}));  // 이동 대입이 원래 핸들 9 를 닫았다
    }
    EXPECT_EQ(SocketHandle::closed_ids(), (vector<int>{9, 7}));  // 7 은 한 번만 닫힌다
}

// ---- A2. Vec3 ----

TEST(Vec3, DefaultedConstructorValueInitializes)
{
    EXPECT_TRUE(is_trivially_default_constructible<Vec3>::value);
    alignas(Vec3) unsigned char storage[sizeof(Vec3)];
    memset(storage, 0xAB, sizeof(storage));
    const Vec3* v = new (storage) Vec3{};
    EXPECT_EQ(v->x, 0.0f);
    EXPECT_EQ(v->y, 0.0f);
    EXPECT_EQ(v->z, 0.0f);
}

// ---- A3. AudioMixer ----

TEST(AudioMixer, OnlyInt)
{
    EXPECT_TRUE((CanSetVolume<AudioMixer, int>::value));
    EXPECT_FALSE((CanSetVolume<AudioMixer, double>::value));
    EXPECT_FALSE((CanSetVolume<AudioMixer, bool>::value));
    EXPECT_FALSE((CanSetVolume<AudioMixer, char>::value));
    AudioMixer mixer;
    mixer.set_volume(70);
    EXPECT_EQ(mixer.volume(), 70);
}

// ---- A4. CombatLog ----

TEST(CombatLog, MoveRestored)
{
    EXPECT_TRUE(is_copy_constructible<CombatLog>::value);
    EXPECT_TRUE(is_nothrow_move_constructible<CombatLog>::value);

    CombatLog log;
    log.add("hit 10");
    log.add("crit 25");
    const string* first = &log.lines()[0];
    CombatLog moved(move(log));
    ASSERT_EQ(moved.lines().size(), 2u);
    EXPECT_EQ(&moved.lines()[0], first);  // 복사였다면 주소가 다르다
    CombatLog copy(moved);
    EXPECT_EQ(copy.lines(), moved.lines());
}

// ---- A5. NameRef ----

TEST(NameRef, RejectsTemporaries)
{
    EXPECT_TRUE((is_constructible<NameRef, const string&>::value));
    EXPECT_TRUE((is_constructible<NameRef, string&>::value));
    EXPECT_FALSE((is_constructible<NameRef, string&&>::value));
    EXPECT_FALSE((is_constructible<NameRef, string>::value));
    const string name = "boss";
    const NameRef ref(name);
    EXPECT_EQ(&ref.get(), &name);
}

// ---- B1. ProfileScope ----

TEST(ProfileScope, StackOnly)
{
    EXPECT_FALSE(is_copy_constructible<ProfileScope>::value);
    EXPECT_FALSE(is_move_constructible<ProfileScope>::value);
    EXPECT_FALSE(is_copy_assignable<ProfileScope>::value);
    EXPECT_FALSE(CanNew<ProfileScope>::value);

    ProfileScope::log().clear();
    {
        ProfileScope outer("frame");
        {
            ProfileScope inner("physics");
        }
    }
    EXPECT_EQ(ProfileScope::log(), (vector<string>{"enter frame", "enter physics", "leave physics", "leave frame"}));
}

// ---- B2. send_packet ----

TEST(SendPacket, OnlyUint16)
{
    EXPECT_TRUE(CanSendPacket<uint16_t>::value);
    EXPECT_TRUE(CanSendPacket<uint16_t&>::value);
    EXPECT_FALSE(CanSendPacket<int>::value);
    EXPECT_FALSE(CanSendPacket<size_t>::value);
    EXPECT_FALSE(CanSendPacket<char>::value);
    EXPECT_FALSE(CanSendPacket<uint8_t>::value);

    sent_ids().clear();
    const uint16_t login = 0x0102;
    send_packet(login);
    EXPECT_EQ(sent_ids(), (vector<uint16_t>{0x0102}));
}
