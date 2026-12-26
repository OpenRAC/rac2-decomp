#include "names.h"
/* func_PAL_L01_003DF4D8, the PAL copy of func_L01_003DAE58: the same C at 50 Hz, with its frame counts,
   rates and accelerations rescaled and the random wait in state 3 scaled by 5/6. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void muckdweller_update_targeting(void *);
extern void muckdweller_init_pal(void *);
extern void part_spawn_moving_bubbles_pal(void *);
extern void muckdweller_tick_timers_pal(void *);
extern void muckdweller_find_farthest_anchor(void *, void *);
extern void moby_move_keeping_transform_alt_pal(void *, void *);
extern s32 moby_move_keeping_transform_pal(void *, void *);
extern void muckdweller_fire_spit_shot_pal(void *, s32);
extern void part_spawn_puffs_around_point(void *, s32);
extern void part_queue_moby_for_glow(void *, s32, s32);
extern s32 FastDecTimer(void *);
extern s32 func_001163B0(void);
extern s32 math_random_int_range(s32, s32);
extern s32 math_random_int_below(s32);
extern s32 moby_dispatch_action_by_kind(void *, void *);
extern s32 level_has_pending_inner_flag(void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void SetDeathBits_pal(void *, s32, s32);
extern f32 math_fabs(f32);
extern f32 FastVecLength(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 moby_get_anim_value(void *);
extern f32 math_random_signed_float_range(f32, f32);
extern f32 coll_probe_ground_height_below(void *, s32, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_to_matrix(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern f32 weapon_compute_shot_launch_speed(void *, void *, void *, f32, f32);
extern void MobySpringTurn(void *, f32, f32, f32, f32, void *);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, s32);
extern int coll_test_hit_at_bone(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 g_monster_vector_template[] MACRO_ADDR;

/* A 16-bit struct stays in HImode, so a local copy loads with lhu and tests with sll. */
typedef struct { s16 value; } Timer16;


/* Runs the moby's state machine on obj[0x95]; from state 3 on, except 5, it then eases the
   rotation at 0xF4 and 0xF0 towards a direction, each angle clamped to 40 degrees. */
void muckdweller_update_pal(Moby *moby)
{
    f32 delta[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 inverse[16] __attribute__((aligned(16)));
    f32 old_inverse[16] __attribute__((aligned(16)));
    f32 height;
    u8 *state = moby->pvars;
    f32 rate, speed, angle, pitch;
    s32 result;

    if (moby->behavior)
        muckdweller_update_targeting(moby);
    switch (moby->behavior) {
    case 0:
        muckdweller_init_pal(moby);
        break;
    case 1:
        if (state[0x3D0]) {
            moby->flags |= 1;
            moby->collision = 0;
            moby->in_view = 0;
        }
        if (*(s32 *)(state + 0x2F4) == 1 && FastDecTimer(state + 0x3D4)) {
            if (state[0x3D0]) {
                muckdweller_find_farthest_anchor(moby, pos);
                FastVecSub(delta, pos, moby->position);
                rate = 0.033333335071802139282f;
                if (FastVecLength(delta) * rate < 0.16000001f)
                    speed = FastVecLength(delta) * rate;
                else
                    speed = 0.16000001f;
                vec_scale_to_length(delta, delta, speed);
                height = 0;
                delta[2] = weapon_compute_shot_launch_speed(moby->position, pos, &height, speed, -0.0072000003f);
                qcopy(state + 0x190, delta);
                qcopy(state + 0x390, pos);
                if (moby->next_seq != 12)
                    anim_start_blended_pal(moby, 12, 0, 2);
                if (height > 0)
                    moby->anim_speed = 51.0f / height;
                moby->collision = *(s32 *)((u8 *)moby->pclass + 0x10);
                moby->in_view = 1;
                moby->flags &= 0xfffe;
                moby_set_state(moby, 0, 2);
            } else {
                if (*(s32 *)(state + 0x41C) != -1)
                    *(s32 *)(state + 0x3F8) = *(s32 *)(state + 0x41C);
                if (moby->next_seq != 7)
                    anim_start_blended_pal(moby, 7, 0, math_random_int_range(7, 12));
                moby_set_state(moby, 3, 3);
            }
        }
        break;
    case 2: {
        f32 distance;

        FastVecAdd(moby->position, moby->position, state + 0x190);
        MobySpringTurn(moby, fast_arc_tan(*(f32 *)(state + 0x2E0) - moby->position[0], *(f32 *)(state + 0x2E4) - moby->position[1]),
                      *(f32 *)(state + 0x1D4), *(f32 *)(state + 0x1E4), *(f32 *)(state + 0x1DC) * 2, state + 0x274);
        *(f32 *)(state + 0x198) -= 0.0072000003f;
        if (*(f32 *)(state + 0x198) <= 0 && math_fabs(moby->position[2] - *(f32 *)(state + 0x398)) < -*(f32 *)(state + 0x198)) {
            moby->anim_speed = 1;
            moby->position[2] = *(f32 *)(state + 0x398);
            *(f32 *)(state + 0x198) = 0;
            distance = vec_distance_xy(moby->position, state + 0x390);
            if (distance < FastVecLength(state + 0x190)) {
                qcopy(moby->position, state + 0x390);
                qzero(state + 0x190);
            }
            if (moby->anim_flags & 2) {
                qcopy(state + 0x2B0, moby->position);
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 0, 10);
                moby->anim_speed = 1;
                *(f32 *)(state + 0x3DC) = math_random_signed_float_range(20, 45) * 0.01745329424738884f;
                if (*(s32 *)(state + 0x41C) != -1)
                    *(s32 *)(state + 0x3F8) = *(s32 *)(state + 0x41C);
                if (state[0x3D3])
                    moby_set_state(moby, 2, 3);
                else {
                    if (*(s32 *)(state + 0x3C0) != -1)
                        *(s32 *)(state + 0x1FC) = *(s32 *)(state + 0x3C0);
                    moby_set_state(moby, 3, 3);
                }
            }
        }
        break;
    }
    case 3:
        switch (moby->state) {
        case 1:
            if ((moby->anim_flags & 2) && !*(s16 *)(state + 0x3D8)) {
                int wait = math_random_int_range(180, 440);

                wait = ((s32)(wait) * 5 + 2) / 6;
                *(s16 *)(state + 0x3D8) = wait;
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 7, math_random_int_range(7, 12));
                moby_set_state(moby, 2, -1);
            }
            break;
        case 2:
            moby_move_keeping_transform_alt_pal(moby, state + 0x2B0);
            if (!moby->frame) {
                if ((*(s32 *)(state + 0x2F4) == 1 || *(s16 *)(state + 0x3D6)) &&
                    (*(s32 *)(state + 0x408) != -1 || (**(s32 **)(state + 0x400) == moby->uid && !*(s32 *)(state + 0x404)))) {
                    if (*(s32 *)(state + 0x3C0) != -1)
                        *(s32 *)(state + 0x1FC) = *(s32 *)(state + 0x3C0);
                    *(s16 *)(state + 0x3D6) = 300;
                    if (*(s32 *)(state + 0x408) != -1) {
                        if (moby->next_seq != 7)
                            anim_start_blended_pal(moby, 7, 0, math_random_int_range(7, 12));
                        moby_set_state(moby, 3, -1);
                    } else {
                        if (moby->next_seq != (func_001163B0() & 1) + 2)
                            anim_start_blended_pal(moby, (func_001163B0() & 1) + 2, 0, math_random_int_range(7, 12));
                        moby_set_state(moby, 5, -1);
                    }
                } else {
                    Timer16 timer = *(Timer16 *)(state + 0x3D8);

                    if (*(s16 *)(state + 0x3D8))
                        break;
                    if (!*(s16 *)(state + 0x3D6) && *(s32 *)(state + 0x408) == -1) {
                        *(s16 *)(state + 0x3D8) = 100;
                        if (moby->next_seq != (func_001163B0() & 1))
                            anim_start_blended_pal(moby, func_001163B0() & 1, 0, 12);
                        moby_set_state(moby, 1, 3);
                    } else if (!timer.value && *(s32 *)(state + 0x408) == -1) {
                        if (moby->next_seq != (func_001163B0() & 1) + 4)
                            anim_start_blended_pal(moby, (func_001163B0() & 1) | 4, 0, 12);
                        moby_set_state(moby, 1, 3);
                    }
                }
            }
            break;
        case 3: {
            f32 distance;

            moby_move_keeping_transform_pal(moby, state + 0x390);
            distance = vec_distance_xy(moby->position, state + 0x390);
            if (moby->anim_flags & 2) {
                if ((*(s16 *)(*(u8 **)(state + 0x2F0) + 0xAA) != 0xB1A && distance <= 3) ||
                    (*(s16 *)(*(u8 **)(state + 0x2F0) + 0xAA) == 0xB1A && distance < 1)) {
                    *(s32 *)(state + 0x404) = 150;
                    *(f32 *)(state + 0x3F4) = 0.3f;
                    *(s32 *)(state + 0x3F0) = 0;
                    if (moby->next_seq != 8)
                        anim_start_blended_pal(moby, 8, 0, math_random_int_range(4, 7));
                    moby_set_state(moby, 0, 4);
                }
                if (*(s32 *)(state + 0x2F4) != 1 && !*(s16 *)(state + 0x3D6) && *(s32 *)(state + 0x408) == -1 && !math_random_int_below(39)) {
                    if (!math_random_int_below(3)) {
                        *(s32 *)(state + 0x404) = 150;
                        *(f32 *)(state + 0x3F4) = 0.3f;
                        *(s32 *)(state + 0x3F0) = 0;
                        if (moby->next_seq != 8)
                            anim_start_blended_pal(moby, 8, 0, math_random_int_range(4, 7));
                        moby_set_state(moby, 0, 4);
                    } else {
                        if (moby->next_seq != 6)
                            anim_start_blended_pal(moby, 6, 0, math_random_int_range(12, 18));
                        moby_set_state(moby, 4, 3);
                    }
                }
            }
            break;
        }
        case 4:
            moby_move_keeping_transform_alt_pal(moby, state + 0x2B0);
            if (moby->anim_flags & 2) {
                if (!*(s32 *)(state + 0x404) || vec_distance_xy(moby->position, g_hero.motion.pos) > 7) {
                    *(s16 *)(state + 0x3D8) = 50;
                    if (moby->next_seq != (func_001163B0() & 1) + 4)
                        anim_start_blended_pal(moby, (func_001163B0() & 1) | 4, 0, 12);
                    moby_set_state(moby, 1, 3);
                }
            }
            break;
        case 5:
            MobySpringTurn(moby, fast_arc_tan(*(f32 *)(state + 0x2E0) - moby->position[0], *(f32 *)(state + 0x2E4) - moby->position[1]),
                          *(f32 *)(state + 0x1D4) * 2, *(f32 *)(state + 0x1E4), *(f32 *)(state + 0x1DC) * 2, state + 0x274);
            if (moby->anim_flags & 2) {
                if (moby->next_seq != 7)
                    anim_start_blended_pal(moby, 7, 0, math_random_int_range(7, 12));
                moby_set_state(moby, 3, -1);
            }
            break;
        }
        break;
    case 4: {
        f32 distance;
        u8 *target;

        distance = moby_get_anim_value(moby);
        target = *(u8 **)(state + 0x2F0);
        math_approach_target_with_direction_mode(&moby->rot[2], fast_arc_tan(*(f32 *)(target + 0x10) - moby->position[0], *(f32 *)(target + 0x14) - moby->position[1]),
                      *(f32 *)(state + 0x1D4), *(f32 *)(state + 0x1D8), *(f32 *)(state + 0x1DC), state + 0x274, 0);
        if (moby->seq == 8 && distance >= 18 && distance <= 23) {
            moby->anim_speed = 0.4f;
            coll_test_hit_at_bone(moby, 0, 0x4000001, 0, 1, 0, 0.2f, (f32)state[0x34], 1);
            muckdweller_fire_spit_shot_pal(moby, 0);
        } else {
            moby->anim_speed = 1;
            muckdweller_fire_spit_shot_pal(moby, 1);
        }
        if (moby->seq == 8 && distance >= 25) {
            *(f32 *)(state + 0x380) = FastCos(moby->rot[2]) * 3.25f;
            *(f32 *)(state + 0x384) = FastSin(moby->rot[2]) * 3.25f;
            *(s32 *)(state + 0x388) = 0;
            FastVecAdd(state + 0x380, state + 0x380, moby->position);
            *(f32 *)(state + 0x388) = coll_probe_ground_height_below(state + 0x380, 0, 0.5f) + 0.025f;
            part_spawn_puffs_around_point(moby, 1);
        }
        if (moby->anim_flags & 2) {
            if (moby->next_seq != 6)
                anim_start_blended_pal(moby, 6, 0, math_random_int_range(12, 18));
            moby_set_state(moby, 4, 3);
        }
        break;
    }
    case 5:
        result = moby_dispatch_action_by_kind(moby, state + 0x110);
        if (result & 1)
            moby_set_state(moby, 0, 6);
        else if (result & 2) {
            *(s32 *)(state + 0x410) = -1;
            part_spawn_moving_bubbles_pal(moby);
            if (*(s32 *)(state + 0x3C0) != -1)
                *(s32 *)(state + 0x1FC) = *(s32 *)(state + 0x3C0);
            if (*(s32 *)(state + 0x41C) != -1)
                *(s32 *)(state + 0x3F8) = *(s32 *)(state + 0x41C);
            *(s16 *)(state + 0x3D6) = 500;
            *(s16 *)(state + 0x3D8) = 25;
            if (moby->next_seq != (func_001163B0() & 1) + 4)
                anim_start_blended_pal(moby, (func_001163B0() & 1) | 4, 0, 12);
            moby_set_state(moby, 1, 3);
        }
        break;
    case 6:
        SetDeathBits_pal(moby, 0, 3);
        part_spawn_moving_bubbles_pal(moby);
        part_spawn_puffs_around_point(moby, 1);
        part_queue_moby_for_glow(moby, 0, 0);
        break;
    }
    if (moby->behavior != 5 && moby->behavior >= 3) {
        *(VecQuad *)pos = 0;
        pos[2] = moby->rot[2];
        *(VecQuad *)delta = *(VecQuad *)pos;
        euler_to_matrix(matrix, delta);
        matrix_from_basis_rows(inverse, matrix);
        matrix_from_basis_rows(old_inverse, moby->rot_rows);
        {
            f32 *v;
            u8 *target = *(u8 **)(state + 0x248);

            if (target && !level_has_pending_inner_flag(target)) {
                v = pos;
                qcopy(v, g_monster_vector_template);
            } else
                vec_scale_to_length(pos, state + 0x210, 1);
            v = pos;
            matrix_mul_vec3(v, v, inverse);
        }
        angle = fast_arc_tan(pos[2], pos[0]);
        pitch = -fast_arc_tan(pos[2], pos[1]);
        if (angle > 0.69813179969787597656f)
            angle = 0.69813179969787597656f;
        else if (angle < -0.69813179969787597656f)
            angle = -0.69813179969787597656f;
        if (pitch > 0.69813179969787597656f)
            pitch = 0.69813179969787597656f;
        else if (pitch < -0.69813179969787597656f)
            pitch = -0.69813179969787597656f;
        math_approach_target_with_direction_mode(&moby->rot[1], angle, 0.0025132746f, 0.0025132746f,
                      0.12566373f, state + 0x3EC, 0);
        math_approach_target_with_direction_mode(moby->rot, pitch, 0.0025132746f, 0.0025132746f,
                      0.12566373f, state + 0x3E8, 0);
    }
    muckdweller_tick_timers_pal(moby);
}
