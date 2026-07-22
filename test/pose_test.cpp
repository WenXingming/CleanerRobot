#include "pose.h"

int main() {
    const Pose pose;

    return pose.x() != 0 || pose.y() != 0 || pose.heading() != Heading::North;
}
