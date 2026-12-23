#include "common.h"

extern char *moby_get_motion_data(char *);
extern int func_001163B0(void);
extern float math_random_float_range(float, float);
extern void FastVecAdd(void *, void *, void *), matrix_mul_vec3(void *, void *, void *);
extern int follower_get_state(char *);
extern void follower_clamp_range_spawn_sparks(char *), follower_check_hazard_contact(char *), follower_move_toward_target(char *), follower_limit_speed(char *), UpdateBankedOrientation(char *);
extern void follower_set_push_vector(char *, void *), follower_set_state(char *, int);
extern int follower_has_reached_target(char *);
extern s64 follower_try_place_at_saved_spot(char *);
extern void moby_release_motion_slot(char *), follower_start_random_push(char *), follower_start_push_from_target(char *);
extern float math_fast_sin_or_cos_b(float), math_fast_sin_or_cos_a(float), FastAddRotations(float, float);
extern void vec_scale_to_length(void *, void *, float), FastVecCross(void *, void *, void *);
extern int math_fast_helper_a(void *, float), math_random_int_range(int, int);
extern char *g_hero_l05_moby;

typedef unsigned int U128_C160 __attribute__((mode(TI)));

/* Moves a follower by its velocity, runs the shared follower updates and picks its target point
   by follower state: 3 holds an offset in the frame of another moby, 4 to 6 aim ahead of its
   target moby, 7 aims behind it, 8 circles it, and 9 (like 8 once the target point is reached)
   releases the follower when it is off screen. */
void moby_update_movement_state(char *moby)
{
    float target_point[4], up_offset[4], leader_forward[4], leader_side[4], leader_up[4];
    U128_C160 axes[2];
    float basis_rows[4], basis_side[4], basis_up[4], bounds[4], rotated_offset[4];
    char *motion = moby_get_motion_data(moby);
    char *hero, *leader;
    float direction;
    if (!motion) return;
    axes[0] = 0;
    axes[1] = 0;
    ((float *)&axes[0])[2] = 1.0f;
    ((float *)&axes[1])[0] = 1.0f;
    qcopy(motion + 0xB0, moby + 0x10);
    if (follower_get_state(moby) != 8) FastVecAdd(moby + 0x10, motion + 0x90, moby + 0x10);
    follower_clamp_range_spawn_sparks(moby);
    follower_check_hazard_contact(moby);
    follower_move_toward_target(moby);
    follower_limit_speed(moby);
    UpdateBankedOrientation(moby);
    hero = g_hero_l05_moby;
    switch (follower_get_state(moby)) {
    case 7:
        vec_scale_to_length(target_point, *(char **)(motion + 0x120) + 0xC0, -50.0f);
        FastVecAdd(target_point, *(char **)(motion + 0x120) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            follower_set_state(moby, 8);
            *(int *)(motion + 0x130) = 900;
            direction = (func_001163B0() & 1) ? -1.0f : 1.0f;
            *(float *)(motion + 0x140) = direction;
            *(float *)(motion + 0x134) = direction < 0.0f ? 1.5707964f : -1.5707964f;
            *(float *)(motion + 0x144) = math_random_float_range(5.0f, 15.0f);
        }
        break;
    case 8: {
            float *basis;
            target_point[2] = 0;
            target_point[0] = math_fast_sin_or_cos_b(*(float *)(motion + 0x134)) * *(float *)(motion + 0x144);
            target_point[1] = -math_fast_sin_or_cos_a(*(float *)(motion + 0x134)) * *(float *)(motion + 0x144);
            target_point[3] = 0;
            *(float *)(motion + 0x134) = FastAddRotations(*(float *)(motion + 0x134), *(float *)(motion + 0x140) * 0.013089972f);
            qcopy(basis_up, hero + 0x20);
            basis = basis_rows;
            FastVecCross(basis_side, &axes[1], basis_up);
            vec_scale_to_length(basis_side, basis_side, 1.0f);
            FastVecCross(basis, basis_up, basis_side);
            matrix_mul_vec3(target_point, target_point, basis);
            FastVecAdd(moby + 0x10, *(char **)(motion + 0x120) + 0x10, target_point);
            follower_set_push_vector(moby, target_point);
            if (follower_try_place_at_saved_spot(moby))follower_set_state(moby, 9);
            if (follower_has_reached_target(moby)) {
                qcopy(bounds, moby + 0x10);
                bounds[3] = 5;
                if (math_fast_helper_a(bounds, 256.0f) == -1) {
                    moby_release_motion_slot(moby);
                    follower_set_state(moby, 1);
                }
            }
            break;
        }
    case 9:
        qcopy(bounds, moby + 0x10);
        bounds[3] = 5;
        if (math_fast_helper_a(bounds, 256.0f) == -1) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
        }
        break;
    case 4:
        if (!*(char **)(motion + 0x120)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
            break;
        }
        vec_scale_to_length(target_point, *(char **)(motion + 0x120) + 0xC0, 25.0f);
        if (*(int *)(motion + 0xFC)) {
            matrix_mul_vec3(rotated_offset, motion + 0x70, *(char **)(motion + 0x120) + 0xC0);
            FastVecAdd(target_point, rotated_offset, target_point);
        }
        FastVecAdd(target_point, *(char **)(motion + 0x120) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            follower_set_state(moby, 5);
            *(int *)(motion + 0x130) = math_random_int_range(300, 600);
        }
        break;
    case 5:
        if (!*(char **)(motion + 0x120)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
            break;
        }
        vec_scale_to_length(target_point, *(char **)(motion + 0x120) + 0xC0, 5.0f);
        if (*(int *)(motion + 0xFC)) {
            matrix_mul_vec3(rotated_offset, motion + 0x70, *(char **)(motion + 0x120) + 0xC0);
            FastVecAdd(target_point, rotated_offset, target_point);
        }
        FastVecAdd(target_point, *(char **)(motion + 0x120) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
        }
        break;
    case 6:
        if (!*(char **)(motion + 0x120)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
            break;
        }
        vec_scale_to_length(target_point, *(char **)(motion + 0x120) + 0xC0, 10.0f);
        vec_scale_to_length(up_offset, *(char **)(motion + 0x120) + 0xE0, 0.05f);
        if (*(int *)(motion + 0xFC)) {
            matrix_mul_vec3(rotated_offset, motion + 0x70, *(char **)(motion + 0x120) + 0xC0);
            FastVecAdd(target_point, rotated_offset, target_point);
        }
        FastVecAdd(target_point, up_offset, target_point);
        FastVecAdd(target_point, *(char **)(motion + 0x120) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
        }
        break;
    case 3:
        leader = *(char **)(motion + 0x10);
        qcopy(leader_forward, leader + 0xC0);
        FastVecCross(leader_side, leader_forward, &axes[0]);
        vec_scale_to_length(leader_side, leader_side, 1.0f);
        FastVecCross(leader_up, leader_side, leader_forward);
        matrix_mul_vec3(target_point, motion, leader_forward);
        FastVecAdd(target_point, leader + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        break;
    case 1: if (follower_has_reached_target(moby))follower_start_random_push(moby);
        break;
    case 13: if (follower_has_reached_target(moby))follower_start_push_from_target(moby);
        break;
    }
}
