add_executable(robot_tests
    pose_test.cpp
    executor_test.cpp
)

target_link_libraries(robot_tests
    PRIVATE
        cleaner_robot
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(robot_tests)
