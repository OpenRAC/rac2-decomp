#include "common.h"
#include "pal_units.h"
#include "pvars/endako_boss.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"

/* steps the entity's two blend channels and its rate */
void endako_boss_blend_parts_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;

    if (state->rotor.attached == 0) AttachManipulator(entity, 7, &state->rotor);
    build_axis_rotation_quaternion(&state->rotor.quat, 2, state->rotor_angle);
    state->rotor_angle = fast_subtract_rotations(state->rotor_angle, PAL_SPEED(DEG_PER_SEC(1430)));
    joint_turn_update(entity, &state->joint0_turn, 0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    joint_turn_update(entity, &state->joint1_turn, 1, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
}
