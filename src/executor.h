#pragma once

#include <cstddef>
#include <vector>

#include "alert.h"
#include "clean.h"
#include "config.h"
#include "pose.h"

enum class Command {
    TurnLeft,
    TurnRight,
    TurnAround,
    Forward,
    Backward,
};

class Executor {
public:
    Executor(Alert& alert, Clean& clean);

    void initialize(RobotConfig config);
    Pose current_pose() const;
    void execute(Command command);

    bool configure_danger_point(Coordinate point);
    bool cancel_danger_point(Coordinate point);
    bool configure_clean_point(Coordinate point);
    bool cancel_clean_point(Coordinate point);

private:
    enum class PointKind;
    struct ConfiguredPoint;

    bool configure_point(Coordinate point, PointKind kind);
    bool cancel_point(Coordinate point, PointKind kind);
    void turn_right();
    void turn_left();
    void turn_around();
    void move_forward();
    void move_backward();
    void alert_if_at_danger_point();
    void clean_if_at_clean_point();

private:
    enum class PointKind {
        Danger,
        Clean,
    };

    struct ConfiguredPoint {
        Coordinate coordinate;
        PointKind kind;
    };

    static constexpr std::size_t kMaxConfiguredPoints{ 16 };

    Alert& alert_;
    Clean& clean_;
    Pose pose_;
    std::optional<Coordinate> danger_point_;
    std::optional<Coordinate> clean_point_;
    bool clean_point_completed_{ false };
    std::vector<ConfiguredPoint> configured_points_;
};
