#include "executor.h"

bool turns_right(Heading initial_heading, Heading expected_heading) {
    Executor executor;
    executor.initialize(Pose{2, 3, initial_heading});
    executor.turn_right();

    const Pose current_pose = executor.current_pose();
    return current_pose.x() == 2 && current_pose.y() == 3 &&
           current_pose.heading() == expected_heading;
}

bool turns_left(Heading initial_heading, Heading expected_heading) {
    Executor executor;
    executor.initialize(Pose{2, 3, initial_heading});
    executor.turn_left();

    const Pose current_pose = executor.current_pose();
    return current_pose.x() == 2 && current_pose.y() == 3 &&
           current_pose.heading() == expected_heading;
}

bool executes(Command command, Heading expected_heading) {
    Executor executor;
    executor.initialize(Pose{2, 3, Heading::North});
    executor.execute(command);

    const Pose current_pose = executor.current_pose();
    return current_pose.x() == 2 && current_pose.y() == 3 &&
           current_pose.heading() == expected_heading;
}

int main() {
    Executor executor;
    executor.initialize(Pose{2, 3, Heading::South});

    const Pose current_pose = executor.current_pose();
    if (current_pose.x() != 2 || current_pose.y() != 3 ||
        current_pose.heading() != Heading::South) {
        return 1;
    }

    return !turns_right(Heading::North, Heading::East) ||
           !turns_right(Heading::East, Heading::South) ||
           !turns_right(Heading::South, Heading::West) ||
           !turns_right(Heading::West, Heading::North) ||
           !turns_left(Heading::North, Heading::West) ||
           !turns_left(Heading::West, Heading::South) ||
           !turns_left(Heading::South, Heading::East) ||
           !turns_left(Heading::East, Heading::North) ||
           !executes(Command::TurnRight, Heading::East) ||
           !executes(Command::TurnLeft, Heading::West);
}
