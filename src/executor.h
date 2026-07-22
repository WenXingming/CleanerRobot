#pragma once

#include "alert.h"
#include "config.h"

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

private:
    Alert& alert_;
    Pose pose_;
};
