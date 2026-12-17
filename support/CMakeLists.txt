# 모든 문제의 테스트 실행 파일에 링크되는 공용 지원 코드
#   - gtest main (테스트가 하나도 없으면 실패 처리, Windows 콘솔 UTF-8)
#   - 테스트별 메모리 누수 검사 (Debug 빌드, Sanitizer 빌드 제외)
#   - 성능 측정 도우미 cppgym/perf.hpp
#   - 모든 소스에 강제 포함되는 공용 헤더 cppgym/common.hpp (표준 헤더 전체 + using namespace std;)
#
# operator new/delete 교체가 확실히 링크되도록 정적 라이브러리가 아닌 OBJECT 라이브러리로 만든다.
add_library(cppgym_test_support OBJECT
    src/test_main.cpp
    src/leak_check.cpp
    src/perf.cpp)

target_include_directories(cppgym_test_support PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cppgym_test_support PUBLIC GTest::gtest Threads::Threads)

if(NOT CPPGYM_SANITIZE)
    target_compile_definitions(cppgym_test_support PRIVATE
        $<$<CONFIG:Debug>:CPPGYM_LEAK_CHECK=1>)
endif()

cppgym_set_common_options(cppgym_test_support)
