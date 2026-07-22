#pragma once

struct Coordinate {
    int x{0};
    int y{0};

    constexpr bool operator==(const Coordinate& other) const noexcept {
        return x == other.x && y == other.y;
    }
};

enum class Heading {
    North,
    East,
    South,
    West,
};

struct Pose {
    Coordinate position;
    Heading heading{Heading::North};
};
