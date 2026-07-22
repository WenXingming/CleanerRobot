#pragma once

enum class Heading {
    North,
    East,
    South,
    West,
};

class Pose {
public:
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
