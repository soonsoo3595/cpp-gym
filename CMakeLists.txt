cmake_minimum_required(VERSION 3.20)

project(cpp-gym
    DESCRIPTION "C++ 심화 학습용 개인 훈련 레포"
    LANGUAGES C CXX)

# ---------------------------------------------------------------------------
# 공통 옵션
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 14)  # C++11/14 문법으로 학습한다 (C++17 이상 기능은 쓰지 않는다)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "빌드 구성 (Debug / Release)" FORCE)
endif()

if(NOT MSVC)
    message(FATAL_ERROR "cpp-gym은 Windows(MSVC) 전용입니다. CMakePresets.json의 windows-* 프리셋을 쓰세요.")
endif()

option(CPPGYM_SANITIZE "ASan 계측 빌드 (windows-asan 프리셋에서 켜짐)" OFF)

# 소스는 UTF-8(한국어 주석)이므로 코드 페이지와 관계없이 UTF-8로 읽는다.
add_compile_options(/utf-8 /Zc:__cplusplus)

# Sanitizer 플래그는 GoogleTest까지 포함한 모든 타깃에 적용해야 한다.
# (MSVC는 ASan 계측 여부가 다른 오브젝트를 함께 링크하면 LNK2038 오류가 난다)
if(CPPGYM_SANITIZE)
    add_compile_options(/fsanitize=address)
    # 동적 ASan 런타임(/MD)은 최신 Windows 11에서 VS 2019 런타임 DLL 초기화에 실패하므로
    # (STATUS_DLL_INIT_FAILED, 0xC0000142) ASan 빌드는 정적 CRT(/MT, /MTd)를 쓴다.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    # ASan은 /RTC1(런타임 검사), 증분 링크와 함께 쓸 수 없다.
    foreach(flags_var CMAKE_C_FLAGS_DEBUG CMAKE_CXX_FLAGS_DEBUG)
        string(REPLACE "/RTC1" "" ${flags_var} "${${flags_var}}")
    endforeach()
    foreach(flags_var CMAKE_EXE_LINKER_FLAGS_DEBUG CMAKE_SHARED_LINKER_FLAGS_DEBUG)
        string(REGEX REPLACE "/INCREMENTAL(:NO)?" "" ${flags_var} "${${flags_var}}")
    endforeach()
    add_link_options(/INCREMENTAL:NO)
    add_compile_definitions(CPPGYM_SANITIZE=1)
endif()

include(cmake/CppGym.cmake)

# ---------------------------------------------------------------------------
# GoogleTest
# ---------------------------------------------------------------------------
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# MSVC: gtest가 CRT 설정을 바꾸지 않고 CMAKE_MSVC_RUNTIME_LIBRARY를 그대로 따르게 한다.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
    URL_HASH SHA256=a9607c9215866bd425a725610c5e0f739eeb50887a57903df48891446ce6fb3c)
FetchContent_MakeAvailable(googletest)

find_package(Threads REQUIRED)
enable_testing()

# 공용 테스트 지원 코드 (gtest main, 메모리 누수 검사, 성능 측정 도우미)
add_subdirectory(support)

# ---------------------------------------------------------------------------
# problems/*, keywords/* 자동 등록: CMakeLists.txt가 있는 폴더를 모두 하위 프로젝트로 추가한다.
# ---------------------------------------------------------------------------
file(GLOB cppgym_exercise_dirs
    LIST_DIRECTORIES true
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/problems/*"
    "${CMAKE_CURRENT_SOURCE_DIR}/keywords/*")
list(SORT cppgym_exercise_dirs)

foreach(exercise_dir IN LISTS cppgym_exercise_dirs)
    if(IS_DIRECTORY "${exercise_dir}" AND EXISTS "${exercise_dir}/CMakeLists.txt")
        add_subdirectory("${exercise_dir}")
    endif()
endforeach()
