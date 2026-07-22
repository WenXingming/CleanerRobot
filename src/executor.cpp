#include "executor.h"

namespace {

constexpr int kDangerCoordinateAlertType = 3;

}  // namespace

Executor::Executor(Alert& alert, Clean& clean) : alert_(alert), clean_(clean) {}

void Executor::initialize(RobotConfig config) {
    pose_ = config.initial_pose();
    danger_point_ = config.danger_point();
    clean_point_ = config.clean_point();
    clean_point_completed_ = false;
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
    clean_if_at_clean_point();
}

void Executor::turn_right() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{Coordinate{x, y}, Heading::East};
        return;
    case Heading::East:
        pose_ = Pose{Coordinate{x, y}, Heading::South};
        return;
    case Heading::South:
        pose_ = Pose{Coordinate{x, y}, Heading::West};
        return;
    case Heading::West:
        pose_ = Pose{Coordinate{x, y}, Heading::North};
        return;
    }
}

void Executor::turn_left() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{Coordinate{x, y}, Heading::West};
        return;
    case Heading::West:
        pose_ = Pose{Coordinate{x, y}, Heading::South};
        return;
    case Heading::South:
        pose_ = Pose{Coordinate{x, y}, Heading::East};
        return;
    case Heading::East:
        pose_ = Pose{Coordinate{x, y}, Heading::North};
        return;
    }
}

void Executor::turn_around() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{Coordinate{x, y}, Heading::South};
        return;
    case Heading::South:
        pose_ = Pose{Coordinate{x, y}, Heading::North};
        return;
    case Heading::East:
        pose_ = Pose{Coordinate{x, y}, Heading::West};
        return;
    case Heading::West:
        pose_ = Pose{Coordinate{x, y}, Heading::East};
        return;
    }
}

void Executor::move_forward() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{Coordinate{x, y + 1}, Heading::North};
        return;
    case Heading::East:
        pose_ = Pose{Coordinate{x + 1, y}, Heading::East};
        return;
    case Heading::South:
        pose_ = Pose{Coordinate{x, y - 1}, Heading::South};
        return;
    case Heading::West:
        pose_ = Pose{Coordinate{x - 1, y}, Heading::West};
        return;
    }
}

void Executor::move_backward() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{Coordinate{x, y - 1}, Heading::North};
        return;
    case Heading::East:
        pose_ = Pose{Coordinate{x - 1, y}, Heading::East};
        return;
    case Heading::South:
        pose_ = Pose{Coordinate{x, y + 1}, Heading::South};
        return;
    case Heading::West:
        pose_ = Pose{Coordinate{x + 1, y}, Heading::West};
        return;
    }
}

void Executor::alert_if_at_danger_point() {
    if (danger_point_ && pose_.position == *danger_point_) {
        alert_.alert(kDangerCoordinateAlertType,
                     pose_.position.x,
                     pose_.position.y);
    }
}

void Executor::clean_if_at_clean_point() {
    if (clean_point_ && !clean_point_completed_ &&
        pose_.position == *clean_point_) {
        clean_.clean(pose_.position.x, pose_.position.y);
        clean_point_completed_ = true;
    }
}
