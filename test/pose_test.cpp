#include <gtest/gtest.h>

#include "pose.h"

// 测试默认构造的位姿是否位于原点并朝向北方。
TEST(PoseTest, DefaultsToOriginFacingNorth) {
    const Pose default_pose;
    EXPECT_EQ(default_pose.x(), 0);
    EXPECT_EQ(default_pose.y(), 0);
    EXPECT_EQ(default_pose.heading(), Heading::North);
}

// 测试带坐标和朝向参数构造的位姿是否保存输入值。
TEST(PoseTest, StoresConfiguredPositionAndHeading) {
    const Pose configured_pose{2, 3, Heading::South};
    EXPECT_EQ(configured_pose.x(), 2);
    EXPECT_EQ(configured_pose.y(), 3);
    EXPECT_EQ(configured_pose.heading(), Heading::South);
}
