#pragma once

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
    Pose pose_;
};
