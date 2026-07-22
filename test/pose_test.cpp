#include "pose.h"

int main() {
    const Pose default_pose;
    if (default_pose.x() != 0 || default_pose.y() != 0 ||
        default_pose.heading() != Heading::North) {
        return 1;
    }

    const Pose configured_pose{2, 3, Heading::South};
    return configured_pose.x() != 2 || configured_pose.y() != 3 ||
           configured_pose.heading() != Heading::South;
}
