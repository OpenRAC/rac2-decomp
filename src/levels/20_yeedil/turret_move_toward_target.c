#include "names.h"
/* Updates motion and clamps the independent yaw and pitch components.
 * Full position transfers use the approved helper; the measured speed local is scalar. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_turret.h"
#include "structs/vector.h"


extern float g_turret_move_accel __attribute__((sda));

extern float g_turret_move_max_speed __attribute__((sda));

extern float g_turret_turn_gain __attribute__((sda));

extern float FastVecLength(void *);

extern void math_approach_target_with_braking(void *, float, float, float, float);

extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

extern int hero_set_control_motion_and_step(char *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* Moves the turret toward its target spot, works out how far it must turn, and returns the distance still to go. */
float turret_move_toward_target(Moby *moby) {
    YeedilTurretVars *state = moby->pvars;
    char *saved_pos = state->last_position;
    char *position = moby->position;
    float to_target[4] __attribute__((aligned(16)));
    float aim_delta[4] __attribute__((aligned(16)));
    float speed;
    float distance;
    float yaw;
    float turn_gain;
    float pitch;

    FastVecSub(to_target, state->goal, state->last_position);
    speed = FastVecLength(state->move.velocity);
    distance = FastVecLength(to_target);
    math_approach_target_with_braking(&speed, distance, g_turret_move_accel * 0.00027777778f,
                  g_turret_move_accel * 0.00027777778f,
                  g_turret_move_max_speed * 0.016666668f);
    vec_scale_to_length(state->move.velocity, to_target, speed);
    qcopy(position, saved_pos);
    hero_set_control_motion_and_step(moby, state->move.velocity);
    qcopy(saved_pos, position);
    vec_transform_by_object_or_given(moby, aim_delta, state->move.velocity, 0);
    turn_gain = g_turret_turn_gain;
    yaw = aim_delta[1] * -turn_gain;
    state->yaw = yaw;
    state->pitch = aim_delta[0] * turn_gain;
    if (yaw > 0.78539824f) {
        state->yaw = 0.78539824f;
    } else if (yaw < -0.78539824f) {
        state->yaw = -0.78539824f;
    }
    pitch = state->pitch;
    if (pitch > 0.78539824f) {
        state->pitch = 0.78539824f;
    } else if (pitch < 0.0f) {
        state->pitch = 0.0f;
    }
    return distance;
}
