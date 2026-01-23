cmake_minimum_required(VERSION 3.14)
project(learn-cpp-again VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Sanitizer options
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)
option(ENABLE_TSAN "Enable ThreadSanitizer" OFF)

if(ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address)
    message(STATUS "AddressSanitizer enabled")
endif()

if(ENABLE_UBSAN)
    add_compile_options(-fsanitize=undefined -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=undefined)
    message(STATUS "UndefinedBehaviorSanitizer enabled")
endif()

if(ENABLE_TSAN)
    add_compile_options(-fsanitize=thread -g)
    add_link_options(-fsanitize=thread)
    message(STATUS "ThreadSanitizer enabled")
endif()

# Library
add_library(project_lib
    src/silly.cpp
    src/string_utils.cpp
    src/swappable.cpp
)
target_include_directories(project_lib PUBLIC include)

# Executable
add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE project_lib)

# Cache Optimizer
add_executable(cache_optimizer src/cache_optimizer.cpp)
target_include_directories(cache_optimizer PRIVATE include)

# Cache Example
add_executable(cache_example src/cache_example.cpp)
target_include_directories(cache_example PRIVATE include)

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Google Benchmark
FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.5
)

FetchContent_MakeAvailable(benchmark)

# Approval Tests
FetchContent_Declare(ApprovalTests
        GIT_REPOSITORY https://github.com/approvals/ApprovalTests.cpp.git
        GIT_TAG master)

FetchContent_MakeAvailable(ApprovalTests)

# fmt
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        e69e5f977d458f2650bb346dadf2ad30c5320281) # 10.2.1
FetchContent_MakeAvailable(fmt)

enable_testing()

add_executable(project_test
    tests/main.cpp
    tests/silly_test.cpp
    tests/string_utils_test.cpp
)

target_link_libraries(project_test PRIVATE
    project_lib
    ApprovalTests::ApprovalTests
    benchmark::benchmark
    gtest_main
    fmt::fmt
)

include(GoogleTest)
gtest_discover_tests(project_test)

# Benchmark executable
add_executable(project_benchmark
    src/benchmark.cpp
)
target_link_libraries(project_benchmark PRIVATE
    benchmark::benchmark
)
