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

private:
    Pose pose_;
};
