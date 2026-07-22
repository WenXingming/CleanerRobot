#pragma once

#include "config.h"

enum class Command {
    TurnLeft,
    TurnRight,
};

class Executor {
public:
    void initialize(RobotConfig config) {
        pose_ = Pose{config.x, config.y, config.heading};
    }

    Pose current_pose() const {
        return pose_;
    }

    void execute(Command command) {
        switch (command) {
        case Command::TurnLeft:
            turn_left();
            return;
        case Command::TurnRight:
            turn_right();
            return;
        }
    }

    void turn_right() {
        const int x = pose_.x();
        const int y = pose_.y();

        switch (pose_.heading()) {
        case Heading::North:
            pose_ = Pose{x, y, Heading::East};
            return;
        case Heading::East:
            pose_ = Pose{x, y, Heading::South};
            return;
        case Heading::South:
            pose_ = Pose{x, y, Heading::West};
            return;
        case Heading::West:
            pose_ = Pose{x, y, Heading::North};
            return;
        }
    }

    void turn_left() {
        const int x = pose_.x();
        const int y = pose_.y();

        switch (pose_.heading()) {
        case Heading::North:
            pose_ = Pose{x, y, Heading::West};
            return;
        case Heading::West:
            pose_ = Pose{x, y, Heading::South};
            return;
        case Heading::South:
            pose_ = Pose{x, y, Heading::East};
            return;
        case Heading::East:
            pose_ = Pose{x, y, Heading::North};
            return;
        }
    }

private:
    Pose pose_;
};
