#pragma once

enum class Heading {
    North,
    East,
    South,
    West,
};

class Pose {
public:
    Pose() = default;

    Pose(int x, int y, Heading heading)
        : x_{x}, y_{y}, heading_{heading} {
    }

    int x() const {
        return x_;
    }

    int y() const {
        return y_;
    }

    Heading heading() const {
        return heading_;
    }

private:
    int x_{0};
    int y_{0};
    Heading heading_{Heading::North};
};
