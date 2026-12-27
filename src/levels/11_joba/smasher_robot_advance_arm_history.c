#include "common.h"
#include "pvars/smasher_robot.h"
#include "structs/moby.h"
#include "game/math.h"

/* Moves the robot's arm history forward one step and stores its current rotation and arm position. */
void smasher_robot_advance_arm_history(Moby *object)
{
    SmasherRobotVars *state = object->pvars;

    state->unk_4B8 = 0;
    state->trail_index = (state->trail_index + 1) % 4;
    if (state->trail_count < 4)
        state->trail_count++;
    mat_build_rotation_from_angles(state->trail_rotations[state->trail_index], object->rot);
    if (state->parts[1] != 0)
        qcopy(state->trail_points[state->trail_index], state->parts[1]->position);
}
