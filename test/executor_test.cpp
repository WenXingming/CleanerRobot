#include <gtest/gtest.h>

#include "executor.h"

namespace {

void expect_pose(const Pose& pose, int x, int y, Heading heading) {
    EXPECT_EQ(pose.x(), x);
    EXPECT_EQ(pose.y(), y);
    EXPECT_EQ(pose.heading(), heading);
}

void expect_right_turn(Heading initial_heading, Heading expected_heading) {
    SCOPED_TRACE(static_cast<int>(initial_heading));
    Executor executor;
    executor.initialize(RobotConfig{2, 3, initial_heading});
    executor.execute(Command::TurnRight);
    expect_pose(executor.current_pose(), 2, 3, expected_heading);
}

void expect_left_turn(Heading initial_heading, Heading expected_heading) {
    SCOPED_TRACE(static_cast<int>(initial_heading));
    Executor executor;
    executor.initialize(RobotConfig{2, 3, initial_heading});
    executor.execute(Command::TurnLeft);
    expect_pose(executor.current_pose(), 2, 3, expected_heading);
}

}  // namespace

// 测试 Executor 是否使用自定义 RobotConfig 初始化当前位姿。
TEST(ExecutorTest, InitializesFromRobotConfig) {
    Executor executor;
    executor.initialize(RobotConfig{2, 3, Heading::South});

    expect_pose(executor.current_pose(), 2, 3, Heading::South);
}

// 测试 Executor 是否使用 RobotConfig 的默认原点和北向配置。
TEST(ExecutorTest, InitializesFromDefaultRobotConfig) {
    Executor executor;
    executor.initialize(RobotConfig{});

    expect_pose(executor.current_pose(), 0, 0, Heading::North);
}

// 测试右转是否覆盖四种朝向并保持坐标不变。
TEST(ExecutorTest, TurnsRightFromEveryHeading) {
    expect_right_turn(Heading::North, Heading::East);
    expect_right_turn(Heading::East, Heading::South);
    expect_right_turn(Heading::South, Heading::West);
    expect_right_turn(Heading::West, Heading::North);
}

// 测试左转是否覆盖四种朝向并保持坐标不变。
TEST(ExecutorTest, TurnsLeftFromEveryHeading) {
    expect_left_turn(Heading::North, Heading::West);
    expect_left_turn(Heading::West, Heading::South);
    expect_left_turn(Heading::South, Heading::East);
    expect_left_turn(Heading::East, Heading::North);
}

// 测试统一命令入口是否正确分发左右转命令。
TEST(ExecutorTest, DispatchesTurnCommands) {
    Executor right_executor;
    right_executor.initialize(RobotConfig{2, 3, Heading::North});
    right_executor.execute(Command::TurnRight);
    expect_pose(right_executor.current_pose(), 2, 3, Heading::East);

    Executor left_executor;
    left_executor.initialize(RobotConfig{2, 3, Heading::North});
    left_executor.execute(Command::TurnLeft);
    expect_pose(left_executor.current_pose(), 2, 3, Heading::West);
}

// 测试连续执行多个转向命令后是否保留最新位姿状态。
TEST(ExecutorTest, MaintainsStateAcrossCommandSequence) {
    Executor executor;
    executor.initialize(RobotConfig{4, -1, Heading::North});

    executor.execute(Command::TurnRight);
    expect_pose(executor.current_pose(), 4, -1, Heading::East);

    executor.execute(Command::TurnRight);
    expect_pose(executor.current_pose(), 4, -1, Heading::South);

    executor.execute(Command::TurnLeft);
    expect_pose(executor.current_pose(), 4, -1, Heading::East);
}
