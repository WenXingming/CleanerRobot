#include <gtest/gtest.h>

#include "config.h"

// 测试默认机器人配置是否没有设置危险坐标。
TEST(RobotConfigTest, HasNoDangerPointByDefault) {
    const RobotConfig config;

    EXPECT_FALSE(config.danger_point.has_value());
}

// 测试机器人配置是否能够保存指定的危险坐标。
TEST(RobotConfigTest, StoresConfiguredDangerPoint) {
    RobotConfig config;
    config.danger_point = Coordinate{4, -2};

    ASSERT_TRUE(config.danger_point.has_value());
    EXPECT_EQ(config.danger_point->x, 4);
    EXPECT_EQ(config.danger_point->y, -2);
}
