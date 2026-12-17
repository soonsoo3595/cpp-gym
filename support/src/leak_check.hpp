#pragma once

// 현재 해제되지 않은 operator new 할당 개수.
// CPPGYM_LEAK_CHECK 빌드(Debug)에서만 정의된다.
long long cppgym_live_allocations();
