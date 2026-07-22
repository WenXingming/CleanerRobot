#pragma once

#include "pose.h"

struct RobotConfig {
    int x{0};
    int y{0};
    Heading heading{Heading::North};
};
