#include "common.h"
#include "pvars/smasher_robot.h"
#include "structs/moby.h"
extern void mat_build_rotation_from_angles(void *a0, float *a1);

/* Moves the robot's arm history forward one step and stores its current arm position and target. */
void smasher_robot_advance_arm_history(Moby *object)
{
    SmasherRobotVars *state = object->pvars;
    char *target_record;
    char *target_slot;
    char *target_pos;

    state->unk_4B8 = 0;
    state->trail_index = (state->trail_index + 1) % 4;
    if (state->trail_count < 4)
        state->trail_count = state->trail_count + 1;
    mat_build_rotation_from_angles(((state->trail_index << 4) + 0x370) + (char *)state, object->rot);
    target_record = state->target_record;
    if (target_record != 0) {
        target_pos = target_record + 0x10;
        target_slot = (char *)((state->trail_index << 4) + (u32)state + 0x270);
        qcopy(target_slot, target_pos);
    }
}
