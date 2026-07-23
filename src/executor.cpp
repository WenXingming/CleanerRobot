#include "executor.h"

#include <algorithm>

namespace {

constexpr int kDangerCoordinateAlertType = 3;

}  // namespace

Executor::Executor(Alert& alert, Clean& clean, Wifi& wifi)
    : alert_(alert), clean_(clean), wifi_(wifi) {}

void Executor::initialize(RobotConfig config) {
    pose_ = config.initial_pose();
    configured_points_.clear();
    if (config.danger_point()) {
        configure_danger_point(*config.danger_point());
    }
    if (config.clean_point()) {
        configure_clean_point(*config.clean_point());
    }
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

bool Executor::configure_danger_point(Coordinate point) {
    return configure_point(point, PointKind::Danger);
}

bool Executor::cancel_danger_point(Coordinate point) {
    return cancel_point(point, PointKind::Danger);
}

bool Executor::configure_clean_point(Coordinate point) {
    return configure_point(point, PointKind::Clean);
}

bool Executor::cancel_clean_point(Coordinate point) {
    return cancel_point(point, PointKind::Clean);
}

bool Executor::configure_point(Coordinate point, PointKind kind) {
    const auto duplicate = std::find_if(
        configured_points_.begin(), configured_points_.end(),
        [point](const ConfiguredPoint& configured_point) {
            return configured_point.coordinate == point;
        });
    if (duplicate != configured_points_.end()) {
        return false;
    }
    if (configured_points_.size() >= kMaxConfiguredPoints) {
        return false;
    }

    configured_points_.push_back(ConfiguredPoint{ point, kind });
    return true;
}

bool Executor::cancel_point(Coordinate point, PointKind kind) {
    const auto configured_point = std::find_if(
        configured_points_.begin(), configured_points_.end(),
        [point, kind](const ConfiguredPoint& configured_point) {
            return configured_point.coordinate == point &&
                configured_point.kind == kind;
        });
    if (configured_point == configured_points_.end()) {
        return false;
    }

    configured_points_.erase(configured_point);
    return true;
}

void Executor::turn_right() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{ Coordinate{x, y}, Heading::East };
        return;
    case Heading::East:
        pose_ = Pose{ Coordinate{x, y}, Heading::South };
        return;
    case Heading::South:
        pose_ = Pose{ Coordinate{x, y}, Heading::West };
        return;
    case Heading::West:
        pose_ = Pose{ Coordinate{x, y}, Heading::North };
        return;
    }
}

void Executor::turn_left() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{ Coordinate{x, y}, Heading::West };
        return;
    case Heading::West:
        pose_ = Pose{ Coordinate{x, y}, Heading::South };
        return;
    case Heading::South:
        pose_ = Pose{ Coordinate{x, y}, Heading::East };
        return;
    case Heading::East:
        pose_ = Pose{ Coordinate{x, y}, Heading::North };
        return;
    }
}

void Executor::turn_around() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{ Coordinate{x, y}, Heading::South };
        return;
    case Heading::South:
        pose_ = Pose{ Coordinate{x, y}, Heading::North };
        return;
    case Heading::East:
        pose_ = Pose{ Coordinate{x, y}, Heading::West };
        return;
    case Heading::West:
        pose_ = Pose{ Coordinate{x, y}, Heading::East };
        return;
    }
}

void Executor::move_forward() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{ Coordinate{x, y + 1}, Heading::North };
        return;
    case Heading::East:
        pose_ = Pose{ Coordinate{x + 1, y}, Heading::East };
        return;
    case Heading::South:
        pose_ = Pose{ Coordinate{x, y - 1}, Heading::South };
        return;
    case Heading::West:
        pose_ = Pose{ Coordinate{x - 1, y}, Heading::West };
        return;
    }
}

void Executor::move_backward() {
    const int x = pose_.position.x;
    const int y = pose_.position.y;

    switch (pose_.heading) {
    case Heading::North:
        pose_ = Pose{ Coordinate{x, y - 1}, Heading::North };
        return;
    case Heading::East:
        pose_ = Pose{ Coordinate{x - 1, y}, Heading::East };
        return;
    case Heading::South:
        pose_ = Pose{ Coordinate{x, y + 1}, Heading::South };
        return;
    case Heading::West:
        pose_ = Pose{ Coordinate{x + 1, y}, Heading::West };
        return;
    }
}

void Executor::alert_if_at_danger_point() {
    const bool at_danger_point = std::any_of(
        configured_points_.begin(), configured_points_.end(),
        [this](const ConfiguredPoint& configured_point) {
            return configured_point.kind == PointKind::Danger &&
                configured_point.coordinate == pose_.position;
        });
    if (at_danger_point) {
        alert_.alert(kDangerCoordinateAlertType,
            pose_.position.x, 
            pose_.position.y);
    }
}

void Executor::clean_if_at_clean_point() {
    const auto clean_point = std::find_if(
        configured_points_.begin(), configured_points_.end(),
        [this](const ConfiguredPoint& configured_point) {
            return configured_point.kind == PointKind::Clean &&
                configured_point.coordinate == pose_.position;
        });
    if (clean_point == configured_points_.end()) {
        return;
    }

    const Coordinate point = clean_point->coordinate;
    clean_.clean(point.x, point.y);
    cancel_clean_point(point);
}
