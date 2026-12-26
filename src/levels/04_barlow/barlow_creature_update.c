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

/* func_L04_003E2438: the level's state-machine update (switch on 0x95), twin of func_L11_0042F018.
   Its own -G8 unit with -frac2-hazard-labels (retail keeps the branch label on the mtc1 hazard
   nop before the 9.0f compare). What it took:
   - the hero block through the HeroView union view; switch bodies in retail address order;
     addressed block locals scoped so their stack slots are reused as retail does;
   - func_002C2210 declared with its float parameters interleaved
     (pos, size, f, f, color, mode, flag, vector, f, counter) and func_00277F48 as
     (pos, f, flag, obj, req): EABI passes floats in their own registers, so only the
     parameter order of the argument moves changes, and retail's order of those moves
     follows this prototype;
   - arg0 + 0x10 written out at each use in the 0x60 & 2 / 0x2AC|0x27C block instead of a
     local, so gcse gives the expression one reaching register with several sets; with a
     single set sched1's birthing-insn priority boost puts the reaching copy before the
     argument move and local-alloc ties the value to $a0 (retail: $v0, copied to $a0 and $s0). */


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
extern void SetDeathBits(u8 *, s32, s32);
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
extern s32 math_is_value_within_step(u8 *, f32);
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
void barlow_creature_update(Moby *moby) {
    BarlowCreatureVars *pvars;

    pvars = moby->pvars;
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

    /* First pass, on the byte at 0x95 (probably the behavior mode): reactions to being hit and
       to noticing the player, which can change the state. */
    switch (moby->behavior) {
    case 0: {
        s32 home_slot;

        home_slot = pvars->home_slot;
        if (home_slot != -1)
            break;
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
            if (pvars->unk_2C0 < 0.2f)
                object_set_linked_states(moby, 4, 3, 0, 0xC);
            if (pvars->unk_2CC != home_slot && pvars->unk_2C4 == home_slot) {
                object_set_linked_states(moby, 5, 4, 0, 0xC);
                moby_set_state(moby, 2, -1);
            }
        }
        if (pvars->unk_258 == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            if (pvars->unk_2C4 != -1) {
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(moby, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
                pvars->unk_164 = 0.0055555557f;
                moby_set_state(moby, 0xD, 2);
            } else if (pvars->unk_2AC != 0) {
                moby_set_state(moby, 0xA, 2);
            } else {
                object_set_linked_states(moby, 0, 2, 0, 0xA);
                moby_set_state(moby, 0xA, 2);
            }
        } else if (pvars->unk_2A6 != 0) {
            moby_set_state(moby, 8, 1);
            pvars->unk_2A6 = 0;
            if (pvars->unk_2A0 < 0x12C)
                pvars->unk_2A0 = math_random_int_range(0x1E0, 0x258);
            if (pvars->unk_2CC != -1) {
                moby_set_state(moby, 8, 1);
                object_set_linked_states(moby, 4, 3, 0, 0xC);
            }
        } else if (pvars->unk_2DC != -1 &&
                   point_in_path_xy(pvars->point, (u8 *)g_route_path_table[pvars->unk_2DC] + 0x10,
                                 *g_route_path_table[pvars->unk_2DC]) != 0) {
            object_set_linked_states(moby, 6, 5, 0, 0xA);
            moby_set_controller_speed_limits(moby, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
            pvars->unk_164 = 0.0055555557f;
            moby_set_state(moby, 0xD, 2);
        }
        break;
    }
    case 1:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if (pvars->unk_258 == 1 || pvars->unk_25C == 1) {
            if (pvars->unk_2AC != 0) {
                moby_set_state(moby, 0xA, 2);
            } else {
                object_set_linked_states(moby, 0, 2, 0, 0xA);
                moby_set_state(moby, 0xA, 2);
            }
        } else if (pvars->unk_2A0 == 0 && pvars->unk_30C == 0) {
            moby_set_state(moby, 1, 0);
            object_set_linked_states(moby, 5, 4, 0, 0xC);
        }
        break;
    case 2:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if ((pvars->unk_2DC == -1 ||
             point_in_path_xy(pvars->point, (u8 *)g_route_path_table[pvars->unk_2DC] + 0x10,
                           *g_route_path_table[pvars->unk_2DC]) == 0) &&
            pvars->unk_258 != 1 && pvars->unk_25C != 1) {
            if (moby->state == 0xD || moby->state == 0x10 || moby->state == 0xC) {
            } else if (moby->state == 0xF) {
                object_set_linked_states(moby, 8, 0, 1, 3);
                moby_set_state(moby, 0x10, -1);
            } else if (pvars->unk_2CC != -1 && pvars->unk_2C4 == -1) {
                object_set_linked_states(moby, 5, 4, 0, 0xC);
                moby_set_state(moby, 2, 1);
            } else {
                pvars->unk_2D0 = 0;
                object_set_linked_states(moby, 3, 1, 0, 0xC);
                moby_set_state(moby, 8, 1);
                if (pvars->unk_2D4 != -1) {
                    qcopy(pvars->home, g_linked_record_table[0] + (pvars->unk_2D4 << 7) + 0x30);
                    if (pvars->unk_12C == 0.0f)
                        pvars->unk_12C = 4.0f;
                }
                pvars->unk_2A0 = math_random_int_range(0x4B0, 0x514);
            }
        }
        break;
    case 3: {
        s32 move_flags;
        s32 home_slot;

        move_flags = moby_dispatch_action_by_kind(moby, (u8 *)pvars + 0x60);
        if (move_flags & 1) {
            SetDeathBits(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (move_flags & 2) {
            home_slot = pvars->home_slot;
            if (home_slot != -1) {
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, 7, 0);
                pvars->unk_307 = 0x78;
            } else if (pvars->unk_258 == 1 || pvars->unk_25C == 1) {
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, 0xB, 2);
            } else {
                moby_set_state(moby, 8, 1);
                object_set_linked_states(moby, 1, 1, 0, 0xA);
                pvars->unk_2A0 = math_random_int_range(0x244, 0x258);
                if (pvars->unk_2CC != -1) {
                    moby_set_state(moby, 8, 1);
                    object_set_linked_states(moby, 4, 3, 0, 0xC);
                }
            }
        }
        break;
    }
    }

    /* Second pass runs the current state (the one moby_set_state sets). */
    switch (moby->state) {
    case 1:
        if (pvars->unk_2C0 > 0.2f) {
            fast_dec_word_timer(&pvars->timer_2BC);
            if (pvars->timer_2BC >= 0x15)
                pvars->unk_124 = 0.06666667f;
            else
                ApproachValue(&pvars->unk_124, 0.0f, 0.0011111111f);
            if (moby->next_seq == 5) {
                if (pvars->timer_2BC == 0) {
                    object_set_linked_states(moby, 1, 1, 0, 0xC);
                    if (math_random_int_below(2) == 1)
                        object_set_linked_states(moby, 0, 0, 0, 0xC);
                }
                moby_wander_around_home_point(moby, pvars->home, 0.35f, 0.25f);
            } else if (moby->next_seq < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                pvars->timer_2BC = math_random_int_range(0x78, 0x2BC);
                object_set_linked_states(moby, 5, 4, 0, 0xC);
            }
        } else if (pvars->unk_2AC != 0 && (((u8 *)pvars->unk_2AC))[0x43] != 3) {
            object_set_linked_states(moby, 4, 3, 0, 0xC);
        }
        break;
    case 2:
        if (path_follow_nodes(moby, g_route_path_table[pvars->unk_2CC]) != 0) {
            moby_set_state(moby, 4, -1);
            object_set_linked_states(moby, 4, 3, 0, 0xA);
            path_set_follower_nodes(moby, g_route_path_table[pvars->unk_2CC], 0, 1);
            pvars->unk_308 = 1;
        }
        break;
    case 3:
        if (path_follow_nodes(moby, g_route_path_table[pvars->unk_2CC]) != 0) {
            moby_set_state(moby, 4, -1);
            object_set_linked_states(moby, 4, 3, 0, 0xA);
            path_set_follower_nodes(moby, g_route_path_table[pvars->unk_2CC], 1, 0);
            pvars->unk_308 = 0;
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            object_set_linked_states(moby, 0xF, 0x17, 0, 7);
            moby_set_state(moby, 0x15, -1);
        }
        break;
    case 5:
        if (FastDecTimer((u8 *)pvars + 0x300) != 0) {
            object_set_linked_states(moby, 5, 4, 0, 0xA);
            SelectRandomOtherLiveSlot(moby);
            moby_set_state(moby, 6, 0);
        }
        break;
    case 6: {
        {
        f32 home_point[4] __attribute__((aligned(16)));

        *(VecQuad *)home_point = *(VecQuad *)pvars->unk_280;
        moby_set_controller_speed_limits(moby, 0.00044444445f, 0.02666667f, 0.001163553f, 0.10471977f);
        moby_l01_turn_toward_target(moby, home_point);
        if (vec_distance_xy(moby->position, home_point) < 1.0f) {
            object_set_linked_states(moby, 1, 1, 0, 0xA);
            pvars->timer_300 = math_random_int_range(0x4B0, 0xBB8);
            moby_set_state(moby, 5, -1);
        }
        }
        break;
    }
    case 7: {
        {
        f32 home_point[4] __attribute__((aligned(16)));
        f32 max_speed;

        *(VecQuad *)home_point = *(VecQuad *)pvars->unk_280;
        moby_set_controller_speed_limits(moby, 0.0006666667f, 0.040000003f, 0.001163553f, 0.10471977f);
        object_move_along_anim_sparks(moby, home_point);
        max_speed = pvars->max_speed_16C * 30.0f;
        if (max_speed < pvars->max_speed_1E8)
            pvars->max_speed_1E8 = max_speed;
        if (vec_distance_xy(moby->position, home_point) < 1.0f || pvars->unk_1C0 >= 0x3D) {
            object_set_linked_states(moby, 1, 1, 0, 0xA);
            pvars->timer_300 = math_random_int_range(0x4B0, 0xBB8);
            moby_set_state(moby, 5, -1);
        }
        }
        break;
    }
    case 8:
        fast_dec_word_timer(&pvars->timer_2BC);
        if (pvars->timer_2BC >= 0x15)
            ApproachValue(&pvars->unk_124, 0.06666667f, 0.0019444445f);
        else
            ApproachValue(&pvars->unk_124, 0.0f, 0.0019444445f);
        if (moby->next_seq == 6) {
            if (pvars->timer_2BC == 0) {
                object_set_linked_states(moby, 3, 2, 0, 0xC);
                if (math_random_int_below(2) == 1)
                    object_set_linked_states(moby, 4, 3, 0, 0xC);
            }
            moby_wander_around_home_point(moby, pvars->home, 0.35f, 0.25f);
        } else if ((u8)(moby->next_seq - 3) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            pvars->timer_2BC = math_random_int_range(0x78, 0x2BC);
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
        moby_turn_toward_position(moby, pvars->target, (u8 *)pvars + 0x2B4, 0.001f, 0.01f, 0.1f);
        if (pvars->unk_2AC != 0) {
            moby_set_state(moby, 0x14, -1);
            object_set_linked_states(moby, 0x10, 4, 0, 0xA);
        } else if (pvars->unk_2D8 != 0) {
            moby_set_state(moby, 0xF, -1);
            object_set_linked_states(moby, 7, 5, 0, 0xA);
        } else {
            moby_set_state(moby, 0xB, -1);
            object_set_linked_states(moby, 6, 5, 0, 0xA);
        }
        break;
    case 11:
        object_move_along_anim_sparks(moby, pvars->point);
        pvars->unk_2B0 = pvars->unk_2B0 + 1;
        if (pvars->unk_2AC != 0) {
            if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) < 20.0f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(pvars->point[0] - moby->position[0],
                                                                 pvars->point[1] - moby->position[1])) < 0.17453295f) {
                object_set_linked_states(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, 0xE, -1);
            }
        } else {
            if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(pvars->point[0] - moby->position[0],
                                                                 pvars->point[1] - moby->position[1])) < 0.3490659f) {
                object_set_linked_states(moby, 0xC, 0, 0, 5);
                moby_set_state(moby, 0x11, -1);
            }
            if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) > 2.7f && (moby->seq == 5 || moby->seq == 0x10)) {
                object_set_linked_states(moby, 6, 5, 0, 4);
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            }
        }
        break;
    case 15: {
        pvars->unk_164 = 0.0069444445f;
        moby_set_controller_speed_limits(moby, 0.006666667f, 0.20000002f, 0.001163553f, 0.10471977f);
        moby_l01_turn_toward_target(moby, pvars->point);
        moby_turn_toward_position(moby, pvars->target, (u8 *)pvars + 0x2B4, 0.001f, 0.01f, 0.1f);
        pvars->unk_2B0 = pvars->unk_2B0 + 1;
        if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) < 3.5f) {
            object_set_linked_states(moby, 8, 0, 1, 3);
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 0x10, -1);
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 hit[0x30] __attribute__((aligned(16)));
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
        make_hit_descriptor(hit, moby, 1, pvars->unk_2E8, scaled);
        hit[0x19] = 1;
        *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
        hit[0x18] = 0;
        coll_process_hit(pos, 1.1f, 0, moby, hit);
        coll_sweep_from_object(moby, pos, 0x10000, 1.1f, pvars->unk_2E8 * 4.0f, z, 0, 1, 0);
        }
        break;
    }
    case 16: {
        u8 *position;

        position = moby->position;
        {
        f32 off[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(moby, 0.004166667f, 0.033333335f, 0.001163553f, 0.10471977f);
        off[0] = FastCos(moby->rot[2]) * 4.0f;
        off[1] = FastSin(moby->rot[2]) * 4.0f;
        off[2] = 0.0f;
        FastVecAdd(off, position, off);
        moby_l01_turn_toward_target(moby, pvars->point);
        pvars->unk_2B0 = pvars->unk_2B0 + 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            object_set_linked_states(moby, 2, 2, 0, 0xA);
            moby_set_state(moby, 0xC, -1);
            if (vec_distance_xy(position, g_hero.motion.pos) < 3.0f) {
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
        u8 hit[0x30] __attribute__((aligned(16)));

        moby_transform_joint_to_world((u32)moby, 1, pos);
        dir[0] = FastCos(moby->rot[2]);
        dir[1] = FastSin(moby->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(hit, moby, 0x04000001, pvars->unk_2E8, scaled);
        hit[0x19] = 1;
        *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
        hit[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, moby, hit);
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
            pvars->unk_164 = 0.00083333335f;
            if (pvars->unk_2AC != 0) {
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
            pvars->unk_164 = 0.00083333335f;
            if (pvars->unk_2AC != 0) {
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
        if (path_follow_nodes(moby, g_route_path_table[pvars->unk_2C4]) != 0) {
            moby_set_state(moby, 0x14, -1);
            object_set_linked_states(moby, 0x10, 4, 0, 0xA);
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            pvars->unk_2C4 = -1;
            pvars->unk_164 = 0.00083333335f;
            pvars->unk_2DC = -1;
        }
        break;
    case 14: {
        f32 muzzle_pos[4] __attribute__((aligned(16)));
        f32 offset[4] __attribute__((aligned(16)));
        f32 f, anim_value;
        s32 spin;

        if (pvars->unk_2AC != 0 && moby->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_2AC) + 0x68) + 0x288), 0, muzzle_pos);
            offset[0] = FastCos(moby->rot[2]) * 0.1f;
            offset[1] = FastSin(moby->rot[2]) * 0.1f;
            offset[2] = 0.0f;
            FastVecAdd(muzzle_pos, muzzle_pos, offset);
            muzzle_pos[2] -= 0.05f;
            anim_value = moby_get_anim_value(moby);
            f = math_random_float_range(0.2f, 0.9f) * 0.2f * anim_value;
            spin = math_random_int_below(2);
            if (spin == 0)
                spin = spin - 1;
            part_spawn_ground_effect(muzzle_pos, 2, f * 0.3f, f, 0x804020FF, 0, spin, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(muzzle_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -spin, g_effect_default_params, 0.0f, 0);
            pvars->anim = anim_value;
        }
        if (moby->state_time >= 0x2E) {
            object_set_linked_states(moby, 0xA, 7, 0, 0xA);
            moby_set_state(moby, 0x12, -1);
        }
        break;
    }
    case 17: {
        f32 f;

        f = moby_get_anim_value(moby);
        if (moby->seq == 0xC && f >= 10.0f && f <= 15.0f)
            coll_test_hit_at_bone(moby, 1.0f, pvars->unk_2E4, 1, 0x04000001, 1.0f, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(pvars->point[0] - moby->position[0],
                                                                 pvars->point[1] - moby->position[1])) < 0.3490659f) {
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
    /* Beam attack: charge at the muzzle joint, then extend a beam with a moving point light
       during part of the animation. */
    case 18: {
        f32 anim_frame;
        f32 damage;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) < 25.0f && pvars->unk_2AC != 0 &&
                pvars->unk_2D0 < 3) {
                if (FastDiffRots(moby->rot[2], fast_arc_tan(pvars->point[0] - moby->position[0],
                                                                     pvars->point[1] - moby->position[1])) > 0.087266475f) {
                    moby_set_state(moby, 0x14, -1);
                    object_set_linked_states(moby, 0x10, 4, 0, 0xA);
                } else {
                    object_set_linked_states(moby, 9, 6, 0, 0xA);
                    moby_set_state(moby, 0xE, -1);
                }
            } else if (vec_distance_xy(moby->position, ((u8 *)pvars->target) + 0x10) > 10.0f && pvars->unk_2AC != 0 &&
                       pvars->unk_2D0 >= 3) {
                object_set_linked_states(moby, 3, 2, 0, 0xA);
                moby_set_state(moby, 0x13, -1);
                pvars->unk_2D0 = 0;
            } else {
                moby_set_state(moby, 0x14, -1);
                object_set_linked_states(moby, 0x10, 4, 0, 0xA);
            }
            if (pvars->unk_2AC != 0) {
                pvars->unk_2D0 = pvars->unk_2D0 + 1;
            } else {
                moby_set_state(moby, 0xB, -1);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
                break;
            }
        } else if (math_is_value_within_step(moby, 3.0f) != 0 && pvars->unk_2AC != 0) {
            f32 muzzle_pos[4] __attribute__((aligned(16)));
            f32 offset[4] __attribute__((aligned(16)));

            if (FastDiffRots(moby->rot[2], fast_arc_tan(pvars->point[0] - moby->position[0],
                                                                 pvars->point[1] - moby->position[1])) < 0.78539824f) {
                s32 light_slot;
                u8 *light;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_2AC) + 0x68) + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                *(VecQuad *)pvars->end_size = *(VecQuad *)muzzle_pos;
                FastVecSub(pvars->unk_280, pvars->point, muzzle_pos);
                pvars->unk_2C8 = 0.0f;
                moby_set_flag_bit(moby, 0);
                light_slot = part_l00_alloc_effect_slot_2(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light = g_creature_light_table + (light_slot << 5);
                    qcopy(light + 0x10, pvars->end_size);
                    *(f32 *)(light + 0x1C) = 5.0f;
                    *(f32 *)(light + 0) = 1.0f;
                    *(f32 *)(light + 4) = 0.0f;
                    *(f32 *)(light + 0x18) = *(f32 *)(light + 0x18) + 1.0f;
                    *(f32 *)(light + 8) = 0.0f;
                    *(f32 *)(light + 0xC) = 0.0f;
                }
            } else {
                s32 light_slot;
                u8 *light;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_2AC) + 0x68) + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                *(VecQuad *)pvars->end_size = *(VecQuad *)muzzle_pos;
                offset[0] = FastCos(moby->rot[2]) * 25.0f;
                offset[1] = FastSin(moby->rot[2]) * 25.0f;
                offset[2] = 0.0f;
                FastVecAdd(offset, offset, moby->position);
                FastVecSub(pvars->unk_280, offset, muzzle_pos);
                pvars->unk_2C8 = 0.0f;
                moby_set_flag_bit(moby, 0);
                light_slot = part_l00_alloc_effect_slot_2(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light = g_creature_light_table + (light_slot << 5);
                    qcopy(light + 0x10, pvars->end_size);
                    *(f32 *)(light + 0x1C) = 5.0f;
                    *(f32 *)(light + 0) = 1.0f;
                    *(f32 *)(light + 4) = 0.0f;
                    *(f32 *)(light + 0x18) = *(f32 *)(light + 0x18) + 1.0f;
                    *(f32 *)(light + 8) = 0.0f;
                    *(f32 *)(light + 0xC) = 0.0f;
                }
            }
        }
        anim_frame = moby_get_anim_value(moby);
        if (anim_frame < 3.0f || moby->seq != 0xA) {
            if (pvars->unk_2AC != 0) {
                f32 muzzle_pos[4] __attribute__((aligned(16)));
                f32 offset[4] __attribute__((aligned(16)));
                f32 f;
                s32 spin;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_2AC) + 0x68) + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                f = math_random_float_range(0.2f, 0.9f) * 0.2f * pvars->anim;
                spin = math_random_int_below(2);
                if (spin == 0)
                    spin = spin - 1;
                part_spawn_ground_effect(muzzle_pos, 2, f * 0.3f, f, 0x804020FF, 0, spin, g_effect_default_params, 0.0f, 0);
                part_spawn_ground_effect(muzzle_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -spin, g_effect_default_params, 0.0f, 0);
                pvars->anim = pvars->anim + 1.0f;
            }
        }
        damage = (f32)((u8 *)pvars)[0x35];
        if (anim_frame >= 3.0f) {
            if (anim_frame < 9.0f) {
                if (moby->seq == 0xA) {
            u8 hit[0x30] __attribute__((aligned(16)));
            f32 temp_vec[4] __attribute__((aligned(16)));
                                    u8 *light;
            f32 f, size_30pct, size_4pct, size_40pct;
            s32 spin;

            pvars->unk_2C8 = pvars->unk_2C8 + 1.0f;
            vec_scale_to_length(pvars->unk_270, pvars->unk_280, pvars->unk_2C8);
            make_hit_descriptor(hit, moby, 0x04000001, damage, pvars->unk_270);
            *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
            FastVecAdd(pvars->unk_270, pvars->end_size, pvars->unk_270);
            if (CollLine(pvars->end_size, pvars->unk_270, 0, moby, hit) != 0) {
                *(VecQuad *)pvars->unk_270 = g_spark_origin_quad;
                if (flag_is_third_pending_set(moby) == 0) {
                    part_l04_spawn_paired_sparks(&g_spark_origin_quad, 0x1E);
                    moby_set_flag_bit(moby, 1);
                }
            }
            f = math_random_float_range(1.0f, 6.0f);
            spin = math_random_int_range(0x19, 0x23);
            if (spin == 0)
                spin = spin - 1;
            qcopy(temp_vec, pvars->unk_270);
            temp_vec[2] -= 0.1f;
            size_30pct = f * 0.3f;
            part_spawn_ground_effect(temp_vec, 0x19, size_30pct, f, 0xFF000080, 0, spin, g_effect_default_params, 0.0f, 0);
            spin = -spin;
            size_4pct = f * 0.04f;
            size_40pct = f * 0.4f;
            part_spawn_ground_effect(temp_vec, 5, size_4pct, size_40pct, 0x7F6F6FFF, 1, spin, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(temp_vec, 0x14, size_40pct, f * 0.2f, 0xFF4080FF, 1, spin, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, size_30pct, f, 0x80CA00CB, 0, spin, g_effect_default_params, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, size_4pct, size_40pct, 0x7F6F6FFF, 1, -spin, g_effect_default_params, 0.0f, 0);
            gfx_add_draw_callback_third(object_draw_linked_beam, moby);
            if (pvars->light_slot >= 0) {
                light = g_creature_light_table + (pvars->light_slot << 5);
                qcopy(light + 0x10, pvars->unk_270);
                *(f32 *)(light + 0x1C) = 5.0f;
                *(f32 *)(light + 0) = 1.0f;
                *(f32 *)(light + 4) = 0.0f;
                *(f32 *)(light + 0x18) = *(f32 *)(light + 0x18) + 1.0f;
                *(f32 *)(light + 8) = 0.0f;
                *(f32 *)(light + 0xC) = 0.0f;
            }
                }
            }
        }
        if (anim_frame >= 9.0f && anim_frame < 15.0f && moby->seq == 0xA) {
                        
            if (vec_distance_xy(pvars->end_size, pvars->unk_270) > 0.5f) {
                u8 hit[0x30] __attribute__((aligned(16)));
                f32 temp_vec[4] __attribute__((aligned(16)));
                f32 spark_pos[4] __attribute__((aligned(16)));
                u8 *light;
                f32 f, size_40pct;
                s32 spin;

                pvars->unk_2C8 = pvars->unk_2C8 + 1.0f;
                vec_scale_to_length(pvars->unk_270, pvars->unk_280, pvars->unk_2C8);
                make_hit_descriptor(hit, moby, 0x04000001, damage, pvars->unk_270);
                *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
                FastVecAdd(pvars->unk_270, pvars->end_size, pvars->unk_270);
                if (CollLine(pvars->end_size, pvars->unk_270, 0, moby, hit) != 0) {
                    *(VecQuad *)pvars->unk_270 = g_spark_origin_quad;
                    if (flag_is_third_pending_set(moby) == 0) {
                        part_l04_spawn_paired_sparks(&g_spark_origin_quad, 0x1E);
                        moby_set_flag_bit(moby, 1);
                    }
                }
                vec_scale_to_length(temp_vec, pvars->unk_280, 1.6666667f);
                FastVecAdd(pvars->end_size, pvars->end_size, temp_vec);
                f = math_random_float_range(1.0f, 6.0f);
                spin = math_random_int_range(0x19, 0x23);
                if (spin == 0)
                    spin = spin - 1;
                qcopy(spark_pos, pvars->unk_270);
                spark_pos[2] -= 0.1f;
                part_spawn_ground_effect(spark_pos, 0x19, f * 0.3f, f, 0xFF000080, 0, spin, g_effect_default_params, 0.0f, 0);
                spin = -spin;
                size_40pct = f * 0.4f;
                part_spawn_ground_effect(spark_pos, 5, f * 0.04f, size_40pct, 0x7F6F6FFF, 1, spin, g_effect_default_params, 0.0f, 0);
                part_spawn_ground_effect(spark_pos, 0x14, size_40pct, f * 0.2f, 0xFF4080FF, 1, spin, g_effect_default_params, 0.0f, 0);
                gfx_add_draw_callback_third(object_draw_linked_beam, moby);
                if (pvars->light_slot >= 0) {
                    light = g_creature_light_table + (pvars->light_slot << 5);
                    qcopy(light + 0x10, pvars->unk_270);
                    *(f32 *)(light + 0x1C) = 5.0f;
                    *(f32 *)(light + 0) = 1.0f;
                    *(f32 *)(light + 4) = 0.0f;
                    *(f32 *)(light + 0x18) = *(f32 *)(light + 0x18) + 1.0f;
                    *(f32 *)(light + 8) = 0.0f;
                    *(f32 *)(light + 0xC) = 0.0f;
                }
            } else if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        } else if (anim_frame > 15.0f && moby->seq == 0xA) {
            if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        }
        break;
    }
    case 19: {
        u8 *position = moby->position;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(position, ((u8 *)pvars->target) + 0x10) < 25.0f && pvars->unk_2AC != 0) {
                moby_set_state(moby, 0x14, -1);
                object_set_linked_states(moby, 5, 4, 0, 0xA);
            } else {
                moby_set_state(moby, 0xB, -1);
                object_set_linked_states(moby, 6, 5, 0, 0xA);
            }
        } else if (vec_distance_xy(position, ((u8 *)pvars->target) + 0x10) < 6.0f) {
            object_set_linked_states(moby, 9, 6, 0, 0xA);
            moby_set_state(moby, 0xE, -1);
        }
        break;
    }
    case 20:
        if (FastDiffRots(moby->rot[2], fast_arc_tan(pvars->point[0] - moby->position[0],
                                                             pvars->point[1] - moby->position[1])) <= 0.087266475f) {
            object_set_linked_states(moby, 9, 6, 0, 0xA);
            moby_set_state(moby, 0xE, -1);
        } else {
            moby_step_controller(moby, moby->position, fast_arc_tan(*(f32 *)(((u8 *)pvars->target) + 0x10) - moby->position[0],
                                                           *(f32 *)(((u8 *)pvars->target) + 0x14) - moby->position[1]));
        }
        break;
    case 21:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->unk_308 == 0) {
                object_set_linked_states(moby, 5, 4, 0, 0);
                moby_set_state(moby, 2, -1);
            } else {
                object_set_linked_states(moby, 5, 4, 0, 0);
                moby_set_state(moby, 3, -1);
            }
        } else if (moby->next_seq == 0xF) {
            moby_set_controller_speed_limits(moby, 0.13333334f, 0.06666667f, 0.009696275f, 0.6981318f);
            path_follow_nodes(moby, g_route_path_table[pvars->unk_2CC]);
        }
        break;
    }
    object_update_age_timer(moby);
    if (moby->position[2] < 40.0f) {
        SetDeathBits(moby, 0, 3);
        DeleteMoby(moby);
    }
}
