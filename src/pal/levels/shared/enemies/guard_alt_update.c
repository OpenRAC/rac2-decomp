#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/collision.h"
/* guard_alt_update_pal, the PAL copy of guard_alt_update: the same C, where blend frame counts are
   scaled by 5/6, the +0x240 timer reloads are scaled and its limit 300 becomes 250, moby_set_controller_speed_limits's
   arguments and vec_scale_to_length's factors take PAL's values, and states 21 and 22 call
   blast_projectile_spawn_pal unconditionally, as in USA v2.00. */
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "game/enemies.h"

/* A 0x80-byte record of the level table at g_cuboids_l13; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; VecQuad point; u8 pad40[0x40]; } L13Cam;

extern Moby *g_moby_pool_start_l13 __attribute__((section(".sdata")));
extern Cuboid *g_cuboids_l13 __attribute__((section(".sdata")));
extern CollisionHit g_collision_hit_l13;
extern LevelPath *g_paths_l13[];
extern char g_str_guard_alt_msg_a[];
extern char g_str_guard_alt_msg_b[];
extern char g_str_guard_alt_msg_c[];
extern char g_str_guard_alt_msg_d[];
extern s32 g_current_map_index[] __attribute__((section(".sdata")));

extern void STUB_printf(void *);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int math_is_value_within_step_pal(void *, float);
extern int path_follow_nodes_pal(void *, void *);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern int guard_alt_init_check_pal(void *);
extern u8 *blast_projectile_spawn_pal(void *, void *, void *, int, float);
extern int moby_step_at_own_position_pal(void *);
extern int creature_move_along_ground_pal(char *, char *);
extern int AdvancePathWaypoint_pal(void *, void *);
extern void moby_turn_toward_hero_pal(void *);

/* The per-frame update of the second level-13 guard kind, built like guard_update_l13:
   the action states (+0x95), the animation states (+0x20), then the shared timer update. */
void guard_alt_update_pal(Moby *guard)
{
    float scratch_mtx[4] __attribute__((aligned(16)));
    float shot_dir[4] __attribute__((aligned(16)));
    GuardAltVars *vars;

    vars = guard->pvars;
    if (guard_alt_init_check_pal(guard) != 0) {
        part_queue_moby_for_glow(guard, 0, 0);
    }
    switch (guard->behavior) {
    case 0: {
        s32 r;
        r = vars->target_near;
        if (r == 1 && fast_dec_word_timer(&vars->start_delay) != 0) {
            if (vars->on_vehicle == 0 || g_hero.magnet_mode == r) {
                vars->has_noticed = r;
                moby_set_state(guard, 0x17, 2);
                if (guard->next_seq != 6) {
                    anim_start_blended_pal(guard, 6, 0, 0x8);
                }
                if (math_random_int_below(2) == r) {
                    if (guard->next_seq != 7) {
                        anim_start_blended_pal(guard, 7, 0, 0x8);
                    }
                }
                if (vars->attack_point != -1) {
                    moby_set_state(guard, 0x12, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended_pal(guard, 3, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(guard, 0xF, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended_pal(guard, 3, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[vars->vehicle_moby];
                    other_moby->state = 3;
                    *(u8 **)((other_moby->pvars) + 0xC) = guard;
                }
            }
        } else if (*(s64 *)&vars->target_in_patrol_area == 1 && fast_dec_word_timer(&vars->start_delay) != 0) {
            if (vars->patrol_path != -1) {
                moby_set_state(guard, 0xE, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended_pal(guard, 3, 0, 0x8);
                }
                vars->patrols = 1;
            }
        } else if (vars->alarmed != 0) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                vars->has_noticed = 1;
                if (guard->next_seq != 0xF) {
                    anim_start_blended_pal(guard, 0xF, 0, 0x15);
                }
                moby_set_state(guard, 0x13, 2);
                if (vars->attack_point != -1) {
                    moby_set_state(guard, 0x12, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended_pal(guard, 3, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(guard, 0xF, 2);
                    if (guard->next_seq != 3) {
                        anim_start_blended_pal(guard, 3, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[vars->vehicle_moby];
                    other_moby->state = 3;
                    *(u8 **)((other_moby->pvars) + 0xC) = guard;
                }
            }
            vars->alarmed = 0;
            if (vars->alert_timer < 0xFA) {
                vars->alert_timer = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
            }
        }
        break;
    }
    case 8: {
        s32 r;
        s32 i;
        Moby *other_moby;
        if (vars->is_hidden != 0 && (i = vars->hiding_moby) != -1) {
            other_moby = &g_moby_pool_start_l13[i];
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
                guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                guard->collision = guard->pclass->collision;
                vars->weapon->flags &= 0xFFBE;
                vars->weapon->flags |= 0x1000;
                vars->weapon->collision = vars->weapon->pclass->collision;
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                vars->is_hidden = 0;
                if (vars->leave_path != -1) {
                    moby_set_state(guard, 0x1B, 7);
                    if (guard->next_seq != 3) {
                        anim_start_blended_pal(guard, 3, 0, 0xC);
                    }
                } else {
                    if (guard->next_seq != 5) {
                        anim_start_blended_pal(guard, 5, 0, 0x8);
                    }
                    if (vars->shoots_kneeling == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended_pal(guard, 0xC, 0, 0x8);
                        }
                    }
                    moby_set_state(guard, 0x15, 2);
                }
            }
        } else {
            r = vars->target_near;
            if (r == 1 && fast_dec_word_timer(&vars->start_delay) != 0) {
                vars->has_noticed = r;
                if (guard->next_seq != 5) {
                    anim_start_blended_pal(guard, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == r) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended_pal(guard, 0xC, 0, 0x8);
                    }
                }
                moby_set_state(guard, 0x15, 2);
                guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                guard->collision = guard->pclass->collision;
                vars->weapon->flags &= 0xFFBE;
                vars->weapon->flags |= 0x1000;
                vars->weapon->collision = vars->weapon->pclass->collision;
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
            } else {
                r = guard->command;
                if (r == 1) {
                    vars->has_noticed = r;
                    if (guard->next_seq != 5) {
                        anim_start_blended_pal(guard, 5, 0, 0x8);
                    }
                    if (vars->shoots_kneeling == r) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended_pal(guard, 0xC, 0, 0x8);
                        }
                    }
                    moby_set_state(guard, 0x15, 2);
                    guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    guard->collision = guard->pclass->collision;
                    vars->weapon->flags &= 0xFFBE;
                    vars->weapon->flags |= 0x1000;
                    vars->weapon->collision = vars->weapon->pclass->collision;
                    moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                }
            }
        }
        break;
    }
    case 6: {
        Moby *other_moby;
        other_moby = &g_moby_pool_start_l13[vars->hiding_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED || vars->target_in_leave_area == 1) {
            vars->is_hidden = 0;
            if (vars->leave_path != -1) {
                moby_set_state(guard, 0x1B, 7);
                if (guard->next_seq != 3) {
                    anim_start_blended_pal(guard, 3, 0, 0xC);
                }
            } else {
                moby_set_state(guard, 0x15, 2);
                if (guard->next_seq != 5) {
                    anim_start_blended_pal(guard, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended_pal(guard, 0xC, 0, 0x8);
                    }
                }
            }
        }
        break;
    }
    case 4:
        moby_step_at_own_position_pal(guard);
        if (vars->target_near == 1) {
            moby_set_state(guard, 0x13, 5);
            if (guard->next_seq != 0xF) {
                anim_start_blended_pal(guard, 0xF, 0, 0x21);
            }
        }
        break;
    case 5:
        moby_step_at_own_position_pal(guard);
        if (vars->target_near != 1 && vars->target_far != 1 && guard->state != 0x12) {
            moby_set_state(guard, 1, 4);
            if (guard->next_seq != 0xD) {
                anim_start_blended_pal(guard, 0xD, 0, 0x19);
            }
        }
        break;
    case 1:
        if (vars->target_near == 1 || vars->target_far == 1) {
            vars->has_noticed = 1;
            if (guard->next_seq != 0xF) {
                anim_start_blended_pal(guard, 0xF, 0, 0x15);
            }
            moby_set_state(guard, 0x13, 2);
            if (vars->attack_point != -1) {
                moby_set_state(guard, 0x12, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended_pal(guard, 3, 0, 0xC);
                }
            }
            if (vars->attack_path != -1) {
                moby_set_state(guard, 0xF, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended_pal(guard, 3, 0, 0xC);
                }
            }
            if (vars->on_vehicle != 0) {
                Moby *other_moby = &g_moby_pool_start_l13[vars->vehicle_moby];
                other_moby->state = 3;
                *(u8 **)((other_moby->pvars) + 0xC) = guard;
            }
        } else if (vars->alert_timer == 0) {
            moby_set_state(guard, 1, 0);
        }
        break;
    case 2: {
        s32 r;
        if (flag_set_second_pending(guard) != 0) {
            moby_set_controller_speed_limits(guard, 0.0048f, 0.120000005f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
        }
        if (vars->target_near != 1 && vars->target_far != 1 && guard->state != 0x12) {
            moby_set_state(guard, 0xD, 1);
            if (guard->next_seq != 0xD) {
                anim_start_blended_pal(guard, 0xD, 0, 0x19);
            }
            vars->alert_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
            r = math_random_int_below(4);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + r;
        }
        break;
    }
    case 3: {
        s32 r;
        r = moby_dispatch_action_by_kind(guard, &vars->reaction);
        if (r & 1) {
            Moby *attached_moby = vars->weapon;
            if (attached_moby != 0 && attached_moby->oclass == 0xEA9) {
                DeleteMoby(attached_moby);
            }
            SetDeathBits_pal(guard, 0, 3);
            part_queue_moby_for_glow(guard, 0, 0);
            return;
        }
        if (r & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                if (guard->next_seq != 5) {
                    anim_start_blended_pal(guard, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended_pal(guard, 0xC, 0, 0x8);
                    }
                }
                moby_set_state(guard, 0x15, 2);
            } else {
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended_pal(guard, 1, 0, 0x11);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended_pal(guard, 0, 0, 0x11);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (guard->next_seq != 0xE) {
                        anim_start_blended_pal(guard, 0xE, 0, 0x19);
                    }
                }
                moby_set_state(guard, 0xD, 1);
                vars->alert_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
            }
            if (vars->patrol_path != -1 && vars->has_noticed == 0) {
                moby_set_state(guard, 0x10, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended_pal(guard, 3, 0, 0x8);
                }
            }
            if (vars->attack_path != -1) {
                moby_set_state(guard, 0xF, 2);
                if (guard->next_seq != 3) {
                    anim_start_blended_pal(guard, 3, 0, 0xC);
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
                anim_start_blended_pal(guard, math_random_int_below(3) + 0x13, 0, 2);
            }
            if (guard->next_seq == 0x13) {
                vars->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (guard->next_seq == 0x15) {
                vars->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                vars->rps_hand = 2;
                STUB_printf(g_str_guard_alt_msg_c);
            }
        }
        break;
    case 12:
        if (guard->state_time >= 0x47) {
            moby_set_state(guard, 0xA, -1);
            if (guard->next_seq != math_random_int_below(3) + 0x13) {
                anim_start_blended_pal(guard, math_random_int_below(3) + 0x13, 0, 2);
            }
            if (guard->next_seq == 0x13) {
                vars->rps_hand = 0;
                STUB_printf(g_str_guard_alt_msg_a);
            } else if (guard->next_seq == 0x15) {
                vars->rps_hand = 1;
                STUB_printf(g_str_guard_alt_msg_b);
            } else {
                vars->rps_hand = 2;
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
                    anim_start_blended_pal(guard, 0x12, 0, 2);
                }
            } else if (r == 0) {
                moby_set_state(guard, 0xB, -1);
                if (guard->next_seq != 7) {
                    anim_start_blended_pal(guard, 7, 0, 0x8);
                }
            } else {
                moby_set_state(guard, 0xB, -1);
                if (guard->next_seq != 0x16) {
                    anim_start_blended_pal(guard, 0x16, 0, 0x8);
                }
            }
        }
        break;
    }
    case 11:
        if (guard->state_time >= 0x49) {
            moby_set_state(guard, 0xC, -1);
            if (guard->next_seq != 0x12) {
                anim_start_blended_pal(guard, 0x12, 0, 0xF);
            }
        }
        break;
    case 7:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(guard, g_paths_l13[vars->walk_path]) != 0) {
                moby_set_state(guard, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended_pal(guard, 1, 0, 0x11);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended_pal(guard, 0, 0, 0x11);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (guard->next_seq != 0xE) {
                        anim_start_blended_pal(guard, 0xE, 0, 0x19);
                    }
                }
            }
        } else {
            if (path_follow_nodes_pal(guard, g_paths_l13[vars->walk_path]) != 0) {
                moby_set_state(guard, 8, -1);
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 1) {
                        anim_start_blended_pal(guard, 1, 0, 0x11);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended_pal(guard, 0, 0, 0x11);
                    }
                }
                if (math_random_int_below(5) == 1) {
                    if (guard->next_seq != 0xE) {
                        anim_start_blended_pal(guard, 0xE, 0, 0x19);
                    }
                }
            }
        }
        break;
    case 8: {
        LevelPath *path;
        float start_distance;
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            path = g_paths_l13[vars->walk_path];
            start_distance = vec_distance_xy(guard->position, path->points);
            if (vec_distance_xy(guard->position, (int *)((u8 *)path + (path->count) * 16)) < start_distance) {
                path_set_follower_nodes(guard, g_paths_l13[vars->walk_path], 0, path->count - 1);
            } else {
                path_set_follower_nodes(guard, g_paths_l13[vars->walk_path], path->count - 1, 0);
            }
            moby_set_state(guard, 7, -1);
            if (guard->next_seq != 2) {
                anim_start_blended_pal(guard, 2, 0, 0x11);
            }
        }
        break;
    }
    case 5:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(guard, 6, 0);
            if (guard->next_seq != 0xD) {
                anim_start_blended_pal(guard, 0xD, 0, 0x21);
            }
        }
        break;
    case 4:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(guard, 1, 0);
            if (guard->next_seq != 0xD) {
                anim_start_blended_pal(guard, 0xD, 0, 0x11);
            }
        }
        break;
    case 6: {
        Moby *other_moby = &g_moby_pool_start_l13[vars->linked_moby];
        moby_start_effect_from_entry(guard, fast_arc_tan(other_moby->position[0] - guard->position[0],
                                             other_moby->position[1] - guard->position[1]));
        break;
    }
    case 13:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->next_seq != 0xD) {
                anim_start_blended_pal(guard, 0xD, 0, 0x8);
            }
            moby_set_state(guard, 1, -1);
        }
        break;
    case 27: {
        s32 r;
        if (vars->on_curved_ground != 0) {
            r = AdvancePathWaypoint_pal(guard, g_paths_l13[vars->leave_path]);
        } else {
            r = path_follow_nodes_pal(guard, g_paths_l13[vars->leave_path]);
        }
        if (r != 0 || vec_distance_xy(guard->position, vars->aim.moby->position) < 8.0f) {
            if (guard->next_seq != 5) {
                anim_start_blended_pal(guard, 5, 0, 0x8);
            }
            if (vars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended_pal(guard, 0xC, 0, 0x8);
                }
            }
            moby_set_state(guard, 0x15, -1);
        }
        break;
    }
    case 14:
        moby_set_state(guard, 0x10, -1);
        if (guard->next_seq != 3) {
            anim_start_blended_pal(guard, 3, 0, 0x8);
        }
        break;
    case 16:
        if (path_follow_nodes_pal(guard, g_paths_l13[vars->patrol_path]) != 0) {
            vars->has_noticed = 1;
            moby_set_state(guard, 0x11, -1);
            if (guard->next_seq != 0xD) {
                anim_start_blended_pal(guard, 0xD, 0, 0x8);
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
        if (flag_set_first_pending(guard) != 0 && vars->on_vehicle != 0) {
            i = vars->called_mobys[0];
            if (i != -1) {
                j = vars->called_mobys[1];
                if (j != -1) {
                    u8 *moby_table = g_moby_pool_start_l13;
                    (moby_table + (i << 8))[0x20] = 4;
                    (moby_table + (j << 8))[0x20] = 4;
                    vars->called_mobys[0] = -1;
                    vars->called_mobys[1] = -1;
                }
            }
        }
        *(VecQuad *)scratch_mtx = ((L13Cam *)g_cuboids_l13)[vars->attack_point].point;
        if (vars->on_curved_ground != 0) {
            creature_move_along_ground_pal(guard, scratch_mtx);
        } else {
            moby_turn_toward_target_l01_pal(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended_pal(guard, 5, 0, 0xC);
            }
            if (vars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended_pal(guard, 0xC, 0, 0x8);
                }
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(guard, 0x18, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended_pal(guard, 0x10, 0, 0x11);
                }
            }
        }
        break;
    }
    case 29:
        vec_copy(scratch_mtx, vars->start_position);
        if (vars->on_curved_ground != 0) {
            creature_move_along_ground_pal(guard, scratch_mtx);
        } else {
            moby_turn_toward_target_l01_pal(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended_pal(guard, 5, 0, 0xC);
            }
            if (vars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended_pal(guard, 0xC, 0, 0x8);
                }
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(guard, 0x18, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended_pal(guard, 0x10, 0, 0x11);
                }
            }
        }
        break;
    case 15:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(guard, g_paths_l13[vars->attack_path]) != 0) {
                moby_set_state(guard, 0x15, -1);
                if (guard->next_seq != 5) {
                    anim_start_blended_pal(guard, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended_pal(guard, 0xC, 0, 0x8);
                    }
                }
                vars->attack_path = -1;
            }
        } else if (path_follow_nodes_pal(guard, g_paths_l13[vars->attack_path]) != 0
                   || vec_distance_xy(guard->position, vars->aim.moby->position) < 8.0f) {
            moby_set_state(guard, 0x15, -1);
            if (guard->next_seq != 5) {
                anim_start_blended_pal(guard, 5, 0, 0x8);
            }
            if (vars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended_pal(guard, 0xC, 0, 0x8);
                }
            }
            vars->attack_path = -1;
        }
        break;
    case 19:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->next_seq != 5) {
                anim_start_blended_pal(guard, 5, 0, 0x8);
            }
            if (vars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended_pal(guard, 0xC, 0, 0x8);
                }
            }
            moby_set_state(guard, 0x15, -1);
        }
        break;
    case 25: {
        Moby *hit_moby;
        if (FastDiffRots(guard->rot[2],
                          fast_arc_tan(vars->aim.position[0] - guard->position[0],
                                        vars->aim.position[1] - guard->position[1])) < DEG(45)) {
            moby_transform_joint_to_world(guard, 2, scratch_mtx);
            FastVecSub(shot_dir, vars->aim.position, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, 0.6f);
            if (CollLine(scratch_mtx, vars->aim.position, 0, guard, 0) == 0) {
                if (guard->next_seq != 5) {
                    anim_start_blended_pal(guard, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended_pal(guard, 0xC, 0, 0x8);
                    }
                }
                moby_set_state(guard, 0x15, -1);
            } else {
                hit_moby = *(u8 * *)&g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == vars->aim.moby
                                 || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY || hit_moby->oclass == 0xC86
                                 || hit_moby->oclass == MOBY_CLASS_CRATE || hit_moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE
                                 || hit_moby->oclass == MOBY_CLASS_AMMO_CRATE)) {
                    if (guard->next_seq != 5) {
                        anim_start_blended_pal(guard, 5, 0, 0x8);
                    }
                    if (vars->shoots_kneeling == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended_pal(guard, 0xC, 0, 0x8);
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
                        anim_start_blended_pal(guard, 1, 0, 0x11);
                    }
                } else {
                    if (guard->next_seq != 0) {
                        anim_start_blended_pal(guard, 0, 0, 0x11);
                    }
                }
            } else {
                if (guard->next_seq != 4) {
                    anim_start_blended_pal(guard, 4, 0, 0x11);
                }
            }
        }
        break;
    }
    case 21:
        moby_start_effect_from_entry(guard, fast_arc_tan(vars->aim.moby->position[0] - guard->position[0],
                                             vars->aim.moby->position[1] - guard->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(guard);
        }
        if (math_is_value_within_step_pal(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(vars->aim.position[0] - guard->position[0],
                                            vars->aim.position[1] - guard->position[1])) < DEG(45)) {
                moby_transform_joint_to_world(vars->weapon, 0, scratch_mtx);
                FastVecSub(shot_dir, vars->aim.position, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.6f);
                blast_projectile_spawn_pal(guard, shot_dir, scratch_mtx, 0, vars->info.damage);
                vars->shots_fired++;
            }
        }
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shots_fired <= 0) {
                moby_set_state(guard, 0x19, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended_pal(guard, 4, 0, 0x8);
                }
            } else {
                s32 r;
                moby_set_state(guard, 0x17, -1);
                if (guard->next_seq != 6) {
                    anim_start_blended_pal(guard, 6, 0, 0x8);
                }
                if (math_random_int_below(2) == 1) {
                    if (guard->next_seq != 7) {
                        anim_start_blended_pal(guard, 7, 0, 0x8);
                    }
                }
                r = math_random_int_below(4);
                vars->shots_fired = 0;
                vars->shots_to_fire = vars->min_shots + r;
            }
        }
        break;
    case 24:
        moby_start_effect_from_entry(guard, fast_arc_tan(vars->aim.moby->position[0] - guard->position[0],
                                             vars->aim.moby->position[1] - guard->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(guard);
        }
        if (math_is_value_within_step_pal(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(vars->aim.position[0] - guard->position[0],
                                            vars->aim.position[1] - guard->position[1])) < DEG(45)) {
                vars->shots_fired++;
                moby_transform_joint_to_world(vars->weapon, 0, scratch_mtx);
                FastVecSub(shot_dir, vars->aim.position, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.6f);
                blast_projectile_spawn_pal(guard, shot_dir, scratch_mtx, 0, vars->info.damage);
            }
        }
        if ((guard->anim_flags & MOBY_ANIM_ENDED) && vars->shots_fired > 0) {
            s32 r;
            moby_set_state(guard, 0x17, -1);
            if (guard->next_seq != 6) {
                anim_start_blended_pal(guard, 6, 0, 0x8);
            }
            if (math_random_int_below(2) == 1) {
                if (guard->next_seq != 7) {
                    anim_start_blended_pal(guard, 7, 0, 0x8);
                }
            }
            r = math_random_int_below(4);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + r;
        }
        break;
    case 22:
        moby_start_effect_from_entry(guard, fast_arc_tan(vars->aim.moby->position[0] - guard->position[0],
                                             vars->aim.moby->position[1] - guard->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(guard);
        }
        if (math_is_value_within_step_pal(guard, 1.0f) != 0) {
            moby_transform_joint_to_world(vars->weapon, 0, scratch_mtx);
            FastVecSub(shot_dir, vars->aim.position, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, PAL_SPEED(PER_SEC(25)));
            blast_projectile_spawn_pal(guard, shot_dir, scratch_mtx, 0, vars->info.damage);
            vars->shots_fired++;
        }
        break;
    case 23:
        moby_start_effect_from_entry(guard, fast_arc_tan(vars->aim.moby->position[0] - guard->position[0],
                                             vars->aim.moby->position[1] - guard->position[1]));
        if (g_current_map_index[0] != LEVEL_SNIVELAK) {
            if (guard->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(guard, 0x19, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended_pal(guard, 4, 0, 0x8);
                }
                if (vars->on_vehicle != 0) {
                    moby_set_state(guard, 0x18, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended_pal(guard, 0x10, 0, 0x11);
                    }
                }
                if (vars->returns != 0 && vec_distance_xy(guard->position, vars->start_position) > 4.0f) {
                    moby_set_state(guard, 0x1D, -1);
                    if (guard->next_seq != 3) {
                        anim_start_blended_pal(guard, 3, 0, 0x8);
                    }
                }
            }
        } else {
            if (guard->state_time >= 0xB5) {
                moby_set_state(guard, 0x15, -1);
                if (guard->next_seq != 5) {
                    anim_start_blended_pal(guard, 5, 0, 0x8);
                }
                if (vars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended_pal(guard, 0xC, 0, 0x8);
                    }
                }
                if (vars->on_vehicle != 0) {
                    moby_set_state(guard, 0x18, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended_pal(guard, 0x10, 0, 0x11);
                    }
                }
            }
            if (guard->anim_flags & MOBY_ANIM_ENDED) {
                if (guard->next_seq != 4) {
                    anim_start_blended_pal(guard, 4, 0, 4);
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
