#include "names.h"
/* Updates motion and clamps the independent yaw and pitch components.
 * Full position transfers use the approved helper; the measured speed local is scalar. */
#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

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
    char *state = moby->pvars;
    char *saved_pos = state + 0x180;
    char *position = moby->position;
    float to_target[4] __attribute__((aligned(16)));
    float aim_delta[4] __attribute__((aligned(16)));
    float speed;
    float distance;
    float yaw;
    float turn_gain;
    float pitch;

    FastVecSub(to_target, state + 0x190, state + 0x180);
    speed = FastVecLength(state + 0xF0);
    distance = FastVecLength(to_target);
    math_approach_target_with_braking(&speed, distance, g_turret_move_accel * 0.00027777778f,
                  g_turret_move_accel * 0.00027777778f,
                  g_turret_move_max_speed * 0.016666668f);
    vec_scale_to_length(state + 0xF0, to_target, speed);
    qcopy(position, saved_pos);
    hero_set_control_motion_and_step(moby, state + 0xF0);
    qcopy(saved_pos, position);
    vec_transform_by_object_or_given(moby, aim_delta, state + 0xF0, 0);
    turn_gain = g_turret_turn_gain;
    yaw = aim_delta[1] * -turn_gain;
    *(float *)(state + 0x1A8) = yaw;
    *(float *)(state + 0x1AC) = aim_delta[0] * turn_gain;
    if (yaw > 0.78539824f) {
        *(float *)(state + 0x1A8) = 0.78539824f;
    } else if (yaw < -0.78539824f) {
        *(float *)(state + 0x1A8) = -0.78539824f;
    }
    pitch = *(float *)(state + 0x1AC);
    if (pitch > 0.78539824f) {
        *(float *)(state + 0x1AC) = 0.78539824f;
    } else if (pitch < 0.0f) {
        *(float *)(state + 0x1AC) = 0.0f;
    }
    return distance;
}
