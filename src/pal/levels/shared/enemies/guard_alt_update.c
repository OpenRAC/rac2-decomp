#include "names.h"
/* func_PAL_L13_0040F08C, the PAL copy of func_L13_0040A720: the same C, where blend frame counts are
   scaled by 5/6, the +0x240 timer reloads are scaled and its limit 300 becomes 250, func_002B60B0's
   arguments and func_00282F20's factors take PAL's values, and states 21 and 22 call
   func_PAL_L12_0040CBA0 unconditionally, as in USA v2.00. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));

/* A 0x80-byte record of the level table at D_L13_001B2A0C; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; TI128 point; u8 pad40[0x40]; } L13Cam;

extern u8 *g_object_table_base __attribute__((section(".sdata")));
extern u8 *g_moby_slot_table __attribute__((section(".sdata")));
extern char g_collision_l13_result[];
extern s32 *g_guard_path_table[];
extern char g_str_guard_alt_msg_a[];
extern char g_str_guard_alt_msg_b[];
extern char g_str_guard_alt_msg_c[];
extern char g_str_guard_alt_msg_d[];
extern s32 g_current_map_index[] __attribute__((section(".sdata")));

extern void STUB_printf(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern int fast_dec_word_timer(void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int CollLine(void *, void *, int, void *, int);
extern int math_is_value_within_step_pal(void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_follow_nodes_pal(void *, void *);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int moby_start_effect_from_entry(void *, float);
extern void part_queue_moby_for_glow(void *, int, void *);
extern int moby_fuse_linked_objects(void *, void *, void *, void *, int);
extern int rps_judge_round(void *);
extern int guard_alt_init_check_pal(void *);
extern void guard_alt_update_hit_timer(void *);
extern u8 *blast_projectile_spawn_pal(void *, void *, void *, int, float);
extern int moby_step_at_own_position_pal(void *);
extern int flag_set_second_pending(void *);
extern void DeleteMoby(void *);
extern int creature_move_along_ground_pal(char *, char *);
extern int AdvancePathWaypoint_pal(void *, void *);
extern void moby_turn_toward_hero_pal(void *);

/* The per-frame update of the second level-13 guard kind, built like func_L13_00406F18:
   the action states (+0x95), the animation states (+0x20), then the shared timer update. */
void guard_alt_update_pal(Moby *moby)
{
    float mat[4] __attribute__((aligned(16)));
    float vec[4] __attribute__((aligned(16)));
    GuardAltVars *vars;

    vars = moby->pvars;
    if (guard_alt_init_check_pal(moby) != 0) {
        part_queue_moby_for_glow(moby, 0, 0);
    }
    switch (moby->behavior) {
    case 0: {
        s32 flag;
        flag = vars->target_near;
        if (flag == 1 && fast_dec_word_timer((u8 *)vars + 0x248) != 0) {
            if (vars->on_vehicle == 0 || g_hero.magnet_mode == flag) {
                vars->has_noticed = flag;
                moby_set_state(moby, 0x17, 2);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 0x8);
                }
                if (math_random_int_below(2) == flag) {
                    if (moby->next_seq != 7) {
                        anim_start_blended_pal(moby, 7, 0, 0x8);
                    }
                }
                if (vars->attack_point != -1) {
                    moby_set_state(moby, 0x12, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    Moby *linked = g_object_table_base + (vars->vehicle_moby << 8);
                    linked->state = 3;
                    *(u8 **)(((u8 *)linked->pvars) + 0xC) = moby;
                }
            }
        } else if (*(s64 *)&vars->target_in_patrol_area == 1 && fast_dec_word_timer((u8 *)vars + 0x248) != 0) {
            if (vars->patrol_path != -1) {
                moby_set_state(moby, 0xE, -1);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                }
                vars->patrols = 1;
            }
        } else if (vars->alarmed != 0) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                vars->has_noticed = 1;
                if (moby->next_seq != 0xF) {
                    anim_start_blended_pal(moby, 0xF, 0, 0x15);
                }
                moby_set_state(moby, 0x13, 2);
                if (vars->attack_point != -1) {
                    moby_set_state(moby, 0x12, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    Moby *linked = g_object_table_base + (vars->vehicle_moby << 8);
                    linked->state = 3;
                    *(u8 **)(((u8 *)linked->pvars) + 0xC) = moby;
                }
            }
            vars->alarmed = 0;
            if (vars->alert_timer < 0xFA) {
                vars->alert_timer = (math_random_int_range(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 8: {
        s32 flag;
        s32 i;
        Moby *linked;
        if (vars->is_hidden != 0 && (i = vars->hiding_moby) != -1) {
            linked = g_object_table_base + (i << 8);
            if (linked == 0 || linked->state == MOBY_FREE || linked->state == MOBY_DELETED) {
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                vars->weapon->flags &= 0xFFBE;
                vars->weapon->flags |= 0x1000;
                vars->weapon->collision = vars->weapon->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                vars->is_hidden = 0;
                if (vars->leave_path != -1) {
                    moby_set_state(moby, 0x1B, 7);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                } else {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 0x8);
                    }
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0xC) {
                            anim_start_blended_pal(moby, 0xC, 0, 0x8);
                        }
                    }
                    moby_set_state(moby, 0x15, 2);
                }
            }
        } else {
            flag = vars->target_near;
            if (flag == 1 && fast_dec_word_timer((u8 *)vars + 0x248) != 0) {
                vars->has_noticed = flag;
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == flag) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended_pal(moby, 0xC, 0, 0x8);
                    }
                }
                moby_set_state(moby, 0x15, 2);
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                vars->weapon->flags &= 0xFFBE;
                vars->weapon->flags |= 0x1000;
                vars->weapon->collision = vars->weapon->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            } else {
                flag = moby->unk_BC;
                if (flag == 1) {
                    vars->has_noticed = flag;
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 0x8);
                    }
                    if (vars->shoots_kneeling == flag) {
                        if (moby->next_seq != 0xC) {
                            anim_start_blended_pal(moby, 0xC, 0, 0x8);
                        }
                    }
                    moby_set_state(moby, 0x15, 2);
                    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    moby->collision = moby->pclass->collision;
                    vars->weapon->flags &= 0xFFBE;
                    vars->weapon->flags |= 0x1000;
                    vars->weapon->collision = vars->weapon->pclass->collision;
                    moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                }
            }
        }
        break;
    }
    case 6: {
        Moby *linked;
        linked = g_object_table_base + (vars->hiding_moby << 8);
        if (linked == 0 || linked->state == MOBY_FREE || linked->state == MOBY_DELETED || vars->target_in_leave_area == 1) {
            vars->is_hidden = 0;
            if (vars->leave_path != -1) {
                moby_set_state(moby, 0x1B, 7);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0xC);
                }
            } else {
                moby_set_state(moby, 0x15, 2);
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended_pal(moby, 0xC, 0, 0x8);
                    }
                }
            }
        }
        break;
    }
    case 4:
        moby_step_at_own_position_pal(moby);
        if (vars->target_near == 1) {
            moby_set_state(moby, 0x13, 5);
            if (moby->next_seq != 0xF) {
                anim_start_blended_pal(moby, 0xF, 0, 0x21);
            }
        }
        break;
    case 5:
        moby_step_at_own_position_pal(moby);
        if (vars->target_near != 1 && vars->target_far != 1 && moby->state != 0x12) {
            moby_set_state(moby, 1, 4);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x19);
            }
        }
        break;
    case 1:
        if (vars->target_near == 1 || vars->target_far == 1) {
            vars->has_noticed = 1;
            if (moby->next_seq != 0xF) {
                anim_start_blended_pal(moby, 0xF, 0, 0x15);
            }
            moby_set_state(moby, 0x13, 2);
            if (vars->attack_point != -1) {
                moby_set_state(moby, 0x12, 2);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0xC);
                }
            }
            if (vars->attack_path != -1) {
                moby_set_state(moby, 0xF, 2);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0xC);
                }
            }
            if (vars->on_vehicle != 0) {
                Moby *linked = g_object_table_base + (vars->vehicle_moby << 8);
                linked->state = 3;
                *(u8 **)(((u8 *)linked->pvars) + 0xC) = moby;
            }
        } else if (vars->alert_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2: {
        s32 flag;
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0048f, 0.120000005f, 0.010053098f, 1.0053098f);
        }
        if (vars->target_near != 1 && vars->target_far != 1 && moby->state != 0x12) {
            moby_set_state(moby, 0xD, 1);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x19);
            }
            vars->alert_timer = (math_random_int_range(0x244, 0x258) * 5 + 2) / 6;
            flag = math_random_int_below(4);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + flag;
        }
        break;
    }
    case 3: {
        s32 flag;
        flag = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if (flag & 1) {
            Moby *child = vars->weapon;
            if (child != 0 && child->oclass == 0xEA9) {
                DeleteMoby(child);
            }
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (flag & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended_pal(moby, 0xC, 0, 0x8);
                    }
                }
                moby_set_state(moby, 0x15, 2);
            } else {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended_pal(moby, 0, 0, 0x11);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (moby->next_seq != 0xE) {
                        anim_start_blended_pal(moby, 0xE, 0, 0x19);
                    }
                }
                moby_set_state(moby, 0xD, 1);
                vars->alert_timer = (math_random_int_range(0x244, 0x258) * 5 + 2) / 6;
            }
            if (vars->patrol_path != -1 && vars->has_noticed == 0) {
                moby_set_state(moby, 0x10, -1);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                }
            }
            if (vars->attack_path != -1) {
                moby_set_state(moby, 0xF, 2);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0xC);
                }
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 9:
        if (moby->state_time >= 0x38) {
            moby_set_state(moby, 0xA, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x13) {
                anim_start_blended_pal(moby, math_random_int_below(3) + 0x13, 0, 2);
            }
            if (moby->next_seq == 0x13) {
                vars->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (moby->next_seq == 0x15) {
                vars->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                vars->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 12:
        if (moby->state_time >= 0x47) {
            moby_set_state(moby, 0xA, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x13) {
                anim_start_blended_pal(moby, math_random_int_below(3) + 0x13, 0, 2);
            }
            if (moby->next_seq == 0x13) {
                vars->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (moby->next_seq == 0x15) {
                vars->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                vars->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 10: {
        s32 flag;
        if (moby->state_time >= 0x3D) {
            flag = rps_judge_round(moby);
            if (flag == 2) {
                moby_set_state(moby, 9, -1);
                if (moby->next_seq != 0x12) {
                    anim_start_blended_pal(moby, 0x12, 0, 2);
                }
            } else if (flag == 0) {
                moby_set_state(moby, 0xB, -1);
                if (moby->next_seq != 7) {
                    anim_start_blended_pal(moby, 7, 0, 0x8);
                }
            } else {
                moby_set_state(moby, 0xB, -1);
                if (moby->next_seq != 0x16) {
                    anim_start_blended_pal(moby, 0x16, 0, 0x8);
                }
            }
        }
        break;
    }
    case 11:
        if (moby->state_time >= 0x49) {
            moby_set_state(moby, 0xC, -1);
            if (moby->next_seq != 0x12) {
                anim_start_blended_pal(moby, 0x12, 0, 0xF);
            }
        }
        break;
    case 7:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(moby, g_guard_path_table[vars->walk_path]) != 0) {
                moby_set_state(moby, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended_pal(moby, 0, 0, 0x11);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (moby->next_seq != 0xE) {
                        anim_start_blended_pal(moby, 0xE, 0, 0x19);
                    }
                }
            }
        } else {
            if (path_follow_nodes_pal(moby, g_guard_path_table[vars->walk_path]) != 0) {
                moby_set_state(moby, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended_pal(moby, 0, 0, 0x11);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (moby->next_seq != 0xE) {
                        anim_start_blended_pal(moby, 0xE, 0, 0x19);
                    }
                }
            }
        }
        break;
    case 8: {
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
            moby_set_state(moby, 7, -1);
            if (moby->next_seq != 2) {
                anim_start_blended_pal(moby, 2, 0, 0x11);
            }
        }
        break;
    }
    case 5:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 6, 0);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x21);
            }
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 1, 0);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x11);
            }
        }
        break;
    case 6: {
        Moby *linked = g_object_table_base + (vars->linked_moby << 8);
        moby_start_effect_from_entry(moby, fast_arc_tan(linked->position[0] - moby->position[0],
                                             linked->position[1] - moby->position[1]));
        break;
    }
    case 13:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x8);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 27: {
        s32 flag;
        if (vars->on_curved_ground != 0) {
            flag = AdvancePathWaypoint_pal(moby, g_guard_path_table[vars->leave_path]);
        } else {
            flag = path_follow_nodes_pal(moby, g_guard_path_table[vars->leave_path]);
        }
        if (flag != 0 || vec_distance_xy(moby->position, vars->aim.moby->position) < 8.0f) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 0x8);
            }
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended_pal(moby, 0xC, 0, 0x8);
                }
            }
            moby_set_state(moby, 0x15, -1);
        }
        break;
    }
    case 14:
        moby_set_state(moby, 0x10, -1);
        if (moby->next_seq != 3) {
            anim_start_blended_pal(moby, 3, 0, 0x8);
        }
        break;
    case 16:
        if (path_follow_nodes_pal(moby, g_guard_path_table[vars->patrol_path]) != 0) {
            vars->has_noticed = 1;
            moby_set_state(moby, 0x11, -1);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x8);
            }
        }
        break;
    case 17:
        STUB_printf(g_str_guard_alt_msg_d);
        moby_set_state(moby, 1, -1);
        break;
    case 18: {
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
        if (vec_distance_xy(moby->position, mat) < 0.5f) {
            moby_set_state(moby, 0x15, -1);
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 0xC);
            }
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended_pal(moby, 0xC, 0, 0x8);
                }
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 0x10) {
                    anim_start_blended_pal(moby, 0x10, 0, 0x11);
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
        if (vec_distance_xy(moby->position, mat) < 0.5f) {
            moby_set_state(moby, 0x15, -1);
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 0xC);
            }
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended_pal(moby, 0xC, 0, 0x8);
                }
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 0x10) {
                    anim_start_blended_pal(moby, 0x10, 0, 0x11);
                }
            }
        }
        break;
    case 15:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(moby, g_guard_path_table[vars->attack_path]) != 0) {
                moby_set_state(moby, 0x15, -1);
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended_pal(moby, 0xC, 0, 0x8);
                    }
                }
                vars->attack_path = -1;
            }
        } else if (path_follow_nodes_pal(moby, g_guard_path_table[vars->attack_path]) != 0
                   || vec_distance_xy(moby->position, vars->aim.moby->position) < 8.0f) {
            moby_set_state(moby, 0x15, -1);
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 0x8);
            }
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended_pal(moby, 0xC, 0, 0x8);
                }
            }
            vars->attack_path = -1;
        }
        break;
    case 19:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 0x8);
            }
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended_pal(moby, 0xC, 0, 0x8);
                }
            }
            moby_set_state(moby, 0x15, -1);
        }
        break;
    case 25: {
        u8 *hit;
        if (FastDiffRots(moby->rot[2],
                          fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                        vars->aim.position[1] - moby->position[1])) < 0.78539824f) {
            moby_transform_joint_to_world(moby, 2, mat);
            FastVecSub(vec, vars->aim.position, mat);
            vec_scale_to_length(vec, vec, 0.6f);
            if (CollLine(mat, vars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended_pal(moby, 0xC, 0, 0x8);
                    }
                }
                moby_set_state(moby, 0x15, -1);
            } else {
                hit = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit != 0 && (hit == g_hero.moby || hit == vars->aim.moby
                                 || *(s16 *)(hit + 0xAA) == 0xC87 || *(s16 *)(hit + 0xAA) == 0xC86
                                 || *(s16 *)(hit + 0xAA) == 0x1F4 || *(s16 *)(hit + 0xAA) == 0x200
                                 || *(s16 *)(hit + 0xAA) == 0x1FF)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 0x8);
                    }
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0xC) {
                            anim_start_blended_pal(moby, 0xC, 0, 0x8);
                        }
                    }
                    moby_set_state(moby, 0x15, -1);
                }
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq == 4) {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 0x11);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended_pal(moby, 0, 0, 0x11);
                    }
                }
            } else {
                if (moby->next_seq != 4) {
                    anim_start_blended_pal(moby, 4, 0, 0x11);
                }
            }
        }
        break;
    }
    case 21:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (math_is_value_within_step_pal(moby, 1.0f) != 0) {
            if (FastDiffRots(moby->rot[2],
                              fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                            vars->aim.position[1] - moby->position[1])) < 0.78539824f) {
                moby_transform_joint_to_world(vars->weapon, 0, mat);
                FastVecSub(vec, vars->aim.position, mat);
                vec_scale_to_length(vec, vec, 0.6f);
                blast_projectile_spawn_pal(moby, vec, mat, 0, vars->info.damage);
                (vars->shots_fired)++;
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shots_fired <= 0) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 4) {
                    anim_start_blended_pal(moby, 4, 0, 0x8);
                }
            } else {
                s32 flag;
                moby_set_state(moby, 0x17, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 0x8);
                }
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 7) {
                        anim_start_blended_pal(moby, 7, 0, 0x8);
                    }
                }
                flag = math_random_int_below(4);
                vars->shots_fired = 0;
                vars->shots_to_fire = vars->min_shots + flag;
            }
        }
        break;
    case 24:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (math_is_value_within_step_pal(moby, 1.0f) != 0) {
            if (FastDiffRots(moby->rot[2],
                              fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                            vars->aim.position[1] - moby->position[1])) < 0.78539824f) {
                (vars->shots_fired)++;
                moby_transform_joint_to_world(vars->weapon, 0, mat);
                FastVecSub(vec, vars->aim.position, mat);
                vec_scale_to_length(vec, vec, 0.6f);
                blast_projectile_spawn_pal(moby, vec, mat, 0, vars->info.damage);
            }
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && vars->shots_fired > 0) {
            s32 flag;
            moby_set_state(moby, 0x17, -1);
            if (moby->next_seq != 6) {
                anim_start_blended_pal(moby, 6, 0, 0x8);
            }
            if (math_random_int_below(2) == 1) {
                if (moby->next_seq != 7) {
                    anim_start_blended_pal(moby, 7, 0, 0x8);
                }
            }
            flag = math_random_int_below(4);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + flag;
        }
        break;
    case 22:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (math_is_value_within_step_pal(moby, 1.0f) != 0) {
            moby_transform_joint_to_world(vars->weapon, 0, mat);
            FastVecSub(vec, vars->aim.position, mat);
            vec_scale_to_length(vec, vec, 0.50000006f);
            blast_projectile_spawn_pal(moby, vec, mat, 0, vars->info.damage);
            (vars->shots_fired)++;
        }
        break;
    case 23:
        moby_start_effect_from_entry(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (g_current_map_index[0] != 0x10) {
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 4) {
                    anim_start_blended_pal(moby, 4, 0, 0x8);
                }
                if (vars->on_vehicle != 0) {
                    moby_set_state(moby, 0x18, -1);
                    if (moby->next_seq != 0x10) {
                        anim_start_blended_pal(moby, 0x10, 0, 0x11);
                    }
                }
                if (vars->returns != 0 && vec_distance_xy(moby->position, vars->start_position) > 4.0f) {
                    moby_set_state(moby, 0x1D, -1);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0x8);
                    }
                }
            }
        } else {
            if (moby->state_time >= 0xB5) {
                moby_set_state(moby, 0x15, -1);
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended_pal(moby, 0xC, 0, 0x8);
                    }
                }
                if (vars->on_vehicle != 0) {
                    moby_set_state(moby, 0x18, -1);
                    if (moby->next_seq != 0x10) {
                        anim_start_blended_pal(moby, 0x10, 0, 0x11);
                    }
                }
            }
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                if (moby->next_seq != 4) {
                    anim_start_blended_pal(moby, 4, 0, 4);
                }
            }
        }
        break;
    case 1:
    default:
        break;
    }
    guard_alt_update_hit_timer(moby);
}
