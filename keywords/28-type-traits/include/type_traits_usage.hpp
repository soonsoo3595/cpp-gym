#pragma once

// [28] type-traits — 과제 (src/type_traits_impl.hpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 타입 판단은 <type_traits> 로 한다. 고르기는 enable_if (SFINAE) 또는 태그 디스패치로 한다
// - 반환 타입이나 템플릿 매개변수를 고쳐야 하는 과제는 선언과 정의가 src/type_traits_impl.hpp 에 함께 있다
//   스텁의 반환 타입·시그니처는 임시이니 고친다 (이름과 매개변수 순서는 그대로)
// - 도우미 템플릿은 src/type_traits_impl.hpp 에 자유롭게 추가한다
// - 바이트 순서는 리틀 엔디언 (Windows x86/x64)
// - 성능 요구 없음

// ---- A. 동작 익히기 (모두 src/type_traits_impl.hpp) ----

// A1. describe_type<T>(): 참조와 const/volatile 을 뗀 뒤 아래 순서로 처음 맞는 것
//     bool → "bool", 정수 → "integral", 실수 → "floating", 열거형 → "enum", 포인터 → "pointer",
//     클래스 → "class", 그 밖 → "other"
// A2. BareType<T>: T 에서 참조와 최상위 const/volatile 을 뗀 타입 (별칭 템플릿)
// A3. max_of(a, b): 둘 중 큰 값을 두 타입의 common_type 으로 (max_of(3, 2.5) 는 double 3.0)
// A4. to_underlying(e): 열거형 값을 그 바탕 타입의 값으로. 열거형이 아니면 후보에서 빠진다 (enable_if)

// ---- B. 응용: 패킷 직렬화 ----

using Buffer = vector<uint8_t>;

// B1. serialize(buffer, value): value 를 buffer 끝에 붙인다. 타입에 따라 고른다
//     - 산술 타입: 메모리 바이트 그대로 (sizeof 만큼)
//     - 열거형: 바탕 타입 값으로 (A4)
//     - string: 길이(uint16_t) 다음 글자들
//     - vector<T>: 개수(uint16_t) 다음 원소마다 serialize
//     - 멤버 함수 void serialize(Buffer&) const 가 있는 클래스: 그 멤버를 부른다 (B2)
//     - 길이·개수가 uint16_t 를 넘으면 length_error
// B2. HasSerialize<T>::value: T 에 위 멤버 함수가 있으면 true (검출 관용구. void_t 는 직접 만든다)
// B3. read_pod<T>(buffer, offset): offset 부터 sizeof(T) 바이트를 T 로 읽고 offset 을 그만큼 옮긴다
//     - T 가 trivially copyable 이 아니면 static_assert 로 컴파일 에러
//     - 남은 바이트가 모자라면 out_of_range (offset 그대로)

#include "type_traits_impl.hpp"
