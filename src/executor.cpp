#include "executor.h"

namespace {

constexpr int kDangerCoordinateAlertType = 3;

}  // namespace

Executor::Executor(Alert& alert) : alert_(alert) {}

void Executor::initialize(RobotConfig config) {
    pose_ = Pose{config.x, config.y, config.heading};
    danger_point_ = config.danger_point;
}

Pose Executor::current_pose() const {
    return pose_;
}

void Executor::execute(Command command) {
    switch (command) {
    case Command::TurnLeft:
        turn_left();
        break;
    case Command::TurnRight:
        turn_right();
        break;
    case Command::TurnAround:
        turn_around();
        break;
    case Command::Forward:
        move_forward();
        break;
    case Command::Backward:
        move_backward();
        break;
    }

    alert_if_at_danger_point();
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

void Executor::turn_around() {
    const int x = pose_.x();
    const int y = pose_.y();

    switch (pose_.heading()) {
    case Heading::North:
        pose_ = Pose{x, y, Heading::South};
        return;
    case Heading::South:
        pose_ = Pose{x, y, Heading::North};
        return;
    case Heading::East:
        pose_ = Pose{x, y, Heading::West};
        return;
    case Heading::West:
        pose_ = Pose{x, y, Heading::East};
        return;
    }
}

void Executor::move_forward() {
    const int x = pose_.x();
    const int y = pose_.y();

    switch (pose_.heading()) {
    case Heading::North:
        pose_ = Pose{x, y + 1, Heading::North};
        return;
    case Heading::East:
        pose_ = Pose{x + 1, y, Heading::East};
        return;
    case Heading::South:
        pose_ = Pose{x, y - 1, Heading::South};
        return;
    case Heading::West:
        pose_ = Pose{x - 1, y, Heading::West};
        return;
    }
}

void Executor::move_backward() {
    const int x = pose_.x();
    const int y = pose_.y();

    switch (pose_.heading()) {
    case Heading::North:
        pose_ = Pose{x, y - 1, Heading::North};
        return;
    case Heading::East:
        pose_ = Pose{x - 1, y, Heading::East};
        return;
    case Heading::South:
        pose_ = Pose{x, y + 1, Heading::South};
        return;
    case Heading::West:
        pose_ = Pose{x + 1, y, Heading::West};
        return;
    }
}

void Executor::alert_if_at_danger_point() {
    if (danger_point_ && pose_.x() == danger_point_->x &&
        pose_.y() == danger_point_->y) {
        alert_.alert(kDangerCoordinateAlertType, pose_.x(), pose_.y());
    }
}
