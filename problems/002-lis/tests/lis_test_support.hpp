#pragma once

// [002] LIS — 정답·성능 테스트가 같이 쓰는 도우미

// candidate 가 values 의 부분 수열인가 (순서를 지키며 골라낸 것인가)
inline bool is_subsequence_of(const vector<int>& candidate, const vector<int>& values)
{
    size_t next = 0;
    for (int value : values)
    {
        if (next < candidate.size() && candidate[next] == value)
        {
            ++next;
        }
    }
    return next == candidate.size();
}

inline bool is_strictly_increasing(const vector<int>& sequence)
{
    return adjacent_find(sequence.begin(), sequence.end(), greater_equal<int>()) == sequence.end();
}

// block_count 개의 블록, 블록 b 는 값 b*size+size-1 ... b*size 를 내림차순으로 담는다 → LIS =
// block_count 값은 넓은 범위(음수 포함)로 늘린다
inline vector<int> descending_blocks(size_t block_count, size_t block_size)
{
    vector<int> values;
    values.reserve(block_count * block_size);
    for (size_t b = 0; b < block_count; ++b)
    {
        for (size_t i = block_size; i > 0; --i)
        {
            const long long rank = static_cast<long long>(b * block_size + i - 1);
            values.push_back(static_cast<int>(rank * 2000 - 1000000000));
        }
    }
    return values;
}

// 0, 1, ..., size-1 을 repeat 번 반복 → LIS = size, 비감소 = size + repeat - 1
inline vector<int> repeated_ascending(size_t repeat, size_t size)
{
    vector<int> values;
    values.reserve(repeat * size);
    for (size_t r = 0; r < repeat; ++r)
    {
        for (size_t i = 0; i < size; ++i)
        {
            values.push_back(static_cast<int>(i));
        }
    }
    return values;
}
