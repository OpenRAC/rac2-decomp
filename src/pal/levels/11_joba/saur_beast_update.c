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

/* func_PAL_L11_00434418, the PAL copy of func_L11_0042F018: the same C (see that unit for what it
   took), where frame counts become ((s32)(x) * 5 + 2) / 6, speeds gain 6/5 and accelerations 36/25,
   and the func_002AEB60(arg0, 3.0f) call is replaced by a 2.8333335f..3.25f window on two
   func_0029F530 calls. Its own -G8 unit with -frac2-hazard-labels, as USA's. */


extern s32 g_enemy_freeze_flag[];
extern s32 *g_path_l11_table[];
extern u8 *const g_moby_l11_table[] __attribute__((sda));
extern u8 *g_arena_camera_table[] __attribute__((sda));
extern s32 g_active_rider_count[] __attribute__((sda));
extern char g_identity_l11_matrix[] __attribute__((sda));
extern u8 g_turret_beam_table[];
extern VecQuad g_aim_position;

extern void saur_beast_update_base_pal(u8 *);
extern void saur_beast_step_timer_clear_flags(u8 *);
extern void saur_beast_draw_beam(u8 *);
extern void joba_walk_and_scatter_dust_pal(u8 *, void *);
extern s32 flag_set_second_pending(u8 *);
extern void moby_set_controller_speed_limits(u8 *, f32, f32, f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern void anim_start_blended_pal(u8 *a0, u32 a1, u32 a2, u32 a3);
extern s32 math_random_int_range(s32, s32);
extern s32 math_random_int_below(s32);
extern s32 point_in_path_xy(void *, void *, s32);
extern s32 moby_dispatch_action_by_kind(u8 *, void *);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern void part_queue_moby_for_glow(u8 *, s32, void *);
extern void DeleteMoby(void *);
extern f32 math_random_float_range(f32, f32);
extern s32 fast_dec_word_timer(void *);
extern f32 ApproachValue(f32 *, f32, f32);
extern void moby_wander_around_home_point_pal(u8 *, void *, f32, f32);
extern s32 path_follow_nodes_pal(u8 *, void *);
extern s32 path_set_follower_nodes(u8 *, void *, s32, s32);
extern f32 moby_turn_toward_position(u8 *, void *, void *, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern s32 moby_l01_turn_toward_target_pal(u8 *, void *);
extern f32 FastCos(f32 a0);
extern f32 FastSin(f32 a0);
extern void FastVecScale(void *, void *, f32);
extern void make_hit_descriptor(void *, void *, s32, f32, void *);
extern s32 coll_process_hit(void *, f32, s32, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern s32 moby_move_to_target_temp_limits_pal(u8 *, void *, f32, s32, f32, f32);
extern f32 moby_get_anim_value(u8 *);
extern void *part_spawn_ground_effect(void *, u32, f32, f32, u32, u32, s32, void *, f32, s32);
extern s32 coll_test_hit_at_bone(void *, f32, f32, s32, s32, f32, s32, s32, s32);
extern void moby_set_flag_bit(u8 *, s32);
extern s32 part_l00_alloc_effect_slot_2(void *, f32, f32, f32, f32, f32);
extern s32 CollLine(void *, void *, s32, void *, void *);
extern s32 flag_is_third_pending_set(u8 *);
extern void part_l04_spawn_paired_sparks_pal(void *, s32);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_free_point_light(s32);
extern s32 moby_step_controller_pal(u8 *, void *, f32);
extern void anim_play_on_self_and_owner(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Updates the Jobian Saur-Beast each frame: picks its next action from its current state,
   walks toward or attacks the player, and puffs smoke and effects (PAL: 50 Hz timings). */
void saur_beast_update_pal(Moby *moby) {
    SaurBeastVars *vars;

    if (g_enemy_freeze_flag[0] != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
        moby->unk_BC = 1;
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    if (moby->unk_BC != 0) {
        moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        moby->collision = moby->pclass->collision;
        moby->unk_BC = 0;
    }
    vars = moby->pvars;
    saur_beast_update_base_pal(moby);

    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
            if (vars->unk_290 < 0.2f)
                anim_play_on_self_and_owner(moby, 0, 0, 0, 0xA);
            if (vars->unk_29C != -1) {
                anim_play_on_self_and_owner(moby, 5, 4, 0, 0xA);
                moby_set_state(moby, 5, -1);
            }
        }
        if (vars->unk_274 == 2 && g_hero.state.current != HERO_STATE_STAND_STILL && vars->unk_2C8 == 0) {
            if (vars->unk_294 != -1) {
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                moby_set_controller_speed_limits(moby, 0.024f, 0.6f, 0.0016755164f, 0.12566373f);
                vars->unk_164 = 0.008f;
                moby_set_state(moby, 0x11, 2);
            } else if (vars->unk_27C != 0) {
                moby_set_state(moby, 0xE, 2);
            } else {
                anim_play_on_self_and_owner(moby, 2, 2, 0, 8);
                moby_set_state(moby, 0xE, 2);
            }
        } else if (vars->unk_276 != 0) {
            moby_set_state(moby, 0xB, 1);
            vars->unk_276 = 0;
            if (vars->unk_270 < 0xFA)
                vars->unk_270 = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
            if (vars->unk_29C != -1) {
                moby_set_state(moby, 0xB, 0xC);
                anim_play_on_self_and_owner(moby, 4, 3, 0, 0xA);
            }
        } else if (vars->unk_2AC != -1 &&
                   point_in_path_xy(&g_hero.motion, (u8 *)g_path_l11_table[vars->unk_2AC] + 0x10,
                                 *g_path_l11_table[vars->unk_2AC]) != 0) {
            anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
            moby_set_controller_speed_limits(moby, 0.024f, 0.6f, 0.0016755164f, 0.12566373f);
            vars->unk_164 = 0.008f;
            moby_set_state(moby, 0x11, 2);
        }
        break;
    case 1:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
        if ((u16)(vars->unk_274 - 1) < 2) {
            if (vars->unk_27C != 0) {
                moby_set_state(moby, 0xE, 2);
            } else if (vars->unk_294 != -1) {
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                moby_set_controller_speed_limits(moby, 0.024f, 0.6f, 0.0016755164f, 0.12566373f);
                vars->unk_164 = 0.008f;
                moby_set_state(moby, 0x11, 2);
            } else {
                anim_play_on_self_and_owner(moby, 2, 2, 0, 8);
                moby_set_state(moby, 0xE, 2);
            }
        } else if (vars->unk_270 == 0) {
            moby_set_state(moby, 1, 0);
            anim_play_on_self_and_owner(moby, 5, 4, 0, 0xA);
        }
        break;
    case 2:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
        if (vars->unk_2AC == -1 ||
            point_in_path_xy(&g_hero.motion, (u8 *)g_path_l11_table[vars->unk_2AC] + 0x10,
                          *g_path_l11_table[vars->unk_2AC]) == 0) {
            if ((u16)(vars->unk_274 - 1) >= 2) {
                if (moby->state == 0x11 || moby->state == 0x14 || moby->state == 0x10) {
                } else if (moby->state == 0x13) {
                    anim_play_on_self_and_owner(moby, 8, 0, 1, 2);
                    moby_set_state(moby, 0x14, -1);
                } else if (vars->unk_29C != -1 && vars->unk_294 == -1) {
                    anim_play_on_self_and_owner(moby, 5, 4, 0, 0xA);
                    moby_set_state(moby, 5, 1);
                } else {
                    vars->unk_2A0 = 0;
                    anim_play_on_self_and_owner(moby, 3, 1, 0, 0xA);
                    moby_set_state(moby, 0xB, 1);
                    if (vars->unk_2A4 != -1) {
                        qcopy(vars->home, g_arena_camera_table[0] + (vars->unk_2A4 << 7) + 0x30);
                        if (vars->unk_12C == 0.0f)
                            vars->unk_12C = 4.0f;
                    }
                    vars->unk_270 = ((s32)(math_random_int_range(0x4B0, 0x514)) * 5 + 2) / 6;
                }
            }
            if (g_hero.state.current == HERO_STATE_RIDE && vars->unk_2C4 != -1) {
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 0, ((s32)(math_random_int_range(5, 0xF)) * 5 + 2) / 6);
                moby_set_state(moby, 0xD, 4);
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.004886923f, 0.31415933f);
            }
            if (vars->unk_2BC != -1 && vars->unk_274 != 2 && vars->unk_27C != 0 &&
                (g_moby_l11_table[0] + (vars->unk_2BC << 8))[0x20] != 2) {
                moby_set_state(moby, 2, 0);
                anim_play_on_self_and_owner(moby, 4, 1, 0, 0xC);
                moby->anim_speed = math_random_float_range(0.5f, 1.25f);
            }
        }
        break;
    case 4:
        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (moby->next_seq != 6)
                anim_start_blended_pal(moby, 6, 0, 8);
            moby_set_state(moby, 0xF, 2);
        }
        break;
    case 3: {
        s32 r;

        r = moby_dispatch_action_by_kind(moby, (u8 *)vars + 0x60);
        if (r & 1) {
            g_active_rider_count[0] = g_active_rider_count[0] - 1;
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if ((u16)(vars->unk_274 - 1) < 2) {
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                moby_set_state(moby, 0xF, 2);
                if (vars->unk_2BC != -1) {
                    moby_set_state(moby, 0x18, -1);
                    anim_play_on_self_and_owner(moby, 0xF, 4, 0, 8);
                }
            } else {
                moby_set_state(moby, 0xB, 1);
                anim_play_on_self_and_owner(moby, 1, 1, 0, 8);
                vars->unk_270 = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
                if (vars->unk_29C != -1) {
                    moby_set_state(moby, 0xB, 0xC);
                    anim_play_on_self_and_owner(moby, 4, 3, 0, 0xA);
                }
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 1:
        if (vars->unk_290 > 0.2f) {
            fast_dec_word_timer(&vars->timer);
            if (vars->timer >= 0x12)
                vars->unk_124 = 0.080000006f;
            else
                ApproachValue(&vars->unk_124, 0.0f, 0.0016000001f);
            if (moby->next_seq == 5) {
                if (vars->timer == 0) {
                    anim_play_on_self_and_owner(moby, 1, 1, 0, 0xA);
                    if (math_random_int_below(2) == 1)
                        anim_play_on_self_and_owner(moby, 0, 0, 0, 0xA);
                }
                moby_wander_around_home_point_pal(moby, vars->home, 0.35f, 0.25f);
            } else if (moby->next_seq < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                vars->timer = math_random_int_range(0x64, 0x247);
                anim_play_on_self_and_owner(moby, 5, 4, 0, 0xA);
            }
        } else if (vars->unk_27C != 0 && (((u8 *)vars->unk_27C))[0x43] != 0) {
            anim_play_on_self_and_owner(moby, 0, 0, 0, 0xA);
        }
        break;
    case 2:
        if ((g_moby_l11_table[0] + (vars->unk_2BC << 8))[0x20] == 2 && vars->unk_27C != 0) {
            moby_set_state(moby, 3, -1);
            anim_start_blended_pal(vars->unk_27C, 0xB, 0, 0xC);
        }
        break;
    case 3: {
        u8 *p;

        p = vars->unk_27C;
        if ((p[0x60] & 2) || p == 0)
            moby_set_state(moby, 0xE, 2);
        break;
    }
    case 5:
        if (vars->unk_29C != -1 && path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_29C]) != 0) {
            moby_set_state(moby, 7, -1);
            anim_play_on_self_and_owner(moby, 4, 3, 0, 8);
            path_set_follower_nodes(moby, g_path_l11_table[vars->unk_29C], 0, 1);
            vars->unk_2C0 = 1;
        }
        break;
    case 6:
        if (vars->unk_29C != -1 && path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_29C]) != 0) {
            moby_set_state(moby, 7, -1);
            anim_play_on_self_and_owner(moby, 4, 3, 0, 8);
            path_set_follower_nodes(moby, g_path_l11_table[vars->unk_29C], 1, 0);
            vars->unk_2C0 = 0;
        }
        break;
    case 7:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(moby, 0xE, 0xA, 0, 6);
            moby_set_state(moby, 0x19, -1);
        }
        break;
    case 13:
        path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_2C4]);
        break;
    case 11:
        fast_dec_word_timer(&vars->timer);
        if (vars->timer >= 0x12)
            ApproachValue(&vars->unk_124, 0.080000006f, 0.0028000001f);
        else
            ApproachValue(&vars->unk_124, 0.0f, 0.0028000001f);
        if (moby->next_seq == 6) {
            if (vars->timer == 0) {
                anim_play_on_self_and_owner(moby, 3, 2, 0, 0xA);
                if (math_random_int_below(2) == 1)
                    anim_play_on_self_and_owner(moby, 4, 3, 0, 0xA);
            }
            moby_wander_around_home_point_pal(moby, vars->home, 0.35f, 0.25f);
        } else if ((u8)(moby->next_seq - 3) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            vars->timer = math_random_int_range(0x64, 0x247);
            anim_play_on_self_and_owner(moby, 6, 5, 0, 0xA);
        }
        break;
    case 12:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(moby, 5, 4, 0, 0xA);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 14:
        moby_turn_toward_position(moby, g_hero.moby, (u8 *)vars + 0x284, 0.001f, 0.01f, 0.1f);
        if (vars->unk_27C != 0) {
            moby_set_state(moby, 0x18, -1);
            anim_play_on_self_and_owner(moby, 0xF, 4, 0, 8);
        } else if (vars->unk_2A8 != 0) {
            moby_set_state(moby, 0x13, -1);
            anim_play_on_self_and_owner(moby, 7, 5, 0, 8);
        } else {
            moby_set_state(moby, 0xF, -1);
            anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
        }
        break;
    case 15:
        joba_walk_and_scatter_dust_pal(moby, &g_hero.motion);
        vars->unk_280 = vars->unk_280 + 1;
        if (vars->unk_27C != 0) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 20.0f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                 g_hero.motion.pos[1] - moby->position[1])) < 0.17453295f) {
                anim_play_on_self_and_owner(moby, 9, 6, 0, 8);
                moby_set_state(moby, 0x12, -1);
            }
        } else {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                 g_hero.motion.pos[1] - moby->position[1])) < 0.3490659f) {
                anim_play_on_self_and_owner(moby, 0xC, 0, 0, 4);
                moby_set_state(moby, 0x15, -1);
            }
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 2.7f && (moby->seq == 5 || moby->seq == 0xF)) {
                anim_play_on_self_and_owner(moby, 6, 5, 0, 3);
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            }
        }
        break;
    case 19: {
        vars->unk_164 = 0.010000001f;
        moby_set_controller_speed_limits(moby, 0.0096f, 0.24000001f, 0.0016755164f, 0.12566373f);
        moby_l01_turn_toward_target_pal(moby, &g_hero.motion);
        moby_turn_toward_position(moby, g_hero.moby, (u8 *)vars + 0x284, 0.001f, 0.01f, 0.1f);
        vars->unk_280 = vars->unk_280 + 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 2.1f) {
            anim_play_on_self_and_owner(moby, 8, 0, 1, 2);
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 0x14, -1);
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
        make_hit_descriptor(req, moby, 0x10001, vars->unk_2B8, scaled);
        req[0x19] = 1;
        *(u16 *)(req + 0x1A) = (u16)moby->oclass;
        req[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, moby, req);
        }
        break;
    }
    case 20: {
        u8 *p;

        p = moby->position;
        {
        f32 off[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(moby, 0.006f, 0.040000003f, 0.0016755164f, 0.12566373f);
        off[0] = FastCos(moby->rot[2]) * 4.0f;
        off[1] = FastSin(moby->rot[2]) * 4.0f;
        off[2] = 0.0f;
        FastVecAdd(off, p, off);
        moby_l01_turn_toward_target_pal(moby, &g_hero.motion);
        vars->unk_280 = vars->unk_280 + 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(moby, 2, 2, 0, 8);
            moby_set_state(moby, 0x10, -1);
            if (vec_distance_xy(p, g_hero.motion.pos) < 3.0f) {
                moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                if (moby->next_seq != 0x10)
                    anim_start_blended_pal(moby, 0x10, 0, 8);
                moby_set_state(moby, 0x1B, -1);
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
        make_hit_descriptor(req, moby, 0x10001, vars->unk_2B8, scaled);
        req[0x19] = 1;
        *(u16 *)(req + 0x1A) = (u16)moby->oclass;
        req[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, moby, req);
        }
        break;
    }
    case 27: {
        moby_set_controller_speed_limits(moby, 0.0016000001f, 0.040000003f, 0.0016755164f, 0.12566373f);
        {
        f32 v[4] __attribute__((aligned(16)));

        vec_scale_to_length(v, moby->rot_rows, -5.5f);
        FastVecAdd(v, v, moby->position);
        moby_move_to_target_temp_limits_pal(moby, v, fast_arc_tan(v[0] - moby->position[0], v[1] - moby->position[1]), 0x10, -1.0f, -1.0f);
        }
        if (moby->state_time >= 0x65) {
            vars->unk_164 = 0.0012f;
            if (vars->unk_27C != 0) {
                moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                anim_play_on_self_and_owner(moby, 9, 6, 0, 8);
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                moby_set_state(moby, 0xF, -1);
            }
        }
        break;
    }
    case 16:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_164 = 0.0012f;
            if (vars->unk_27C != 0) {
                moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                anim_play_on_self_and_owner(moby, 9, 6, 0, 8);
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                moby_set_state(moby, 0xF, -1);
            }
        }
        break;
    case 17:
        moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
        if (path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_294]) != 0) {
            moby_set_state(moby, 0x18, -1);
            anim_play_on_self_and_owner(moby, 0xF, 4, 0, 8);
            moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            vars->unk_164 = 0.0012f;
            vars->unk_294 = -1;
            vars->unk_2AC = -1;
            if (vars->unk_27C == 0)
                moby_set_state(moby, 0xE, 2);
        }
        break;
    case 18: {
        f32 v0[4] __attribute__((aligned(16)));
        f32 v10[4] __attribute__((aligned(16)));
        f32 f, g;
        s32 n;

        if (vars->unk_27C != 0 && moby->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_27C) + 0x68) + 0x278), 0, v0);
            v10[0] = FastCos(moby->rot[2]) * 0.1f;
            v10[1] = FastSin(moby->rot[2]) * 0.1f;
            v10[2] = 0.0f;
            FastVecAdd(v0, v0, v10);
            v0[2] -= 0.05f;
            g = moby_get_anim_value(moby);
            f = math_random_float_range(0.2f, 0.9f) * 0.2f * g;
            n = math_random_int_below(2);
            if (n == 0)
                n = n - 1;
            part_spawn_ground_effect(v0, 2, f * 0.3f, f, 0x804020FF, 0, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(v0, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -n, g_identity_l11_matrix, 0.0f, 0);
            vars->unk_288 = g;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(moby, 0xA, 7, 0, 8);
            moby_set_state(moby, 0x16, -1);
        }
        break;
    }
    case 21: {
        f32 f;

        f = moby_get_anim_value(moby);
        if (moby->seq == 0xC && f >= 10.0f && f <= 15.0f)
            coll_test_hit_at_bone(moby, 1.0f, vars->unk_2B4, 1, 1, 1.0f, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                 g_hero.motion.pos[1] - moby->position[1])) < 0.3490659f) {
                anim_play_on_self_and_owner(moby, 0xC, 0, 0, 8);
                moby_set_state(moby, 0x15, -1);
            } else {
                moby_set_state(moby, 0xF, -1);
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            }
        }
        break;
    }
    case 22: {
        f32 t;
        f32 hp;

        if (vars->unk_27C == 0) {
            moby_set_state(moby, 0xF, -1);
            anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 25.0f && vars->unk_27C != 0 &&
                vars->unk_2A0 < 3) {
                if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                     g_hero.motion.pos[1] - moby->position[1])) > 0.087266475f) {
                    moby_set_state(moby, 0x18, -1);
                    anim_play_on_self_and_owner(moby, 0xF, 4, 0, 8);
                } else {
                    anim_play_on_self_and_owner(moby, 9, 6, 0, 8);
                    moby_set_state(moby, 0x12, -1);
                }
            } else if (vec_distance_xy(moby->position, g_hero.motion.pos) > 10.0f && vars->unk_27C != 0 &&
                       vars->unk_2A0 >= 3 && vars->unk_2BC == -1) {
                anim_play_on_self_and_owner(moby, 3, 2, 0, 8);
                moby_set_state(moby, 0x17, -1);
                vars->unk_2A0 = 0;
            } else {
                moby_set_state(moby, 0x18, -1);
                anim_play_on_self_and_owner(moby, 0xF, 4, 0, 8);
            }
            if (vars->unk_27C != 0) {
                vars->unk_2A0 = vars->unk_2A0 + 1;
            } else {
                moby_set_state(moby, 0xF, -1);
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
                break;
            }
        } else if (moby_get_anim_value(moby) >= 2.8333335f && moby_get_anim_value(moby) < 3.25f && vars->unk_27C != 0) {
            f32 v0[4] __attribute__((aligned(16)));
            f32 v10[4] __attribute__((aligned(16)));

            if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                 g_hero.motion.pos[1] - moby->position[1])) < 0.78539824f) {
                s32 k;
                u8 *l;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_27C) + 0x68) + 0x278), 0, v0);
                v10[0] = FastCos(moby->rot[2]) * 0.1f;
                v10[1] = FastSin(moby->rot[2]) * 0.1f;
                v10[2] = 0.0f;
                FastVecAdd(v0, v0, v10);
                v0[2] -= 0.05f;
                *(VecQuad *)vars->end_size = *(VecQuad *)v0;
                FastVecSub(vars->unk_250, g_hero.motion.near_ground_point, v0);
                vars->unk_298 = 0.0f;
                moby_set_flag_bit(moby, 0);
                k = part_l00_alloc_effect_slot_2(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                vars->light_slot = k;
                if (k >= 0) {
                    l = g_turret_beam_table + (k << 5);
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

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_27C) + 0x68) + 0x278), 0, v0);
                v10[0] = FastCos(moby->rot[2]) * 0.1f;
                v10[1] = FastSin(moby->rot[2]) * 0.1f;
                v10[2] = 0.0f;
                FastVecAdd(v0, v0, v10);
                v0[2] -= 0.05f;
                *(VecQuad *)vars->end_size = *(VecQuad *)v0;
                v10[0] = FastCos(moby->rot[2]) * 25.0f;
                v10[1] = FastSin(moby->rot[2]) * 25.0f;
                v10[2] = 0.0f;
                FastVecAdd(v10, v10, moby->position);
                FastVecSub(vars->unk_250, v10, v0);
                vars->unk_298 = 0.0f;
                moby_set_flag_bit(moby, 0);
                k = part_l00_alloc_effect_slot_2(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                vars->light_slot = k;
                if (k >= 0) {
                    l = g_turret_beam_table + (k << 5);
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
            if (vars->unk_27C != 0) {
                f32 v0[4] __attribute__((aligned(16)));
                f32 v10[4] __attribute__((aligned(16)));
                f32 f;
                s32 n;

                moby_transform_joint_to_world(*(u32 *)(*(u8 **)(((u8 *)vars->unk_27C) + 0x68) + 0x278), 0, v0);
                v10[0] = FastCos(moby->rot[2]) * 0.1f;
                v10[1] = FastSin(moby->rot[2]) * 0.1f;
                v10[2] = 0.0f;
                FastVecAdd(v0, v0, v10);
                v0[2] -= 0.05f;
                f = math_random_float_range(0.2f, 0.9f) * 0.2f * vars->unk_288;
                n = math_random_int_below(2);
                if (n == 0)
                    n = n - 1;
                part_spawn_ground_effect(v0, 2, f * 0.3f, f, 0x804020FF, 0, n, g_identity_l11_matrix, 0.0f, 0);
                part_spawn_ground_effect(v0, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -n, g_identity_l11_matrix, 0.0f, 0);
                vars->unk_288 = vars->unk_288 + 1.0f;
            }
        }
        hp = (f32)((u8 *)vars)[0x35];
        if (t >= 3.0f) {
            if (t < 9.0f) {
                if (moby->seq == 0xA) {
            u8 req[0x30] __attribute__((aligned(16)));
            f32 v30[4] __attribute__((aligned(16)));
                                    u8 *l;
            f32 f, f3, f04, f4;
            s32 n;

            vars->unk_298 = vars->unk_298 + 1.2f;
            vec_scale_to_length(vars->unk_240, vars->unk_250, vars->unk_298);
            make_hit_descriptor(req, moby, 1, hp, vars->unk_240);
            *(u16 *)(req + 0x1A) = (u16)moby->oclass;
            FastVecAdd(vars->unk_240, vars->end_size, vars->unk_240);
            if (CollLine(vars->end_size, vars->unk_240, 0, moby, req) != 0) {
                *(VecQuad *)vars->unk_240 = g_aim_position;
                if (flag_is_third_pending_set(moby) == 0) {
                    part_l04_spawn_paired_sparks_pal(&g_aim_position, 6);
                    moby_set_flag_bit(moby, 1);
                }
            }
            f = math_random_float_range(1.0f, 6.0f);
            n = math_random_int_range(0x19, 0x23);
            if (n == 0)
                n = n - 1;
            qcopy(v30, vars->unk_240);
            v30[2] -= 0.1f;
            f3 = f * 0.3f;
            part_spawn_ground_effect(v30, 0x15, f3, f, 0xFF000080, 0, n, g_identity_l11_matrix, 0.0f, 0);
            n = -n;
            f04 = f * 0.04f;
            f4 = f * 0.4f;
            part_spawn_ground_effect(v30, 4, f04, f4, 0x7F6F6FFF, 1, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(v30, 0x11, f4, f * 0.2f, 0xFF4080FF, 1, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(vars->end_size, 8, f3, f, 0x80CA00CB, 0, n, g_identity_l11_matrix, 0.0f, 0);
            part_spawn_ground_effect(vars->end_size, 8, f04, f4, 0x7F6F6FFF, 1, -n, g_identity_l11_matrix, 0.0f, 0);
            gfx_add_draw_callback_first(saur_beast_draw_beam, moby);
            if (vars->light_slot >= 0) {
                l = g_turret_beam_table + (vars->light_slot << 5);
                qcopy(l + 0x10, vars->unk_240);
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
                        
            if (vec_distance_xy(vars->end_size, vars->unk_240) > 2.0000002f) {
                u8 req[0x30] __attribute__((aligned(16)));
                f32 v30[4] __attribute__((aligned(16)));
                f32 v40[4] __attribute__((aligned(16)));
                u8 *l;
                f32 f, f4;
                s32 n;

                vars->unk_298 = vars->unk_298 + 1.2f;
                vec_scale_to_length(vars->unk_240, vars->unk_250, vars->unk_298);
                make_hit_descriptor(req, moby, 1, hp, vars->unk_240);
                *(u16 *)(req + 0x1A) = (u16)moby->oclass;
                FastVecAdd(vars->unk_240, vars->end_size, vars->unk_240);
                if (CollLine(vars->end_size, vars->unk_240, 0, moby, req) != 0) {
                    *(VecQuad *)vars->unk_240 = g_aim_position;
                    if (flag_is_third_pending_set(moby) == 0) {
                        part_l04_spawn_paired_sparks_pal(&g_aim_position, 6);
                        moby_set_flag_bit(moby, 1);
                    }
                }
                vec_scale_to_length(v30, vars->unk_250, 2.0000002f);
                FastVecAdd(vars->end_size, vars->end_size, v30);
                f = math_random_float_range(1.0f, 6.0f);
                n = math_random_int_range(0x19, 0x23);
                if (n == 0)
                    n = n - 1;
                qcopy(v40, vars->unk_240);
                v40[2] -= 0.1f;
                part_spawn_ground_effect(v40, 0x15, f * 0.3f, f, 0xFF000080, 0, n, g_identity_l11_matrix, 0.0f, 0);
                n = -n;
                f4 = f * 0.4f;
                part_spawn_ground_effect(v40, 4, f * 0.04f, f4, 0x7F6F6FFF, 1, n, g_identity_l11_matrix, 0.0f, 0);
                part_spawn_ground_effect(v40, 0x11, f4, f * 0.2f, 0xFF4080FF, 1, n, g_identity_l11_matrix, 0.0f, 0);
                gfx_add_draw_callback_first(saur_beast_draw_beam, moby);
                if (vars->light_slot >= 0) {
                    l = g_turret_beam_table + (vars->light_slot << 5);
                    qcopy(l + 0x10, vars->unk_240);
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
    case 23: {
        u8 *p = moby->position;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(p, g_hero.motion.pos) < 25.0f && vars->unk_27C != 0) {
                moby_set_state(moby, 0x18, -1);
                anim_play_on_self_and_owner(moby, 5, 4, 0, 8);
            } else {
                moby_set_state(moby, 0xF, -1);
                anim_play_on_self_and_owner(moby, 6, 5, 0, 8);
            }
        } else if (vec_distance_xy(p, g_hero.motion.pos) < 6.0f) {
            anim_play_on_self_and_owner(moby, 9, 6, 0, 8);
            moby_set_state(moby, 0x12, -1);
        }
        break;
    }
    case 24:
        if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                             g_hero.motion.pos[1] - moby->position[1])) <= 0.087266475f) {
            anim_play_on_self_and_owner(moby, 9, 6, 0, 8);
            moby_set_state(moby, 0x12, -1);
        } else {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        }
        break;
    case 25:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->unk_2C0 == 0) {
                anim_play_on_self_and_owner(moby, 5, 4, 0, 0);
                moby_set_state(moby, 5, -1);
            } else {
                anim_play_on_self_and_owner(moby, 5, 4, 0, 0);
                moby_set_state(moby, 6, -1);
            }
        } else if (moby->next_seq == 0xE) {
            moby_set_controller_speed_limits(moby, 0.16000001f, 0.080000006f, 0.013962637f, 0.8377582f);
            path_follow_nodes_pal(moby, g_path_l11_table[vars->unk_29C]);
        }
        break;
    }
    saur_beast_step_timer_clear_flags(moby);
    if (moby->position[2] < 74.0f) {
        SetDeathBits_pal(moby, 0, 3);
        g_active_rider_count[0] = g_active_rider_count[0] - 1;
        DeleteMoby(moby);
    }
}
