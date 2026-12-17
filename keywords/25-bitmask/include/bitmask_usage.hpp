#pragma once

// [25] bitmask — 과제 (src/bitmask_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 비트 연산(&, |, ^, ~, <<, >>)과 bitset 으로 푼다. 비트마다 bool 을 담는 vector·배열로 옮기지 않는다
// - index 는 0 이 가장 낮은 비트. 전제: index < 64
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. index 번째 비트가 1 인가 / 1 로 / 0 으로 / 뒤집기
bool has_bit(uint64_t mask, unsigned index);
uint64_t set_bit(uint64_t mask, unsigned index);
uint64_t clear_bit(uint64_t mask, unsigned index);
uint64_t toggle_bit(uint64_t mask, unsigned index);

// A2. bitset. 1 인 비트 수
size_t count_bits(uint64_t mask);

// A3. 가장 낮은 1 비트만 남긴 값. 0 이면 0 (x & 음수 x)
uint64_t lowest_bit(uint64_t mask);

// A4. bitset::to_string. 아래 width 비트를 "0101" 형태로 (높은 비트가 왼쪽). 전제: 1 <= width <= 32
string to_binary(uint32_t value, size_t width);

// ---- B. 응용: 슬롯 비트맵과 파티 역할 ----

// 64 칸 슬롯 할당기 (인벤토리 칸, 오브젝트 풀, 채널 번호 등). 비트 1 이 사용 중
class SlotAllocator
{
public:
    // B1. 가장 낮은 번호의 빈 슬롯을 사용 중으로 바꾸고 그 번호. 가득 찼으면 -1
    // - 빈 슬롯은 ~_used 의 가장 낮은 1 비트다 (모든 칸을 차례로 보지 않는다)
    int acquire();

    // B2. 슬롯을 비운다. 이미 비었거나 index >= 64 면 false
    bool release(unsigned index);

    // B3. 사용 중인 슬롯 수
    size_t used_count() const;

    bool is_used(unsigned index) const
    {
        return index < 64 && ((_used >> index) & 1u) != 0;
    }

private:
    uint64_t _used = 0;
};

// 역할 비트
const uint32_t kTank = 1u << 0;
const uint32_t kHealer = 1u << 1;
const uint32_t kDealer = 1u << 2;
const uint32_t kSupport = 1u << 3;

// B4. 후보마다 맡을 수 있는 역할 비트가 있다. required 역할을 모두 채우는 가장 적은 인원 수. 불가능하면 -1
// - 후보 부분집합을 비트마스크(0 ~ 2^N - 1)로 돌며 역할을 OR 해 본다. required 가 0 이면 0
// - 전제: candidates.size() <= 16
int min_party_size(const vector<uint32_t>& candidates, uint32_t required);
