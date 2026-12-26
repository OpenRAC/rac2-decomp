#include "common.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));

/* A 0x80-byte record of the level table at D_L13_001B2A0C; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; TI128 v; u8 pad40[0x40]; } L13Cam;

extern u8 *g_object_table_base __attribute__((section(".sdata")));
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
extern void SetDeathBits(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int CollLine(void *, void *, int, void *, int);
extern int math_is_value_within_step(void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_follow_nodes(void *, void *);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int moby_l01_turn_toward_target(void *, void *);
extern int moby_start_effect_from_entry(void *, float);
extern void part_queue_moby_for_glow(void *, int, void *);
extern int moby_fuse_linked_objects(void *, void *, void *, void *, int);
extern int path_check_entry_for_moby(void *, int);
extern int rps_judge(void *);
extern int guard_init_check(void *);
extern int creature_move_along_ground(char *, char *);
extern int AdvancePathWaypoint(void *, void *);
extern void moby_turn_toward_hero(void *);
extern void guard_update_hit_timer(void *);
extern u8 *SpawnEA7Moby(void *, void *, void *, int, float);

/* The per-frame update of the level-13 guard: the action states (+0x95) first, then the
   animation states (+0x20), then the shared timer update. */
void guard_l13_update(Moby *moby)
{
    float scratch_mtx[16] __attribute__((aligned(16)));
    float shot_dir[4];
    GuardVars *pvars;

    pvars = moby->pvars;
    if (guard_init_check(moby) != 0) {
        part_queue_moby_for_glow(moby, 0, 0);
    }
    switch (moby->behavior) {
    case 0: {
        s32 r;
        r = pvars->target_near;
        if (r == 1 && fast_dec_word_timer((u8 *)pvars + 0x248) != 0) {
            if (pvars->on_vehicle == 0 || g_hero.magnet_mode == r) {
                pvars->has_noticed = r;
                moby_set_state(moby, 0x18, 2);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                if (pvars->attack_point != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (pvars->attack_path != -1) {
                    moby_set_state(moby, 0xE, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    u8 *other_moby = g_object_table_base + (pvars->vehicle_moby << 8);
                    other_moby[0x20] = 3;
                    *(u8 **)(*(u8 **)(other_moby + 0x68) + 0xC) = moby;
                }
                if (pvars->follows_shield != 0) {
                    moby_set_state(moby, 0xA, 7);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                    moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.006981318f, 0.8377582f);
                }
            }
        } else if (*(s64 *)&pvars->target_in_patrol_area == 1) {
            if (pvars->patrol_path != -1) {
                moby_set_state(moby, 0x10, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
                pvars->patrols = 1;
            }
        } else if (pvars->alarmed != 0) {
            if (pvars->target_near == 1 || pvars->target_far == 1) {
                pvars->has_noticed = 1;
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, 0x16, 2);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
                if (pvars->attack_point != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (pvars->attack_path != -1) {
                    moby_set_state(moby, 0xE, 2);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    u8 *other_moby = g_object_table_base + (pvars->vehicle_moby << 8);
                    other_moby[0x20] = 3;
                    *(u8 **)(*(u8 **)(other_moby + 0x68) + 0xC) = moby;
                }
                if (pvars->follows_shield != 0) {
                    moby_set_state(moby, 0xA, 7);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                    moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.006981318f, 0.8377582f);
                }
            }
            pvars->alarmed = 0;
            if (pvars->alert_timer < 0x12C) {
                pvars->alert_timer = math_random_int_range(0x1E0, 0x258);
            }
        }
        break;
    }
    case 8: {
        s32 r;
        s32 i;
        u8 *other_moby;
        if (pvars->is_hidden != 0 && (i = pvars->hiding_moby) != -1) {
            other_moby = g_object_table_base + (i << 8);
            if (other_moby == 0 || other_moby[0x20] == 0xFE || other_moby[0x20] == 0xFD) {
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                pvars->is_hidden = 0;
                if (pvars->leave_path != -1) {
                    moby_set_state(moby, 0x1C, 6);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                } else {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    moby_set_state(moby, 0x16, 2);
                    if (pvars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
                        }
                        moby_set_state(moby, 0x14, 2);
                    }
                }
            }
        } else {
            r = pvars->target_near;
            if (r == 1 && fast_dec_word_timer((u8 *)pvars + 0x248) != 0) {
                pvars->has_noticed = r;
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, 0x16, 2);
                if (pvars->shoots_kneeling == r) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            } else {
                r = moby->unk_BC;
                if (r == 1) {
                    pvars->has_noticed = r;
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    moby_set_state(moby, 0x16, 2);
                    if (pvars->shoots_kneeling == r) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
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
        if (pvars->target_near == 1 || pvars->target_far == 1) {
            pvars->has_noticed = 1;
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, 0x16, 2);
            if (pvars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, 0x14, 2);
            }
            if (pvars->attack_point != -1) {
                moby_set_state(moby, 0xF, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            }
            if (pvars->attack_path != -1) {
                moby_set_state(moby, 0xE, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            }
            if (pvars->on_vehicle != 0) {
                u8 *other_moby = g_object_table_base + (pvars->vehicle_moby << 8);
                other_moby[0x20] = 3;
                *(u8 **)(*(u8 **)(other_moby + 0x68) + 0xC) = moby;
            }
        }
        break;
    case 2: {
        s32 r;
        if (pvars->target_near != 1 && pvars->target_far != 1 && moby->state != 0xF) {
            moby_set_state(moby, 9, 1);
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0x1E);
            }
            pvars->alert_timer = math_random_int_range(0x244, 0x258);
            r = math_random_int_below(2);
            pvars->shots_fired = 0;
            pvars->shots_to_fire = pvars->min_shots + r;
        }
        if (pvars->target_in_warn_area == 1 && pvars->has_noticed == 0) {
            moby_set_state(moby, 0x17, 3);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0x14);
            }
            r = math_random_int_below(2);
            pvars->shots_fired = 0;
            pvars->shots_to_fire = pvars->min_shots + r;
        }
        break;
    }
    case 5: {
        u8 *other_moby;
        other_moby = g_object_table_base + (pvars->hiding_moby << 8);
        if (other_moby == 0 || other_moby[0x20] == 0xFE || other_moby[0x20] == 0xFD || pvars->target_in_leave_area == 1) {
            pvars->is_hidden = 0;
            if (pvars->leave_path != -1) {
                moby_set_state(moby, 0x1C, 6);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            } else {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, 0x16, 2);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            }
        }
        break;
    }
    case 4: {
        s32 r;
        u8 *other_moby;
        r = moby_dispatch_action_by_kind(moby, &pvars->reaction);
        if (r & 1) {
            SetDeathBits(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (pvars->target_near == 1 || pvars->target_far == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, 0x14, 2);
            } else {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 4) {
                        anim_start_blended(moby, 4, 0, 0xA);
                    }
                }
                moby_set_state(moby, 9, 1);
                pvars->alert_timer = math_random_int_range(0x244, 0x258);
            }
            if (pvars->attack_path != -1) {
                moby_set_state(moby, 0xE, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            }
            if (pvars->patrol_path != -1 && pvars->has_noticed == 0) {
                moby_set_state(moby, 0x10, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
            }
            if (pvars->is_hidden != 0) {
                if (moby->next_seq != 0x15) {
                    anim_start_blended(moby, 0x15, 0, 0xA);
                }
                moby_set_state(moby, 0x1B, 5);
            }
            other_moby = g_object_table_base + (pvars->shield_moby << 8);
            if (pvars->follows_shield != 0 && other_moby != 0 && other_moby[0x20] != 0xFE && other_moby[0x20] != 0xFD) {
                moby_set_state(moby, 0xA, 7);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xF);
                }
                moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.006981318f, 0.8377582f);
            }
        }
        if (pvars->info.health <= 0.0f && moby->state_time == 0x28) {
            STUB_printf(g_str_guard_msg_a);
            moby_transform_joint_point(moby, 0, scratch_mtx);
            vec_scale_to_length(shot_dir, &scratch_mtx[4], -0.8333334f);
            SpawnEA7Moby(moby, shot_dir, &scratch_mtx[12], 0, pvars->info.damage);
        }
        break;
    }
    }

    switch (moby->state) {
    case 5:
        if (moby->state_time >= 0x38) {
            moby_set_state(moby, 6, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended(moby, math_random_int_below(3) + 0x19, 0, 3);
            }
            if (moby->next_seq == 0x19) {
                pvars->rps_hand = 0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                pvars->rps_hand = 1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                pvars->rps_hand = 2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case 8:
        if (moby->state_time >= 0x47) {
            moby_set_state(moby, 6, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended(moby, math_random_int_below(3) + 0x19, 0, 3);
            }
            if (moby->next_seq == 0x19) {
                pvars->rps_hand = 0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                pvars->rps_hand = 1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                pvars->rps_hand = 2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case 6: {
        s32 r;
        if (moby->state_time >= 0x3D) {
            r = rps_judge(moby);
            if (r == 2) {
                moby_set_state(moby, 5, -1);
                if (moby->next_seq != 0x18) {
                    anim_start_blended(moby, 0x18, 0, 3);
                }
            } else if (r == 0) {
                moby_set_state(moby, 7, -1);
                if (moby->next_seq != 7) {
                    anim_start_blended(moby, 7, 2, 0x1B);
                }
            } else {
                moby_set_state(moby, 7, -1);
                if (moby->next_seq != 0x1C) {
                    anim_start_blended(moby, 0x1C, 0, 0xA);
                }
            }
        }
        break;
    }
    case 7:
        if (moby->state_time >= 0x49) {
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 0x18) {
                anim_start_blended(moby, 0x18, 0, 0x12);
            }
        }
        break;
    case 3:
        if (pvars->on_curved_ground != 0) {
            if (AdvancePathWaypoint(moby, g_guard_path_table[pvars->walk_path]) != 0) {
                moby_set_state(moby, 4, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0x16) {
                        anim_start_blended(moby, 0x16, 0, 0xA);
                    }
                }
                if (math_random_int_below(3) == 1) {
                    if (moby->next_seq != 4) {
                        anim_start_blended(moby, 4, 0, 0xA);
                    }
                }
            }
        } else {
            if (path_follow_nodes(moby, g_guard_path_table[pvars->walk_path]) != 0) {
                moby_set_state(moby, 4, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0x16) {
                        anim_start_blended(moby, 0x16, 0, 0xA);
                    }
                }
                if (math_random_int_below(3) == 1) {
                    if (moby->next_seq != 4) {
                        anim_start_blended(moby, 4, 0, 0xA);
                    }
                }
            }
        }
        break;
    case 4: {
        s32 *path;
        float start_distance;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path = g_guard_path_table[pvars->walk_path];
            start_distance = vec_distance_xy(moby->position, path + 4);
            if (vec_distance_xy(moby->position, path + *path * 4) < start_distance) {
                path_set_follower_nodes(moby, g_guard_path_table[pvars->walk_path], 0, *path - 1);
            } else {
                path_set_follower_nodes(moby, g_guard_path_table[pvars->walk_path], *path - 1, 0);
            }
            moby_set_state(moby, 3, -1);
            if (moby->next_seq != 3) {
                anim_start_blended(moby, 3, 0, 0x14);
            }
        }
        break;
    }
    case 16:
        if (path_follow_nodes(moby, g_guard_path_table[pvars->patrol_path]) != 0) {
            pvars->has_noticed = 1;
            moby_set_state(moby, 2, -1);
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0xA);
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
                anim_start_blended(moby, 0x15, 0, 0xA);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 10: {
        u8 *other_moby;
        if (path_check_entry_for_moby(moby, pvars->shield_path) != 0) {
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0xA);
            }
            moby_set_state(moby, 0xD, -1);
        }
        other_moby = g_object_table_base + (pvars->shield_moby << 8);
        if (other_moby == 0 || other_moby[0x20] == 0xFE || other_moby[0x20] == 0xFD
            || FastDiffRots(moby->rot[2],
                             fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                           pvars->aim.position[1] - moby->position[1])) > 1.7453294f) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, 0x16, 2);
            if (pvars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, 0x14, 2);
            }
            if (pvars->charges != 0) {
                moby_set_state(moby, 0xB, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.006981318f, 0.8377582f);
            }
        }
        break;
    }
    case 11:
        moby_turn_toward_target_and_step(moby, pvars->aim.position, pvars->charge_angle * 0.017453294f);
        if (moby->state_time >= 0x65) {
            if (math_random_int_below(0xA) == 1) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, 0x16, 2);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            }
        }
        break;
    case 28: {
        s32 r;
        if (pvars->on_curved_ground != 0) {
            r = AdvancePathWaypoint(moby, g_guard_path_table[pvars->leave_path]);
        } else {
            r = path_follow_nodes(moby, g_guard_path_table[pvars->leave_path]);
        }
        if (r != 0 || vec_distance_xy(moby->position, pvars->aim.moby->position) < 8.0f) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, 0x16, 2);
            if (pvars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, 0x14, 2);
            }
        }
        break;
    }
    case 15: {
        s32 i;
        s32 j;
        if (flag_set_first_pending(moby) != 0 && pvars->on_vehicle != 0) {
            i = pvars->called_mobys[0];
            if (i != -1) {
                j = pvars->called_mobys[1];
                if (j != -1) {
                    u8 *moby_table = g_object_table_base;
                    (moby_table + (i << 8))[0x20] = 4;
                    (moby_table + (j << 8))[0x20] = 4;
                    pvars->called_mobys[0] = -1;
                    pvars->called_mobys[1] = -1;
                }
            }
        }
        *(TI128 *)scratch_mtx = ((L13Cam *)g_moby_slot_table)[pvars->attack_point].v;
        if (pvars->on_curved_ground != 0) {
            creature_move_along_ground(moby, scratch_mtx);
        } else {
            moby_l01_turn_toward_target(moby, scratch_mtx);
        }
        if (pvars->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, scratch_mtx) < 0.9f) {
                moby_set_state(moby, 0x14, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xF);
                }
            }
        } else if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            moby_set_state(moby, 0x14, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xF);
            }
            if (pvars->on_vehicle != 0) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
            }
        }
        break;
    }
    case 29:
        *(TI128 *)scratch_mtx = *(TI128 *)pvars->start_position;
        if (pvars->on_curved_ground != 0) {
            creature_move_along_ground(moby, scratch_mtx);
        } else {
            moby_l01_turn_toward_target(moby, scratch_mtx);
        }
        if (pvars->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, scratch_mtx) < 0.9f) {
                moby_set_state(moby, 0x14, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xF);
                }
            }
        } else if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            moby_set_state(moby, 0x14, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xF);
            }
            if (pvars->on_vehicle != 0) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
            }
        }
        break;
    case 13: {
        u8 *other_moby;
        u8 *hit_moby;
        other_moby = g_object_table_base + (pvars->shield_moby << 8);
        if (other_moby == 0 || other_moby[0x20] == 0xFE || other_moby[0x20] == 0xFD) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, 0x16, 2);
            if (pvars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, 0x14, 2);
            }
            if (pvars->charges != 0) {
                moby_set_state(moby, 0xB, 2);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.006981318f, 0.8377582f);
            }
        } else {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            if (CollLine(scratch_mtx, pvars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, 0x16, 2);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            } else {
                hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit_moby != 0 && (hit_moby == g_hero.moby || *(s16 *)(hit_moby + 0xAA) == 0xC87
                                 || hit_moby == pvars->aim.moby)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    moby_set_state(moby, 0x16, 2);
                    if (pvars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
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
                anim_start_blended(moby, 0x13, 0, 0xA);
            }
            moby_set_state(moby, 0x14, -1);
        }
        break;
    case 14:
        if (pvars->on_curved_ground != 0) {
            if (AdvancePathWaypoint(moby, g_guard_path_table[pvars->attack_path]) != 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, 0x16, 2);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
                pvars->attack_path = -1;
            }
        } else if (path_follow_nodes(moby, g_guard_path_table[pvars->attack_path]) != 0
                   || vec_distance_xy(moby->position, pvars->aim.moby->position) < 8.0f) {
            moby_set_state(moby, 0x18, 2);
            if (moby->next_seq != 6) {
                anim_start_blended(moby, 6, 0, 0xA);
            }
            pvars->attack_path = -1;
        }
        break;
    case 19: {
        u8 *hit_moby;
        moby_transform_joint_to_world(moby, 0, scratch_mtx);
        FastVecSub(&scratch_mtx[4], pvars->aim.position, scratch_mtx);
        vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], 0.6666667f);
        if (CollLine(scratch_mtx, pvars->aim.position, 0, moby, 0) == 0) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 1);
            }
            moby_set_state(moby, 0x16, -1);
            if (pvars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, 0x14, 2);
            }
        } else {
            hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
            if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                             || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                             || *(s16 *)(hit_moby + 0xAA) == MOBY_CLASS_CRATE || *(s16 *)(hit_moby + 0xAA) == 0x10CE
                             || *(s16 *)(hit_moby + 0xAA) == 0x200 || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, math_random_int_below(0xF));
                }
                moby_set_state(moby, 0x16, -1);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq == 0xE) {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0x16) {
                        anim_start_blended(moby, 0x16, 0, 0xA);
                    }
                }
                if (math_random_int_below(3) == 1) {
                    if (moby->next_seq != 4) {
                        anim_start_blended(moby, 4, 0, 0xA);
                    }
                }
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, 0x14);
                }
            }
        }
        break;
    }
    case 20:
        moby_start_effect_from_entry(moby, fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                             pvars->aim.moby->position[1] - moby->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (math_is_value_within_step(moby, 1.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], pvars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], 0.6666667f);
            SpawnEA7Moby(moby, &scratch_mtx[4], scratch_mtx, 0, pvars->info.damage);
            (pvars->shots_fired)++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->shots_to_fire == pvars->shots_fired) {
                s32 r;
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                r = math_random_int_below(4);
                pvars->shots_fired = 0;
                pvars->shots_to_fire = pvars->min_shots + r;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, math_random_int_below(5) + 0xA);
                }
                moby_set_state(moby, 0x13, -1);
            }
        }
        break;
    case 21: {
        u8 *hit_moby;
        if (moby->state_time >= 0x79) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], pvars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], 0.6666667f);
            if (CollLine(scratch_mtx, pvars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 1);
                }
                moby_set_state(moby, 0x16, -1);
                if (pvars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, 0x14, 2);
                }
            } else {
                hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                 || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                 || *(s16 *)(hit_moby + 0xAA) == MOBY_CLASS_CRATE || *(s16 *)(hit_moby + 0xAA) == 0x10CE
                                 || *(s16 *)(hit_moby + 0xAA) == 0x200 || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, math_random_int_below(0xF));
                    }
                    moby_set_state(moby, 0x16, -1);
                    if (pvars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
                        }
                        moby_set_state(moby, 0x14, 2);
                    }
                }
            }
        }
        break;
    }
    case 22:
        moby_start_effect_from_entry(moby, fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                             pvars->aim.moby->position[1] - moby->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (math_is_value_within_step(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], pvars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], 0.6666667f);
            SpawnEA7Moby(moby, &scratch_mtx[4], scratch_mtx, 0, pvars->info.damage);
            (pvars->shots_fired)++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->shots_to_fire == pvars->shots_fired) {
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == 1) {
                    pvars->shots_to_fire = pvars->min_shots + math_random_int_below(4);
                }
                pvars->shots_fired = 0;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, math_random_int_below(5) + 0xA);
                }
                moby_set_state(moby, 0x15, -1);
            }
        }
        break;
    case 25:
        moby_start_effect_from_entry(moby, fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                             pvars->aim.moby->position[1] - moby->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (math_is_value_within_step(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], pvars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], 0.6666667f);
            SpawnEA7Moby(moby, &scratch_mtx[4], scratch_mtx, 0, pvars->info.damage);
            (pvars->shots_fired)++;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && pvars->shots_to_fire == pvars->shots_fired) {
            moby_set_state(moby, 0x18, -1);
            if (moby->next_seq != 6) {
                anim_start_blended(moby, 6, 0, 0x14);
            }
            if (math_random_int_below(2) == 1) {
                pvars->shots_to_fire = pvars->min_shots + math_random_int_below(4);
            }
            pvars->shots_fired = 0;
        }
        break;
    case 23:
        *(TI128 *)scratch_mtx = ((L13Cam *)g_moby_slot_table)[pvars->warn_point].v;
        moby_l01_turn_toward_target(moby, scratch_mtx);
        if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            pvars->has_noticed = 1;
            moby_set_state(moby, 0x14, 2);
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xF);
            }
        }
        break;
    case 24:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0xE) {
                anim_start_blended(moby, 0xE, 0, 0xA);
            }
            moby_set_state(moby, 0x15, 2);
            if (pvars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, 0xA);
                }
                moby_set_state(moby, 0x13, 2);
            }
            if (pvars->on_vehicle != 0 && g_hero.motion.pos[2] - moby->position[2] > 6.0f) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
            }
            if (pvars->returns != 0 && vec_distance_xy(moby->position, pvars->start_position) > 4.0f) {
                moby_set_state(moby, 0x1D, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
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
