#include <gtest/gtest.h>

#include "pose.h"

// 测试默认构造的位姿是否位于原点并朝向北方。
TEST(PoseTest, DefaultsToOriginFacingNorth) {
    const Pose default_pose;
    EXPECT_EQ(default_pose.position.x, 0);
    EXPECT_EQ(default_pose.position.y, 0);
    EXPECT_EQ(default_pose.heading, Heading::North);
}

// 测试带坐标和朝向参数构造的位姿是否保存输入值。
TEST(PoseTest, StoresConfiguredPositionAndHeading) {
    const Pose configured_pose{Coordinate{2, 3}, Heading::South};
    EXPECT_EQ(configured_pose.position.x, 2);
    EXPECT_EQ(configured_pose.position.y, 3);
    EXPECT_EQ(configured_pose.heading, Heading::South);
}

// 测试坐标是否仅在 x、y 都相同时判定为相等。
TEST(CoordinateTest, ComparesBothAxesForEquality) {
    const Coordinate coordinate{2, 3};
    const Coordinate same_coordinate{2, 3};
    const Coordinate different_x{4, 3};
    const Coordinate different_y{2, 4};

    EXPECT_TRUE(coordinate == same_coordinate);
    EXPECT_FALSE(coordinate == different_x);
    EXPECT_FALSE(coordinate == different_y);
}
