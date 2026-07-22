#pragma once

#include <optional>
#include <stdexcept>

#include "pose.h"

struct RobotConfig {
    RobotConfig(Pose initial_pose = Pose{}, std::optional<Coordinate> danger_point = std::nullopt)
        : initial_pose{ initial_pose }
        , danger_point{ danger_point } {

        if (danger_point && *danger_point == initial_pose.position) {
            throw std::invalid_argument{
                "danger point must differ from initial position" };
        }
    }

    const Pose initial_pose;
    const std::optional<Coordinate> danger_point;
};
