#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowCreatureVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 home[4];
    /* 0x120 */ u8 pad_120[0x4];
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ u8 pad_128[0x4];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x34];
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 pad_168[0x4];
    /* 0x16C */ f32 max_speed_16C;
    /* 0x170 */ u8 pad_170[0x50];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0x24];
    /* 0x1E8 */ f32 max_speed_1E8;
    /* 0x1EC */ u8 pad_1EC[0x44];
    /* 0x230 */ f32 point[4];
    /* 0x240 */ void *target;
    /* 0x244 */ u8 pad_244[0x14];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ f32 end_size[4];
    /* 0x270 */ f32 unk_270[4];
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ u8 pad_290[0x10];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 pad_2A2[0x4];
    /* 0x2A6 */ s16 unk_2A6;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ void *unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x4];
    /* 0x2B8 */ f32 anim;
    /* 0x2BC */ s32 timer_2BC;
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 light_slot;
    /* 0x2E4 */ f32 unk_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ s32 home_slot;
    /* 0x2F4 */ u8 pad_2F4[0xC];
    /* 0x300 */ s16 timer_300;
    /* 0x302 */ u8 pad_302[0x5];
    /* 0x307 */ s8 unk_307;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
} BarlowCreatureVars;

extern s32 g_barlow_state_flags[];
extern s32 g_game_l04_mode;
extern s32 *g_route_path_table[];
extern u8 *g_linked_record_table[] __attribute__((sda));
extern char g_effect_default_params[] __attribute__((sda));
extern u8 g_creature_light_table[];
extern VecQuad g_spark_origin_quad;
extern s32 barlow_enemy_update_core(u8 *);
extern void object_update_age_timer(u8 *);
extern void object_draw_linked_beam(u8 *);
extern void object_move_along_anim_sparks(u8 *, void *);
extern void SelectRandomOtherLiveSlot(u8 *);
extern s32 flag_set_second_pending(u8 *);
extern void moby_set_controller_speed_limits(u8 *, f32, f32, f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern void anim_start_blended(u8 *a0, u32 a1, u32 a2, u32 a3);
extern s32 math_random_int_range(s32, s32);
extern s32 math_random_int_below(s32);
extern s32 point_in_path_xy(void *, void *, s32);
extern s32 moby_dispatch_action_by_kind(u8 *, void *);
extern void SetDeathBits_us2(u8 *, s32, s32);
extern void part_queue_moby_for_glow(u8 *, s32, void *);
extern void DeleteMoby(void *);
extern f32 math_random_float_range(f32, f32);
extern s32 fast_dec_word_timer(void *);
extern s32 FastDecTimer(void *);
extern f32 ApproachValue(f32 *, f32, f32);
extern void moby_wander_around_home_point(u8 *, void *, f32, f32);
extern s32 path_follow_nodes(u8 *, void *);
extern s32 path_set_follower_nodes(u8 *, void *, s32, s32);
extern f32 moby_turn_toward_position(u8 *, void *, void *, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern s32 moby_l01_turn_toward_target(u8 *, void *);
extern f32 FastCos(f32 a0);
extern f32 FastSin(f32 a0);
extern void FastVecScale(void *, void *, f32);
extern void make_hit_descriptor(void *, void *, s32, f32, void *);
extern int coll_sweep_from_object(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 coll_process_hit(void *, f32, s32, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern s32 moby_move_to_target_temp_limits(u8 *, void *, f32, s32, f32, f32);
extern f32 moby_get_anim_value(u8 *);
extern void *part_spawn_ground_effect(void *, u32, f32, f32, u32, u32, s32, void *, f32, s32);
extern s32 coll_test_hit_at_bone(void *, f32, f32, s32, s32, f32, s32, s32, s32);
extern s32 math_is_value_within_step_us2(u8 *, f32);
extern void moby_set_flag_bit(u8 *, s32);
extern s32 part_l00_alloc_effect_slot_2(void *, f32, f32, f32, f32, f32);
extern s32 CollLine(void *, void *, s32, void *, void *);
extern s32 flag_is_third_pending_set(u8 *);
extern void part_l04_spawn_paired_sparks(void *, s32);
extern void gfx_add_draw_callback_third(void *, void *);
extern void gfx_free_point_light(s32);
extern s32 moby_step_controller(u8 *, void *, f32);
extern void object_set_linked_states(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Updates the main creature on this level. It picks its next action (idle, walk, chase, attack) based on the player and plays the matching animations and sounds. */
void barlow_creature_update_us2(Moby *moby) {
    BarlowCreatureVars *vars;

    vars = moby->pvars;
    if (g_barlow_state_flags[0] == 1) {
        if (g_game_l04_mode == 2) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        } else {
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
        }
    }
    if (barlow_enemy_update_core(moby) != 0) {
        DeleteMoby(moby);
        return;
    }

    switch (moby->behavior) {
    case 0: {
        s32 home_slot;

        home_slot = vars->home_slot;
        if (home_slot != -1)
            break;
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
            if (vars->unk_2C0 < 0.2f)
                object_set_linked_states(moby, 4, 3, 0, 0xC);
            if (vars->unk_2CC != home_slot && vars->unk_2C4 == home_slot) {
                object_set_linked_states(moby, 5, 4, 0, 0xC);
                moby_set_state(moby, 2, -1);
            }
        }
        if (vars->unk_258 == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            if (vars->unk_2C4 != -1) {
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(moby, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
                vars->unk_164 = 0.0055555557f;
                moby_set_state(moby, 0xD, 2);
            } else if (vars->unk_2AC != 0) {
                moby_set_state(moby, 0xA, 2);
            } else {
                object_set_linked_states(moby, 0, 2, 0, 0xA);
                moby_set_state(moby, 0xA, 2);
            }
        } else if (vars->unk_2A6 != 0) {
            moby_set_state(moby, 8, 1);
            vars->unk_2A6 = 0;
            if (vars->unk_2A0 < 0x12C)
                vars->unk_2A0 = math_random_int_range(0x1E0, 0x258);
            if (vars->unk_2CC != -1) {
                moby_set_state(moby, 8, 1);
                object_set_linked_states(moby, 4, 3, 0, 0xC);
            }
        } else if (vars->unk_2DC != -1 &&
                   point_in_path_xy(vars->point, (u8 *)g_route_path_table[vars->unk_2DC] + 0x10,
                                 *g_route_path_table[vars->unk_2DC]) != 0) {
            object_set_linked_states(moby, 6, 5, 0, 0xA);
            moby_set_controller_speed_limits(moby, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
            vars->unk_164 = 0.0055555557f;
            moby_set_state(moby, 0xD, 2);
        }
        break;
    }
    case 1:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if (vars->unk_258 == 1 || vars->unk_25C == 1) {
            if (vars->unk_2AC != 0) {
                moby_set_state(moby, 0xA, 2);
            } else {
                object_set_linked_states(moby, 0, 2, 0, 0xA);
                moby_set_state(moby, 0xA, 2);
            }
        } else if (vars->unk_2A0 == 0 && vars->unk_30C == 0) {
            moby_set_state(moby, 1, 0);
            object_set_linked_states(moby, 5, 4, 0, 0xC);
        }
        break;
    case 2:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if ((vars->unk_2DC == -1 ||
             point_in_path_xy(vars->point, (u8 *)g_route_path_table[vars->unk_2DC] + 0x10,
                           *g_route_path_table[vars->unk_2DC]) == 0) &&
            vars->unk_258 != 1 && vars->unk_25C != 1) {
            if (moby->state == 0xD || moby->state == 0x10 || moby->state == 0xC) {
            } else if (moby->state == 0xF) {
                object_set_linked_states(moby, 8, 0, 1, 3);
                moby_set_state(moby, 0x10, -1);
            } else if (vars->unk_2CC != -1 && vars->unk_2C4 == -1) {
                object_set_linked_states(moby, 5, 4, 0, 0xC);
                moby_set_state(moby, 2, 1);
            } else {
                vars->unk_2D0 = 0;
                object_set_linked_states(moby, 3, 1, 0, 0xC);
                moby_set_state(moby, 8, 1);
                if (vars->unk_2D4 != -1) {
                    qcopy(vars->home, g_linked_record_table[0] + (vars->unk_2D4 << 7) + 0x30);
                    if (vars->unk_12C == 0.0f)
                        vars->unk_12C = 4.0f;
                }
                vars->unk_2A0 = math_random_int_range(0x4B0, 0x514);
            }
        }
        break;
    case 3: {
        s32 move_flags;
        s32 home_slot;

        move_flags = moby_dispatch_action_by_kind(moby, (u8 *)vars + 0x60);
        if (move_flags & 1) {
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (move_flags & 2) {
            home_slot = vars->home_slot;
            if (home_slot != -1) {
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, 7, 0);
                vars->unk_307 = 0x78;
            } else if (vars->unk_258 == 1 || vars->unk_25C == 1) {
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, 0xB, 2);
            } else {
                moby_set_state(moby, 8, 1);
                object_set_linked_states(moby, 1, 1, 0, 0xA);
                vars->unk_2A0 = math_random_int_range(0x244, 0x258);
                if (vars->unk_2CC != -1) {
                    moby_set_state(moby, 8, 1);
                    object_set_linked_states(moby, 4, 3, 0, 0xC);
                }
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 1:
        if (vars->unk_2C0 > 0.2f) {
            fast_dec_word_timer(&vars->timer_2BC);
            if (vars->timer_2BC >= 0x15)
                vars->unk_124 = 0.06666667f;
            else
                ApproachValue(&vars->unk_124, 0.0f, 0.0011111111f);
            if (moby->next_seq == 5) {
                if (vars->timer_2BC == 0) {
                    object_set_linked_states(moby, 1, 1, 0, 0xC);
                    if (math_random_int_below(2) == 1)
                        object_set_linked_states(moby, 0, 0, 0, 0xC);
                }
                moby_wander_around_home_point(moby, vars->home, 0.35f, 0.25f);
            } else if (moby->next_seq < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                vars->timer_2BC = math_random_int_range(0x78, 0x2BC);
                object_set_linked_states(moby, 5, 4, 0, 0xC);
            }
        } else if (vars->unk_2AC != 0 && (((u8 *)vars->unk_2AC))[0x43] != 3) {
            object_set_linked_states(moby, 4, 3, 0, 0xC);
        }
        break;
    case 2:
        if (path_follow_nodes(moby, g_route_path_table[vars->unk_2CC]) != 0) {
            moby_set_state(moby, 4, -1);
            object_set_linked_states(moby, 4, 3, 0, 0xA);
            path_set_follower_nodes(moby, g_route_path_table[vars->unk_2CC], 0, 1);
            vars->unk_308 = 1;
        }
        break;
    case 3:
        if (path_follow_nodes(moby, g_route_path_table[vars->unk_2CC]) != 0) {
            moby_set_state(moby, 4, -1);
            object_set_linked_states(moby, 4, 3, 0, 0xA);
            path_set_follower_nodes(moby, g_route_path_table[vars->unk_2CC], 1, 0);
            vars->unk_308 = 0;
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            object_set_linked_states(moby, 0xF, 0x17, 0, 7);
            moby_set_state(moby, 0x15, -1);
        }
        break;
    case 5:
        if (FastDecTimer((u8 *)vars + 0x300) != 0) {
            object_set_linked_states(moby, 5, 4, 0, 0xA);
            SelectRandomOtherLiveSlot(moby);
            moby_set_state(moby, 6, 0);
        }
        break;
    case 6: {
        {
        f32 home_point[4] __attribute__((aligned(16)));

        *(VecQuad *)home_point = *(VecQuad *)vars->unk_280;
        moby_set_controller_speed_limits(moby, 0.00044444445f, 0.02666667f, 0.001163553f, 0.10471977f);
        moby_l01_turn_toward_target(moby, home_point);
        if (vec_distance_xy(moby->position, home_point) < 1.0f) {
            object_set_linked_states(moby, 1, 1, 0, 0xA);
            vars->timer_300 = math_random_int_range(0x4B0, 0xBB8);
            moby_set_state(moby, 5, -1);
        }
        }
        break;
    }
    case 7: {
        {
        f32 home_point[4] __attribute__((aligned(16)));
        f32 m;

        *(VecQuad *)home_point = *(VecQuad *)vars->unk_280;
        moby_set_controller_speed_limits(moby, 0.0006666667f, 0.040000003f, 0.001163553f, 0.10471977f);
        object_move_along_anim_sparks(moby, home_point);
        m = vars->max_speed_16C * 30.0f;
        if (m < vars->max_speed_1E8)
            vars->max_speed_1E8 = m;
        if (vec_distance_xy(moby->position, home_point) < 1.0f || vars->unk_1C0 >= 0x3D) {
            object_set_linked_states(moby, 1, 1, 0, 0xA);
            vars->timer_300 = math_random_int_range(0x4B0, 0xBB8);
            moby_set_state(moby, 5, -1);
        }
        }
        break;
    }
    case 8:
        fast_dec_word_timer(&vars->timer_2BC);
        if (vars->timer_2BC >= 0x15)
            ApproachValue(&vars->unk_124, 0.06666667f, 0.0019444445f);
        else
            ApproachValue(&vars->unk_124, 0.0f, 0.0019444445f);
        if (moby->next_seq == 6) {
            if (vars->timer_2BC == 0) {
                object_set_linked_states(moby, 3, 2, 0, 0xC);
                if (math_random_int_below(2) == 1)
                    object_set_linked_states(moby, 4, 3, 0, 0xC);
            }
            moby_wander_around_home_point(moby, vars->home, 0.35f, 0.25f);
        } else if ((u8)(moby->next_seq - 3) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            vars->timer_2BC = math_random_int_range(0x78, 0x2BC);
            object_set_linked_states(moby, 6, 5, 0, 0xC);
        }
        break;
    case 9:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            object_set_linked_states(moby, 5, 4, 0, 0xC);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 10:
        moby_turn_toward_position(moby, vars->target, (u8 *)vars + 0x2B4, 0.001f, 0.01f, 0.1f);
        if (vars->unk_2AC != 0) {
            moby_set_state(moby, 0x14, -1);
            object_set_linked_states(moby, 0x10, 4, 0, 0xA);
        } else if (vars->unk_2D8 != 0) {
            moby_set_state(moby, 0xF, -1);
            object_set_linked_states(moby, 7, 5, 0, 0xA);
        } else {
            moby_set_state(moby, 0xB, -1);
            object_set_linked_states(moby, 6, 5, 0, 0xA);
        }
        break;
    case 11:
        object_move_along_anim_sparks(moby, vars->point);
        vars->unk_2B0 = vars->unk_2B0 + 1;
        if (vars->unk_2AC != 0) {
            if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) < 20.0f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(vars->point[0] - moby->position[0],
                                                                 vars->point[1] - moby->position[1])) < 0.17453295f) {
                object_set_linked_states(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, 0xE, -1);
            }
        } else {
            if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(vars->point[0] - moby->position[0],
                                                                 vars->point[1] - moby->position[1])) < 0.3490659f) {
                object_set_linked_states(moby, 0xC, 0, 0, 5);
                moby_set_state(moby, 0x11, -1);
            }
            if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) > 2.7f && (moby->seq == 5 || moby->seq == 0x10)) {
                object_set_linked_states(moby, 6, 5, 0, 4);
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            }
        }
        break;
    case 15: {
        vars->unk_164 = 0.0069444445f;
        moby_set_controller_speed_limits(moby, 0.006666667f, 0.20000002f, 0.001163553f, 0.10471977f);
        moby_l01_turn_toward_target(moby, vars->point);
        moby_turn_toward_position(moby, vars->target, (u8 *)vars + 0x2B4, 0.001f, 0.01f, 0.1f);
        vars->unk_2B0 = vars->unk_2B0 + 1;
        if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) < 3.5f) {
            object_set_linked_states(moby, 8, 0, 1, 3);
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 0x10, -1);
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 req[0x30] __attribute__((aligned(16)));
        f32 z;

        moby_transform_joint_to_world((u32)moby, 1, pos);
        dir[0] = FastCos(moby->rot[2]);
        dir[1] = FastSin(moby->rot[2]);
        dir[2] = 0.0f;
        z = dir[2];
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(req, moby, 1, vars->unk_2E8, scaled);
        req[0x19] = 1;
        *(u16 *)(req + 0x1A) = (u16)moby->oclass;
        req[0x18] = 0;
        coll_process_hit(pos, 1.1f, 0, moby, req);
        coll_sweep_from_object(moby, pos, 0x10000, 1.1f, vars->unk_2E8 * 4.0f, z, 0, 1, 0);
        }
        break;
    }
    case 16: {
        u8 *p;

        p = moby->position;
        {
        f32 off[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(moby, 0.004166667f, 0.033333335f, 0.001163553f, 0.10471977f);
        off[0] = FastCos(moby->rot[2]) * 4.0f;
        off[1] = FastSin(moby->rot[2]) * 4.0f;
        off[2] = 0.0f;
        FastVecAdd(off, p, off);
        moby_l01_turn_toward_target(moby, vars->point);
        vars->unk_2B0 = vars->unk_2B0 + 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            object_set_linked_states(moby, 2, 2, 0, 0xA);
            moby_set_state(moby, 0xC, -1);
            if (vec_distance_xy(p, g_hero.motion.pos) < 3.0f) {
                moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                if (moby->next_seq != 0x11)
                    anim_start_blended(moby, 0x11, 0, 0xA);
                moby_set_state(moby, 0x17, -1);
            }
        }
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 req[0x30] __attribute__((aligned(16)));

        moby_transform_joint_to_world((u32)moby, 1, pos);
        dir[0] = FastCos(moby->rot[2]);
        dir[1] = FastSin(moby->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(req, moby, 0x04000001, vars->unk_2E8, scaled);
        req[0x19] = 1;
        *(u16 *)(req + 0x1A) = (u16)moby->oclass;
        req[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, moby, req);
        }
        break;
    }
    case 23: {
        moby_set_controller_speed_limits(moby, 0.0011111111f, 0.033333335f, 0.001163553f, 0.10471977f);
        {
        f32 home_point[4] __attribute__((aligned(16)));

        vec_scale_to_length(home_point, moby->rot_rows, -5.5f);
        FastVecAdd(home_point, home_point, moby->position);
        moby_move_to_target_temp_limits(moby, home_point, fast_arc_tan(home_point[0] - moby->position[0], home_point[1] - moby->position[1]), 0x10, -1.0f, -1.0f);
        }
        if (moby->state_time >= 0x79) {
            vars->unk_164 = 0.00083333335f;
            if (vars->unk_2AC != 0) {
                moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                object_set_linked_states(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, 0xE, -1);
            } else {
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    }
    case 12:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_164 = 0.00083333335f;
            if (vars->unk_2AC != 0) {
                moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                object_set_linked_states(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, 0xE, -1);
            } else {
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, 0xB, -1);
            }
        }
        break;
    case 13:
        moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if (path_follow_nodes(moby, g_route_path_table[vars->unk_2C4]) != 0) {
            moby_set_state(moby, 0x14, -1);
            object_set_linked_states(moby, 0x10, 4, 0, 0xA);
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            vars->unk_2C4 = -1;
            vars->unk_164 = 0.00083333335f;
            vars->unk_2DC = -1;
        }
        break;
    case 14: {
        f32 position[4] __attribute__((aligned(16)));
        f32 offset[4] __attribute__((aligned(16)));
        f32 scale, g;
        s32 n;

        if (vars->unk_2AC != 0 && moby->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_2AC) + 0x68) + 0x288), 0, position);
            offset[0] = FastCos(moby->rot[2]) * 0.1f;
            offset[1] = FastSin(moby->rot[2]) * 0.1f;
            offset[2] = 0.0f;
            FastVecAdd(position, position, offset);
            position[2] -= 0.05f;
            g = moby_get_anim_value(moby);
            scale = math_random_float_range(0.2f, 0.9f) * 0.2f * g;
            n = math_random_int_below(2);
            if (n == 0)
                n = n - 1;
            part_spawn_ground_effect(position, 2, scale * 0.3f, scale, 0x804020FF, 0, n, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(position, 2, scale * 0.04f, scale * 0.4f, 0x7F6F6FFF, 1, -n, g_effect_default_params, 0.0f, 0);
            vars->anim = g;
        }
        if (moby->state_time >= 0x2E) {
            object_set_linked_states(moby, 0xA, 7, 0, 0xA);
            moby_set_state(moby, 0x12, -1);
        }
        break;
    }
    case 17: {
        f32 scale;

        scale = moby_get_anim_value(moby);
        if (moby->seq == 0xC && scale >= 10.0f && scale <= 15.0f)
            coll_test_hit_at_bone(moby, 1.0f, vars->unk_2E4, 1, 0x04000001, 1.0f, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(vars->point[0] - moby->position[0],
                                                                 vars->point[1] - moby->position[1])) < 0.3490659f) {
                object_set_linked_states(moby, 0xC, 0, 0, 0xA);
                moby_set_state(moby, 0x11, -1);
            } else {
                moby_set_state(moby, 0xB, -1);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            }
        }
        break;
    }
    case 18: {
        f32 t;
        f32 hp;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) < 25.0f && vars->unk_2AC != 0 &&
                vars->unk_2D0 < 3) {
                if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->point[0] - moby->position[0],
                                                                     vars->point[1] - moby->position[1])) > 0.087266475f) {
                    moby_set_state(moby, 0x14, -1);
                    object_set_linked_states(moby, 0x10, 4, 0, 0xA);
                } else {
                    object_set_linked_states(moby, 9, 6, 0, 0xA);
                    moby_set_state(moby, 0xE, -1);
                }
            } else if (vec_distance_xy(moby->position, ((u8 *)vars->target) + 0x10) > 10.0f && vars->unk_2AC != 0 &&
                       vars->unk_2D0 >= 3) {
                object_set_linked_states(moby, 3, 2, 0, 0xA);
                moby_set_state(moby, 0x13, -1);
                vars->unk_2D0 = 0;
            } else {
                moby_set_state(moby, 0x14, -1);
                object_set_linked_states(moby, 0x10, 4, 0, 0xA);
            }
            if (vars->unk_2AC != 0) {
                vars->unk_2D0 = vars->unk_2D0 + 1;
            } else {
                moby_set_state(moby, 0xB, -1);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                break;
            }
        } else if (math_is_value_within_step_us2(moby, 3.0f) != 0 && vars->unk_2AC != 0) {
            f32 position[4] __attribute__((aligned(16)));
            f32 offset[4] __attribute__((aligned(16)));

            if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->point[0] - moby->position[0],
                                                                 vars->point[1] - moby->position[1])) < 0.78539824f) {
                s32 k;
                u8 *l;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_2AC) + 0x68) + 0x288), 0, position);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(position, position, offset);
                position[2] -= 0.05f;
                *(VecQuad *)vars->end_size = *(VecQuad *)position;
                FastVecSub(vars->unk_280, vars->point, position);
                vars->unk_2C8 = 0.0f;
                moby_set_flag_bit(moby, 0);
                k = part_l00_alloc_effect_slot_2(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                vars->light_slot = k;
                if (k >= 0) {
                    l = g_creature_light_table + (k << 5);
                    qcopy(l + 0x10, vars->end_size);
                    *(f32 *)(l + 0x1C) = 5.0f;
                    *(f32 *)(l + 0) = 1.0f;
                    *(f32 *)(l + 4) = 0.0f;
                    *(f32 *)(l + 0x18) = *(f32 *)(l + 0x18) + 1.0f;
                    *(f32 *)(l + 8) = 0.0f;
                    *(f32 *)(l + 0xC) = 0.0f;
                }
            } else {
                s32 k;
                u8 *l;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_2AC) + 0x68) + 0x288), 0, position);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(position, position, offset);
                position[2] -= 0.05f;
                *(VecQuad *)vars->end_size = *(VecQuad *)position;
                offset[0] = FastCos(moby->rot[2]) * 25.0f;
                offset[1] = FastSin(moby->rot[2]) * 25.0f;
                offset[2] = 0.0f;
                FastVecAdd(offset, offset, moby->position);
                FastVecSub(vars->unk_280, offset, position);
                vars->unk_2C8 = 0.0f;
                moby_set_flag_bit(moby, 0);
                k = part_l00_alloc_effect_slot_2(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                vars->light_slot = k;
                if (k >= 0) {
                    l = g_creature_light_table + (k << 5);
                    qcopy(l + 0x10, vars->end_size);
                    *(f32 *)(l + 0x1C) = 5.0f;
                    *(f32 *)(l + 0) = 1.0f;
                    *(f32 *)(l + 4) = 0.0f;
                    *(f32 *)(l + 0x18) = *(f32 *)(l + 0x18) + 1.0f;
                    *(f32 *)(l + 8) = 0.0f;
                    *(f32 *)(l + 0xC) = 0.0f;
                }
            }
        }
        t = moby_get_anim_value(moby);
        if (t < 3.0f || moby->seq != 0xA) {
            if (vars->unk_2AC != 0) {
                f32 position[4] __attribute__((aligned(16)));
                f32 offset[4] __attribute__((aligned(16)));
                f32 scale;
                s32 n;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_2AC) + 0x68) + 0x288), 0, position);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(position, position, offset);
                position[2] -= 0.05f;
                scale = math_random_float_range(0.2f, 0.9f) * 0.2f * vars->anim;
                n = math_random_int_below(2);
                if (n == 0)
                    n = n - 1;
                part_spawn_ground_effect(position, 2, scale * 0.3f, scale, 0x804020FF, 0, n, g_effect_default_params, 0.0f, 0);
                part_spawn_ground_effect(position, 2, scale * 0.04f, scale * 0.4f, 0x7F6F6FFF, 1, -n, g_effect_default_params, 0.0f, 0);
                vars->anim = vars->anim + 1.0f;
            }
        }
        hp = (f32)((u8 *)vars)[0x35];
        if (t >= 3.0f) {
            if (t < 9.0f) {
                if (moby->seq == 0xA) {
            u8 req[0x30] __attribute__((aligned(16)));
            f32 v30[4] __attribute__((aligned(16)));
                                    u8 *l;
            f32 scale, scale_30, scale_04, scale_40;
            s32 n;

            vars->unk_2C8 = vars->unk_2C8 + 1.0f;
            vec_scale_to_length(vars->unk_270, vars->unk_280, vars->unk_2C8);
            make_hit_descriptor(req, moby, 0x04000001, hp, vars->unk_270);
            *(u16 *)(req + 0x1A) = (u16)moby->oclass;
            FastVecAdd(vars->unk_270, vars->end_size, vars->unk_270);
            if (CollLine(vars->end_size, vars->unk_270, 0, moby, req) != 0) {
                *(VecQuad *)vars->unk_270 = g_spark_origin_quad;
                if (flag_is_third_pending_set(moby) == 0) {
                    part_l04_spawn_paired_sparks(&g_spark_origin_quad, 0x1E);
                    moby_set_flag_bit(moby, 1);
                }
            }
            scale = math_random_float_range(1.0f, 6.0f);
            n = math_random_int_range(0x19, 0x23);
            if (n == 0)
                n = n - 1;
            qcopy(v30, vars->unk_270);
            v30[2] -= 0.1f;
            scale_30 = scale * 0.3f;
            part_spawn_ground_effect(v30, 0x19, scale_30, scale, 0xFF000080, 0, n, g_effect_default_params, 0.0f, 0);
            n = -n;
            scale_04 = scale * 0.04f;
            scale_40 = scale * 0.4f;
            part_spawn_ground_effect(v30, 5, scale_04, scale_40, 0x7F6F6FFF, 1, n, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(v30, 0x14, scale_40, scale * 0.2f, 0xFF4080FF, 1, n, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(vars->end_size, 0xA, scale_30, scale, 0x80CA00CB, 0, n, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(vars->end_size, 0xA, scale_04, scale_40, 0x7F6F6FFF, 1, -n, g_effect_default_params, 0.0f, 0);
            gfx_add_draw_callback_third(object_draw_linked_beam, moby);
            if (vars->light_slot >= 0) {
                l = g_creature_light_table + (vars->light_slot << 5);
                qcopy(l + 0x10, vars->unk_270);
                *(f32 *)(l + 0x1C) = 5.0f;
                *(f32 *)(l + 0) = 1.0f;
                *(f32 *)(l + 4) = 0.0f;
                *(f32 *)(l + 0x18) = *(f32 *)(l + 0x18) + 1.0f;
                *(f32 *)(l + 8) = 0.0f;
                *(f32 *)(l + 0xC) = 0.0f;
            }
                }
            }
        }
        if (t >= 9.0f && t < 15.0f && moby->seq == 0xA) {
                        
            if (vec_distance_xy(vars->end_size, vars->unk_270) > 0.5f) {
                u8 req[0x30] __attribute__((aligned(16)));
                f32 v30[4] __attribute__((aligned(16)));
                f32 v40[4] __attribute__((aligned(16)));
                u8 *l;
                f32 scale, scale_40;
                s32 n;

                vars->unk_2C8 = vars->unk_2C8 + 1.0f;
                vec_scale_to_length(vars->unk_270, vars->unk_280, vars->unk_2C8);
                make_hit_descriptor(req, moby, 0x04000001, hp, vars->unk_270);
                *(u16 *)(req + 0x1A) = (u16)moby->oclass;
                FastVecAdd(vars->unk_270, vars->end_size, vars->unk_270);
                if (CollLine(vars->end_size, vars->unk_270, 0, moby, req) != 0) {
                    *(VecQuad *)vars->unk_270 = g_spark_origin_quad;
                    if (flag_is_third_pending_set(moby) == 0) {
                        part_l04_spawn_paired_sparks(&g_spark_origin_quad, 0x1E);
                        moby_set_flag_bit(moby, 1);
                    }
                }
                vec_scale_to_length(v30, vars->unk_280, 1.6666667f);
                FastVecAdd(vars->end_size, vars->end_size, v30);
                scale = math_random_float_range(1.0f, 6.0f);
                n = math_random_int_range(0x19, 0x23);
                if (n == 0)
                    n = n - 1;
                qcopy(v40, vars->unk_270);
                v40[2] -= 0.1f;
                part_spawn_ground_effect(v40, 0x19, scale * 0.3f, scale, 0xFF000080, 0, n, g_effect_default_params, 0.0f, 0);
                n = -n;
                scale_40 = scale * 0.4f;
                part_spawn_ground_effect(v40, 5, scale * 0.04f, scale_40, 0x7F6F6FFF, 1, n, g_effect_default_params, 0.0f, 0);
                part_spawn_ground_effect(v40, 0x14, scale_40, scale * 0.2f, 0xFF4080FF, 1, n, g_effect_default_params, 0.0f, 0);
                gfx_add_draw_callback_third(object_draw_linked_beam, moby);
                if (vars->light_slot >= 0) {
                    l = g_creature_light_table + (vars->light_slot << 5);
                    qcopy(l + 0x10, vars->unk_270);
                    *(f32 *)(l + 0x1C) = 5.0f;
                    *(f32 *)(l + 0) = 1.0f;
                    *(f32 *)(l + 4) = 0.0f;
                    *(f32 *)(l + 0x18) = *(f32 *)(l + 0x18) + 1.0f;
                    *(f32 *)(l + 8) = 0.0f;
                    *(f32 *)(l + 0xC) = 0.0f;
                }
            } else if (vars->light_slot >= 0) {
                gfx_free_point_light(vars->light_slot);
                vars->light_slot = -1;
            }
        } else if (t > 15.0f && moby->seq == 0xA) {
            if (vars->light_slot >= 0) {
                gfx_free_point_light(vars->light_slot);
                vars->light_slot = -1;
            }
        }
        break;
    }
    case 19: {
        u8 *p = moby->position;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(p, ((u8 *)vars->target) + 0x10) < 25.0f && vars->unk_2AC != 0) {
                moby_set_state(moby, 0x14, -1);
                object_set_linked_states(moby, 5, 4, 0, 0xA);
            } else {
                moby_set_state(moby, 0xB, -1);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
            }
        } else if (vec_distance_xy(p, ((u8 *)vars->target) + 0x10) < 6.0f) {
            object_set_linked_states(moby, 9, 6, 0, 0xA);
            moby_set_state(moby, 0xE, -1);
        }
        break;
    }
    case 20:
        if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->point[0] - moby->position[0],
                                                             vars->point[1] - moby->position[1])) <= 0.087266475f) {
            object_set_linked_states(moby, 9, 6, 0, 0xA);
            moby_set_state(moby, 0xE, -1);
        } else {
            moby_step_controller(moby, moby->position, fast_arc_tan(*(f32 *)(((u8 *)vars->target) + 0x10) - moby->position[0],
                                                           *(f32 *)(((u8 *)vars->target) + 0x14) - moby->position[1]));
        }
        break;
    case 21:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->unk_308 == 0) {
                object_set_linked_states(moby, 5, 4, 0, 0);
                moby_set_state(moby, 2, -1);
            } else {
                object_set_linked_states(moby, 5, 4, 0, 0);
                moby_set_state(moby, 3, -1);
            }
        } else if (moby->next_seq == 0xF) {
            moby_set_controller_speed_limits(moby, 0.13333334f, 0.06666667f, 0.009696275f, 0.6981318f);
            path_follow_nodes(moby, g_route_path_table[vars->unk_2CC]);
        }
        break;
    }
    object_update_age_timer(moby);
    if (moby->position[2] < 40.0f) {
        SetDeathBits_us2(moby, 0, 3);
        DeleteMoby(moby);
    }
}
