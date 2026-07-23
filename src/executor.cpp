#include "executor.h"

#include <algorithm>
#include <string>

namespace {

constexpr int kDangerCoordinateAlertType = 3;

}  // namespace

Executor::Executor(Alert& alert, Clean& clean, Wifi& wifi)
    : alert_(alert), clean_(clean), wifi_(wifi) {
}

void Executor::initialize(RobotConfig config, WifiConfig wifi_config) {
    pose_ = config.initial_pose();
    wifi_message_format_ = wifi_config.message_format();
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

void Executor::execute(Command command, int repeat_count) {
    if (repeat_count < 0) {
        throw std::invalid_argument{ "repeat count must not be negative" };
    }

    for (int i = 0; i < repeat_count; ++i) {
        execute_once(command);
    }
}

void Executor::execute_once(Command command) {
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

    const Activity activity = trigger_activity_at_current_position();
    send_status(activity);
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

Executor::Activity Executor::trigger_activity_at_current_position() {
    const auto configured_point = std::find_if(
        configured_points_.begin(), configured_points_.end(),
        [this](const ConfiguredPoint& configured_point) {
            return configured_point.coordinate == pose_.position;
        });
    if (configured_point == configured_points_.end()) {
        return Activity::None;
    }

    Activity res = Activity::None;
    switch (configured_point->kind) {
    case PointKind::Danger:
        trigger_alert(configured_point->coordinate);
        res = Activity::Alert;
        break;
    case PointKind::Clean:
        trigger_clean(configured_point->coordinate);
        res = Activity::Clean;
        break;
    }
    return res;
}

void Executor::trigger_alert(Coordinate point) {
    alert_.alert(kDangerCoordinateAlertType, point.x, point.y);
}

void Executor::trigger_clean(Coordinate point) {
    clean_.clean(point.x, point.y);
    cancel_clean_point(point);
}

void Executor::send_status(Activity activity) {
    switch (wifi_message_format_) {
    case WifiMessageFormat::Json:
        send_json_status(activity);
        break;
    case WifiMessageFormat::Binary:
        send_binary_status(activity);
        break;
    }
}

void Executor::send_json_status(Activity activity) {
    const char* action = "none";
    switch (activity) {
    case Activity::None:
        action = "none";
        break;
    case Activity::Alert:
        action = "alert";
        break;
    case Activity::Clean:
        action = "clean";
        break;
    }

    const std::string json =
        "{ \"x\": " + std::to_string(pose_.position.x) +
        ", \"y\": " + std::to_string(pose_.position.y) +
        ", \"action\": \"" + action + "\" }";
    wifi_.send_json(json.c_str());
}

void Executor::send_binary_status(Activity activity) {
    const WifiMsg message{
        pose_.position.x,
        pose_.position.y,
        wifi_action(activity),
    };
    wifi_.send_msg(&message);
}

int Executor::wifi_action(Activity activity) {
    int action = 0;
    switch (activity) {
    case Activity::None:
        action = 0;
        break;
    case Activity::Alert:
        action = 1;
        break;
    case Activity::Clean:
        action = 2;
        break;
    }
    return action;
}
