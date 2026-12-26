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
extern void SetDeathBits(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int CollLine(void *, void *, int, void *, int);
extern int math_is_value_within_step(void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_follow_nodes(void *, void *);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int moby_l01_turn_toward_target(void *, void *);
extern int moby_start_effect_from_entry(void *, float);
extern void part_queue_moby_for_glow(void *, int, void *);
extern int moby_fuse_linked_objects(void *, void *, void *, void *, int);
extern int rps_judge_round(void *);
extern int guard_alt_init_check(void *);
extern void guard_alt_update_hit_timer(void *);
extern u8 *blast_projectile_spawn(void *, void *, void *, int, float);
extern int moby_step_at_own_position(void *);
extern int flag_set_second_pending(void *);
extern void DeleteMoby(void *);
extern int creature_move_along_ground(char *, char *);
extern int AdvancePathWaypoint(void *, void *);
extern void moby_turn_toward_hero(void *);

/* The per-frame update of the second level-13 guard kind, built like func_L13_00406F18:
   the action states (+0x95), the animation states (+0x20), then the shared timer update. */
/* Updates the guard moby of class 3748 (see the comment above). */
void guard_alt_update(Moby *guard)
{
    float scratch_mtx[4] __attribute__((aligned(16)));
    float shot_dir[4] __attribute__((aligned(16)));
    GuardAltVars *pvars;

    pvars = guard->pvars;
    if (guard_alt_init_check(guard) != 0) {
        part_queue_moby_for_glow(guard, 0, 0);
    }
    switch (guard->behavior) {
    case 0: {
        s32 r;
        r = pvars->target_near;
        if (r == 1 && fast_dec_word_timer((u8 *)pvars + 0x248) != 0) {
            if (pvars->on_vehicle == 0 || g_hero.magnet_mode == r) {
                pvars->has_noticed = r;
                moby_set_state(guard, 0x17, 2);
                if (guard->next_seq != 6) {
                    anim_start_blended(guard, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == r) {
                    if (guard->next_seq != 7) {
                        anim_start_blended(guard, 7, 0, 0xA);
                    }
                }
                if (pvars->attack_point != -1) {
                    moby_set_state(guard, 0x12, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->attack_path != -1) {
                    moby_set_state(guard, 0xF, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    Moby *other_moby = g_object_table_base + (pvars->vehicle_moby << 8);
                    other_moby->state = 3;
                    *(u8 **)(((u8 *)other_moby->pvars) + 0xC) = guard;
                }
            }
        } else if (*(s64 *)&pvars->target_in_patrol_area == 1 && fast_dec_word_timer((u8 *)pvars + 0x248) != 0) {
            if (pvars->patrol_path != -1) {
                moby_set_state(guard, 0xE, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xA);
                }
                pvars->patrols = 1;
            }
        } else if (pvars->alarmed != 0) {
            if (pvars->target_near == 1 || pvars->target_far == 1) {
                pvars->has_noticed = 1;
                if (guard->next_seq != 0xF) {
                    anim_start_blended(guard, 0xF, 0, 0x19);
                }
                moby_set_state(guard, 0x13, 2);
                if (pvars->attack_point != -1) {
                    moby_set_state(guard, 0x12, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->attack_path != -1) {
                    moby_set_state(guard, 0xF, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    Moby *other_moby = g_object_table_base + (pvars->vehicle_moby << 8);
                    other_moby->state = 3;
                    *(u8 **)(((u8 *)other_moby->pvars) + 0xC) = guard;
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
        Moby *other_moby;
        if (pvars->is_hidden != 0 && (i = pvars->hiding_moby) != -1) {
            other_moby = g_object_table_base + (i << 8);
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
                guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                guard->collision = guard->pclass->collision;
                pvars->weapon->flags &= 0xFFBE;
                pvars->weapon->flags |= 0x1000;
                pvars->weapon->collision = pvars->weapon->pclass->collision;
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                pvars->is_hidden = 0;
                if (pvars->leave_path != -1) {
                    moby_set_state(guard, 0x1B, 7);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                } else {
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (pvars->shoots_kneeling == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, 0x15, 2);
                }
            }
        } else {
            r = pvars->target_near;
            if (r == 1 && fast_dec_word_timer((u8 *)pvars + 0x248) != 0) {
                pvars->has_noticed = r;
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == r) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(guard, 0x15, 2);
                guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                guard->collision = guard->pclass->collision;
                pvars->weapon->flags &= 0xFFBE;
                pvars->weapon->flags |= 0x1000;
                pvars->weapon->collision = pvars->weapon->pclass->collision;
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
            } else {
                r = guard->unk_BC;
                if (r == 1) {
                    pvars->has_noticed = r;
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (pvars->shoots_kneeling == r) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, 0x15, 2);
                    guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    guard->collision = guard->pclass->collision;
                    pvars->weapon->flags &= 0xFFBE;
                    pvars->weapon->flags |= 0x1000;
                    pvars->weapon->collision = pvars->weapon->pclass->collision;
                    moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                }
            }
        }
        break;
    }
    case 6: {
        Moby *other_moby;
        other_moby = g_object_table_base + (pvars->hiding_moby << 8);
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED || pvars->target_in_leave_area == 1) {
            pvars->is_hidden = 0;
            if (pvars->leave_path != -1) {
                moby_set_state(guard, 0x1B, 7);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            } else {
                moby_set_state(guard, 0x15, 2);
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
            }
        }
        break;
    }
    case 4:
        moby_step_at_own_position(guard);
        if (pvars->target_near == 1) {
            moby_set_state(guard, 0x13, 5);
            if (guard->next_seq != 0xF) {
                anim_start_blended(guard, 0xF, 0, 0x28);
            }
        }
        break;
    case 5:
        moby_step_at_own_position(guard);
        if (pvars->target_near != 1 && pvars->target_far != 1 && guard->state != 0x12) {
            moby_set_state(guard, 1, 4);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x1E);
            }
        }
        break;
    case 1:
        if (pvars->target_near == 1 || pvars->target_far == 1) {
            pvars->has_noticed = 1;
            if (guard->next_seq != 0xF) {
                anim_start_blended(guard, 0xF, 0, 0x19);
            }
            moby_set_state(guard, 0x13, 2);
            if (pvars->attack_point != -1) {
                moby_set_state(guard, 0x12, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
            if (pvars->attack_path != -1) {
                moby_set_state(guard, 0xF, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
            if (pvars->on_vehicle != 0) {
                Moby *other_moby = g_object_table_base + (pvars->vehicle_moby << 8);
                other_moby->state = 3;
                *(u8 **)(((u8 *)other_moby->pvars) + 0xC) = guard;
            }
        } else if (pvars->alert_timer == 0) {
            moby_set_state(guard, 1, 0);
        }
        break;
    case 2: {
        s32 r;
        if (flag_set_second_pending(guard) != 0) {
            moby_set_controller_speed_limits(guard, 0.0033333334f, 0.10000001f, 0.006981318f, 0.8377582f);
        }
        if (pvars->target_near != 1 && pvars->target_far != 1 && guard->state != 0x12) {
            moby_set_state(guard, 0xD, 1);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x1E);
            }
            pvars->alert_timer = math_random_int_range(0x244, 0x258);
            r = math_random_int_below(4);
            pvars->shots_fired = 0;
            pvars->shots_to_fire = pvars->min_shots + r;
        }
        break;
    }
    case 3: {
        s32 r;
        r = moby_dispatch_action_by_kind(guard, &pvars->reaction);
        if (r & 1) {
            u8 *attached_moby = pvars->weapon;
            if (attached_moby != 0 && *(s16 *)(attached_moby + 0xAA) == 0xEA9) {
                DeleteMoby(attached_moby);
            }
            SetDeathBits(guard, 0, 3);
            part_queue_moby_for_glow(guard, 0, 0);
            return;
        }
        if (r & 2) {
            if (pvars->target_near == 1 || pvars->target_far == 1) {
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(guard, 0x15, 2);
            } else {
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended(guard, 1, 0, 0x14);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended(guard, 0, 0, 0x14);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (guard->next_seq != 0xE) {
                        anim_start_blended(guard, 0xE, 0, 0x1E);
                    }
                }
                moby_set_state(guard, 0xD, 1);
                pvars->alert_timer = math_random_int_range(0x244, 0x258);
            }
            if (pvars->patrol_path != -1 && pvars->has_noticed == 0) {
                moby_set_state(guard, 0x10, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xA);
                }
            }
            if (pvars->attack_path != -1) {
                moby_set_state(guard, 0xF, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
        }
        break;
    }
    }

    switch (guard->state) {
    case 9:
        if (guard->state_time >= 0x38) {
            moby_set_state(guard, 0xA, -1);
            if (guard->next_seq != math_random_int_below(3) + 0x13) {
                anim_start_blended(guard, math_random_int_below(3) + 0x13, 0, 3);
            }
            if (guard->next_seq == 0x13) {
                pvars->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (guard->next_seq == 0x15) {
                pvars->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                pvars->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 12:
        if (guard->state_time >= 0x47) {
            moby_set_state(guard, 0xA, -1);
            if (guard->next_seq != math_random_int_below(3) + 0x13) {
                anim_start_blended(guard, math_random_int_below(3) + 0x13, 0, 3);
            }
            if (guard->next_seq == 0x13) {
                pvars->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (guard->next_seq == 0x15) {
                pvars->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                pvars->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 10: {
        s32 r;
        if (guard->state_time >= 0x3D) {
            r = rps_judge_round(guard);
            if (r == 2) {
                moby_set_state(guard, 9, -1);
                if (guard->next_seq != 0x12) {
                    anim_start_blended(guard, 0x12, 0, 3);
                }
            } else if (r == 0) {
                moby_set_state(guard, 0xB, -1);
                if (guard->next_seq != 7) {
                    anim_start_blended(guard, 7, 0, 0xA);
                }
            } else {
                moby_set_state(guard, 0xB, -1);
                if (guard->next_seq != 0x16) {
                    anim_start_blended(guard, 0x16, 0, 0xA);
                }
            }
        }
        break;
    }
    case 11:
        if (guard->state_time >= 0x49) {
            moby_set_state(guard, 0xC, -1);
            if (guard->next_seq != 0x12) {
                anim_start_blended(guard, 0x12, 0, 0x12);
            }
        }
        break;
    case 7:
        if (pvars->on_curved_ground != 0) {
            if (AdvancePathWaypoint(guard, g_guard_path_table[pvars->walk_path]) != 0) {
                moby_set_state(guard, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended(guard, 1, 0, 0x14);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended(guard, 0, 0, 0x14);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (guard->next_seq != 0xE) {
                        anim_start_blended(guard, 0xE, 0, 0x1E);
                    }
                }
            }
        } else {
            if (path_follow_nodes(guard, g_guard_path_table[pvars->walk_path]) != 0) {
                moby_set_state(guard, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended(guard, 1, 0, 0x14);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended(guard, 0, 0, 0x14);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (guard->next_seq != 0xE) {
                        anim_start_blended(guard, 0xE, 0, 0x1E);
                    }
                }
            }
        }
        break;
    case 8: {
        s32 *path;
        float start_distance;
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            path = g_guard_path_table[pvars->walk_path];
            start_distance = vec_distance_xy(guard->position, path + 4);
            if (vec_distance_xy(guard->position, path + *path * 4) < start_distance) {
                path_set_follower_nodes(guard, g_guard_path_table[pvars->walk_path], 0, *path - 1);
            } else {
                path_set_follower_nodes(guard, g_guard_path_table[pvars->walk_path], *path - 1, 0);
            }
            moby_set_state(guard, 7, -1);
            if (guard->next_seq != 2) {
                anim_start_blended(guard, 2, 0, 0x14);
            }
        }
        break;
    }
    case 5:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(guard, 6, 0);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x28);
            }
        }
        break;
    case 4:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(guard, 1, 0);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x14);
            }
        }
        break;
    case 6: {
        Moby *other_moby = g_object_table_base + (pvars->linked_moby << 8);
        moby_start_effect_from_entry(guard, fast_arc_tan(other_moby->position[0] - guard->position[0],
                                             other_moby->position[1] - guard->position[1]));
        break;
    }
    case 13:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0xA);
            }
            moby_set_state(guard, 1, -1);
        }
        break;
    case 27: {
        s32 r;
        if (pvars->on_curved_ground != 0) {
            r = AdvancePathWaypoint(guard, g_guard_path_table[pvars->leave_path]);
        } else {
            r = path_follow_nodes(guard, g_guard_path_table[pvars->leave_path]);
        }
        if (r != 0 || vec_distance_xy(guard->position, pvars->aim.moby->position) < 8.0f) {
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            moby_set_state(guard, 0x15, -1);
        }
        break;
    }
    case 14:
        moby_set_state(guard, 0x10, -1);
        if (guard->next_seq != 3) {
            anim_start_blended(guard, 3, 0, 0xA);
        }
        break;
    case 16:
        if (path_follow_nodes(guard, g_guard_path_table[pvars->patrol_path]) != 0) {
            pvars->has_noticed = 1;
            moby_set_state(guard, 0x11, -1);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0xA);
            }
        }
        break;
    case 17:
        STUB_printf(g_str_guard_alt_msg_d);
        moby_set_state(guard, 1, -1);
        break;
    case 18: {
        s32 i;
        s32 j;
        if (flag_set_first_pending(guard) != 0 && pvars->on_vehicle != 0) {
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
            creature_move_along_ground(guard, scratch_mtx);
        } else {
            moby_l01_turn_toward_target(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xF);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            if (pvars->on_vehicle != 0) {
                moby_set_state(guard, 0x18, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended(guard, 0x10, 0, 0x14);
                }
            }
        }
        break;
    }
    case 29:
        *(TI128 *)scratch_mtx = *(TI128 *)pvars->start_position;
        if (pvars->on_curved_ground != 0) {
            creature_move_along_ground(guard, scratch_mtx);
        } else {
            moby_l01_turn_toward_target(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xF);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            if (pvars->on_vehicle != 0) {
                moby_set_state(guard, 0x18, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended(guard, 0x10, 0, 0x14);
                }
            }
        }
        break;
    case 15:
        if (pvars->on_curved_ground != 0) {
            if (AdvancePathWaypoint(guard, g_guard_path_table[pvars->attack_path]) != 0) {
                moby_set_state(guard, 0x15, -1);
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                pvars->attack_path = -1;
            }
        } else if (path_follow_nodes(guard, g_guard_path_table[pvars->attack_path]) != 0
                   || vec_distance_xy(guard->position, pvars->aim.moby->position) < 8.0f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            pvars->attack_path = -1;
        }
        break;
    case 19:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            moby_set_state(guard, 0x15, -1);
        }
        break;
    case 25: {
        u8 *hit_moby;
        if (FastDiffRots(guard->rot[2],
                          fast_arc_tan(pvars->aim.position[0] - guard->position[0],
                                        pvars->aim.position[1] - guard->position[1])) < 0.78539824f) {
            moby_transform_joint_to_world(guard, 2, scratch_mtx);
            FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, 0.5f);
            if (CollLine(scratch_mtx, pvars->aim.position, 0, guard, 0) == 0) {
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(guard, 0x15, -1);
            } else {
                hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                 || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1F4 || *(s16 *)(hit_moby + 0xAA) == 0x200
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (pvars->shoots_kneeling == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, 0x15, -1);
                }
            }
        }
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->seq == 4) {
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended(guard, 1, 0, 0x14);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended(guard, 0, 0, 0x14);
                    }
                }
            } else {
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 0x14);
                }
            }
        }
        break;
    }
    case 21: {
        u8 *hit_moby;
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(guard);
        }
        if (math_is_value_within_step(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(pvars->aim.position[0] - guard->position[0],
                                            pvars->aim.position[1] - guard->position[1])) < 0.78539824f) {
                moby_transform_joint_to_world(pvars->weapon, 0, scratch_mtx);
                FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.5f);
                if (CollLine(scratch_mtx, pvars->aim.position, 0, guard, 0) == 0) {
                    blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                    (pvars->shots_fired)++;
                } else {
                    hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                    if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                     || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                     || *(s16 *)(hit_moby + 0xAA) == 0x1F4 || *(s16 *)(hit_moby + 0xAA) == 0x200
                                     || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                        blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                        (pvars->shots_fired)++;
                    }
                }
            }
        }
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->shots_fired <= 0) {
                moby_set_state(guard, 0x19, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 0xA);
                }
            } else {
                s32 r;
                moby_set_state(guard, 0x17, -1);
                if (guard->next_seq != 6) {
                    anim_start_blended(guard, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 7) {
                        anim_start_blended(guard, 7, 0, 0xA);
                    }
                }
                r = math_random_int_below(4);
                pvars->shots_fired = 0;
                pvars->shots_to_fire = pvars->min_shots + r;
            }
        }
        break;
    }
    case 24:
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(guard);
        }
        if (math_is_value_within_step(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(pvars->aim.position[0] - guard->position[0],
                                            pvars->aim.position[1] - guard->position[1])) < 0.78539824f) {
                (pvars->shots_fired)++;
                moby_transform_joint_to_world(pvars->weapon, 0, scratch_mtx);
                FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.5f);
                blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
            }
        }
        if ((guard->anim_flags & MOBY_ANIM_ENDED) && pvars->shots_fired > 0) {
            s32 r;
            moby_set_state(guard, 0x17, -1);
            if (guard->next_seq != 6) {
                anim_start_blended(guard, 6, 0, 0xA);
            }
            if (math_random_int_below(2) == 1) {
                if (guard->next_seq != 7) {
                    anim_start_blended(guard, 7, 0, 0xA);
                }
            }
            r = math_random_int_below(4);
            pvars->shots_fired = 0;
            pvars->shots_to_fire = pvars->min_shots + r;
        }
        break;
    case 22: {
        u8 *hit_moby;
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(guard);
        }
        if (math_is_value_within_step(guard, 1.0f) != 0) {
            moby_transform_joint_to_world(pvars->weapon, 0, scratch_mtx);
            FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, 0.4166667f);
            if (CollLine(scratch_mtx, pvars->aim.position, 0, guard, 0) == 0) {
                blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                (pvars->shots_fired)++;
            } else {
                hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                 || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1F4 || *(s16 *)(hit_moby + 0xAA) == 0x200
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                    blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                    (pvars->shots_fired)++;
                }
            }
        }
        break;
    }
    case 23:
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (g_current_map_index[0] != 0x10) {
            if (guard->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(guard, 0x19, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 0xA);
                }
                if (pvars->on_vehicle != 0) {
                    moby_set_state(guard, 0x18, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended(guard, 0x10, 0, 0x14);
                    }
                }
                if (pvars->returns != 0 && vec_distance_xy(guard->position, pvars->start_position) > 4.0f) {
                    moby_set_state(guard, 0x1D, -1);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xA);
                    }
                }
            }
        } else {
            if (guard->state_time >= 0xB5) {
                moby_set_state(guard, 0x15, -1);
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    moby_set_state(guard, 0x18, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended(guard, 0x10, 0, 0x14);
                    }
                }
            }
            if (guard->anim_flags & MOBY_ANIM_ENDED) {
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 5);
                }
            }
        }
        break;
    case 1:
    default:
        break;
    }
    guard_alt_update_hit_timer(guard);
}
