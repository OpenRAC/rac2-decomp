#include "common.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"

#include "pvars/launcher_sequence.h"
#include "structs/moby.h"

extern f32 g_spin_x_rate __attribute__((sda)), g_spin_y_rate __attribute__((sda));
extern f32 g_bob_amplitude_l07 __attribute__((sda)), g_rotation_base_step __attribute__((sda));
extern f32 g_rotation_step_a __attribute__((sda)), g_rotation_step_b __attribute__((sda));
extern f32 g_motion_rate __attribute__((sda)), g_motion_maximum __attribute__((sda));
extern f32 g_motion_scale __attribute__((sda)), g_turn_limit_l07 __attribute__((sda));
extern f32 g_turn_accel_limit __attribute__((sda));

/* Moves the object toward its target point with eased speed, spins and bobs it, then returns the
   distance left to the target. */
f32 SteerTowardTarget_pal(Moby *object)
{
    Vec4 oldPosition, oldRotation, target, difference, step, correction, delta;
    LauncherSequenceVars *state = object->pvars;
    u8 *support;
    f32 rate, distance, amount, maximum, value, nextAngle, nextStep;
    qcopy(&oldPosition, object->position);
    qcopy(&oldRotation, object->rot);
    support = state->support;
    if (support) {
        FastVecAdd(state->offset, state->offset, moby_get_ride(support)->step);
        matrix_mul_vec3(&target, state->anchor, (state->support) + 0xC0);
        FastVecAdd(&target, &target, (state->support) + 0x10);
        state->rotation[2] = *(f32 *)((u8 *)(state->support) + 0xF8);
    } else qcopy(&target, state->anchor);
    FastVecSub(&difference, &target, state->offset);
    rate = g_motion_rate * (0.00040000002f);
    distance = FastVecLength(&difference);
    amount = square_root(distance * rate * 0.5f);
    maximum = g_motion_maximum;
    maximum *= (0.020000001f);
    if (maximum < amount) amount = maximum;
    if (amount < distance) vec_scale_to_length(&step, &difference, amount);
    else qcopy(&step, &difference);
    FastVecSub(&correction, &step, state->push);
    vec_clamp_length(&correction, rate);
    FastVecAdd(state->push, state->push, &correction);
    FastVecAdd(state->offset, state->offset, state->push);
    value = FastVecDot(object->rot_rows[1], state->push);
    math_step_value_toward_target(state->rotation, (f32 *)(&state->pitch_velocity), value * g_motion_scale,
                 g_turn_limit_l07 * PAL_ACCEL(DEG_PER_SEC_SQ(1)), g_turn_limit_l07 * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                 g_turn_accel_limit * PAL_SPEED(DEG_PER_SEC(1)));
    qcopy(object->position, state->offset);
    qcopy(object->rot, state->rotation);
    value = FastAddRotations(state->sway_phase, g_rotation_base_step * PAL_SPEED(DEG_PER_SEC(1)));
    nextStep = g_rotation_step_a * PAL_SPEED(DEG_PER_SEC(1));
    nextAngle = state->angle_104;
    state->sway_phase = value;
    value = FastAddRotations(nextAngle, nextStep);
    nextStep = g_rotation_step_b * PAL_SPEED(DEG_PER_SEC(1));
    nextAngle = state->angle_108;
    state->angle_104 = value;
    state->angle_108 = FastAddRotations(nextAngle, nextStep);
    value = FastSin(state->sway_phase) * DEG(1);
    object->rot[0] = FastAddRotations(object->rot[0], g_spin_x_rate * value);
    value = FastSin(state->angle_104) * DEG(1);
    object->rot[1] = FastAddRotations(object->rot[1], g_spin_y_rate * value);
    object->position[2] += g_bob_amplitude_l07 * FastSin(state->angle_108) + state->base_z;
    FastVecSub(&delta, object->position, &oldPosition);
    moby_ride_from_poses(&state->ride, &delta, &oldRotation, object->rot);
    return vec_distance_xy(state->offset, &target);
}
