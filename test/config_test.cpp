#include <gtest/gtest.h>

#include <stdexcept>

#include "config.h"

// 测试默认机器人配置是否没有设置危险坐标。
TEST(RobotConfigTest, HasNoDangerPointByDefault) {
    const RobotConfig config;

    EXPECT_FALSE(config.danger_point().has_value());
}

// 测试机器人配置是否能够通过构造函数保存指定的危险坐标。
TEST(RobotConfigTest, StoresConfiguredDangerPoint) {
    const RobotConfig config{Pose{}, Coordinate{4, -2}};

    EXPECT_EQ(config.initial_pose().position, Coordinate{});
    ASSERT_TRUE(config.danger_point().has_value());
    EXPECT_EQ(config.danger_point()->x, 4);
    EXPECT_EQ(config.danger_point()->y, -2);
}

// 测试机器人配置是否能够通过公开接口设置指定的危险坐标。
TEST(RobotConfigTest, SetsConfiguredDangerPointThroughPublicInterface) {
    RobotConfig config;
    config.set_danger_point(Coordinate{4, -2});

    ASSERT_TRUE(config.danger_point().has_value());
    EXPECT_EQ(config.danger_point()->x, 4);
    EXPECT_EQ(config.danger_point()->y, -2);
}

// 测试危险坐标与机器人初始坐标相同时是否拒绝创建配置。
TEST(RobotConfigTest, RejectsDangerPointAtInitialPosition) {
    RobotConfig config{Pose{Coordinate{2, 3}, Heading::North}};

    EXPECT_THROW(config.set_danger_point(Coordinate{2, 3}),
                 std::invalid_argument);
}
