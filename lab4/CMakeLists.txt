cmake_minimum_required(VERSION 3.16)

project(Lab4_GenericProgramming LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build unit tests" ON)
option(ENABLE_COVERAGE "Enable code coverage" OFF)

add_executable(lab4 src/main.cpp)
target_include_directories(lab4 PRIVATE include)

if(MSVC)
    target_compile_options(lab4 PRIVATE /W4)
else()
    target_compile_options(lab4 PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTS)
    enable_testing()

    add_executable(lab4_tests tests/test_lab4.cpp)
    target_include_directories(lab4_tests PRIVATE include)

    if(MSVC)
        target_compile_options(lab4_tests PRIVATE /W4)
    else()
        target_compile_options(lab4_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    add_test(NAME Lab4Tests COMMAND lab4_tests)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    foreach(target lab4 lab4_tests)
        if(TARGET ${target})
            target_compile_options(${target} PRIVATE --coverage -O0 -g)
            target_link_options(${target} PRIVATE --coverage)
        endif()
    endforeach()
endif()
