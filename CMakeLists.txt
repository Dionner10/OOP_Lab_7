cmake_minimum_required(VERSION 3.14)
project(oop_lab7)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(oop_lab7_lib STATIC
        Library.cpp
)

enable_testing()
add_executable(oop_lab7_test
        test.cpp
)

target_link_libraries(oop_lab7_test
        oop_lab7_lib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(oop_lab7_test)