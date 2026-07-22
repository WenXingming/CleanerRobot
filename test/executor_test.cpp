#include "executor.h"

int main() {
    Executor executor;
    executor.initialize(Pose{2, 3, Heading::South});

    const Pose current_pose = executor.current_pose();
    return current_pose.x() != 2 || current_pose.y() != 3 ||
           current_pose.heading() != Heading::South;
}
