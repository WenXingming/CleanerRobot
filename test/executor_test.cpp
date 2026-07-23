#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "executor.h"

namespace {

class StubAlert : public Alert {
public:
    void alert(int, int, int) override {}
};

class StubClean : public Clean {
public:
    void clean(int, int) override {}
};

class StubWifi : public Wifi {
public:
    void send_json(const char*) override {}
    void send_msg(const WifiMsg*) override {}
};

class RecordingWifi : public Wifi {
public:
    void send_json(const char* json) override {
        ++call_count;
        last_json = json;
        messages.push_back(last_json);
    }

    void send_msg(const WifiMsg* message) override {
        ++msg_call_count;
        last_msg = *message;
        binary_messages.push_back(last_msg);
    }

    int call_count{ 0 };
    int msg_call_count{ 0 };
    std::string last_json;
    std::vector<std::string> messages;
    std::vector<WifiMsg> binary_messages;
    WifiMsg last_msg{};
};

class RecordingAlert : public Alert {
public:
    void alert(int type, int x, int y) override {
        ++call_count;
        last_type = type;
        last_x = x;
        last_y = y;
    }

    int call_count{ 0 };
    int last_type{ 0 };
    int last_x{ 0 };
    int last_y{ 0 };
};

class RecordingClean : public Clean {
public:
    void clean(int x, int y) override {
        ++call_count;
        last_x = x;
        last_y = y;
    }

    int call_count{ 0 };
    int last_x{ 0 };
    int last_y{ 0 };
};

void expect_pose(const Pose& pose, int x, int y, Heading heading) {
    EXPECT_EQ(pose.position.x, x);
    EXPECT_EQ(pose.position.y, y);
    EXPECT_EQ(pose.heading, heading);
}

void expect_right_turn(Heading initial_heading, Heading expected_heading) {
    SCOPED_TRACE(static_cast<int>(initial_heading));
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{ Pose{Coordinate{2, 3}, initial_heading} });
    executor.execute(Command::TurnRight);
    expect_pose(executor.current_pose(), 2, 3, expected_heading);
}

void expect_left_turn(Heading initial_heading, Heading expected_heading) {
    SCOPED_TRACE(static_cast<int>(initial_heading));
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{ Pose{Coordinate{2, 3}, initial_heading} });
    executor.execute(Command::TurnLeft);
    expect_pose(executor.current_pose(), 2, 3, expected_heading);
}

void expect_turn_around(Heading initial_heading, Heading expected_heading) {
    SCOPED_TRACE(static_cast<int>(initial_heading));
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{ Pose{Coordinate{2, 3}, initial_heading} });
    executor.execute(Command::TurnAround);
    expect_pose(executor.current_pose(), 2, 3, expected_heading);
}

void expect_forward(Heading heading, int expected_x, int expected_y) {
    SCOPED_TRACE(static_cast<int>(heading));
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{ Pose{Coordinate{2, 3}, heading} });
    executor.execute(Command::Forward);
    expect_pose(executor.current_pose(), expected_x, expected_y, heading);
}

void expect_backward(Heading heading, int expected_x, int expected_y) {
    SCOPED_TRACE(static_cast<int>(heading));
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{ Pose{Coordinate{2, 3}, heading} });
    executor.execute(Command::Backward);
    expect_pose(executor.current_pose(), expected_x, expected_y, heading);
}

}  // namespace

// 测试 Executor 是否使用自定义 RobotConfig 初始化当前位姿。
TEST(ExecutorTest, InitializesFromRobotConfig) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{Coordinate{2, 3}, Heading::South} });

    expect_pose(executor.current_pose(), 2, 3, Heading::South);
}

// 测试 Executor 是否使用 RobotConfig 的默认原点和北向配置。
TEST(ExecutorTest, InitializesFromDefaultRobotConfig) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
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

// 测试右转命令执行两次时是否重复转向并在每次执行后上报状态。
TEST(ExecutorTest, RepeatsTurnCommandAndReportsEachExecution) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{ Coordinate{ 2, 3 }, Heading::North } });

    executor.execute(Command::TurnRight, 2);

    expect_pose(executor.current_pose(), 2, 3, Heading::South);
    ASSERT_EQ(wifi.call_count, 2);
    ASSERT_EQ(wifi.messages.size(), 2);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 2, "y": 3, "action": "none" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 2, "y": 3, "action": "none" })");
}

// 测试命令执行零次时是否保持位姿不变且不发送任何 Wifi 消息。
TEST(ExecutorTest, DoesNothingWhenRepeatCountIsZero) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{ Coordinate{ 2, 3 }, Heading::North } });

    executor.execute(Command::Forward, 0);

    expect_pose(executor.current_pose(), 2, 3, Heading::North);
    EXPECT_EQ(wifi.call_count, 0);
    EXPECT_EQ(wifi.msg_call_count, 0);
    EXPECT_TRUE(wifi.messages.empty());
}

// 测试命令执行次数为负数时是否拒绝执行并保持状态不变。
TEST(ExecutorTest, RejectsNegativeRepeatCount) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{ Coordinate{ 2, 3 }, Heading::North } });

    EXPECT_THROW(executor.execute(Command::Forward, -1),
                 std::invalid_argument);

    expect_pose(executor.current_pose(), 2, 3, Heading::North);
    EXPECT_EQ(wifi.call_count, 0);
    EXPECT_EQ(wifi.msg_call_count, 0);
    EXPECT_TRUE(wifi.messages.empty());
}

// 测试左转是否覆盖四种朝向并保持坐标不变。
TEST(ExecutorTest, TurnsLeftFromEveryHeading) {
    expect_left_turn(Heading::North, Heading::West);
    expect_left_turn(Heading::West, Heading::South);
    expect_left_turn(Heading::South, Heading::East);
    expect_left_turn(Heading::East, Heading::North);
}

// 测试 180 度转向是否反转朝向并保持坐标不变。
TEST(ExecutorTest, TurnsAroundFromEveryHeading) {
    expect_turn_around(Heading::North, Heading::South);
    expect_turn_around(Heading::South, Heading::North);
    expect_turn_around(Heading::East, Heading::West);
    expect_turn_around(Heading::West, Heading::East);
}

// 测试前进命令是否沿当前朝向移动一步且保持朝向不变。
TEST(ExecutorTest, MovesForwardFromEveryHeading) {
    expect_forward(Heading::North, 2, 4);
    expect_forward(Heading::East, 3, 3);
    expect_forward(Heading::South, 2, 2);
    expect_forward(Heading::West, 1, 3);
}

// 测试前进命令执行三次时是否逐格移动并在每一步上报最新状态。
TEST(ExecutorTest, MovesForwardMultipleStepsAndReportsEachStep) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});

    executor.execute(Command::Forward, 3);

    expect_pose(executor.current_pose(), 0, 3, Heading::North);
    ASSERT_EQ(wifi.call_count, 3);
    ASSERT_EQ(wifi.messages.size(), 3);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 0, "y": 1, "action": "none" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 0, "y": 2, "action": "none" })");
    EXPECT_EQ(wifi.messages[2],
        R"({ "x": 0, "y": 3, "action": "none" })");
}

// 测试后退命令是否沿当前朝向的反方向移动一步且保持朝向不变。
TEST(ExecutorTest, MovesBackwardFromEveryHeading) {
    expect_backward(Heading::North, 2, 2);
    expect_backward(Heading::East, 1, 3);
    expect_backward(Heading::South, 2, 4);
    expect_backward(Heading::West, 3, 3);
}

// 测试后退命令执行三次时是否逐格移动并在每一步上报最新状态。
TEST(ExecutorTest, MovesBackwardMultipleStepsAndReportsEachStep) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});

    executor.execute(Command::Backward, 3);

    expect_pose(executor.current_pose(), 0, -3, Heading::North);
    ASSERT_EQ(wifi.call_count, 3);
    ASSERT_EQ(wifi.messages.size(), 3);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 0, "y": -1, "action": "none" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 0, "y": -2, "action": "none" })");
    EXPECT_EQ(wifi.messages[2],
        R"({ "x": 0, "y": -3, "action": "none" })");
}

// 测试转向、前进和后退组合执行后是否得到正确的最新状态。
TEST(ExecutorTest, MaintainsStateAcrossMixedMovementCommands) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{Coordinate{0, 0}, Heading::North} });

    executor.execute(Command::Forward);
    expect_pose(executor.current_pose(), 0, 1, Heading::North);

    executor.execute(Command::TurnRight);
    executor.execute(Command::Forward);
    expect_pose(executor.current_pose(), 1, 1, Heading::East);

    executor.execute(Command::Backward);
    expect_pose(executor.current_pose(), 0, 1, Heading::East);

    executor.execute(Command::TurnAround);
    executor.execute(Command::Forward);
    expect_pose(executor.current_pose(), -1, 1, Heading::West);
}

// 测试统一命令入口是否正确分发左右转命令。
TEST(ExecutorTest, DispatchesTurnCommands) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor right_executor{ alert, clean, wifi };
    right_executor.initialize(
        RobotConfig{ Pose{Coordinate{2, 3}, Heading::North} });
    right_executor.execute(Command::TurnRight);
    expect_pose(right_executor.current_pose(), 2, 3, Heading::East);

    Executor left_executor{ alert, clean, wifi };
    left_executor.initialize(
        RobotConfig{ Pose{Coordinate{2, 3}, Heading::North} });
    left_executor.execute(Command::TurnLeft);
    expect_pose(left_executor.current_pose(), 2, 3, Heading::West);
}

// 测试连续执行多个转向命令后是否保留最新位姿状态。
TEST(ExecutorTest, MaintainsStateAcrossCommandSequence) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{Coordinate{4, -1}, Heading::North} });

    executor.execute(Command::TurnRight);
    expect_pose(executor.current_pose(), 4, -1, Heading::East);

    executor.execute(Command::TurnRight);
    expect_pose(executor.current_pose(), 4, -1, Heading::South);

    executor.execute(Command::TurnLeft);
    expect_pose(executor.current_pose(), 4, -1, Heading::East);
}

// 测试前进到危险坐标时是否上报一次类型为 3 的当前位置告警。
TEST(ExecutorTest, AlertsWhenForwardReachesDangerPoint) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_danger_point(Coordinate{ 0, 1 });
    executor.initialize(config);

    executor.execute(Command::Forward);

    EXPECT_EQ(alert.call_count, 1);
    EXPECT_EQ(alert.last_type, 3);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, 1);
}

// 测试多步前进经过中途危险点时是否逐格检查并上报告警活动序列。
TEST(ExecutorTest, AlertsAtIntermediateDangerPointDuringMultipleSteps) {
    RecordingAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 2 }));

    executor.execute(Command::Forward, 3);

    expect_pose(executor.current_pose(), 0, 3, Heading::North);
    ASSERT_EQ(alert.call_count, 1);
    EXPECT_EQ(alert.last_type, 3);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, 2);
    ASSERT_EQ(wifi.call_count, 3);
    ASSERT_EQ(wifi.messages.size(), 3);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 0, "y": 1, "action": "none" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 0, "y": 2, "action": "alert" })");
    EXPECT_EQ(wifi.messages[2],
        R"({ "x": 0, "y": 3, "action": "none" })");
}

// 测试后退到危险坐标时是否上报一次类型为 3 的当前位置告警。
TEST(ExecutorTest, AlertsWhenBackwardReachesDangerPoint) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_danger_point(Coordinate{ 0, -1 });
    executor.initialize(config);

    executor.execute(Command::Backward);

    EXPECT_EQ(alert.call_count, 1);
    EXPECT_EQ(alert.last_type, 3);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, -1);
}

// 测试停留在同一危险坐标并重复执行转向命令时是否每次都重新告警。
TEST(ExecutorTest, RepeatsAlertForEachCommandAtSameDangerPoint) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_danger_point(Coordinate{ 0, 1 });
    executor.initialize(config);

    executor.execute(Command::Forward);
    executor.execute(Command::TurnRight);
    executor.execute(Command::TurnLeft);

    EXPECT_EQ(alert.call_count, 3);
    EXPECT_EQ(alert.last_type, 3);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, 1);
}

// 测试离开危险坐标时不告警，并在重新进入时再次告警。
TEST(ExecutorTest, AlertsAgainAfterLeavingAndReenteringDangerPoint) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_danger_point(Coordinate{ 0, 1 });
    executor.initialize(config);

    executor.execute(Command::Forward);
    EXPECT_EQ(alert.call_count, 1);

    executor.execute(Command::Forward);
    EXPECT_EQ(alert.call_count, 1);

    executor.execute(Command::Backward);
    EXPECT_EQ(alert.call_count, 2);
    EXPECT_EQ(alert.last_type, 3);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, 1);
}

// 测试未配置危险坐标时执行多种命令是否始终不触发告警。
TEST(ExecutorTest, DoesNotAlertWithoutDangerPoint) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});

    executor.execute(Command::Forward);
    executor.execute(Command::TurnRight);
    executor.execute(Command::Backward);
    executor.execute(Command::TurnAround);

    EXPECT_EQ(alert.call_count, 0);
}

// 测试 Executor 到达清扫点时会调用 Clean 接口并传递坐标。
TEST(ExecutorTest, CleansWhenReachingCleanPoint) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_clean_point(Coordinate{ 0, 1 });
    executor.initialize(config);

    executor.execute(Command::Forward);

    EXPECT_EQ(clean.call_count, 1);
    EXPECT_EQ(clean.last_x, 0);
    EXPECT_EQ(clean.last_y, 1);
}

// 测试多步前进经过中途清扫点时是否只清扫一次并上报清扫活动序列。
TEST(ExecutorTest, CleansAtIntermediateCleanPointDuringMultipleSteps) {
    StubAlert alert;
    RecordingClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 2 }));

    executor.execute(Command::Forward, 3);

    expect_pose(executor.current_pose(), 0, 3, Heading::North);
    ASSERT_EQ(clean.call_count, 1);
    EXPECT_EQ(clean.last_x, 0);
    EXPECT_EQ(clean.last_y, 2);
    ASSERT_EQ(wifi.call_count, 3);
    ASSERT_EQ(wifi.messages.size(), 3);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 0, "y": 1, "action": "none" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 0, "y": 2, "action": "clean" })");
    EXPECT_EQ(wifi.messages[2],
        R"({ "x": 0, "y": 3, "action": "none" })");
}

// 测试未配置清扫点时 Executor 不会调用 Clean 接口。
TEST(ExecutorTest, DoesNotCleanWithoutCleanPoint) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});

    executor.execute(Command::Forward);

    EXPECT_EQ(clean.call_count, 0);
}

// 测试机器人停留在清扫点或离开后返回时只清扫一次。
TEST(ExecutorTest, CleansCleanPointOnlyOnce) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_clean_point(Coordinate{ 0, 1 });
    executor.initialize(config);

    executor.execute(Command::Forward);
    executor.execute(Command::TurnRight);
    executor.execute(Command::TurnLeft);
    executor.execute(Command::Backward);
    executor.execute(Command::Forward);

    EXPECT_EQ(clean.call_count, 1);
}

// 测试 Executor 重新初始化任务后会重置清扫状态。
TEST(ExecutorTest, ResetsCleanStateWhenReinitialized) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    RobotConfig config{ Pose{Coordinate{0, 0}, Heading::North} };
    config.set_clean_point(Coordinate{ 0, 1 });

    executor.initialize(config);
    executor.execute(Command::Forward);
    executor.initialize(config);
    executor.execute(Command::Forward);

    EXPECT_EQ(clean.call_count, 2);
}

// 测试 Executor 能够配置多个不同的告警点和清扫点。
TEST(ExecutorTest, ConfiguresMultipleDistinctPoints) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 3, 4 }));
    EXPECT_TRUE(executor.configure_clean_point(Coordinate{ 5, 6 }));
}

// 测试 Executor 拒绝重复配置相同的告警坐标。
TEST(ExecutorTest, RejectsDuplicateDangerPoint) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 1, 2 }));
    EXPECT_FALSE(executor.configure_danger_point(Coordinate{ 1, 2 }));
}

// 测试 Executor 拒绝重复配置相同的清扫坐标。
TEST(ExecutorTest, RejectsDuplicateCleanPoint) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_clean_point(Coordinate{ 1, 2 }));
    EXPECT_FALSE(executor.configure_clean_point(Coordinate{ 1, 2 }));
}

// 测试告警点和清扫点之间也不能配置重复坐标。
TEST(ExecutorTest, RejectsDuplicateCoordinateAcrossPointKinds) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 1, 2 }));
    EXPECT_FALSE(executor.configure_clean_point(Coordinate{ 1, 2 }));
}

// 测试取消告警点后可以在相同坐标重新配置告警点。
TEST(ExecutorTest, ReconfiguresDangerPointAfterCancellation) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.cancel_danger_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 1, 2 }));
}

// 测试取消清扫点后可以在相同坐标重新配置清扫点。
TEST(ExecutorTest, ReconfiguresCleanPointAfterCancellation) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_clean_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.cancel_clean_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.configure_clean_point(Coordinate{ 1, 2 }));
}

// 测试取消一种类型的坐标后可以在相同坐标配置另一种类型。
TEST(ExecutorTest, ReconfiguresCoordinateAcrossPointKindsAfterCancellation) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.cancel_danger_point(Coordinate{ 1, 2 }));
    EXPECT_TRUE(executor.configure_clean_point(Coordinate{ 1, 2 }));
}

// 测试取消不存在的坐标配置时返回失败。
TEST(ExecutorTest, RejectsCancellationOfMissingPoint) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    EXPECT_FALSE(executor.cancel_danger_point(Coordinate{ 1, 2 }));
    EXPECT_FALSE(executor.cancel_clean_point(Coordinate{ 1, 2 }));
}

// 测试告警点和清扫点共享最多十六个配置槽位。
TEST(ExecutorTest, SharesSixteenSlotsAcrossPointKinds) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    for (int x = 0; x < 8; ++x) {
        EXPECT_TRUE(executor.configure_danger_point(Coordinate{ x, 0 }));
    }
    for (int x = 0; x < 8; ++x) {
        EXPECT_TRUE(executor.configure_clean_point(Coordinate{ x, 1 }));
    }

    EXPECT_FALSE(executor.configure_clean_point(Coordinate{ 100, 100 }));
}

// 测试取消已有配置后释放的槽位能够被新坐标复用。
TEST(ExecutorTest, ReusesSlotAfterCancellation) {
    StubAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };

    for (int x = 0; x < 16; ++x) {
        EXPECT_TRUE(executor.configure_danger_point(Coordinate{ x, 0 }));
    }
    ASSERT_TRUE(executor.cancel_danger_point(Coordinate{ 0, 0 }));

    EXPECT_TRUE(executor.configure_clean_point(Coordinate{ 100, 100 }));
}

// 测试机器人依次经过多个已配置告警点时会分别触发告警。
TEST(ExecutorTest, AlertsAtMultipleConfiguredDangerPoints) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 1 }));
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 2 }));

    executor.execute(Command::Forward);
    executor.execute(Command::Forward);

    EXPECT_EQ(alert.call_count, 2);
    EXPECT_EQ(alert.last_type, 3);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, 2);
}

// 测试取消一个告警点后该点不再告警，其他告警点仍然有效。
TEST(ExecutorTest, StopsAlertingAtCancelledDangerPoint) {
    RecordingAlert alert;
    StubClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 1 }));
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 2 }));
    ASSERT_TRUE(executor.cancel_danger_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);
    EXPECT_EQ(alert.call_count, 0);

    executor.execute(Command::Forward);
    EXPECT_EQ(alert.call_count, 1);
    EXPECT_EQ(alert.last_x, 0);
    EXPECT_EQ(alert.last_y, 2);
}

// 测试机器人依次经过多个已配置清扫点时会分别触发清扫。
TEST(ExecutorTest, CleansAtMultipleConfiguredCleanPoints) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 1 }));
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 2 }));

    executor.execute(Command::Forward);
    executor.execute(Command::Forward);

    EXPECT_EQ(clean.call_count, 2);
    EXPECT_EQ(clean.last_x, 0);
    EXPECT_EQ(clean.last_y, 2);
}

// 测试取消一个清扫点后该点不再清扫，其他清扫点仍然有效。
TEST(ExecutorTest, StopsCleaningAtCancelledCleanPoint) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 1 }));
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 2 }));
    ASSERT_TRUE(executor.cancel_clean_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);
    EXPECT_EQ(clean.call_count, 0);

    executor.execute(Command::Forward);
    EXPECT_EQ(clean.call_count, 1);
    EXPECT_EQ(clean.last_x, 0);
    EXPECT_EQ(clean.last_y, 2);
}

// 测试清扫成功后会自动释放对应的配置槽位。
TEST(ExecutorTest, ReleasesSlotAfterSuccessfulCleaning) {
    StubAlert alert;
    RecordingClean clean;
    StubWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    for (int x = 1; x <= 15; ++x) {
        ASSERT_TRUE(executor.configure_danger_point(Coordinate{ x, 100 }));
    }
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 1 }));
    ASSERT_FALSE(executor.configure_danger_point(Coordinate{ 100, 100 }));

    executor.execute(Command::Forward);

    EXPECT_EQ(clean.call_count, 1);
    EXPECT_TRUE(executor.configure_danger_point(Coordinate{ 100, 100 }));
}

// 测试普通移动后通过 Wifi 发送当前位置和 none 行为的 JSON。
TEST(ExecutorTest, SendsNoneActivityJsonAfterMovement) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 1);
    EXPECT_EQ(wifi.last_json,
        R"({ "x": 0, "y": 1, "action": "none" })");
}

// 测试二进制模式下普通移动只发送包含最新坐标和 none 行为的 WifiMsg。
TEST(ExecutorTest, SendsNoneActivityBinaryMessageAfterMovement) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    WifiConfig wifi_config;
    wifi_config.set_message_format(WifiMessageFormat::Binary);
    executor.initialize(RobotConfig{}, wifi_config);

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 0);
    ASSERT_EQ(wifi.msg_call_count, 1);
    EXPECT_EQ(wifi.last_msg.x, 0);
    EXPECT_EQ(wifi.last_msg.y, 1);
    EXPECT_EQ(wifi.last_msg.action, 0);
}

// 测试二进制模式下到达告警点只发送 action 为 1 的 WifiMsg。
TEST(ExecutorTest, SendsAlertActivityBinaryMessageAtDangerPoint) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    WifiConfig wifi_config;
    wifi_config.set_message_format(WifiMessageFormat::Binary);
    executor.initialize(RobotConfig{}, wifi_config);
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 0);
    ASSERT_EQ(wifi.msg_call_count, 1);
    EXPECT_EQ(wifi.last_msg.x, 0);
    EXPECT_EQ(wifi.last_msg.y, 1);
    EXPECT_EQ(wifi.last_msg.action, 1);
}

// 测试二进制模式下到达清扫点只发送 action 为 2 的 WifiMsg。
TEST(ExecutorTest, SendsCleanActivityBinaryMessageAtCleanPoint) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    WifiConfig wifi_config;
    wifi_config.set_message_format(WifiMessageFormat::Binary);
    executor.initialize(RobotConfig{}, wifi_config);
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 0);
    ASSERT_EQ(wifi.msg_call_count, 1);
    EXPECT_EQ(wifi.last_msg.x, 0);
    EXPECT_EQ(wifi.last_msg.y, 1);
    EXPECT_EQ(wifi.last_msg.action, 2);
}

// 测试二进制模式下多步执行是否按顺序上报 none、alert、none 消息。
TEST(ExecutorTest, SendsBinaryMessageSequenceForMultipleSteps) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    WifiConfig wifi_config;
    wifi_config.set_message_format(WifiMessageFormat::Binary);
    executor.initialize(RobotConfig{}, wifi_config);
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 2 }));

    executor.execute(Command::Forward, 3);

    EXPECT_EQ(wifi.call_count, 0);
    ASSERT_EQ(wifi.msg_call_count, 3);
    ASSERT_EQ(wifi.binary_messages.size(), 3);
    EXPECT_EQ(wifi.binary_messages[0].x, 0);
    EXPECT_EQ(wifi.binary_messages[0].y, 1);
    EXPECT_EQ(wifi.binary_messages[0].action, 0);
    EXPECT_EQ(wifi.binary_messages[1].x, 0);
    EXPECT_EQ(wifi.binary_messages[1].y, 2);
    EXPECT_EQ(wifi.binary_messages[1].action, 1);
    EXPECT_EQ(wifi.binary_messages[2].x, 0);
    EXPECT_EQ(wifi.binary_messages[2].y, 3);
    EXPECT_EQ(wifi.binary_messages[2].action, 0);
}

// 测试到达告警点后通过 Wifi 发送 alert 行为的 JSON。
TEST(ExecutorTest, SendsAlertActivityJsonAtDangerPoint) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 1);
    EXPECT_EQ(wifi.last_json,
        R"({ "x": 0, "y": 1, "action": "alert" })");
}

// 测试到达清扫点后通过 Wifi 发送 clean 行为的 JSON。
TEST(ExecutorTest, SendsCleanActivityJsonAtCleanPoint) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 1);
    EXPECT_EQ(wifi.last_json,
        R"({ "x": 0, "y": 1, "action": "clean" })");
}

// 测试转向后坐标不变时仍会上报当前位置和 none 行为。
TEST(ExecutorTest, SendsUnchangedPositionJsonAfterTurn) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{ Coordinate{ 2, 3 }, Heading::North } });

    executor.execute(Command::TurnRight);

    EXPECT_EQ(wifi.call_count, 1);
    EXPECT_EQ(wifi.last_json,
        R"({ "x": 2, "y": 3, "action": "none" })");
}

// 测试负坐标能够按 JSON 数字格式正确上报。
TEST(ExecutorTest, SendsNegativeCoordinatesInJson) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(
        RobotConfig{ Pose{ Coordinate{ -2, -3 }, Heading::North } });

    executor.execute(Command::Forward);

    EXPECT_EQ(wifi.call_count, 1);
    EXPECT_EQ(wifi.last_json,
        R"({ "x": -2, "y": -2, "action": "none" })");
}

// 测试连续执行命令时 Wifi 按执行顺序逐条上报坐标和行为。
TEST(ExecutorTest, SendsJsonSequenceForConsecutiveCommands) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 2 }));

    executor.execute(Command::Forward);
    executor.execute(Command::Forward);
    executor.execute(Command::Backward);

    ASSERT_EQ(wifi.call_count, 3);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 0, "y": 1, "action": "none" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 0, "y": 2, "action": "alert" })");
    EXPECT_EQ(wifi.messages[2],
        R"({ "x": 0, "y": 1, "action": "none" })");
}

// 测试在同一告警点重复执行命令时 Wifi 每次都上报 alert 行为。
TEST(ExecutorTest, RepeatsAlertActivityJsonAtSameDangerPoint) {
    StubAlert alert;
    StubClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_danger_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);
    executor.execute(Command::TurnRight);
    executor.execute(Command::TurnLeft);

    ASSERT_EQ(wifi.call_count, 3);
    for (const auto& message : wifi.messages) {
        EXPECT_EQ(message,
            R"({ "x": 0, "y": 1, "action": "alert" })");
    }
}

// 测试清扫点被消费后离开并返回时不再重复清扫且上报 none。
TEST(ExecutorTest, ReportsNoneAfterReturningToConsumedCleanPoint) {
    StubAlert alert;
    RecordingClean clean;
    RecordingWifi wifi;
    Executor executor{ alert, clean, wifi };
    executor.initialize(RobotConfig{});
    ASSERT_TRUE(executor.configure_clean_point(Coordinate{ 0, 1 }));

    executor.execute(Command::Forward);
    executor.execute(Command::Forward);
    executor.execute(Command::Backward);

    ASSERT_EQ(clean.call_count, 1);
    ASSERT_EQ(wifi.call_count, 3);
    EXPECT_EQ(wifi.messages[0],
        R"({ "x": 0, "y": 1, "action": "clean" })");
    EXPECT_EQ(wifi.messages[1],
        R"({ "x": 0, "y": 2, "action": "none" })");
    EXPECT_EQ(wifi.messages[2],
        R"({ "x": 0, "y": 1, "action": "none" })");
}

// 测试北、南、东、西四个方向移动后上报的坐标均为最新位置。
TEST(ExecutorTest, ReportsCoordinatesForAllMovementDirections) {
    const auto expect_json = [](Heading heading, int x, int y) {
        StubAlert alert;
        StubClean clean;
        RecordingWifi wifi;
        Executor executor{ alert, clean, wifi };
        executor.initialize(RobotConfig{ Pose{ Coordinate{}, heading } });

        executor.execute(Command::Forward);

        ASSERT_EQ(wifi.call_count, 1);
        EXPECT_EQ(wifi.last_json,
            "{ \"x\": " + std::to_string(x) +
            ", \"y\": " + std::to_string(y) +
            ", \"action\": \"none\" }");
    };

    expect_json(Heading::North, 0, 1);
    expect_json(Heading::South, 0, -1);
    expect_json(Heading::East, 1, 0);
    expect_json(Heading::West, -1, 0);
}
