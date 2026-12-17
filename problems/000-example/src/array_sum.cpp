// [000] 예제 문제의 구현.
// 파이프라인 검증용 예제라서 유일하게 구현까지 완성된 상태로 둔다.
// (다른 문제의 src/ 는 "// TODO: 구현하세요" 스텁으로 시작하고 학습자가 직접 작성한다)

#include "array_sum.hpp"

long long sum(const vector<int>& values) noexcept
{
    // int로 누적하면 오버플로(정의되지 않은 동작)가 날 수 있으므로 64비트로 누적한다.
    long long total = 0;
    for (const int value : values)
    {
        total += value;
    }
    return total;
}

long long range_sum(const vector<int>& values, size_t first, size_t last)
{
    if (first > last || last > values.size())
    {
        throw out_of_range("range_sum: 구간 [first, last)가 배열 범위를 벗어났습니다");
    }
    long long total = 0;
    for (size_t i = first; i < last; ++i)
    {
        total += values[i];
    }
    return total;
}
