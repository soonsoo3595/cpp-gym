# cpp-gym 공용 CMake 함수

set(CPPGYM_COMMON_HEADER "${CMAKE_CURRENT_LIST_DIR}/../support/include/cppgym/common.hpp")
get_filename_component(CPPGYM_COMMON_HEADER "${CPPGYM_COMMON_HEADER}" ABSOLUTE)

# 레포 공통 컴파일 옵션을 적용한다. (GoogleTest 등 외부 코드에는 적용하지 않는다)
#   - 경고=에러 (C4100 "참조되지 않은 매개변수"는 끈다: 스텁에서 매개변수 이름을 그대로 두기 위해)
#   - 공용 헤더 cppgym/common.hpp 강제 포함 (표준 헤더 전체 + using namespace std;)
function(cppgym_set_common_options target)
    target_compile_options(${target} PRIVATE /W4 /WX /wd4100 /permissive- "/FI${CPPGYM_COMMON_HEADER}")
endfunction()

# 문제(problems/<id>) 또는 키워드(keywords/<id>) 하나를 빌드 타깃으로 등록한다.
# problems/<id>/CMakeLists.txt 에서는 cppgym_add_problem(),
# keywords/<id>/CMakeLists.txt 에서는 cppgym_add_keyword() 를 호출한다 (인자는 같다).
#
#   cppgym_add_problem(
#       [SOURCES   <파일>...]   # 기본값: src/*.cpp
#       [LIBRARIES <타깃>...]   # 추가로 링크할 타깃 (예: 이전 문제 재사용 004-memory-pool_impl)
#   )
#
# 만들어지는 타깃 (<id> = 폴더 이름, 예: 001-dynamic-array / 키워드는 keyword-01-atomic)
#   <id>_impl              학습자 구현 (src/). .cpp가 없으면 헤더 전용 INTERFACE 라이브러리
#   <id>_correctness_test  tests/correctness_test.cpp → 실행 파일 correctness_test
#   <id>_performance_test  tests/performance_test.cpp → 실행 파일 performance_test
#
# include/ 와 src/ 는 모두 include 경로에 들어간다.
# (템플릿 문제는 include/<주제>.hpp 끝에서 src/<주제>_impl.hpp 를 include 한다)
function(cppgym_add_problem)
    cppgym_add_exercise_(problems ${ARGN})
endfunction()

function(cppgym_add_keyword)
    cppgym_add_exercise_(keywords ${ARGN})
endfunction()

function(cppgym_add_exercise_ category)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "SOURCES;LIBRARIES")

    get_filename_component(folder "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    if(category STREQUAL "keywords")
        if(NOT folder MATCHES "^[0-9][0-9]-[a-z0-9]+(-[a-z0-9]+)*$")
            message(FATAL_ERROR
                "키워드 폴더 이름은 <2자리 번호>-<kebab-case 키워드> 여야 합니다: ${folder}")
        endif()
        # 문제와 타깃 이름이 겹치지 않도록 접두사를 붙인다 (scripts/submit.ps1 과 같은 규칙)
        set(id "keyword-${folder}")
    else()
        if(NOT folder MATCHES "^[0-9][0-9][0-9]-[a-z0-9]+(-[a-z0-9]+)*$")
            message(FATAL_ERROR
                "문제 폴더 이름은 <3자리 번호>-<kebab-case 주제명> 이어야 합니다: ${folder}")
        endif()
        set(id "${folder}")
    endif()

    if(ARG_SOURCES)
        set(sources ${ARG_SOURCES})
    else()
        file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
    endif()

    set(impl ${id}_impl)
    if(sources)
        add_library(${impl} STATIC ${sources})
        target_include_directories(${impl} PUBLIC
            "${CMAKE_CURRENT_SOURCE_DIR}/include"
            "${CMAKE_CURRENT_SOURCE_DIR}/src")
        target_link_libraries(${impl} PUBLIC Threads::Threads ${ARG_LIBRARIES})
        cppgym_set_common_options(${impl})
    else()
        add_library(${impl} INTERFACE)
        target_include_directories(${impl} INTERFACE
            "${CMAKE_CURRENT_SOURCE_DIR}/include"
            "${CMAKE_CURRENT_SOURCE_DIR}/src")
        target_link_libraries(${impl} INTERFACE Threads::Threads ${ARG_LIBRARIES})
    endif()

    foreach(kind IN ITEMS correctness performance)
        set(test_source "${CMAKE_CURRENT_SOURCE_DIR}/tests/${kind}_test.cpp")
        if(NOT EXISTS "${test_source}")
            continue()
        endif()

        set(test_target ${id}_${kind}_test)
        add_executable(${test_target} "${test_source}")
        set_target_properties(${test_target} PROPERTIES OUTPUT_NAME ${kind}_test)
        target_link_libraries(${test_target} PRIVATE ${impl} cppgym_test_support)
        cppgym_set_common_options(${test_target})

        add_test(NAME ${id}.${kind} COMMAND ${test_target})
        set_tests_properties(${id}.${kind} PROPERTIES LABELS "${id};${kind}")
    endforeach()
endfunction()
