#include "common.h"
#include "pal_units.h"
#include "pvars/yeedil_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"

extern void object_swing_along_arc_pal(unsigned char *);

/* Turns the trooper toward its target, tilts it up or down to aim, then runs the move step. */
void trooper_aim_at_target_pal(Moby *object) {
    Vec4 position;
    YeedilEnemyVars *state = object->pvars;
    if (object->state_time < 65000)
        ++object->state_time;
    state->joint0_turn.goal[2] = fast_arc_tan(state->aim.position[0] - object->position[0],
                                           state->aim.position[1] - object->position[1]);
    state->joint0_turn.goal[2] = fast_subtract_rotations(state->joint0_turn.goal[2], object->rot[2]);
    joint_turn_update(object, &state->joint0_turn, 0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    position.q = *(VecQuad *)object->position;
    position.f[2] += 2.0f;
    state->joint1_turn.goal[1] = -fast_arc_tan(vec_distance_xy(&position, state->aim.position),
                                            state->aim.position[2] - position.f[2]);
    joint_turn_update(object, &state->joint1_turn, 1, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    object_swing_along_arc_pal(object);
}
