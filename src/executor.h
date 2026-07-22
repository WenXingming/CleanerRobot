#pragma once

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

private:
    void turn_right();
    void turn_left();
    void turn_around();
    void move_forward();
    void move_backward();
    void alert_if_at_danger_point();
    void clean_if_at_clean_point();

private:
    Alert& alert_;
    Clean& clean_;
    Pose pose_;
    std::optional<Coordinate> danger_point_;
    std::optional<Coordinate> clean_point_;
    bool clean_point_completed_{false};
};
