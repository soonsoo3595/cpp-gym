#pragma once

// [40] iterator — 템플릿 구현 (include/iterator_usage.hpp 맨 끝에서 include 된다)
// 태그를 받는 도우미 오버로드는 여기에 추가한다

template <typename Iterator>
typename iterator_traits<Iterator>::value_type middle_value(Iterator first, Iterator last)
{
    // TODO: 구현하세요
    return typename iterator_traits<Iterator>::value_type{};  // 임시 반환값
}

template <typename Iterator>
string iterator_kind(Iterator it)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
