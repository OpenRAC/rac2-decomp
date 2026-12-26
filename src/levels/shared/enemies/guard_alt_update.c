#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; TI128 q[0x260]; } Hero;

/* A 0x80-byte record of the level table at D_L13_001B2A0C; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; TI128 v; u8 pad40[0x40]; } L13Cam;

extern char g_hero_state[];
extern float g_hero_position[];
extern u8 *g_hero_moby;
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
    u8 *pvars;

    pvars = guard->pvars;
    if (guard_alt_init_check(guard) != 0) {
        part_queue_moby_for_glow(guard, 0, 0);
    }
    switch (guard->behavior) {
    case 0: {
        s32 r;
        r = *(s32 *)(pvars + 0x250);
        if (r == 1 && fast_dec_word_timer(pvars + 0x248) != 0) {
            if (*(s32 *)(pvars + 0x2A8) == 0 || ((Hero *)g_hero_state)->h[0x348 / 2] == r) {
                *(s32 *)(pvars + 0x288) = r;
                moby_set_state(guard, 0x17, 2);
                if (guard->next_seq != 6) {
                    anim_start_blended(guard, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == r) {
                    if (guard->next_seq != 7) {
                        anim_start_blended(guard, 7, 0, 0xA);
                    }
                }
                if (*(s32 *)(pvars + 0x268) != -1) {
                    moby_set_state(guard, 0x12, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (*(s32 *)(pvars + 0x294) != -1) {
                    moby_set_state(guard, 0xF, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (*(s32 *)(pvars + 0x2A8) != 0) {
                    u8 *other_moby = g_object_table_base + (*(s32 *)(pvars + 0x2AC) << 8);
                    other_moby[0x20] = 3;
                    *(u8 **)(*(u8 **)(other_moby + 0x68) + 0xC) = guard;
                }
            }
        } else if (*(s64 *)(pvars + 0x280) == 1 && fast_dec_word_timer(pvars + 0x248) != 0) {
            if (*(s32 *)(pvars + 0x278) != -1) {
                moby_set_state(guard, 0xE, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xA);
                }
                *(s32 *)(pvars + 0x284) = 1;
            }
        } else if (*(s32 *)(pvars + 0x24C) != 0) {
            if (*(s32 *)(pvars + 0x250) == 1 || *(s32 *)(pvars + 0x254) == 1) {
                *(s32 *)(pvars + 0x288) = 1;
                if (guard->next_seq != 0xF) {
                    anim_start_blended(guard, 0xF, 0, 0x19);
                }
                moby_set_state(guard, 0x13, 2);
                if (*(s32 *)(pvars + 0x268) != -1) {
                    moby_set_state(guard, 0x12, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (*(s32 *)(pvars + 0x294) != -1) {
                    moby_set_state(guard, 0xF, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (*(s32 *)(pvars + 0x2A8) != 0) {
                    u8 *other_moby = g_object_table_base + (*(s32 *)(pvars + 0x2AC) << 8);
                    other_moby[0x20] = 3;
                    *(u8 **)(*(u8 **)(other_moby + 0x68) + 0xC) = guard;
                }
            }
            *(s32 *)(pvars + 0x24C) = 0;
            if (*(s32 *)(pvars + 0x240) < 0x12C) {
                *(s32 *)(pvars + 0x240) = math_random_int_range(0x1E0, 0x258);
            }
        }
        break;
    }
    case 8: {
        s32 r;
        s32 i;
        u8 *other_moby;
        if (*(s32 *)(pvars + 0x298) != 0 && (i = *(s32 *)(pvars + 0x29C)) != -1) {
            other_moby = g_object_table_base + (i << 8);
            if (other_moby == 0 || other_moby[0x20] == 0xFE || other_moby[0x20] == 0xFD) {
                guard->flags = (guard->flags & 0xFFBE) | 0x1000;
                guard->collision = *(s32 *)(guard->pclass + 0x10);
                *(u16 *)(*(u8 **)(pvars + 0x25C) + 0x34) &= 0xFFBE;
                *(u16 *)(*(u8 **)(pvars + 0x25C) + 0x34) |= 0x1000;
                *(s32 *)(*(u8 **)(pvars + 0x25C) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x25C) + 0x24) + 0x10);
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                *(s32 *)(pvars + 0x298) = 0;
                if (*(s32 *)(pvars + 0x2A0) != -1) {
                    moby_set_state(guard, 0x1B, 7);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                } else {
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (*(s32 *)(pvars + 0x290) == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, 0x15, 2);
                }
            }
        } else {
            r = *(s32 *)(pvars + 0x250);
            if (r == 1 && fast_dec_word_timer(pvars + 0x248) != 0) {
                *(s32 *)(pvars + 0x288) = r;
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (*(s32 *)(pvars + 0x290) == r) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(guard, 0x15, 2);
                guard->flags = (guard->flags & 0xFFBE) | 0x1000;
                guard->collision = *(s32 *)(guard->pclass + 0x10);
                *(u16 *)(*(u8 **)(pvars + 0x25C) + 0x34) &= 0xFFBE;
                *(u16 *)(*(u8 **)(pvars + 0x25C) + 0x34) |= 0x1000;
                *(s32 *)(*(u8 **)(pvars + 0x25C) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x25C) + 0x24) + 0x10);
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
            } else {
                r = guard->unk_BC;
                if (r == 1) {
                    *(s32 *)(pvars + 0x288) = r;
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (*(s32 *)(pvars + 0x290) == r) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, 0x15, 2);
                    guard->flags = (guard->flags & 0xFFBE) | 0x1000;
                    guard->collision = *(s32 *)(guard->pclass + 0x10);
                    *(u16 *)(*(u8 **)(pvars + 0x25C) + 0x34) &= 0xFFBE;
                    *(u16 *)(*(u8 **)(pvars + 0x25C) + 0x34) |= 0x1000;
                    *(s32 *)(*(u8 **)(pvars + 0x25C) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x25C) + 0x24) + 0x10);
                    moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                }
            }
        }
        break;
    }
    case 6: {
        u8 *other_moby;
        other_moby = g_object_table_base + (*(s32 *)(pvars + 0x29C) << 8);
        if (other_moby == 0 || other_moby[0x20] == 0xFE || other_moby[0x20] == 0xFD || *(s32 *)(pvars + 0x2B8) == 1) {
            *(s32 *)(pvars + 0x298) = 0;
            if (*(s32 *)(pvars + 0x2A0) != -1) {
                moby_set_state(guard, 0x1B, 7);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            } else {
                moby_set_state(guard, 0x15, 2);
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (*(s32 *)(pvars + 0x290) == 1) {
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
        if (*(s32 *)(pvars + 0x250) == 1) {
            moby_set_state(guard, 0x13, 5);
            if (guard->next_seq != 0xF) {
                anim_start_blended(guard, 0xF, 0, 0x28);
            }
        }
        break;
    case 5:
        moby_step_at_own_position(guard);
        if (*(s32 *)(pvars + 0x250) != 1 && *(s32 *)(pvars + 0x254) != 1 && guard->state != 0x12) {
            moby_set_state(guard, 1, 4);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x1E);
            }
        }
        break;
    case 1:
        if (*(s32 *)(pvars + 0x250) == 1 || *(s32 *)(pvars + 0x254) == 1) {
            *(s32 *)(pvars + 0x288) = 1;
            if (guard->next_seq != 0xF) {
                anim_start_blended(guard, 0xF, 0, 0x19);
            }
            moby_set_state(guard, 0x13, 2);
            if (*(s32 *)(pvars + 0x268) != -1) {
                moby_set_state(guard, 0x12, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
            if (*(s32 *)(pvars + 0x294) != -1) {
                moby_set_state(guard, 0xF, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
            if (*(s32 *)(pvars + 0x2A8) != 0) {
                u8 *other_moby = g_object_table_base + (*(s32 *)(pvars + 0x2AC) << 8);
                other_moby[0x20] = 3;
                *(u8 **)(*(u8 **)(other_moby + 0x68) + 0xC) = guard;
            }
        } else if (*(s32 *)(pvars + 0x240) == 0) {
            moby_set_state(guard, 1, 0);
        }
        break;
    case 2: {
        s32 r;
        if (flag_set_second_pending(guard) != 0) {
            moby_set_controller_speed_limits(guard, 0.0033333334f, 0.10000001f, 0.006981318f, 0.8377582f);
        }
        if (*(s32 *)(pvars + 0x250) != 1 && *(s32 *)(pvars + 0x254) != 1 && guard->state != 0x12) {
            moby_set_state(guard, 0xD, 1);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x1E);
            }
            *(s32 *)(pvars + 0x240) = math_random_int_range(0x244, 0x258);
            r = math_random_int_below(4);
            *(s32 *)(pvars + 0x26C) = 0;
            *(s32 *)(pvars + 0x274) = *(s32 *)(pvars + 0x270) + r;
        }
        break;
    }
    case 3: {
        s32 r;
        r = moby_dispatch_action_by_kind(guard, pvars + 0x140);
        if (r & 1) {
            u8 *attached_moby = *(u8 **)(pvars + 0x25C);
            if (attached_moby != 0 && *(s16 *)(attached_moby + 0xAA) == 0xEA9) {
                DeleteMoby(attached_moby);
            }
            SetDeathBits(guard, 0, 3);
            part_queue_moby_for_glow(guard, 0, 0);
            return;
        }
        if (r & 2) {
            if (*(s32 *)(pvars + 0x250) == 1 || *(s32 *)(pvars + 0x254) == 1) {
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (*(s32 *)(pvars + 0x290) == 1) {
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
                *(s32 *)(pvars + 0x240) = math_random_int_range(0x244, 0x258);
            }
            if (*(s32 *)(pvars + 0x278) != -1 && *(s32 *)(pvars + 0x288) == 0) {
                moby_set_state(guard, 0x10, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xA);
                }
            }
            if (*(s32 *)(pvars + 0x294) != -1) {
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
                *(s32 *)(pvars + 0x2C4) = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (guard->next_seq == 0x15) {
                *(s32 *)(pvars + 0x2C4) = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                *(s32 *)(pvars + 0x2C4) = 2;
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
                *(s32 *)(pvars + 0x2C4) = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (guard->next_seq == 0x15) {
                *(s32 *)(pvars + 0x2C4) = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                *(s32 *)(pvars + 0x2C4) = 2;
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
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            if (AdvancePathWaypoint(guard, g_guard_path_table[*(s32 *)(pvars + 0x2B0)]) != 0) {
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
            if (path_follow_nodes(guard, g_guard_path_table[*(s32 *)(pvars + 0x2B0)]) != 0) {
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
        if (guard->anim_flags & 2) {
            path = g_guard_path_table[*(s32 *)(pvars + 0x2B0)];
            start_distance = vec_distance_xy(guard->position, path + 4);
            if (vec_distance_xy(guard->position, path + *path * 4) < start_distance) {
                path_set_follower_nodes(guard, g_guard_path_table[*(s32 *)(pvars + 0x2B0)], 0, *path - 1);
            } else {
                path_set_follower_nodes(guard, g_guard_path_table[*(s32 *)(pvars + 0x2B0)], *path - 1, 0);
            }
            moby_set_state(guard, 7, -1);
            if (guard->next_seq != 2) {
                anim_start_blended(guard, 2, 0, 0x14);
            }
        }
        break;
    }
    case 5:
        if (guard->anim_flags & 2) {
            moby_set_state(guard, 6, 0);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x28);
            }
        }
        break;
    case 4:
        if (guard->anim_flags & 2) {
            moby_set_state(guard, 1, 0);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x14);
            }
        }
        break;
    case 6: {
        u8 *other_moby = g_object_table_base + (*(s32 *)(pvars + 0x264) << 8);
        moby_start_effect_from_entry(guard, fast_arc_tan(*(float *)(other_moby + 0x10) - guard->position[0],
                                             *(float *)(other_moby + 0x14) - guard->position[1]));
        break;
    }
    case 13:
        if (guard->anim_flags & 2) {
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0xA);
            }
            moby_set_state(guard, 1, -1);
        }
        break;
    case 27: {
        s32 r;
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            r = AdvancePathWaypoint(guard, g_guard_path_table[*(s32 *)(pvars + 0x2A0)]);
        } else {
            r = path_follow_nodes(guard, g_guard_path_table[*(s32 *)(pvars + 0x2A0)]);
        }
        if (r != 0 || vec_distance_xy(guard->position, *(u8 **)(pvars + 0x200) + 0x10) < 8.0f) {
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (*(s32 *)(pvars + 0x290) == 1) {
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
        if (path_follow_nodes(guard, g_guard_path_table[*(s32 *)(pvars + 0x278)]) != 0) {
            *(s32 *)(pvars + 0x288) = 1;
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
        if (flag_set_first_pending(guard) != 0 && *(s32 *)(pvars + 0x2A8) != 0) {
            i = *(s32 *)(pvars + 0x350);
            if (i != -1) {
                j = *(s32 *)(pvars + 0x354);
                if (j != -1) {
                    u8 *moby_table = g_object_table_base;
                    (moby_table + (i << 8))[0x20] = 4;
                    (moby_table + (j << 8))[0x20] = 4;
                    *(s32 *)(pvars + 0x350) = -1;
                    *(s32 *)(pvars + 0x354) = -1;
                }
            }
        }
        *(TI128 *)scratch_mtx = ((L13Cam *)g_moby_slot_table)[*(s32 *)(pvars + 0x268)].v;
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            creature_move_along_ground(guard, scratch_mtx);
        } else {
            moby_l01_turn_toward_target(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xF);
            }
            if (*(s32 *)(pvars + 0x290) == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            if (*(s32 *)(pvars + 0x2A8) != 0) {
                moby_set_state(guard, 0x18, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended(guard, 0x10, 0, 0x14);
                }
            }
        }
        break;
    }
    case 29:
        *(TI128 *)scratch_mtx = *(TI128 *)(pvars + 0x360);
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            creature_move_along_ground(guard, scratch_mtx);
        } else {
            moby_l01_turn_toward_target(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xF);
            }
            if (*(s32 *)(pvars + 0x290) == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            if (*(s32 *)(pvars + 0x2A8) != 0) {
                moby_set_state(guard, 0x18, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended(guard, 0x10, 0, 0x14);
                }
            }
        }
        break;
    case 15:
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            if (AdvancePathWaypoint(guard, g_guard_path_table[*(s32 *)(pvars + 0x294)]) != 0) {
                moby_set_state(guard, 0x15, -1);
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (*(s32 *)(pvars + 0x290) == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                *(s32 *)(pvars + 0x294) = -1;
            }
        } else if (path_follow_nodes(guard, g_guard_path_table[*(s32 *)(pvars + 0x294)]) != 0
                   || vec_distance_xy(guard->position, *(u8 **)(pvars + 0x200) + 0x10) < 8.0f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (*(s32 *)(pvars + 0x290) == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            *(s32 *)(pvars + 0x294) = -1;
        }
        break;
    case 19:
        if (guard->anim_flags & 2) {
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (*(s32 *)(pvars + 0x290) == 1) {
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
                          fast_arc_tan(*(float *)(pvars + 0x1F0) - guard->position[0],
                                        *(float *)(pvars + 0x1F4) - guard->position[1])) < 0.78539824f) {
            moby_transform_joint_to_world(guard, 2, scratch_mtx);
            FastVecSub(shot_dir, pvars + 0x1F0, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, 0.5f);
            if (CollLine(scratch_mtx, pvars + 0x1F0, 0, guard, 0) == 0) {
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (*(s32 *)(pvars + 0x290) == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(guard, 0x15, -1);
            } else {
                hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit_moby != 0 && (hit_moby == g_hero_moby || hit_moby == *(u8 **)(pvars + 0x200)
                                 || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1F4 || *(s16 *)(hit_moby + 0xAA) == 0x200
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (*(s32 *)(pvars + 0x290) == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, 0x15, -1);
                }
            }
        }
        if (guard->anim_flags & 2) {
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
        moby_start_effect_from_entry(guard, fast_arc_tan(*(float *)(*(u8 **)(pvars + 0x200) + 0x10) - guard->position[0],
                                             *(float *)(*(u8 **)(pvars + 0x200) + 0x14) - guard->position[1]));
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            moby_turn_toward_hero(guard);
        }
        if (math_is_value_within_step(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(*(float *)(pvars + 0x1F0) - guard->position[0],
                                            *(float *)(pvars + 0x1F4) - guard->position[1])) < 0.78539824f) {
                moby_transform_joint_to_world(*(u8 **)(pvars + 0x25C), 0, scratch_mtx);
                FastVecSub(shot_dir, pvars + 0x1F0, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.5f);
                if (CollLine(scratch_mtx, pvars + 0x1F0, 0, guard, 0) == 0) {
                    blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars[0x34]);
                    (*(s32 *)(pvars + 0x26C))++;
                } else {
                    hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                    if (hit_moby != 0 && (hit_moby == g_hero_moby || hit_moby == *(u8 **)(pvars + 0x200)
                                     || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                     || *(s16 *)(hit_moby + 0xAA) == 0x1F4 || *(s16 *)(hit_moby + 0xAA) == 0x200
                                     || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                        blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars[0x34]);
                        (*(s32 *)(pvars + 0x26C))++;
                    }
                }
            }
        }
        if (guard->anim_flags & 2) {
            if (*(s32 *)(pvars + 0x26C) <= 0) {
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
                *(s32 *)(pvars + 0x26C) = 0;
                *(s32 *)(pvars + 0x274) = *(s32 *)(pvars + 0x270) + r;
            }
        }
        break;
    }
    case 24:
        moby_start_effect_from_entry(guard, fast_arc_tan(*(float *)(*(u8 **)(pvars + 0x200) + 0x10) - guard->position[0],
                                             *(float *)(*(u8 **)(pvars + 0x200) + 0x14) - guard->position[1]));
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            moby_turn_toward_hero(guard);
        }
        if (math_is_value_within_step(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(*(float *)(pvars + 0x1F0) - guard->position[0],
                                            *(float *)(pvars + 0x1F4) - guard->position[1])) < 0.78539824f) {
                (*(s32 *)(pvars + 0x26C))++;
                moby_transform_joint_to_world(*(u8 **)(pvars + 0x25C), 0, scratch_mtx);
                FastVecSub(shot_dir, pvars + 0x1F0, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.5f);
                blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars[0x34]);
            }
        }
        if ((guard->anim_flags & 2) && *(s32 *)(pvars + 0x26C) > 0) {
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
            *(s32 *)(pvars + 0x26C) = 0;
            *(s32 *)(pvars + 0x274) = *(s32 *)(pvars + 0x270) + r;
        }
        break;
    case 22: {
        u8 *hit_moby;
        moby_start_effect_from_entry(guard, fast_arc_tan(*(float *)(*(u8 **)(pvars + 0x200) + 0x10) - guard->position[0],
                                             *(float *)(*(u8 **)(pvars + 0x200) + 0x14) - guard->position[1]));
        if (*(s32 *)(pvars + 0x2A4) != 0) {
            moby_turn_toward_hero(guard);
        }
        if (math_is_value_within_step(guard, 1.0f) != 0) {
            moby_transform_joint_to_world(*(u8 **)(pvars + 0x25C), 0, scratch_mtx);
            FastVecSub(shot_dir, pvars + 0x1F0, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, 0.4166667f);
            if (CollLine(scratch_mtx, pvars + 0x1F0, 0, guard, 0) == 0) {
                blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars[0x34]);
                (*(s32 *)(pvars + 0x26C))++;
            } else {
                hit_moby = *(u8 **)(g_collision_l13_result + 0x18);
                if (hit_moby != 0 && (hit_moby == g_hero_moby || hit_moby == *(u8 **)(pvars + 0x200)
                                 || *(s16 *)(hit_moby + 0xAA) == 0xC87 || *(s16 *)(hit_moby + 0xAA) == 0xC86
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1F4 || *(s16 *)(hit_moby + 0xAA) == 0x200
                                 || *(s16 *)(hit_moby + 0xAA) == 0x1FF)) {
                    blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars[0x34]);
                    (*(s32 *)(pvars + 0x26C))++;
                }
            }
        }
        break;
    }
    case 23:
        moby_start_effect_from_entry(guard, fast_arc_tan(*(float *)(*(u8 **)(pvars + 0x200) + 0x10) - guard->position[0],
                                             *(float *)(*(u8 **)(pvars + 0x200) + 0x14) - guard->position[1]));
        if (g_current_map_index[0] != 0x10) {
            if (guard->anim_flags & 2) {
                moby_set_state(guard, 0x19, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 0xA);
                }
                if (*(s32 *)(pvars + 0x2A8) != 0) {
                    moby_set_state(guard, 0x18, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended(guard, 0x10, 0, 0x14);
                    }
                }
                if (*(s32 *)(pvars + 0x358) != 0 && vec_distance_xy(guard->position, pvars + 0x360) > 4.0f) {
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
                if (*(s32 *)(pvars + 0x290) == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                if (*(s32 *)(pvars + 0x2A8) != 0) {
                    moby_set_state(guard, 0x18, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended(guard, 0x10, 0, 0x14);
                    }
                }
            }
            if (guard->anim_flags & 2) {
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
