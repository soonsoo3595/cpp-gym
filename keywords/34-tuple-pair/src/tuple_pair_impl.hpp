#pragma once

// [34] tuple-pair — B2·B3 구현 (include/tuple_pair.hpp 맨 끝에서 include 된다)
// index_sequence 를 받는 도우미 함수는 여기에 자유롭게 추가한다

template <typename F, typename... Args>
decltype(auto) DeferredCall<F, Args...>::invoke()
{
    // TODO: 구현하세요
    return 0;  // 임시 반환값 (구현하면 f 의 반환 타입이 된다)
}

template <typename... Ts>
string tuple_to_string(const tuple<Ts...>& values)
{
    // TODO: 구현하세요
    return {};  // 임시 반환값
}
