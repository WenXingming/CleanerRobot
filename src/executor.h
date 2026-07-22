#pragma once

#include "pose.h"

class Executor {
public:
    void initialize(Pose initial_pose) {
        pose_ = initial_pose;
    }

    Pose current_pose() const {
        return pose_;
    }

    void turn_right() {
        const int x = pose_.x();
        const int y = pose_.y();

        switch (pose_.heading()) {
        case Heading::North:
            pose_ = Pose{x, y, Heading::East};
            return;
        case Heading::East:
            pose_ = Pose{x, y, Heading::South};
            return;
        case Heading::South:
            pose_ = Pose{x, y, Heading::West};
            return;
        case Heading::West:
            pose_ = Pose{x, y, Heading::North};
            return;
        }
    }

    void turn_left() {
        const int x = pose_.x();
        const int y = pose_.y();

        switch (pose_.heading()) {
        case Heading::North:
            pose_ = Pose{x, y, Heading::West};
            return;
        case Heading::West:
            pose_ = Pose{x, y, Heading::South};
            return;
        case Heading::South:
            pose_ = Pose{x, y, Heading::East};
            return;
        case Heading::East:
            pose_ = Pose{x, y, Heading::North};
            return;
        }
    }

private:
    Pose pose_;
};
