cmake_minimum_required(VERSION 3.16)

project(CleanerRobot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# 不构建 Google Mock 框架（只使用 Google Test 核心功能）。GMock 用于创建模拟对象，如果不需要可以关闭以加快编译速度
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
# 强制使用动态运行时库（MD/MDd 而不是 MT/MTd），避免静态链接运行时库可能导致的链接错误和重复定义问题
# 特别在 Windows 平台下，确保测试框架与主项目使用相同的 CRT
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_subdirectory(src)
add_subdirectory(test)
