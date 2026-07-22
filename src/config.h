#pragma once

#include <optional>
#include <stdexcept>

#include "pose.h"

struct Coordinate {
    int x;
    int y;
};

struct RobotConfig {
    RobotConfig(int x = 0,
                int y = 0,
                Heading heading = Heading::North,
                std::optional<Coordinate> danger_point = std::nullopt)
        : x{x}, y{y}, heading{heading}, danger_point{danger_point} {
        if (danger_point && danger_point->x == x && danger_point->y == y) {
            throw std::invalid_argument{
                "danger point must differ from initial position"};
        }
    }

    const int x;
    const int y;
    const Heading heading;
    const std::optional<Coordinate> danger_point;
};
