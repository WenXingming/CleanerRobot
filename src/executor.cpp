#include "executor.h"

void Executor::initialize(RobotConfig config) {
    pose_ = Pose{config.x, config.y, config.heading};
}

Pose Executor::current_pose() const {
    return pose_;
}

void Executor::execute(Command command) {
    switch (command) {
    case Command::TurnLeft:
        turn_left();
        return;
    case Command::TurnRight:
        turn_right();
        return;
    }
}

void Executor::turn_right() {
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

void Executor::turn_left() {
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
