cmake_minimum_required(VERSION 3.14)
project(learn-cpp-again VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library
add_library(project_lib src/project.cpp src/umm.cpp)
target_include_directories(project_lib PUBLIC include)

# Executable
add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE project_lib)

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

enable_testing()

add_executable(project_test tests/project_test.cpp)
target_link_libraries(project_test PRIVATE project_lib gtest_main)

include(GoogleTest)
gtest_discover_tests(project_test)
