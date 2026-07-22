#pragma once

#include <optional>

#include "pose.h"

struct Coordinate {
    int x;
    int y;
};

struct RobotConfig {
    int x{0};
    int y{0};
    Heading heading{Heading::North};
    std::optional<Coordinate> danger_point;
};
