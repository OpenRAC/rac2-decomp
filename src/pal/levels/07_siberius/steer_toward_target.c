#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SteerTowardTargetVars {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ f32 unk_C0[4];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ f32 unk_E0[4];
    /* 0xF0 */ f32 unk_F0[4];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ u8 pad_10C[0x4];
    /* 0x110 */ void *support;
    /* 0x114 */ u8 pad_114[0x4];
    /* 0x118 */ f32 unk_118;
} SteerTowardTargetVars;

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

/* Moves the object toward its target point with eased speed, spins and bobs it, then returns the
   distance left to the target. */
f32 SteerTowardTarget_pal(Moby *moby)
{
    Vector old_position, old_rotation, target, difference, step, correction, delta;
    SteerTowardTargetVars *state = moby->pvars;
    u8 *support;
    f32 rate, distance, amount, maximum, value, next_angle, next_step;
    qcopy(&old_position, moby->position);
    qcopy(&old_rotation, moby->rot);
    support = state->support;
    if (support) {
        FastVecAdd(state->unk_F0, state->unk_F0, (u8 *)moby_get_private_value_2(support) + 0x10);
        matrix_mul_vec3(&target, state->unk_D0, ((u8 *)state->support) + 0xC0);
        FastVecAdd(&target, &target, ((u8 *)state->support) + 0x10);
        state->unk_E0[2] = *(f32 *)((u8 *)((u8 *)state->support) + 0xF8);
    } else qcopy(&target, state->unk_D0);
    FastVecSub(&difference, &target, state->unk_F0);
    rate = g_motion_rate * (0.00040000002f);
    distance = FastVecLength(&difference);
    amount = square_root(distance * rate * 0.5f);
    maximum = g_motion_maximum;
    maximum *= (0.020000001f);
    if (maximum < amount) amount = maximum;
    if (amount < distance) vec_scale_to_length(&step, &difference, amount);
    else qcopy(&step, &difference);
    FastVecSub(&correction, &step, state->unk_C0);
    vec_clamp_length(&correction, rate);
    FastVecAdd(state->unk_C0, state->unk_C0, &correction);
    FastVecAdd(state->unk_F0, state->unk_F0, state->unk_C0);
    value = FastVecDot(moby->rot_rows[1], state->unk_C0);
    math_step_value_toward_target(state->unk_E0, (f32 *)((u8 *)state + 0x11C), value * g_motion_scale,
                 g_turn_l07_limit * 6.981318e-06f, g_turn_l07_limit * 6.981318e-06f,
                 g_turn_accel_limit * 0.0003490659f);
    qcopy(moby->position, state->unk_F0);
    qcopy(moby->rot, state->unk_E0);
    value = FastAddRotations(state->unk_100, g_rotation_base_step * 0.0003490659f);
    next_step = g_rotation_step_a * 0.0003490659f;
    next_angle = state->unk_104;
    state->unk_100 = value;
    value = FastAddRotations(next_angle, next_step);
    next_step = g_rotation_step_b * 0.0003490659f;
    next_angle = state->unk_108;
    state->unk_104 = value;
    state->unk_108 = FastAddRotations(next_angle, next_step);
    value = FastSin(state->unk_100) * 0.017453294f;
    moby->rot[0] = FastAddRotations(moby->rot[0], g_spin_x_rate * value);
    value = FastSin(state->unk_104) * 0.017453294f;
    moby->rot[1] = FastAddRotations(moby->rot[1], g_spin_y_rate * value);
    moby->position[2] += g_bob_l07_amplitude * FastSin(state->unk_108) + state->unk_118;
    FastVecSub(&delta, moby->position, &old_position);
    mat_combine_and_store((u8 *)state + 0x50, &delta, &old_rotation, moby->rot);
    return vec_distance_xy(state->unk_F0, &target);
}
