#pragma once

#include "alert.h"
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
    explicit Executor(Alert& alert);

    void initialize(RobotConfig config);
    Pose current_pose() const;
    void execute(Command command);

private:
    void turn_right();
    void turn_left();
    void turn_around();
    void move_forward();
    void move_backward();
    void alert_if_at_danger_point();

private:
    Alert& alert_;
    Pose pose_;
    std::optional<Coordinate> danger_point_;
};
