#pragma once

// [14] unordered-map — C. MyHashMap 구현 (include/unordered_map_usage.hpp 맨 끝에서 include 된다)

template <typename K, typename V, typename Hash>
bool MyHashMap<K, V, Hash>::insert_or_assign(const K& key, const V& value)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

template <typename K, typename V, typename Hash>
V* MyHashMap<K, V, Hash>::find(const K& key)
{
    // TODO: 구현하세요
    return nullptr;  // 임시 반환값
}

template <typename K, typename V, typename Hash>
const V* MyHashMap<K, V, Hash>::find(const K& key) const
{
    // TODO: 구현하세요
    return nullptr;  // 임시 반환값
}

template <typename K, typename V, typename Hash>
bool MyHashMap<K, V, Hash>::erase(const K& key)
{
    // TODO: 구현하세요
    return false;  // 임시 반환값
}

template <typename K, typename V, typename Hash>
void MyHashMap<K, V, Hash>::reserve(size_t count)
{
    // TODO: 구현하세요
}

template <typename K, typename V, typename Hash>
V& MyHashMap<K, V, Hash>::operator[](const K& key)
{
    // TODO: 구현하세요
    // 임시 반환값: 참조를 돌려줘야 해서 static 객체를 둔다. 구현할 때 지운다
    static V placeholder{};
    return placeholder;
}
