cmake_minimum_required(VERSION 3.16)

project(CleanerRobot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(smoke_test test/smoke_test.cpp)
add_test(NAME smoke_test COMMAND smoke_test)

add_executable(pose_test test/pose_test.cpp)
target_include_directories(pose_test PRIVATE src)
add_test(NAME pose_test COMMAND pose_test)

add_executable(executor_test test/executor_test.cpp)
target_include_directories(executor_test PRIVATE src)
add_test(NAME executor_test COMMAND executor_test)
