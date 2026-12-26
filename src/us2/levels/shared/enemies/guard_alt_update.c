/* func_US2_L13_0040BC84, the USA v2.00 copy of func_L13_0040A720: the same C, except that
   states 21 and 22 call func_L12_00408050 unconditionally, without the func_002761F8 test
   and its hit-object fallback. */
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
void guard_alt_update_us2(Moby *moby)
{
    float m[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    GuardAltVars *st;

    st = moby->pvars;
    if (guard_alt_init_check(moby) != 0) {
        part_queue_moby_for_glow(moby, 0, 0);
    }
    switch (moby->behavior) {
    case 0: {
        s32 r;
        r = st->target_near;
        if (r == 1 && fast_dec_word_timer((u8 *)st + 0x248) != 0) {
            if (st->on_vehicle == 0 || g_hero.magnet_mode == r) {
                st->has_noticed = r;
                moby_set_state(moby, 0x17, 2);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == r) {
                    if (moby->next_seq != 7) {
                        anim_start_blended(moby, 7, 0, 0xA);
                    }
                }
                if (st->attack_point != -1) {
                    moby_set_state(moby, 0x12, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                }
                if (st->attack_path != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                }
                if (st->on_vehicle != 0) {
                    Moby *e = g_object_table_base + (st->vehicle_moby << 8);
                    e->state = 3;
                    *(u8 **)(((u8 *)e->pvars) + 0xC) = moby;
                }
            }
        } else if (*(s64 *)&st->target_in_patrol_area == 1 && fast_dec_word_timer((u8 *)st + 0x248) != 0) {
            if (st->patrol_path != -1) {
                moby_set_state(moby, 0xE, -1);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xA);
                }
                st->patrols = 1;
            }
        } else if (st->alarmed != 0) {
            if (st->target_near == 1 || st->target_far == 1) {
                st->has_noticed = 1;
                if (moby->next_seq != 0xF) {
                    anim_start_blended(moby, 0xF, 0, 0x19);
                }
                moby_set_state(moby, 0x13, 2);
                if (st->attack_point != -1) {
                    moby_set_state(moby, 0x12, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                }
                if (st->attack_path != -1) {
                    moby_set_state(moby, 0xF, 2);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                }
                if (st->on_vehicle != 0) {
                    Moby *e = g_object_table_base + (st->vehicle_moby << 8);
                    e->state = 3;
                    *(u8 **)(((u8 *)e->pvars) + 0xC) = moby;
                }
            }
            st->alarmed = 0;
            if (st->alert_timer < 0x12C) {
                st->alert_timer = math_random_int_range(0x1E0, 0x258);
            }
        }
        break;
    }
    case 8: {
        s32 r;
        s32 i;
        Moby *e;
        if (st->is_hidden != 0 && (i = st->hiding_moby) != -1) {
            e = g_object_table_base + (i << 8);
            if (e == 0 || e->state == MOBY_FREE || e->state == MOBY_DELETED) {
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                st->weapon->flags &= 0xFFBE;
                st->weapon->flags |= 0x1000;
                st->weapon->collision = st->weapon->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                st->is_hidden = 0;
                if (st->leave_path != -1) {
                    moby_set_state(moby, 0x1B, 7);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                } else {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    if (st->shoots_kneeling == 1) {
                        if (moby->next_seq != 0xC) {
                            anim_start_blended(moby, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(moby, 0x15, 2);
                }
            }
        } else {
            r = st->target_near;
            if (r == 1 && fast_dec_word_timer((u8 *)st + 0x248) != 0) {
                st->has_noticed = r;
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                if (st->shoots_kneeling == r) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended(moby, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(moby, 0x15, 2);
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                st->weapon->flags &= 0xFFBE;
                st->weapon->flags |= 0x1000;
                st->weapon->collision = st->weapon->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            } else {
                r = moby->unk_BC;
                if (r == 1) {
                    st->has_noticed = r;
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    if (st->shoots_kneeling == r) {
                        if (moby->next_seq != 0xC) {
                            anim_start_blended(moby, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(moby, 0x15, 2);
                    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    moby->collision = moby->pclass->collision;
                    st->weapon->flags &= 0xFFBE;
                    st->weapon->flags |= 0x1000;
                    st->weapon->collision = st->weapon->pclass->collision;
                    moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                }
            }
        }
        break;
    }
    case 6: {
        Moby *e;
        e = g_object_table_base + (st->hiding_moby << 8);
        if (e == 0 || e->state == MOBY_FREE || e->state == MOBY_DELETED || st->target_in_leave_area == 1) {
            st->is_hidden = 0;
            if (st->leave_path != -1) {
                moby_set_state(moby, 0x1B, 7);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xF);
                }
            } else {
                moby_set_state(moby, 0x15, 2);
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended(moby, 0xC, 0, 0xA);
                    }
                }
            }
        }
        break;
    }
    case 4:
        moby_step_at_own_position(moby);
        if (st->target_near == 1) {
            moby_set_state(moby, 0x13, 5);
            if (moby->next_seq != 0xF) {
                anim_start_blended(moby, 0xF, 0, 0x28);
            }
        }
        break;
    case 5:
        moby_step_at_own_position(moby);
        if (st->target_near != 1 && st->target_far != 1 && moby->state != 0x12) {
            moby_set_state(moby, 1, 4);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0x1E);
            }
        }
        break;
    case 1:
        if (st->target_near == 1 || st->target_far == 1) {
            st->has_noticed = 1;
            if (moby->next_seq != 0xF) {
                anim_start_blended(moby, 0xF, 0, 0x19);
            }
            moby_set_state(moby, 0x13, 2);
            if (st->attack_point != -1) {
                moby_set_state(moby, 0x12, 2);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xF);
                }
            }
            if (st->attack_path != -1) {
                moby_set_state(moby, 0xF, 2);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xF);
                }
            }
            if (st->on_vehicle != 0) {
                Moby *e = g_object_table_base + (st->vehicle_moby << 8);
                e->state = 3;
                *(u8 **)(((u8 *)e->pvars) + 0xC) = moby;
            }
        } else if (st->alert_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2: {
        s32 r;
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.006981318f, 0.8377582f);
        }
        if (st->target_near != 1 && st->target_far != 1 && moby->state != 0x12) {
            moby_set_state(moby, 0xD, 1);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0x1E);
            }
            st->alert_timer = math_random_int_range(0x244, 0x258);
            r = math_random_int_below(4);
            st->shots_fired = 0;
            st->shots_to_fire = st->min_shots + r;
        }
        break;
    }
    case 3: {
        s32 r;
        r = moby_dispatch_action_by_kind(moby, &st->reaction);
        if (r & 1) {
            u8 *p = st->weapon;
            if (p != 0 && *(s16 *)(p + 0xAA) == 0xEA9) {
                DeleteMoby(p);
            }
            SetDeathBits(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (st->target_near == 1 || st->target_far == 1) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended(moby, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(moby, 0x15, 2);
            } else {
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended(moby, 0, 0, 0x14);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (moby->next_seq != 0xE) {
                        anim_start_blended(moby, 0xE, 0, 0x1E);
                    }
                }
                moby_set_state(moby, 0xD, 1);
                st->alert_timer = math_random_int_range(0x244, 0x258);
            }
            if (st->patrol_path != -1 && st->has_noticed == 0) {
                moby_set_state(moby, 0x10, -1);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xA);
                }
            }
            if (st->attack_path != -1) {
                moby_set_state(moby, 0xF, 2);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xF);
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
                anim_start_blended(moby, math_random_int_below(3) + 0x13, 0, 3);
            }
            if (moby->next_seq == 0x13) {
                st->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (moby->next_seq == 0x15) {
                st->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                st->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 12:
        if (moby->state_time >= 0x47) {
            moby_set_state(moby, 0xA, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x13) {
                anim_start_blended(moby, math_random_int_below(3) + 0x13, 0, 3);
            }
            if (moby->next_seq == 0x13) {
                st->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (moby->next_seq == 0x15) {
                st->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                st->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 10: {
        s32 r;
        if (moby->state_time >= 0x3D) {
            r = rps_judge_round(moby);
            if (r == 2) {
                moby_set_state(moby, 9, -1);
                if (moby->next_seq != 0x12) {
                    anim_start_blended(moby, 0x12, 0, 3);
                }
            } else if (r == 0) {
                moby_set_state(moby, 0xB, -1);
                if (moby->next_seq != 7) {
                    anim_start_blended(moby, 7, 0, 0xA);
                }
            } else {
                moby_set_state(moby, 0xB, -1);
                if (moby->next_seq != 0x16) {
                    anim_start_blended(moby, 0x16, 0, 0xA);
                }
            }
        }
        break;
    }
    case 11:
        if (moby->state_time >= 0x49) {
            moby_set_state(moby, 0xC, -1);
            if (moby->next_seq != 0x12) {
                anim_start_blended(moby, 0x12, 0, 0x12);
            }
        }
        break;
    case 7:
        if (st->on_curved_ground != 0) {
            if (AdvancePathWaypoint(moby, g_guard_path_table[st->walk_path]) != 0) {
                moby_set_state(moby, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended(moby, 0, 0, 0x14);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (moby->next_seq != 0xE) {
                        anim_start_blended(moby, 0xE, 0, 0x1E);
                    }
                }
            }
        } else {
            if (path_follow_nodes(moby, g_guard_path_table[st->walk_path]) != 0) {
                moby_set_state(moby, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 1) {
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended(moby, 0, 0, 0x14);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (moby->next_seq != 0xE) {
                        anim_start_blended(moby, 0xE, 0, 0x1E);
                    }
                }
            }
        }
        break;
    case 8: {
        s32 *path;
        float d;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path = g_guard_path_table[st->walk_path];
            d = vec_distance_xy(moby->position, path + 4);
            if (vec_distance_xy(moby->position, path + *path * 4) < d) {
                path_set_follower_nodes(moby, g_guard_path_table[st->walk_path], 0, *path - 1);
            } else {
                path_set_follower_nodes(moby, g_guard_path_table[st->walk_path], *path - 1, 0);
            }
            moby_set_state(moby, 7, -1);
            if (moby->next_seq != 2) {
                anim_start_blended(moby, 2, 0, 0x14);
            }
        }
        break;
    }
    case 5:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 6, 0);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0x28);
            }
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 1, 0);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0x14);
            }
        }
        break;
    case 6: {
        Moby *e = g_object_table_base + (st->linked_moby << 8);
        moby_start_effect_from_entry(moby, fast_arc_tan(e->position[0] - moby->position[0],
                                             e->position[1] - moby->position[1]));
        break;
    }
    case 13:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0xA);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 27: {
        s32 r;
        if (st->on_curved_ground != 0) {
            r = AdvancePathWaypoint(moby, g_guard_path_table[st->leave_path]);
        } else {
            r = path_follow_nodes(moby, g_guard_path_table[st->leave_path]);
        }
        if (r != 0 || vec_distance_xy(moby->position, st->aim.moby->position) < 8.0f) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended(moby, 0xC, 0, 0xA);
                }
            }
            moby_set_state(moby, 0x15, -1);
        }
        break;
    }
    case 14:
        moby_set_state(moby, 0x10, -1);
        if (moby->next_seq != 3) {
            anim_start_blended(moby, 3, 0, 0xA);
        }
        break;
    case 16:
        if (path_follow_nodes(moby, g_guard_path_table[st->patrol_path]) != 0) {
            st->has_noticed = 1;
            moby_set_state(moby, 0x11, -1);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0xA);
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
        if (flag_set_first_pending(moby) != 0 && st->on_vehicle != 0) {
            i = st->called_mobys[0];
            if (i != -1) {
                j = st->called_mobys[1];
                if (j != -1) {
                    u8 *base = g_object_table_base;
                    (base + (i << 8))[0x20] = 4;
                    (base + (j << 8))[0x20] = 4;
                    st->called_mobys[0] = -1;
                    st->called_mobys[1] = -1;
                }
            }
        }
        *(TI128 *)m = ((L13Cam *)g_moby_slot_table)[st->attack_point].v;
        if (st->on_curved_ground != 0) {
            creature_move_along_ground(moby, m);
        } else {
            moby_l01_turn_toward_target(moby, m);
        }
        if (vec_distance_xy(moby->position, m) < 0.5f) {
            moby_set_state(moby, 0x15, -1);
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xF);
            }
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended(moby, 0xC, 0, 0xA);
                }
            }
            if (st->on_vehicle != 0) {
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 0x10) {
                    anim_start_blended(moby, 0x10, 0, 0x14);
                }
            }
        }
        break;
    }
    case 29:
        *(TI128 *)m = *(TI128 *)st->start_position;
        if (st->on_curved_ground != 0) {
            creature_move_along_ground(moby, m);
        } else {
            moby_l01_turn_toward_target(moby, m);
        }
        if (vec_distance_xy(moby->position, m) < 0.5f) {
            moby_set_state(moby, 0x15, -1);
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xF);
            }
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended(moby, 0xC, 0, 0xA);
                }
            }
            if (st->on_vehicle != 0) {
                moby_set_state(moby, 0x18, -1);
                if (moby->next_seq != 0x10) {
                    anim_start_blended(moby, 0x10, 0, 0x14);
                }
            }
        }
        break;
    case 15:
        if (st->on_curved_ground != 0) {
            if (AdvancePathWaypoint(moby, g_guard_path_table[st->attack_path]) != 0) {
                moby_set_state(moby, 0x15, -1);
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended(moby, 0xC, 0, 0xA);
                    }
                }
                st->attack_path = -1;
            }
        } else if (path_follow_nodes(moby, g_guard_path_table[st->attack_path]) != 0
                   || vec_distance_xy(moby->position, st->aim.moby->position) < 8.0f) {
            moby_set_state(moby, 0x15, -1);
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended(moby, 0xC, 0, 0xA);
                }
            }
            st->attack_path = -1;
        }
        break;
    case 19:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0xC) {
                    anim_start_blended(moby, 0xC, 0, 0xA);
                }
            }
            moby_set_state(moby, 0x15, -1);
        }
        break;
    case 25: {
        u8 *hit;
        if (FastDiffRots(moby->rot[2],
                          fast_arc_tan(st->aim.position[0] - moby->position[0],
                                        st->aim.position[1] - moby->position[1])) < 0.78539824f) {
            moby_transform_joint_to_world(moby, 2, m);
            FastVecSub(v, st->aim.position, m);
            vec_scale_to_length(v, v, 0.5f);
            if (CollLine(m, st->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended(moby, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(moby, 0x15, -1);
            } else {
                hit = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit != 0 && (hit == g_hero.moby || hit == st->aim.moby
                                 || *(s16 *)(hit + 0xAA) == 0xC87 || *(s16 *)(hit + 0xAA) == 0xC86
                                 || *(s16 *)(hit + 0xAA) == 0x1F4 || *(s16 *)(hit + 0xAA) == 0x200
                                 || *(s16 *)(hit + 0xAA) == 0x1FF)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    if (st->shoots_kneeling == 1) {
                        if (moby->next_seq != 0xC) {
                            anim_start_blended(moby, 0xC, 0, 0xA);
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
                        anim_start_blended(moby, 1, 0, 0x14);
                    }
                } else {
                    if (moby->next_seq != 0) {
                        anim_start_blended(moby, 0, 0, 0x14);
                    }
                }
            } else {
                if (moby->next_seq != 4) {
                    anim_start_blended(moby, 4, 0, 0x14);
                }
            }
        }
        break;
    }
    case 21:
        moby_start_effect_from_entry(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (st->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (math_is_value_within_step(moby, 1.0f) != 0) {
            if (FastDiffRots(moby->rot[2],
                              fast_arc_tan(st->aim.position[0] - moby->position[0],
                                            st->aim.position[1] - moby->position[1])) < 0.78539824f) {
                moby_transform_joint_to_world(st->weapon, 0, m);
                FastVecSub(v, st->aim.position, m);
                vec_scale_to_length(v, v, 0.5f);
                blast_projectile_spawn(moby, v, m, 0, st->info.damage);
                (st->shots_fired)++;
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (st->shots_fired <= 0) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 4) {
                    anim_start_blended(moby, 4, 0, 0xA);
                }
            } else {
                s32 r;
                moby_set_state(moby, 0x17, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == 1) {
                    if (moby->next_seq != 7) {
                        anim_start_blended(moby, 7, 0, 0xA);
                    }
                }
                r = math_random_int_below(4);
                st->shots_fired = 0;
                st->shots_to_fire = st->min_shots + r;
            }
        }
        break;
    case 24:
        moby_start_effect_from_entry(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (st->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (math_is_value_within_step(moby, 1.0f) != 0) {
            if (FastDiffRots(moby->rot[2],
                              fast_arc_tan(st->aim.position[0] - moby->position[0],
                                            st->aim.position[1] - moby->position[1])) < 0.78539824f) {
                (st->shots_fired)++;
                moby_transform_joint_to_world(st->weapon, 0, m);
                FastVecSub(v, st->aim.position, m);
                vec_scale_to_length(v, v, 0.5f);
                blast_projectile_spawn(moby, v, m, 0, st->info.damage);
            }
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && st->shots_fired > 0) {
            s32 r;
            moby_set_state(moby, 0x17, -1);
            if (moby->next_seq != 6) {
                anim_start_blended(moby, 6, 0, 0xA);
            }
            if (math_random_int_below(2) == 1) {
                if (moby->next_seq != 7) {
                    anim_start_blended(moby, 7, 0, 0xA);
                }
            }
            r = math_random_int_below(4);
            st->shots_fired = 0;
            st->shots_to_fire = st->min_shots + r;
        }
        break;
    case 22:
        moby_start_effect_from_entry(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (st->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (math_is_value_within_step(moby, 1.0f) != 0) {
            moby_transform_joint_to_world(st->weapon, 0, m);
            FastVecSub(v, st->aim.position, m);
            vec_scale_to_length(v, v, 0.4166667f);
            blast_projectile_spawn(moby, v, m, 0, st->info.damage);
            (st->shots_fired)++;
        }
        break;
    case 23:
        moby_start_effect_from_entry(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (g_current_map_index[0] != 0x10) {
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(moby, 0x19, -1);
                if (moby->next_seq != 4) {
                    anim_start_blended(moby, 4, 0, 0xA);
                }
                if (st->on_vehicle != 0) {
                    moby_set_state(moby, 0x18, -1);
                    if (moby->next_seq != 0x10) {
                        anim_start_blended(moby, 0x10, 0, 0x14);
                    }
                }
                if (st->returns != 0 && vec_distance_xy(moby->position, st->start_position) > 4.0f) {
                    moby_set_state(moby, 0x1D, -1);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xA);
                    }
                }
            }
        } else {
            if (moby->state_time >= 0xB5) {
                moby_set_state(moby, 0x15, -1);
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0xC) {
                        anim_start_blended(moby, 0xC, 0, 0xA);
                    }
                }
                if (st->on_vehicle != 0) {
                    moby_set_state(moby, 0x18, -1);
                    if (moby->next_seq != 0x10) {
                        anim_start_blended(moby, 0x10, 0, 0x14);
                    }
                }
            }
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                if (moby->next_seq != 4) {
                    anim_start_blended(moby, 4, 0, 5);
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
