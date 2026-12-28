cmake_minimum_required(VERSION 3.20)
project(twice_test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GoogleTest를 내려받아 함께 build한다. 처음 한 번은 network가 필요하다.
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
# Windows에서 runtime library 설정이 어긋나지 않게 한다.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(twice_test twice_test.cc)
target_link_libraries(twice_test PRIVATE GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(twice_test)
