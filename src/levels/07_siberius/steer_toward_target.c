#include "common.h"
#include "pvars/launcher_sequence.h"
#include "structs/moby.h"

typedef union { s32 q __attribute__((mode(TI))); f32 f[4]; } Vector;
extern char *moby_get_private_value_2(u8 *);
extern void FastVecAdd(void *, void *, void *), matrix_mul_vec3(void *, void *, void *);
extern void FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, f32);
extern f32 FastVecLength(void *), square_root(f32), FastVecDot(void *, void *);
extern void vec_clamp_length(void *, f32), mat_combine_and_store(void *, void *, void *, void *);
extern f32 math_step_value_toward_target(f32 *, f32 *, f32, f32, f32, f32);
extern f32 FastAddRotations(f32, f32), FastSin(f32), vec_distance_xy(void *, void *);
extern f32 g_spin_x_rate __attribute__((sda)), g_spin_y_rate __attribute__((sda));
extern f32 g_bob_l07_amplitude __attribute__((sda)), g_rotation_base_step __attribute__((sda));
extern f32 g_rotation_step_a __attribute__((sda)), g_rotation_step_b __attribute__((sda));
extern f32 g_motion_rate __attribute__((sda)), g_motion_maximum __attribute__((sda));
extern f32 g_motion_scale __attribute__((sda)), g_turn_l07_limit __attribute__((sda));
extern f32 g_turn_accel_limit __attribute__((sda));

/* Moves the object smoothly toward its target point (relative to the platform it rides, if any) and eases its turning angles. Returns the distance left to the target. */
f32 SteerTowardTarget(Moby *object)
{
    Vector oldPosition, oldRotation, target, difference, step, correction, delta;
    LauncherSequenceVars *state = object->pvars;
    u8 *support;
    f32 rate, distance, amount, maximum, value, nextAngle, nextStep;
    qcopy(&oldPosition, object->position);
    qcopy(&oldRotation, object->rot);
    support = state->support;
    if (support) {
        FastVecAdd(state->offset, state->offset, (u8 *)moby_get_private_value_2(support) + 0x10);
        matrix_mul_vec3(&target, state->anchor, ((u8 *)state->support) + 0xC0);
        FastVecAdd(&target, &target, ((u8 *)state->support) + 0x10);
        state->rotation[2] = *(f32 *)((u8 *)((u8 *)state->support) + 0xF8);
    } else qcopy(&target, state->anchor);
    FastVecSub(&difference, &target, state->offset);
    rate = g_motion_rate * (1.0f / 3600.0f);
    distance = FastVecLength(&difference);
    amount = square_root(distance * rate * 0.5f);
    maximum = g_motion_maximum;
    maximum *= (1.0f / 60.0f);
    if (maximum < amount) amount = maximum;
    if (amount < distance) vec_scale_to_length(&step, &difference, amount);
    else qcopy(&step, &difference);
    FastVecSub(&correction, &step, state->push);
    vec_clamp_length(&correction, rate);
    FastVecAdd(state->push, state->push, &correction);
    FastVecAdd(state->offset, state->offset, state->push);
    value = FastVecDot(object->rot_rows[1], state->push);
    math_step_value_toward_target(state->rotation, (f32 *)(&state->pitch_velocity), value * g_motion_scale,
                 g_turn_l07_limit * 0.0000048481374f, g_turn_l07_limit * 0.0000048481374f,
                 g_turn_accel_limit * 0.00029088825f);
    qcopy(object->position, state->offset);
    qcopy(object->rot, state->rotation);
    value = FastAddRotations(state->sway_phase, g_rotation_base_step * 0.00029088825f);
    nextStep = g_rotation_step_a * 0.00029088825f;
    nextAngle = state->angle_104;
    state->sway_phase = value;
    value = FastAddRotations(nextAngle, nextStep);
    nextStep = g_rotation_step_b * 0.00029088825f;
    nextAngle = state->angle_108;
    state->angle_104 = value;
    state->angle_108 = FastAddRotations(nextAngle, nextStep);
    value = FastSin(state->sway_phase) * 0.017453294f;
    object->rot[0] = FastAddRotations(object->rot[0], g_spin_x_rate * value);
    value = FastSin(state->angle_104) * 0.017453294f;
    object->rot[1] = FastAddRotations(object->rot[1], g_spin_y_rate * value);
    object->position[2] += g_bob_l07_amplitude * FastSin(state->angle_108) + state->base_z;
    FastVecSub(&delta, object->position, &oldPosition);
    mat_combine_and_store(&state->ride, &delta, &oldRotation, object->rot);
    return vec_distance_xy(state->offset, &target);
}
