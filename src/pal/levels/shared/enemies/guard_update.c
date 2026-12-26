#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GuardInitCheckVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x3];
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x6];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xC4];
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 pad_151[0x4];
    /* 0x155 */ u8 unk_155;
    /* 0x156 */ u8 pad_156[0x1A];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x30];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 pad_1C0[0x70];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ u8 pad_240[0x10];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x8];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ u8 pad_27C[0x8];
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ u8 pad_290[0x4];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x4];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0x4];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0x4];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x8];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x8];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 pad_2D4[0x98];
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ f32 unk_370[4];
} GuardInitCheckVars;

extern int math_random_int_below(int);
extern void moby_set_controller_speed_limits(char *,float,float,float,float);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended_pal(char *,int,int,int);
extern int FloatToInt(float);
extern void moby_update_ground_check(char *);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void SetDeathBits_pal(char *,int,int);
extern char g_camera_l13_position[];
extern float fast_vec_dist(void *, void *);
extern void guard_alert_nearby(u8 *);
extern u8 *g_object_table_base __attribute__((section(".sdata")));
typedef int TI128 __attribute__((mode(TI)));
/* A 0x80-byte record of the level table at D_L13_001B2A0C; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; TI128 point; u8 pad40[0x40]; } L13Cam;
extern u8 *g_moby_slot_table __attribute__((section(".sdata")));
extern char g_collision_l13_result[];
extern s32 *g_guard_path_table[];
extern char g_str_guard_msg_a[];
extern char g_str_guard_msg_b[];
extern char g_str_guard_msg_c[];
extern char g_str_guard_msg_d[];
extern char g_str_guard_msg_e[];
extern void STUB_printf(void *);
extern void moby_transform_joint_point(void *, int, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern int fast_dec_word_timer(void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern int math_random_int_range(int, int);
extern int CollLine(void *, void *, int, void *, int);
extern int math_is_value_within_step_pal(void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern int path_follow_nodes_pal(void *, void *);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int moby_start_effect_from_entry(void *, float);
extern void part_queue_moby_for_glow(void *, int, void *);
extern int moby_fuse_linked_objects(void *, void *, void *, void *, int);
extern int path_check_entry_for_moby_pal(void *, int);
extern int rps_judge(void *);
extern int guard_init_check_pal(Moby *);
extern int creature_move_along_ground_pal(char *, char *);
extern int AdvancePathWaypoint_pal(void *, void *);
extern void moby_turn_toward_hero_pal(void *);
extern void guard_update_hit_timer(void *);
extern u8 *SpawnEA7Moby_pal(void *, void *, void *, int, float);

/* func_PAL_L13_0040B7AC, the PAL copy of func_L13_00406F18: the same C, where frame counts are scaled to 50 Hz,
   ((s32)(x) * 5 + 2) / 6, and per-frame rates grow by 6/5. */
/* The per-frame update of the level-13 guard: the action states (+0x95) first, then the
   animation states (+0x20), then the shared timer update. */
void guard_l13_update_pal(Moby *moby)
{
    float mat[16] __attribute__((aligned(16)));
    float vec[4];
    GuardVars *vars;

    vars = moby->pvars;
    if (guard_init_check_pal(moby) != 0) {
        part_queue_moby_for_glow(moby, 0, 0);
    }
    switch (moby->behavior) {
    case 0: {
        s32 flag;
        flag = vars->target_near;
        if (flag == 1 && fast_dec_word_timer((u8 *)vars + 0x248) != 0) {
            if (vars->on_vehicle == 0 || g_hero.magnet_mode == flag) {
                vars->has_noticed = flag;
                moby_set_state(moby, 0x18, 2);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 8);
                }
                if (vars->attack_point != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(moby, 0xE, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    u8 *linked = g_object_table_base + (vars->vehicle_moby << 8);
                    linked[0x20] = 3;
                    *(u8 **)(*(u8 **)(linked + 0x68) + 0xC) = moby;
                }
                if (vars->follows_shield != 0) {
                    moby_set_state(moby, 0xA, 7);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                    moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.010053098f, 1.0053098f);
                }
            }
        } else if (*(s64 *)&vars->target_in_patrol_area == 1) {
            if (vars->patrol_path != -1) {
                moby_set_state(moby, 0x10, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
                vars->patrols = 1;
            }
        } else if (vars->alarmed != 0) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                vars->has_noticed = 1;
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x16, 2);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
                if (vars->attack_point != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(moby, 0xE, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    u8 *linked = g_object_table_base + (vars->vehicle_moby << 8);
                    linked[0x20] = 3;
                    *(u8 **)(*(u8 **)(linked + 0x68) + 0xC) = moby;
                }
                if (vars->follows_shield != 0) {
                    moby_set_state(moby, 0xA, 7);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                    moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.010053098f, 1.0053098f);
                }
            }
            vars->alarmed = 0;
            if (vars->alert_timer < 0xFA) {
                vars->alert_timer = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 8: {
        s32 flag;
        s32 i;
        u8 *linked;
        if (vars->is_hidden != 0 && (i = vars->hiding_moby) != -1) {
            linked = g_object_table_base + (i << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                vars->is_hidden = 0;
                if (vars->leave_path != -1) {
                    moby_set_state(moby, 0x1C, 6);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                } else {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, 0x16, 2);
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
                        }
                        moby_set_state(moby, 0x14, 2);
                    }
                }
            }
        } else {
            flag = vars->target_near;
            if (flag == 1 && fast_dec_word_timer((u8 *)vars + 0x248) != 0) {
                vars->has_noticed = flag;
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x16, 2);
                if (vars->shoots_kneeling == flag) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            } else {
                flag = moby->unk_BC;
                if (flag == 1) {
                    vars->has_noticed = flag;
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, 0x16, 2);
                    if (vars->shoots_kneeling == flag) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
                        }
                        moby_set_state(moby, 0x14, 2);
                    }
                    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    moby->collision = moby->pclass->collision;
                    moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                }
            }
        }
        break;
    }
    case 1:
        if (vars->target_near == 1 || vars->target_far == 1) {
            vars->has_noticed = 1;
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, 0x16, 2);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0x14, 2);
            }
            if (vars->attack_point != -1) {
                moby_set_state(moby, 0xF, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            }
            if (vars->attack_path != -1) {
                moby_set_state(moby, 0xE, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            }
            if (vars->on_vehicle != 0) {
                u8 *linked = g_object_table_base + (vars->vehicle_moby << 8);
                linked[0x20] = 3;
                *(u8 **)(*(u8 **)(linked + 0x68) + 0xC) = moby;
            }
        }
        break;
    case 2: {
        s32 flag;
        if (vars->target_near != 1 && vars->target_far != 1 && moby->state != 0xF) {
            moby_set_state(moby, 9, 1);
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 0x19);
            }
            vars->alert_timer = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            flag = math_random_int_below(2);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + flag;
        }
        if (vars->target_in_warn_area == 1 && vars->has_noticed == 0) {
            moby_set_state(moby, 0x17, 3);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x11);
            }
            flag = math_random_int_below(2);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + flag;
        }
        break;
    }
    case 5: {
        u8 *linked;
        linked = g_object_table_base + (vars->hiding_moby << 8);
        if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD || vars->target_in_leave_area == 1) {
            vars->is_hidden = 0;
            if (vars->leave_path != -1) {
                moby_set_state(moby, 0x1C, 6);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            } else {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x16, 2);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            }
        }
        break;
    }
    case 4: {
        s32 flag;
        u8 *linked;
        flag = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if (flag & 1) {
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (flag & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0x14, 2);
            } else {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 8);
                    }
                }
                moby_set_state(moby, 9, 1);
                vars->alert_timer = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            }
            if (vars->attack_path != -1) {
                moby_set_state(moby, 0xE, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            }
            if (vars->patrol_path != -1 && vars->has_noticed == 0) {
                moby_set_state(moby, 0x10, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
            }
            if (vars->is_hidden != 0) {
                if (moby->next_seq != 0x15) {
                    anim_start_blended_pal(moby, 0x15, 0, 8);
                }
                moby_set_state(moby, 0x1B, 5);
            }
            linked = g_object_table_base + (vars->shield_moby << 8);
            if (vars->follows_shield != 0 && linked != 0 && linked[0x20] != 0xFE && linked[0x20] != 0xFD) {
                moby_set_state(moby, 0xA, 7);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0xC);
                }
                moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.010053098f, 1.0053098f);
            }
        }
        if (vars->info.health <= 0.0f && moby->state_time == 0x28) {
            STUB_printf(g_str_guard_msg_a);
            moby_transform_joint_point(moby, 0, mat);
            vec_scale_to_length(vec, &mat[4], -1.0000001f);
            SpawnEA7Moby_pal(moby, vec, &mat[12], 0, vars->info.damage);
        }
        break;
    }
    }

    switch (moby->state) {
    case 5:
        if (moby->state_time >= 0x38) {
            moby_set_state(moby, 6, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended_pal(moby, math_random_int_below(3) + 0x19, 0, 2);
            }
            if (moby->next_seq == 0x19) {
                vars->rps_hand = 0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                vars->rps_hand = 1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                vars->rps_hand = 2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case 8:
        if (moby->state_time >= 0x47) {
            moby_set_state(moby, 6, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended_pal(moby, math_random_int_below(3) + 0x19, 0, 2);
            }
            if (moby->next_seq == 0x19) {
                vars->rps_hand = 0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                vars->rps_hand = 1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                vars->rps_hand = 2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case 6: {
        s32 flag;
        if (moby->state_time >= 0x3D) {
            flag = rps_judge(moby);
            if (flag == 2) {
                moby_set_state(moby, 5, -1);
                if (moby->next_seq != 0x18) {
                    anim_start_blended_pal(moby, 0x18, 0, 2);
                }
            } else if (flag == 0) {
                moby_set_state(moby, 7, -1);
                if (moby->next_seq != 7) {
                    anim_start_blended_pal(moby, 7, 2, 0x16);
                }
            } else {
                moby_set_state(moby, 7, -1);
                if (moby->next_seq != 0x1C) {
                    anim_start_blended_pal(moby, 0x1C, 0, 8);
                }
            }
        }
        break;
    }
    case 7:
        if (moby->state_time >= 0x49) {
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 0x18) {
                anim_start_blended_pal(moby, 0x18, 0, 0xF);
            }
        }
        break;
    case 3:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(moby, g_guard_path_table[vars->walk_path]) != 0) {
                moby_set_state(moby, 4, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0x16) {
                        anim_start_blended_pal(moby, 0x16, 0, 8);
                    }
                }
                if (math_random_int_below(3) == 1) {
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 8);
                    }
                }
            }
        } else {
            if (path_follow_nodes_pal(moby, g_guard_path_table[vars->walk_path]) != 0) {
                moby_set_state(moby, 4, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0x16) {
                        anim_start_blended_pal(moby, 0x16, 0, 8);
                    }
                }
                if (math_random_int_below(3) == 1) {
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 8);
                    }
                }
            }
        }
        break;
    case 4: {
        s32 *path;
        float dist;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path = g_guard_path_table[vars->walk_path];
            dist = vec_distance_xy(moby->position, path + 4);
            if (vec_distance_xy(moby->position, path + *path * 4) < dist) {
                path_set_follower_nodes(moby, g_guard_path_table[vars->walk_path], 0, *path - 1);
            } else {
                path_set_follower_nodes(moby, g_guard_path_table[vars->walk_path], *path - 1, 0);
            }
            moby_set_state(moby, 3, -1);
            if (moby->next_seq != 3) {
                anim_start_blended_pal(moby, 3, 0, 0x11);
            }
        }
        break;
    }
    case 16:
        if (path_follow_nodes_pal(moby, g_guard_path_table[vars->patrol_path]) != 0) {
            vars->has_noticed = 1;
            moby_set_state(moby, 2, -1);
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 8);
            }
        }
        break;
    case 2:
        STUB_printf(g_str_guard_msg_e);
        moby_set_state(moby, 1, -1);
        break;
    case 9:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 10: {
        u8 *linked;
        if (path_check_entry_for_moby_pal(moby, vars->shield_path) != 0) {
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 8);
            }
            moby_set_state(moby, 0xD, -1);
        }
        linked = g_object_table_base + (vars->shield_moby << 8);
        if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD
            || FastDiffRots(moby->rot[2],
                             fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                           vars->aim.position[1] - moby->position[1])) > 1.7453294f) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, 0x16, 2);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0x14, 2);
            }
            if (vars->charges != 0) {
                moby_set_state(moby, 0xB, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.010053098f, 1.0053098f);
            }
        }
        break;
    }
    case 11:
        moby_turn_toward_target_and_step_pal(moby, vars->aim.position, vars->charge_angle * 0.017453294f);
        if (moby->state_time >= 0x65) {
            if (math_random_int_below(0xA) == 1) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x16, 2);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            }
        }
        break;
    case 28: {
        s32 flag;
        if (vars->on_curved_ground != 0) {
            flag = AdvancePathWaypoint_pal(moby, g_guard_path_table[vars->leave_path]);
        } else {
            flag = path_follow_nodes_pal(moby, g_guard_path_table[vars->leave_path]);
        }
        if (flag != 0 || vec_distance_xy(moby->position, vars->aim.moby->position) < 8.0f) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, 0x16, 2);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0x14, 2);
            }
        }
        break;
    }
    case 15: {
        s32 i;
        s32 j;
        if (flag_set_first_pending(moby) != 0 && vars->on_vehicle != 0) {
            i = vars->called_mobys[0];
            if (i != -1) {
                j = vars->called_mobys[1];
                if (j != -1) {
                    u8 *base = g_object_table_base;
                    (base + (i << 8))[0x20] = 4;
                    (base + (j << 8))[0x20] = 4;
                    vars->called_mobys[0] = -1;
                    vars->called_mobys[1] = -1;
                }
            }
        }
        *(TI128 *)mat = ((L13Cam *)g_moby_slot_table)[vars->attack_point].point;
        if (vars->on_curved_ground != 0) {
            creature_move_along_ground_pal(moby, mat);
        } else {
            moby_l01_turn_toward_target_pal(moby, mat);
        }
        if (vars->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, mat) < 0.9f) {
                moby_set_state(moby, 0x14, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 0xC);
                }
            }
        } else if (vec_distance_xy(moby->position, mat) < 0.5f) {
            moby_set_state(moby, 0x14, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 0xC);
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended_pal(moby, 0x11, 0, 0x11);
                }
            }
        }
        break;
    }
    case 29:
        *(TI128 *)mat = *(TI128 *)vars->start_position;
        if (vars->on_curved_ground != 0) {
            creature_move_along_ground_pal(moby, mat);
        } else {
            moby_l01_turn_toward_target_pal(moby, mat);
        }
        if (vars->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, mat) < 0.9f) {
                moby_set_state(moby, 0x14, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 0xC);
                }
            }
        } else if (vec_distance_xy(moby->position, mat) < 0.5f) {
            moby_set_state(moby, 0x14, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 0xC);
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended_pal(moby, 0x11, 0, 0x11);
                }
            }
        }
        break;
    case 13: {
        u8 *linked;
        u8 *hit;
        linked = g_object_table_base + (vars->shield_moby << 8);
        if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, 0x16, 2);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0x14, 2);
            }
            if (vars->charges != 0) {
                moby_set_state(moby, 0xB, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
                moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.010053098f, 1.0053098f);
            }
        } else {
            moby_transform_joint_to_world(moby, 0, mat);
            if (CollLine(mat, vars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x16, 2);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            } else {
                hit = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit != 0 && (hit == g_hero.moby || *(s16 *)(hit + 0xAA) == 0xC87
                                 || hit == vars->aim.moby)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, 0x16, 2);
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
                        }
                        moby_set_state(moby, 0x14, 2);
                    }
                }
            }
        }
        break;
    }
    case 18:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0x14, -1);
        }
        break;
    case 14:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(moby, g_guard_path_table[vars->attack_path]) != 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x16, 2);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
                vars->attack_path = -1;
            }
        } else if (path_follow_nodes_pal(moby, g_guard_path_table[vars->attack_path]) != 0
                   || vec_distance_xy(moby->position, vars->aim.moby->position) < 8.0f) {
            moby_set_state(moby, 0x18, 2);
            if (moby->next_seq != 6) {
                anim_start_blended_pal(moby, 6, 0, 8);
            }
            vars->attack_path = -1;
        }
        break;
    case 19: {
        u8 *hit;
        moby_transform_joint_to_world(moby, 0, mat);
        FastVecSub(&mat[4], vars->aim.position, mat);
        vec_scale_to_length(&mat[4], &mat[4], 0.8000001f);
        if (CollLine(mat, vars->aim.position, 0, moby, 0) == 0) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 1);
            }
            moby_set_state(moby, 0x16, -1);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0x14, 2);
            }
        } else {
            hit = *(u8 **)(g_collision_l13_result + 0x18);
            if (hit != 0 && (hit == g_hero.moby || hit == vars->aim.moby
                             || *(s16 *)(hit + 0xAA) == 0xC87 || *(s16 *)(hit + 0xAA) == 0xC86
                             || *(s16 *)(hit + 0xAA) == 0x1F4 || *(s16 *)(hit + 0xAA) == 0x10CE
                             || *(s16 *)(hit + 0xAA) == 0x200 || *(s16 *)(hit + 0xAA) == 0x1FF)) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, ((s32)(math_random_int_below(0xF)) * 5 + 2) / 6);
                }
                moby_set_state(moby, 0x16, -1);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq == 0xE) {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0x16) {
                        anim_start_blended_pal(moby, 0x16, 0, 8);
                    }
                }
                if (math_random_int_below(3) == 1) {
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 8);
                    }
                }
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, 0x11);
                }
            }
        }
        break;
    }
    case 20:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (math_is_value_within_step_pal(moby, 1.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, mat);
            FastVecSub(&mat[4], vars->aim.position, mat);
            vec_scale_to_length(&mat[4], &mat[4], 0.8000001f);
            SpawnEA7Moby_pal(moby, &mat[4], mat, 0, vars->info.damage);
            (vars->shots_fired)++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shots_to_fire == vars->shots_fired) {
                s32 flag;
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 8);
                }
                flag = math_random_int_below(4);
                vars->shots_fired = 0;
                vars->shots_to_fire = vars->min_shots + flag;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, ((s32)(math_random_int_below(5) + 0xA) * 5 + 2) / 6);
                }
                moby_set_state(moby, 0x13, -1);
            }
        }
        break;
    case 21: {
        u8 *hit;
        if (moby->state_time >= 0x79) {
            moby_transform_joint_to_world(moby, 0, mat);
            FastVecSub(&mat[4], vars->aim.position, mat);
            vec_scale_to_length(&mat[4], &mat[4], 0.8000001f);
            if (CollLine(mat, vars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 1);
                }
                moby_set_state(moby, 0x16, -1);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            } else {
                hit = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit != 0 && (hit == g_hero.moby || hit == vars->aim.moby
                                 || *(s16 *)(hit + 0xAA) == 0xC87 || *(s16 *)(hit + 0xAA) == 0xC86
                                 || *(s16 *)(hit + 0xAA) == 0x1F4 || *(s16 *)(hit + 0xAA) == 0x10CE
                                 || *(s16 *)(hit + 0xAA) == 0x200 || *(s16 *)(hit + 0xAA) == 0x1FF)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, ((s32)(math_random_int_below(0xF)) * 5 + 2) / 6);
                    }
                    moby_set_state(moby, 0x16, -1);
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
                        }
                        moby_set_state(moby, 0x14, 2);
                    }
                }
            }
        }
        break;
    }
    case 22:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (math_is_value_within_step_pal(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, mat);
            FastVecSub(&mat[4], vars->aim.position, mat);
            vec_scale_to_length(&mat[4], &mat[4], 0.8000001f);
            SpawnEA7Moby_pal(moby, &mat[4], mat, 0, vars->info.damage);
            (vars->shots_fired)++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shots_to_fire == vars->shots_fired) {
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 8);
                }
                if (math_random_int_below(2) == 1) {
                    vars->shots_to_fire = vars->min_shots + math_random_int_below(4);
                }
                vars->shots_fired = 0;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, ((s32)(math_random_int_below(5) + 0xA) * 5 + 2) / 6);
                }
                moby_set_state(moby, 0x15, -1);
            }
        }
        break;
    case 25:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (math_is_value_within_step_pal(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, mat);
            FastVecSub(&mat[4], vars->aim.position, mat);
            vec_scale_to_length(&mat[4], &mat[4], 0.8000001f);
            SpawnEA7Moby_pal(moby, &mat[4], mat, 0, vars->info.damage);
            (vars->shots_fired)++;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && vars->shots_to_fire == vars->shots_fired) {
            moby_set_state(moby, 0x18, -1);
            if (moby->next_seq != 6) {
                anim_start_blended_pal(moby, 6, 0, 0x11);
            }
            if (math_random_int_below(2) == 1) {
                vars->shots_to_fire = vars->min_shots + math_random_int_below(4);
            }
            vars->shots_fired = 0;
        }
        break;
    case 23:
        *(TI128 *)mat = ((L13Cam *)g_moby_slot_table)[vars->warn_point].point;
        moby_l01_turn_toward_target_pal(moby, mat);
        if (vec_distance_xy(moby->position, mat) < 0.5f) {
            vars->has_noticed = 1;
            moby_set_state(moby, 0x14, 2);
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 0xC);
            }
        }
        break;
    case 24:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0xE) {
                anim_start_blended_pal(moby, 0xE, 0, 8);
            }
            moby_set_state(moby, 0x15, 2);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, 8);
                }
                moby_set_state(moby, 0x13, 2);
            }
            if (vars->on_vehicle != 0 && g_hero.motion.pos[2] - moby->position[2] > 6.0f) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended_pal(moby, 0x11, 0, 0x11);
                }
            }
            if (vars->returns != 0 && vec_distance_xy(moby->position, vars->start_position) > 4.0f) {
                moby_set_state(moby, 0x1D, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
            }
        }
        break;
    case 1:
    default:
        break;
    }
    guard_update_hit_timer(moby);
}

/* Sets up a guard on its first frame from its path and settings, then keeps its ground check
 * and aim targets up to date; returns 1 when the guard is gone. (PAL) */
int guard_init_check_pal(Moby *moby) {
    GuardInitCheckVars *vars = moby->pvars;
    if (!moby->state) {
        qcopy(vars->unk_370,moby->position);
        vars->unk_30=1.25f;
        if (math_random_int_below(2)) moby->flags|=MOBY_MIRRORED;
        vars->unk_288=vars->unk_284+math_random_int_below(2);
        vars->unk_150=0x1a; vars->unk_188=4;
        vars->unk_17C=0.15f; vars->unk_155=12;
        vars->unk_28C=0; vars->unk_26C=0;
        vars->unk_174=vars->unk_170=0.5f;
        if (vars->unk_36C!=-1) vars->unk_1BC=vars->unk_36C;
        if (!vars->unk_24) { vars->unk_24=1; vars->unk_20=1.0f; }
        vars->unk_84=0.5f; vars->unk_54=0.2f; vars->unk_50=0.825f;
        vars->unk_5C=vars->unk_58=0.75f;
        vars->unk_60=1.5707964897155762f; vars->unk_80=0.523598849773407f;
        if (vars->unk_2A0) {
            vars->unk_88|=4; vars->unk_5C=vars->unk_58=0.7f;
            moby->flags|=MOBY_OWN_MATRIX; vars->unk_60=12.56637191772461f;
            vars->unk_88|=1;
        }
        if (vars->unk_2A8) { vars->unk_88|=5; vars->unk_50=0; vars->unk_180=97.5f; }
        moby_set_controller_speed_limits(moby,0.0048f,0.120000005f,0.010053098f,1.0053098f);
        moby_set_state(moby,1,0);
        if (moby->next_seq!=21) anim_start_blended_pal(moby,21,0,0);
        if (vars->unk_2B0!=-1) {
            moby_set_state(moby,3,0); if (moby->next_seq!=3) anim_start_blended_pal(moby,3,0,0);
            moby_set_controller_speed_limits(moby,0.0032000002f,0.080000006f,0.010053098f,1.0053098f);
        }
        if (vars->unk_294 && vars->unk_298!=-1) moby_set_state(moby,27,5);
        if (vars->unk_2C4) { moby_set_state(moby,5,0); if (moby->next_seq!=24) anim_start_blended_pal(moby,24,0,0); }
        if (vars->unk_2D0) {
            moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
            moby_set_state(moby,1,8);
        }
        vars->unk_48=FloatToInt(17.0f); vars->unk_4A=FloatToInt(12.0f); vars->unk_29=1;
    }
    if (moby->in_view && fast_vec_dist(moby->position,g_camera_l13_position)<24.0f) { moby_update_ground_check(moby); moby->shadow_range=22; }
    if (moby_apply_damage_to_object_pal(moby,(char *)vars+0x140,0)) guard_alert_nearby((u8 *)moby);
    vars->unk_264=weapon_select_aim_target(moby,vars->unk_260,0.0f,0.0f,0,0);
    vars->unk_278=weapon_select_aim_target(moby,vars->unk_274,0.0f,0.0f,0,0);
    vars->unk_2B8=weapon_select_aim_target(moby,vars->unk_2B4,0.0f,0.0f,0,0);
    vars->unk_250=weapon_select_aim_target(moby,vars->unk_230,vars->unk_238,0.0f,0,0);
    vars->unk_254=weapon_select_aim_target(moby,vars->unk_234,vars->unk_23C,0.0f,0,0);
    if (moby->position[2]<89.0f || (vars->unk_2A8 && moby->position[2]<98.0f)) {
        vars->unk_20=0; SetDeathBits_pal(moby,0,3); return 1;
    }
    return 0;
}

