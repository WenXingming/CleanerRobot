#pragma once

#include "config.h"

enum class Command {
    TurnLeft,
    TurnRight,
};

class Executor {
public:
    void initialize(RobotConfig config);
    Pose current_pose() const;
    void execute(Command command);

private:
    void turn_right();
    void turn_left();

private:
    Pose pose_;
};
