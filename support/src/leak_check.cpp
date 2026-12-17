// 전역 operator new/delete를 교체해 살아 있는 할당 개수를 센다.
// test_main.cpp의 리스너가 테스트 시작·끝의 개수를 비교해 메모리 누수를 잡는다.
//
// MSVC의 AddressSanitizer는 LeakSanitizer를 지원하지 않으므로 Debug 빌드에서 이 방식으로 누수를
// 잡는다. (Sanitizer 빌드에서는 ASan의 new/delete 검사를 가리지 않도록 끈다)

#if defined(CPPGYM_LEAK_CHECK)

#include "leak_check.hpp"

#include <atomic>
#include <cstddef>
#include <cstdlib>
#include <new>

namespace
{
std::atomic<long long> g_live_allocations{0};

void* allocate(std::size_t size)
{
    if (size == 0)
    {
        size = 1;
    }
    for (;;)
    {
        if (void* p = std::malloc(size))
        {
            g_live_allocations.fetch_add(1, std::memory_order_relaxed);
            return p;
        }
        std::new_handler handler = std::get_new_handler();
        if (handler == nullptr)
        {
            throw std::bad_alloc();
        }
        handler();
    }
}

void deallocate(void* p) noexcept
{
    if (p != nullptr)
    {
        g_live_allocations.fetch_sub(1, std::memory_order_relaxed);
        std::free(p);
    }
}

}  // namespace

long long cppgym_live_allocations()
{
    return g_live_allocations.load(std::memory_order_relaxed);
}

// ---- 일반 할당 ----
void* operator new(std::size_t size)
{
    return allocate(size);
}
void* operator new[](std::size_t size)
{
    return allocate(size);
}
void* operator new(std::size_t size, const std::nothrow_t& /*tag*/) noexcept
{
    try
    {
        return allocate(size);
    }
    catch (...)
    {
        return nullptr;
    }
}
void* operator new[](std::size_t size, const std::nothrow_t& /*tag*/) noexcept
{
    try
    {
        return allocate(size);
    }
    catch (...)
    {
        return nullptr;
    }
}

void operator delete(void* p) noexcept
{
    deallocate(p);
}
void operator delete[](void* p) noexcept
{
    deallocate(p);
}
void operator delete(void* p, std::size_t /*size*/) noexcept
{
    deallocate(p);
}
void operator delete[](void* p, std::size_t /*size*/) noexcept
{
    deallocate(p);
}
void operator delete(void* p, const std::nothrow_t& /*tag*/) noexcept
{
    deallocate(p);
}
void operator delete[](void* p, const std::nothrow_t& /*tag*/) noexcept
{
    deallocate(p);
}

#endif  // CPPGYM_LEAK_CHECK
