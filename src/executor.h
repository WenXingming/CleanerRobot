#pragma once

#include <cstddef>
#include <vector>

#include "alert.h"
#include "clean.h"
#include "robot_config.h"
#include "pose.h"
#include "wifi.h"
#include "wifi_config.h"

// 公共类型放在类外。Controller 或未来的调用方都需要构造它
enum class Command {
    TurnLeft,
    TurnRight,
    TurnAround,
    Forward,
    Backward,
};

class Executor {
private:
    enum class Activity;
    enum class PointKind;
    struct ConfiguredPoint;
public:
    Executor(Alert& alert, Clean& clean, Wifi& wifi);

    void initialize(RobotConfig config, WifiConfig wifi_config = WifiConfig{});
    Pose current_pose() const;
    void execute(Command command, int repeat_count = 1);

    bool configure_danger_point(Coordinate point);
    bool cancel_danger_point(Coordinate point);
    bool configure_clean_point(Coordinate point);
    bool cancel_clean_point(Coordinate point);

private:
    void execute_once(Command command);
    void turn_right();
    void turn_left();
    void turn_around();
    void move_forward();
    void move_backward();

    Activity trigger_activity_at_current_position();
    void trigger_alert(Coordinate point);
    void trigger_clean(Coordinate point);
    void send_status(Activity activity);
    void send_json_status(Activity activity);
    void send_binary_status(Activity activity);
    static int wifi_action(Activity activity);

    bool configure_point(Coordinate point, PointKind kind);
    bool cancel_point(Coordinate point, PointKind kind);

private:
    enum class Activity {
        None,
        Alert,
        Clean,
    };

    enum class PointKind {
        Danger,
        Clean,
    };

    struct ConfiguredPoint {
        Coordinate coordinate;
        PointKind kind;
    };

    static constexpr std::size_t kMaxConfiguredPoints{ 16 };

    Alert& alert_; // 依赖注入抽象接口
    Clean& clean_;
    Wifi& wifi_;
    Pose pose_;
    WifiMessageFormat wifi_message_format_{ WifiMessageFormat::Json };
    std::vector<ConfiguredPoint> configured_points_; // 需求点较少，可以使用 vector 直接线性查找，无性能损失
};
