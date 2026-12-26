#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SaurBeastVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 home[4];
    /* 0x120 */ u8 pad_120[0x4];
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ u8 pad_128[0x4];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x34];
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 pad_168[0xC8];
    /* 0x230 */ f32 end_size[4];
    /* 0x240 */ f32 unk_240[4];
    /* 0x250 */ f32 unk_250[4];
    /* 0x260 */ u8 pad_260[0x10];
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ s16 unk_276;
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ void *unk_27C;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ s32 timer;
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 light_slot;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
} SaurBeastVars;

/* func_L11_0042F018: the level's state-machine update (switch on 0x95), twin of func_L04_003E2438.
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


extern s32 g_enemy_freeze_flag[];
extern s32 *g_path_l11_table[];
extern u8 *const g_moby_l11_table[] __attribute__((sda));
extern u8 *g_arena_camera_table[] __attribute__((sda));
extern s32 g_active_rider_count[] __attribute__((sda));
extern char g_identity_l11_matrix[] __attribute__((sda));
extern u8 g_turret_beam_table[];
extern VecQuad g_aim_position;

extern void saur_beast_update_base(u8 *);
extern void saur_beast_step_timer_clear_flags(u8 *);
extern void saur_beast_draw_beam(u8 *);
extern void joba_walk_and_scatter_dust(u8 *, void *);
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
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_free_point_light(s32);
extern s32 moby_step_controller(u8 *, void *, f32);
extern void anim_play_on_self_and_owner(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Updates the Jobian Saur-Beast each frame: picks its next action from its current state, walks toward or attacks the player, and puffs smoke and effects. */
void saur_beast_update(Moby *saur) {
    SaurBeastVars *pvars;

    if (g_enemy_freeze_flag[0] != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
        saur->unk_BC = 1;
        saur->collision = 0;
        saur->flags = (saur->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    if (saur->unk_BC != 0) {
        saur->flags = (saur->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        saur->collision = saur->pclass->collision;
        saur->unk_BC = 0;
    }
    pvars = saur->pvars;
    saur_beast_update_base(saur);

    switch (saur->behavior) {
    case 0:
        if (flag_set_second_pending(saur) != 0) {
            moby_set_controller_speed_limits(saur, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
            if (pvars->unk_290 < 0.2f)
                anim_play_on_self_and_owner(saur, 0, 0, 0, 0xC);
            if (pvars->unk_29C != -1) {
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
                moby_set_state(saur, 5, -1);
            }
        }
        if (pvars->unk_274 == 2 && g_hero.state.current != HERO_STATE_STAND_STILL && pvars->unk_2C8 == 0) {
            if (pvars->unk_294 != -1) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(saur, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
                pvars->unk_164 = 0.0055555557f;
                moby_set_state(saur, 0x11, 2);
            } else if (pvars->unk_27C != 0) {
                moby_set_state(saur, 0xE, 2);
            } else {
                anim_play_on_self_and_owner(saur, 2, 2, 0, 0xA);
                moby_set_state(saur, 0xE, 2);
            }
        } else if (pvars->unk_276 != 0) {
            moby_set_state(saur, 0xB, 1);
            pvars->unk_276 = 0;
            if (pvars->unk_270 < 0x12C)
                pvars->unk_270 = math_random_int_range(0x1E0, 0x258);
            if (pvars->unk_29C != -1) {
                moby_set_state(saur, 0xB, 0xC);
                anim_play_on_self_and_owner(saur, 4, 3, 0, 0xC);
            }
        } else if (pvars->unk_2AC != -1 &&
                   point_in_path_xy(&g_hero.motion, (u8 *)g_path_l11_table[pvars->unk_2AC] + 0x10,
                                 *g_path_l11_table[pvars->unk_2AC]) != 0) {
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
            moby_set_controller_speed_limits(saur, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
            pvars->unk_164 = 0.0055555557f;
            moby_set_state(saur, 0x11, 2);
        }
        break;
    case 1:
        if (flag_set_second_pending(saur) != 0)
            moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if ((u16)(pvars->unk_274 - 1) < 2) {
            if (pvars->unk_27C != 0) {
                moby_set_state(saur, 0xE, 2);
            } else if (pvars->unk_294 != -1) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(saur, 0.016666668f, 0.5f, 0.001163553f, 0.10471977f);
                pvars->unk_164 = 0.0055555557f;
                moby_set_state(saur, 0x11, 2);
            } else {
                anim_play_on_self_and_owner(saur, 2, 2, 0, 0xA);
                moby_set_state(saur, 0xE, 2);
            }
        } else if (pvars->unk_270 == 0) {
            moby_set_state(saur, 1, 0);
            anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
        }
        break;
    case 2:
        if (flag_set_second_pending(saur) != 0)
            moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if (pvars->unk_2AC == -1 ||
            point_in_path_xy(&g_hero.motion, (u8 *)g_path_l11_table[pvars->unk_2AC] + 0x10,
                          *g_path_l11_table[pvars->unk_2AC]) == 0) {
            if ((u16)(pvars->unk_274 - 1) >= 2) {
                if (saur->state == 0x11 || saur->state == 0x14 || saur->state == 0x10) {
                } else if (saur->state == 0x13) {
                    anim_play_on_self_and_owner(saur, 8, 0, 1, 3);
                    moby_set_state(saur, 0x14, -1);
                } else if (pvars->unk_29C != -1 && pvars->unk_294 == -1) {
                    anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
                    moby_set_state(saur, 5, 1);
                } else {
                    pvars->unk_2A0 = 0;
                    anim_play_on_self_and_owner(saur, 3, 1, 0, 0xC);
                    moby_set_state(saur, 0xB, 1);
                    if (pvars->unk_2A4 != -1) {
                        qcopy(pvars->home, g_arena_camera_table[0] + (pvars->unk_2A4 << 7) + 0x30);
                        if (pvars->unk_12C == 0.0f)
                            pvars->unk_12C = 4.0f;
                    }
                    pvars->unk_270 = math_random_int_range(0x4B0, 0x514);
                }
            }
            if (g_hero.state.current == HERO_STATE_RIDE && pvars->unk_2C4 != -1) {
                if (saur->next_seq != 6)
                    anim_start_blended(saur, 6, 0, math_random_int_range(5, 0xF));
                moby_set_state(saur, 0xD, 4);
                moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.0033936962f, 0.26179942f);
            }
            if (pvars->unk_2BC != -1 && pvars->unk_274 != 2 && pvars->unk_27C != 0 &&
                (g_moby_l11_table[0] + (pvars->unk_2BC << 8))[0x20] != 2) {
                moby_set_state(saur, 2, 0);
                anim_play_on_self_and_owner(saur, 4, 1, 0, 0xF);
                saur->anim_speed = math_random_float_range(0.5f, 1.25f);
            }
        }
        break;
    case 4:
        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (saur->next_seq != 6)
                anim_start_blended(saur, 6, 0, 0xA);
            moby_set_state(saur, 0xF, 2);
        }
        break;
    case 3: {
        s32 action_flags;

        action_flags = moby_dispatch_action_by_kind(saur, (u8 *)pvars + 0x60);
        if (action_flags & 1) {
            g_active_rider_count[0] = g_active_rider_count[0] - 1;
            SetDeathBits(saur, 0, 3);
            part_queue_moby_for_glow(saur, 0, 0);
            return;
        }
        if (action_flags & 2) {
            if ((u16)(pvars->unk_274 - 1) < 2) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_state(saur, 0xF, 2);
                if (pvars->unk_2BC != -1) {
                    moby_set_state(saur, 0x18, -1);
                    anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
                }
            } else {
                moby_set_state(saur, 0xB, 1);
                anim_play_on_self_and_owner(saur, 1, 1, 0, 0xA);
                pvars->unk_270 = math_random_int_range(0x244, 0x258);
                if (pvars->unk_29C != -1) {
                    moby_set_state(saur, 0xB, 0xC);
                    anim_play_on_self_and_owner(saur, 4, 3, 0, 0xC);
                }
            }
        }
        break;
    }
    }

    switch (saur->state) {
    case 1:
        if (pvars->unk_290 > 0.2f) {
            fast_dec_word_timer(&pvars->timer);
            if (pvars->timer >= 0x15)
                pvars->unk_124 = 0.06666667f;
            else
                ApproachValue(&pvars->unk_124, 0.0f, 0.0011111111f);
            if (saur->next_seq == 5) {
                if (pvars->timer == 0) {
                    anim_play_on_self_and_owner(saur, 1, 1, 0, 0xC);
                    if (math_random_int_below(2) == 1)
                        anim_play_on_self_and_owner(saur, 0, 0, 0, 0xC);
                }
                moby_wander_around_home_point(saur, pvars->home, 0.35f, 0.25f);
            } else if (saur->next_seq < 2 && (saur->anim_flags & MOBY_ANIM_ENDED)) {
                pvars->timer = math_random_int_range(0x78, 0x2BC);
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
            }
        } else if (pvars->unk_27C != 0 && (((u8 *)pvars->unk_27C))[0x43] != 0) {
            anim_play_on_self_and_owner(saur, 0, 0, 0, 0xC);
        }
        break;
    case 2:
        if ((g_moby_l11_table[0] + (pvars->unk_2BC << 8))[0x20] == 2 && pvars->unk_27C != 0) {
            moby_set_state(saur, 3, -1);
            anim_start_blended(pvars->unk_27C, 0xB, 0, 0xF);
        }
        break;
    case 3: {
        u8 *p;

        p = pvars->unk_27C;
        if ((p[0x60] & 2) || p == 0)
            moby_set_state(saur, 0xE, 2);
        break;
    }
    case 5:
        if (pvars->unk_29C != -1 && path_follow_nodes(saur, g_path_l11_table[pvars->unk_29C]) != 0) {
            moby_set_state(saur, 7, -1);
            anim_play_on_self_and_owner(saur, 4, 3, 0, 0xA);
            path_set_follower_nodes(saur, g_path_l11_table[pvars->unk_29C], 0, 1);
            pvars->unk_2C0 = 1;
        }
        break;
    case 6:
        if (pvars->unk_29C != -1 && path_follow_nodes(saur, g_path_l11_table[pvars->unk_29C]) != 0) {
            moby_set_state(saur, 7, -1);
            anim_play_on_self_and_owner(saur, 4, 3, 0, 0xA);
            path_set_follower_nodes(saur, g_path_l11_table[pvars->unk_29C], 1, 0);
            pvars->unk_2C0 = 0;
        }
        break;
    case 7:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 0xE, 0xA, 0, 7);
            moby_set_state(saur, 0x19, -1);
        }
        break;
    case 13:
        path_follow_nodes(saur, g_path_l11_table[pvars->unk_2C4]);
        break;
    case 11:
        fast_dec_word_timer(&pvars->timer);
        if (pvars->timer >= 0x15)
            ApproachValue(&pvars->unk_124, 0.06666667f, 0.0019444445f);
        else
            ApproachValue(&pvars->unk_124, 0.0f, 0.0019444445f);
        if (saur->next_seq == 6) {
            if (pvars->timer == 0) {
                anim_play_on_self_and_owner(saur, 3, 2, 0, 0xC);
                if (math_random_int_below(2) == 1)
                    anim_play_on_self_and_owner(saur, 4, 3, 0, 0xC);
            }
            moby_wander_around_home_point(saur, pvars->home, 0.35f, 0.25f);
        } else if ((u8)(saur->next_seq - 3) < 2 && (saur->anim_flags & MOBY_ANIM_ENDED)) {
            pvars->timer = math_random_int_range(0x78, 0x2BC);
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xC);
        }
        break;
    case 12:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
            moby_set_state(saur, 5, -1);
        }
        break;
    case 14:
        moby_turn_toward_position(saur, g_hero.moby, (u8 *)pvars + 0x284, 0.001f, 0.01f, 0.1f);
        if (pvars->unk_27C != 0) {
            moby_set_state(saur, 0x18, -1);
            anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
        } else if (pvars->unk_2A8 != 0) {
            moby_set_state(saur, 0x13, -1);
            anim_play_on_self_and_owner(saur, 7, 5, 0, 0xA);
        } else {
            moby_set_state(saur, 0xF, -1);
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
        }
        break;
    case 15:
        joba_walk_and_scatter_dust(saur, &g_hero.motion);
        pvars->unk_280 = pvars->unk_280 + 1;
        if (pvars->unk_27C != 0) {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 20.0f &&
                FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < 0.17453295f) {
                anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                moby_set_state(saur, 0x12, -1);
            }
        } else {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 2.7f &&
                FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < 0.3490659f) {
                anim_play_on_self_and_owner(saur, 0xC, 0, 0, 5);
                moby_set_state(saur, 0x15, -1);
            }
            if (vec_distance_xy(saur->position, g_hero.motion.pos) > 2.7f && (saur->seq == 5 || saur->seq == 0xF)) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 4);
                moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            }
        }
        break;
    case 19: {
        pvars->unk_164 = 0.0069444445f;
        moby_set_controller_speed_limits(saur, 0.006666667f, 0.20000002f, 0.001163553f, 0.10471977f);
        moby_l01_turn_toward_target(saur, &g_hero.motion);
        moby_turn_toward_position(saur, g_hero.moby, (u8 *)pvars + 0x284, 0.001f, 0.01f, 0.1f);
        pvars->unk_280 = pvars->unk_280 + 1;
        if (vec_distance_xy(saur->position, g_hero.motion.pos) < 2.1f) {
            anim_play_on_self_and_owner(saur, 8, 0, 1, 3);
            saur->anim_speed = 1.0f;
            moby_set_state(saur, 0x14, -1);
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 hit_descriptor[0x30] __attribute__((aligned(16)));

        moby_transform_joint_to_world((u32)saur, 1, pos);
        dir[0] = FastCos(saur->rot[2]);
        dir[1] = FastSin(saur->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(hit_descriptor, saur, 0x10001, pvars->unk_2B8, scaled);
        hit_descriptor[0x19] = 1;
        *(u16 *)(hit_descriptor + 0x1A) = (u16)saur->oclass;
        hit_descriptor[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, saur, hit_descriptor);
        }
        break;
    }
    case 20: {
        u8 *p;

        p = saur->position;
        {
        f32 ahead_pos[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(saur, 0.004166667f, 0.033333335f, 0.001163553f, 0.10471977f);
        ahead_pos[0] = FastCos(saur->rot[2]) * 4.0f;
        ahead_pos[1] = FastSin(saur->rot[2]) * 4.0f;
        ahead_pos[2] = 0.0f;
        FastVecAdd(ahead_pos, p, ahead_pos);
        moby_l01_turn_toward_target(saur, &g_hero.motion);
        pvars->unk_280 = pvars->unk_280 + 1;
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 2, 2, 0, 0xA);
            moby_set_state(saur, 0x10, -1);
            if (vec_distance_xy(p, g_hero.motion.pos) < 3.0f) {
                moby_set_controller_speed_limits(saur, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                if (saur->next_seq != 0x10)
                    anim_start_blended(saur, 0x10, 0, 0xA);
                moby_set_state(saur, 0x1B, -1);
            }
        }
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 hit_descriptor[0x30] __attribute__((aligned(16)));

        moby_transform_joint_to_world((u32)saur, 1, pos);
        dir[0] = FastCos(saur->rot[2]);
        dir[1] = FastSin(saur->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(hit_descriptor, saur, 0x10001, pvars->unk_2B8, scaled);
        hit_descriptor[0x19] = 1;
        *(u16 *)(hit_descriptor + 0x1A) = (u16)saur->oclass;
        hit_descriptor[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, saur, hit_descriptor);
        }
        break;
    }
    case 27: {
        moby_set_controller_speed_limits(saur, 0.0011111111f, 0.033333335f, 0.001163553f, 0.10471977f);
        {
        f32 v[4] __attribute__((aligned(16)));

        vec_scale_to_length(v, saur->rot_rows, -5.5f);
        FastVecAdd(v, v, saur->position);
        moby_move_to_target_temp_limits(saur, v, fast_arc_tan(v[0] - saur->position[0], v[1] - saur->position[1]), 0x10, -1.0f, -1.0f);
        }
        if (saur->state_time >= 0x79) {
            pvars->unk_164 = 0.00083333335f;
            if (pvars->unk_27C != 0) {
                moby_set_controller_speed_limits(saur, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                moby_set_state(saur, 0x12, -1);
            } else {
                moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_state(saur, 0xF, -1);
            }
        }
        break;
    }
    case 16:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            pvars->unk_164 = 0.00083333335f;
            if (pvars->unk_27C != 0) {
                moby_set_controller_speed_limits(saur, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                moby_set_state(saur, 0x12, -1);
            } else {
                moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_state(saur, 0xF, -1);
            }
        }
        break;
    case 17:
        moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
        if (path_follow_nodes(saur, g_path_l11_table[pvars->unk_294]) != 0) {
            moby_set_state(saur, 0x18, -1);
            anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
            moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            pvars->unk_164 = 0.00083333335f;
            pvars->unk_294 = -1;
            pvars->unk_2AC = -1;
            if (pvars->unk_27C == 0)
                moby_set_state(saur, 0xE, 2);
        }
        break;
    case 18: {
        f32 spark_pos[4] __attribute__((aligned(16)));
        f32 spark_offset[4] __attribute__((aligned(16)));
        f32 f, g;
        s32 n;

        if (pvars->unk_27C != 0 && saur->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_27C) + 0x68) + 0x278), 0, spark_pos);
            spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
            spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
            spark_offset[2] = 0.0f;
            FastVecAdd(spark_pos, spark_pos, spark_offset);
            spark_pos[2] -= 0.05f;
            g = moby_get_anim_value(saur);
            f = math_random_float_range(0.2f, 0.9f) * 0.2f * g;
            n = math_random_int_below(2);
            if (n == 0)
                n = n - 1;
            part_spawn_ground_effect(spark_pos, 2, f * 0.3f, f, 0x804020FF, 0, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(spark_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -n, g_identity_l11_matrix, 0.0f, 0);
            pvars->unk_288 = g;
        }
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 0xA, 7, 0, 0xA);
            moby_set_state(saur, 0x16, -1);
        }
        break;
    }
    case 21: {
        f32 f;

        f = moby_get_anim_value(saur);
        if (saur->seq == 0xC && f >= 10.0f && f <= 15.0f)
            coll_test_hit_at_bone(saur, 1.0f, pvars->unk_2B4, 1, 1, 1.0f, 0, 1, 0);
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 2.7f &&
                FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < 0.3490659f) {
                anim_play_on_self_and_owner(saur, 0xC, 0, 0, 0xA);
                moby_set_state(saur, 0x15, -1);
            } else {
                moby_set_state(saur, 0xF, -1);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(saur, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            }
        }
        break;
    }
    /* Fires the beam from the rider's gun: aims on frame 3, extends it until frame 9, then pulls
       in its tail. */
    case 22: {
        f32 anim_time;
        f32 beam_damage;

        if (pvars->unk_27C == 0) {
            moby_set_state(saur, 0xF, -1);
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
        }
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 25.0f && pvars->unk_27C != 0 &&
                pvars->unk_2A0 < 3) {
                if (FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                     g_hero.motion.pos[1] - saur->position[1])) > 0.087266475f) {
                    moby_set_state(saur, 0x18, -1);
                    anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
                } else {
                    anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                    moby_set_state(saur, 0x12, -1);
                }
            } else if (vec_distance_xy(saur->position, g_hero.motion.pos) > 10.0f && pvars->unk_27C != 0 &&
                       pvars->unk_2A0 >= 3 && pvars->unk_2BC == -1) {
                anim_play_on_self_and_owner(saur, 3, 2, 0, 0xA);
                moby_set_state(saur, 0x17, -1);
                pvars->unk_2A0 = 0;
            } else {
                moby_set_state(saur, 0x18, -1);
                anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
            }
            if (pvars->unk_27C != 0) {
                pvars->unk_2A0 = pvars->unk_2A0 + 1;
            } else {
                moby_set_state(saur, 0xF, -1);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                break;
            }
        } else if (math_is_value_within_step(saur, 3.0f) != 0 && pvars->unk_27C != 0) {
            f32 spark_pos[4] __attribute__((aligned(16)));
            f32 spark_offset[4] __attribute__((aligned(16)));

            if (FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < 0.78539824f) {
                s32 light_slot;
                u8 *light_entry;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_27C) + 0x68) + 0x278), 0, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
                spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_pos, spark_pos, spark_offset);
                spark_pos[2] -= 0.05f;
                *(VecQuad *)pvars->end_size = *(VecQuad *)spark_pos;
                FastVecSub(pvars->unk_250, g_hero.motion.near_ground_point, spark_pos);
                pvars->unk_298 = 0.0f;
                moby_set_flag_bit(saur, 0);
                light_slot = part_l00_alloc_effect_slot_2(saur->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light_entry = g_turret_beam_table + (light_slot << 5);
                    qcopy(light_entry + 0x10, pvars->end_size);
                    *(f32 *)(light_entry + 0x1C) = 5.0f;
                    *(f32 *)(light_entry + 0) = 1.0f;
                    *(f32 *)(light_entry + 4) = 0.0f;
                    *(f32 *)(light_entry + 0x18) = *(f32 *)(light_entry + 0x18) + 1.0f;
                    *(f32 *)(light_entry + 8) = 0.0f;
                    *(f32 *)(light_entry + 0xC) = 0.0f;
                }
            } else {
                s32 light_slot;
                u8 *light_entry;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_27C) + 0x68) + 0x278), 0, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
                spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_pos, spark_pos, spark_offset);
                spark_pos[2] -= 0.05f;
                *(VecQuad *)pvars->end_size = *(VecQuad *)spark_pos;
                spark_offset[0] = FastCos(saur->rot[2]) * 25.0f;
                spark_offset[1] = FastSin(saur->rot[2]) * 25.0f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_offset, spark_offset, saur->position);
                FastVecSub(pvars->unk_250, spark_offset, spark_pos);
                pvars->unk_298 = 0.0f;
                moby_set_flag_bit(saur, 0);
                light_slot = part_l00_alloc_effect_slot_2(saur->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light_entry = g_turret_beam_table + (light_slot << 5);
                    qcopy(light_entry + 0x10, pvars->end_size);
                    *(f32 *)(light_entry + 0x1C) = 5.0f;
                    *(f32 *)(light_entry + 0) = 1.0f;
                    *(f32 *)(light_entry + 4) = 0.0f;
                    *(f32 *)(light_entry + 0x18) = *(f32 *)(light_entry + 0x18) + 1.0f;
                    *(f32 *)(light_entry + 8) = 0.0f;
                    *(f32 *)(light_entry + 0xC) = 0.0f;
                }
            }
        }
        anim_time = moby_get_anim_value(saur);
        if (anim_time < 3.0f || saur->seq != 0xA) {
            if (pvars->unk_27C != 0) {
                f32 spark_pos[4] __attribute__((aligned(16)));
                f32 spark_offset[4] __attribute__((aligned(16)));
                f32 f;
                s32 n;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)pvars->unk_27C) + 0x68) + 0x278), 0, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
                spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_pos, spark_pos, spark_offset);
                spark_pos[2] -= 0.05f;
                f = math_random_float_range(0.2f, 0.9f) * 0.2f * pvars->unk_288;
                n = math_random_int_below(2);
                if (n == 0)
                    n = n - 1;
                part_spawn_ground_effect(spark_pos, 2, f * 0.3f, f, 0x804020FF, 0, n, g_identity_l11_matrix, 0.0f, 0);
                part_spawn_ground_effect(spark_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -n, g_identity_l11_matrix, 0.0f, 0);
                pvars->unk_288 = pvars->unk_288 + 1.0f;
            }
        }
        beam_damage = (f32)((u8 *)pvars)[0x35];
        if (anim_time >= 3.0f) {
            if (anim_time < 9.0f) {
                if (saur->seq == 0xA) {
            u8 hit_descriptor[0x30] __attribute__((aligned(16)));
            f32 beam_end_pos[4] __attribute__((aligned(16)));
                                    u8 *light_entry;
            f32 f, f3, f04, f4;
            s32 n;

            pvars->unk_298 = pvars->unk_298 + 1.0f;
            vec_scale_to_length(pvars->unk_240, pvars->unk_250, pvars->unk_298);
            make_hit_descriptor(hit_descriptor, saur, 1, beam_damage, pvars->unk_240);
            *(u16 *)(hit_descriptor + 0x1A) = (u16)saur->oclass;
            FastVecAdd(pvars->unk_240, pvars->end_size, pvars->unk_240);
            if (CollLine(pvars->end_size, pvars->unk_240, 0, saur, hit_descriptor) != 0) {
                *(VecQuad *)pvars->unk_240 = g_aim_position;
                if (flag_is_third_pending_set(saur) == 0) {
                    part_l04_spawn_paired_sparks(&g_aim_position, 6);
                    moby_set_flag_bit(saur, 1);
                }
            }
            f = math_random_float_range(1.0f, 6.0f);
            n = math_random_int_range(0x19, 0x23);
            if (n == 0)
                n = n - 1;
            qcopy(beam_end_pos, pvars->unk_240);
            beam_end_pos[2] -= 0.1f;
            f3 = f * 0.3f;
            part_spawn_ground_effect(beam_end_pos, 0x19, f3, f, 0xFF000080, 0, n, g_identity_l11_matrix, 0.0f, 0);
            n = -n;
            f04 = f * 0.04f;
            f4 = f * 0.4f;
            part_spawn_ground_effect(beam_end_pos, 5, f04, f4, 0x7F6F6FFF, 1, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(beam_end_pos, 0x14, f4, f * 0.2f, 0xFF4080FF, 1, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, f3, f, 0x80CA00CB, 0, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, f04, f4, 0x7F6F6FFF, 1, -n, g_identity_l11_matrix, 0.0f, 0);
            gfx_add_draw_callback_first(saur_beast_draw_beam, saur);
            if (pvars->light_slot >= 0) {
                light_entry = g_turret_beam_table + (pvars->light_slot << 5);
                qcopy(light_entry + 0x10, pvars->unk_240);
                *(f32 *)(light_entry + 0x1C) = 5.0f;
                *(f32 *)(light_entry + 0) = 1.0f;
                *(f32 *)(light_entry + 4) = 0.0f;
                *(f32 *)(light_entry + 0x18) = *(f32 *)(light_entry + 0x18) + 1.0f;
                *(f32 *)(light_entry + 8) = 0.0f;
                *(f32 *)(light_entry + 0xC) = 0.0f;
            }
                }
            }
        }
        if (anim_time >= 9.0f && anim_time < 15.0f && saur->seq == 0xA) {
                        
            if (vec_distance_xy(pvars->end_size, pvars->unk_240) > 1.6666667f) {
                u8 hit_descriptor[0x30] __attribute__((aligned(16)));
                f32 beam_end_pos[4] __attribute__((aligned(16)));
                f32 beam_tip_pos[4] __attribute__((aligned(16)));
                u8 *light_entry;
                f32 f, f4;
                s32 n;

                pvars->unk_298 = pvars->unk_298 + 1.0f;
                vec_scale_to_length(pvars->unk_240, pvars->unk_250, pvars->unk_298);
                make_hit_descriptor(hit_descriptor, saur, 1, beam_damage, pvars->unk_240);
                *(u16 *)(hit_descriptor + 0x1A) = (u16)saur->oclass;
                FastVecAdd(pvars->unk_240, pvars->end_size, pvars->unk_240);
                if (CollLine(pvars->end_size, pvars->unk_240, 0, saur, hit_descriptor) != 0) {
                    *(VecQuad *)pvars->unk_240 = g_aim_position;
                    if (flag_is_third_pending_set(saur) == 0) {
                        part_l04_spawn_paired_sparks(&g_aim_position, 6);
                        moby_set_flag_bit(saur, 1);
                    }
                }
                vec_scale_to_length(beam_end_pos, pvars->unk_250, 1.6666667f);
                FastVecAdd(pvars->end_size, pvars->end_size, beam_end_pos);
                f = math_random_float_range(1.0f, 6.0f);
                n = math_random_int_range(0x19, 0x23);
                if (n == 0)
                    n = n - 1;
                qcopy(beam_tip_pos, pvars->unk_240);
                beam_tip_pos[2] -= 0.1f;
                part_spawn_ground_effect(beam_tip_pos, 0x19, f * 0.3f, f, 0xFF000080, 0, n, g_identity_l11_matrix, 0.0f, 0);
                n = -n;
                f4 = f * 0.4f;
                part_spawn_ground_effect(beam_tip_pos, 5, f * 0.04f, f4, 0x7F6F6FFF, 1, n, g_identity_l11_matrix, 0.0f, 0);
                part_spawn_ground_effect(beam_tip_pos, 0x14, f4, f * 0.2f, 0xFF4080FF, 1, n, g_identity_l11_matrix, 0.0f, 0);
                gfx_add_draw_callback_first(saur_beast_draw_beam, saur);
                if (pvars->light_slot >= 0) {
                    light_entry = g_turret_beam_table + (pvars->light_slot << 5);
                    qcopy(light_entry + 0x10, pvars->unk_240);
                    *(f32 *)(light_entry + 0x1C) = 5.0f;
                    *(f32 *)(light_entry + 0) = 1.0f;
                    *(f32 *)(light_entry + 4) = 0.0f;
                    *(f32 *)(light_entry + 0x18) = *(f32 *)(light_entry + 0x18) + 1.0f;
                    *(f32 *)(light_entry + 8) = 0.0f;
                    *(f32 *)(light_entry + 0xC) = 0.0f;
                }
            } else if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        } else if (anim_time > 15.0f && saur->seq == 0xA) {
            if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        }
        break;
    }
    case 23: {
        u8 *p = saur->position;

        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(p, g_hero.motion.pos) < 25.0f && pvars->unk_27C != 0) {
                moby_set_state(saur, 0x18, -1);
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0xA);
            } else {
                moby_set_state(saur, 0xF, -1);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
            }
        } else if (vec_distance_xy(p, g_hero.motion.pos) < 6.0f) {
            anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
            moby_set_state(saur, 0x12, -1);
        }
        break;
    }
    case 24:
        if (FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                             g_hero.motion.pos[1] - saur->position[1])) <= 0.087266475f) {
            anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
            moby_set_state(saur, 0x12, -1);
        } else {
            moby_step_controller(saur, saur->position, fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                           g_hero.motion.pos[1] - saur->position[1]));
        }
        break;
    case 25:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->unk_2C0 == 0) {
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0);
                moby_set_state(saur, 5, -1);
            } else {
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0);
                moby_set_state(saur, 6, -1);
            }
        } else if (saur->next_seq == 0xE) {
            moby_set_controller_speed_limits(saur, 0.13333334f, 0.06666667f, 0.009696275f, 0.6981318f);
            path_follow_nodes(saur, g_path_l11_table[pvars->unk_29C]);
        }
        break;
    }
    saur_beast_step_timer_clear_flags(saur);
    if (saur->position[2] < 74.0f) {
        SetDeathBits(saur, 0, 3);
        g_active_rider_count[0] = g_active_rider_count[0] - 1;
        DeleteMoby(saur);
    }
}
