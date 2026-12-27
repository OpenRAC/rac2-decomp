#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/collision.h"
#include "structs/collision.h"
#include "game/enemies.h"

/* A 0x80-byte record of the level table at g_cuboids_l13; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; VecQuad v; u8 pad40[0x40]; } L13Cam;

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
extern u8 *blast_projectile_spawn(void *, void *, void *, int, float);

/* The per-frame update of the second level-13 guard kind, built like guard_update_l13:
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
    case GUARD_ALT_IS_CALM: {
        s32 r;
        r = pvars->target_near;
        if (r == 1 && fast_dec_word_timer(&pvars->start_delay) != 0) {
            if (pvars->on_vehicle == 0 || g_hero.magnet_mode == r) {
                pvars->has_noticed = r;
                moby_set_state(guard, GUARD_ALT_PAUSES, GUARD_ALT_FIGHTS);
                if (guard->next_seq != 6) {
                    anim_start_blended(guard, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == r) {
                    if (guard->next_seq != 7) {
                        anim_start_blended(guard, 7, 0, 0xA);
                    }
                }
                if (pvars->attack_point != -1) {
                    moby_set_state(guard, GUARD_ALT_RUNS_TO_ATTACK_POINT, GUARD_ALT_FIGHTS);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->attack_path != -1) {
                    moby_set_state(guard, GUARD_ALT_FOLLOWS_ATTACK_PATH, GUARD_ALT_FIGHTS);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[pvars->vehicle_moby];
                    other_moby->state = 3;
                    *(u8 **)((other_moby->pvars) + 0xC) = guard;
                }
            }
        } else if (*(s64 *)&pvars->target_in_patrol_area == 1 && fast_dec_word_timer(&pvars->start_delay) != 0) {
            if (pvars->patrol_path != -1) {
                moby_set_state(guard, GUARD_ALT_STARTS_PATROL, -1);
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
                moby_set_state(guard, GUARD_ALT_NOTICES, GUARD_ALT_FIGHTS);
                if (pvars->attack_point != -1) {
                    moby_set_state(guard, GUARD_ALT_RUNS_TO_ATTACK_POINT, GUARD_ALT_FIGHTS);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->attack_path != -1) {
                    moby_set_state(guard, GUARD_ALT_FOLLOWS_ATTACK_PATH, GUARD_ALT_FIGHTS);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xF);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[pvars->vehicle_moby];
                    other_moby->state = 3;
                    *(u8 **)((other_moby->pvars) + 0xC) = guard;
                }
            }
            pvars->alarmed = 0;
            if (pvars->alert_timer < 0x12C) {
                pvars->alert_timer = math_random_int_range(0x1E0, 0x258);
            }
        }
        break;
    }
    case GUARD_ALT_HIDES: {
        s32 r;
        s32 i;
        Moby *other_moby;
        if (pvars->is_hidden != 0 && (i = pvars->hiding_moby) != -1) {
            other_moby = &g_moby_pool_start_l13[i];
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
                guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                guard->collision = guard->pclass->collision;
                pvars->weapon->flags &= 0xFFBE;
                pvars->weapon->flags |= 0x1000;
                pvars->weapon->collision = pvars->weapon->pclass->collision;
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
                pvars->is_hidden = 0;
                if (pvars->leave_path != -1) {
                    moby_set_state(guard, GUARD_ALT_FOLLOWS_LEAVE_PATH, GUARD_ALT_LEAVES);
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
                    moby_set_state(guard, GUARD_ALT_SHOOTS, GUARD_ALT_FIGHTS);
                }
            }
        } else {
            r = pvars->target_near;
            if (r == 1 && fast_dec_word_timer(&pvars->start_delay) != 0) {
                pvars->has_noticed = r;
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == r) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                moby_set_state(guard, GUARD_ALT_SHOOTS, GUARD_ALT_FIGHTS);
                guard->flags = (guard->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                guard->collision = guard->pclass->collision;
                pvars->weapon->flags &= 0xFFBE;
                pvars->weapon->flags |= 0x1000;
                pvars->weapon->collision = pvars->weapon->pclass->collision;
                moby_fuse_linked_objects(guard, guard->position, guard->rot, 0, 0);
            } else {
                r = guard->command;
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
                    moby_set_state(guard, GUARD_ALT_SHOOTS, GUARD_ALT_FIGHTS);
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
    case GUARD_ALT_WAITS_FOR_OTHER: {
        Moby *other_moby;
        other_moby = &g_moby_pool_start_l13[pvars->hiding_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED || pvars->target_in_leave_area == 1) {
            pvars->is_hidden = 0;
            if (pvars->leave_path != -1) {
                moby_set_state(guard, GUARD_ALT_FOLLOWS_LEAVE_PATH, GUARD_ALT_LEAVES);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            } else {
                moby_set_state(guard, GUARD_ALT_SHOOTS, GUARD_ALT_FIGHTS);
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
    case GUARD_ALT_STANDS_GUARD:
        moby_step_at_own_position(guard);
        if (pvars->target_near == 1) {
            moby_set_state(guard, GUARD_ALT_NOTICES, GUARD_ALT_GUARDS_AND_FIGHTS);
            if (guard->next_seq != 0xF) {
                anim_start_blended(guard, 0xF, 0, 0x28);
            }
        }
        break;
    case GUARD_ALT_GUARDS_AND_FIGHTS:
        moby_step_at_own_position(guard);
        if (pvars->target_near != 1 && pvars->target_far != 1 && guard->state != GUARD_ALT_RUNS_TO_ATTACK_POINT) {
            moby_set_state(guard, GUARD_ALT_STANDS, GUARD_ALT_STANDS_GUARD);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x1E);
            }
        }
        break;
    case GUARD_ALT_IS_ALERT:
        if (pvars->target_near == 1 || pvars->target_far == 1) {
            pvars->has_noticed = 1;
            if (guard->next_seq != 0xF) {
                anim_start_blended(guard, 0xF, 0, 0x19);
            }
            moby_set_state(guard, GUARD_ALT_NOTICES, GUARD_ALT_FIGHTS);
            if (pvars->attack_point != -1) {
                moby_set_state(guard, GUARD_ALT_RUNS_TO_ATTACK_POINT, GUARD_ALT_FIGHTS);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
            if (pvars->attack_path != -1) {
                moby_set_state(guard, GUARD_ALT_FOLLOWS_ATTACK_PATH, GUARD_ALT_FIGHTS);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
            if (pvars->on_vehicle != 0) {
                Moby *other_moby = &g_moby_pool_start_l13[pvars->vehicle_moby];
                other_moby->state = 3;
                *(u8 **)((other_moby->pvars) + 0xC) = guard;
            }
        } else if (pvars->alert_timer == 0) {
            moby_set_state(guard, GUARD_ALT_STANDS, GUARD_ALT_IS_CALM);
        }
        break;
    case GUARD_ALT_FIGHTS: {
        s32 r;
        if (moby_enters_behavior(guard) != 0) {
            moby_set_controller_speed_limits(guard, 0.0033333334f, PER_SEC(6), DEG(0.4f), PER_SEC(DEG(2880)));
        }
        if (pvars->target_near != 1 && pvars->target_far != 1 && guard->state != GUARD_ALT_RUNS_TO_ATTACK_POINT) {
            moby_set_state(guard, GUARD_ALT_LOOKS_AROUND, GUARD_ALT_IS_ALERT);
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
    case GUARD_ALT_WAS_HIT: {
        s32 r;
        r = moby_dispatch_action_by_kind(guard, &pvars->reaction);
        if (r & 1) {
            Moby *attached_moby = pvars->weapon;
            if (attached_moby != 0 && attached_moby->oclass == 0xEA9) {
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
                moby_set_state(guard, GUARD_ALT_SHOOTS, GUARD_ALT_FIGHTS);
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
                moby_set_state(guard, GUARD_ALT_LOOKS_AROUND, GUARD_ALT_IS_ALERT);
                pvars->alert_timer = math_random_int_range(0x244, 0x258);
            }
            if (pvars->patrol_path != -1 && pvars->has_noticed == 0) {
                moby_set_state(guard, GUARD_ALT_PATROLS, -1);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xA);
                }
            }
            if (pvars->attack_path != -1) {
                moby_set_state(guard, GUARD_ALT_FOLLOWS_ATTACK_PATH, GUARD_ALT_FIGHTS);
                if (guard->next_seq != 3) {
                    anim_start_blended(guard, 3, 0, 0xF);
                }
            }
        }
        break;
    }
    }

    switch (guard->state) {
    case GUARD_ALT_STARTS_RPS:
        if (guard->state_time >= 0x38) {
            moby_set_state(guard, GUARD_ALT_PLAYS_RPS, -1);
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
    case GUARD_ALT_WAITS_FOR_RPS:
        if (guard->state_time >= 0x47) {
            moby_set_state(guard, GUARD_ALT_PLAYS_RPS, -1);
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
    case GUARD_ALT_PLAYS_RPS: {
        s32 r;
        if (guard->state_time >= 0x3D) {
            r = rps_judge_round(guard);
            if (r == 2) {
                moby_set_state(guard, GUARD_ALT_STARTS_RPS, -1);
                if (guard->next_seq != 0x12) {
                    anim_start_blended(guard, 0x12, 0, 3);
                }
            } else if (r == 0) {
                moby_set_state(guard, GUARD_ALT_ENDS_RPS, -1);
                if (guard->next_seq != 7) {
                    anim_start_blended(guard, 7, 0, 0xA);
                }
            } else {
                moby_set_state(guard, GUARD_ALT_ENDS_RPS, -1);
                if (guard->next_seq != 0x16) {
                    anim_start_blended(guard, 0x16, 0, 0xA);
                }
            }
        }
        break;
    }
    case GUARD_ALT_ENDS_RPS:
        if (guard->state_time >= 0x49) {
            moby_set_state(guard, GUARD_ALT_WAITS_FOR_RPS, -1);
            if (guard->next_seq != 0x12) {
                anim_start_blended(guard, 0x12, 0, 0x12);
            }
        }
        break;
    case GUARD_ALT_FOLLOWS_WALK_PATH:
        if (pvars->on_curved_ground != 0) {
            if (AdvancePathWaypoint(guard, g_paths_l13[pvars->walk_path]) != 0) {
                moby_set_state(guard, GUARD_ALT_PAUSES_ON_PATH, -1);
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
            if (path_follow_nodes(guard, g_paths_l13[pvars->walk_path]) != 0) {
                moby_set_state(guard, GUARD_ALT_PAUSES_ON_PATH, -1);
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
    case GUARD_ALT_PAUSES_ON_PATH: {
        LevelPath *path;
        float start_distance;
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            path = g_paths_l13[pvars->walk_path];
            start_distance = vec_distance_xy(guard->position, path->points);
            if (vec_distance_xy(guard->position, (int *)((u8 *)path + (path->count) * 16)) < start_distance) {
                path_set_follower_nodes(guard, g_paths_l13[pvars->walk_path], 0, path->count - 1);
            } else {
                path_set_follower_nodes(guard, g_paths_l13[pvars->walk_path], path->count - 1, 0);
            }
            moby_set_state(guard, GUARD_ALT_FOLLOWS_WALK_PATH, -1);
            if (guard->next_seq != 2) {
                anim_start_blended(guard, 2, 0, 0x14);
            }
        }
        break;
    }
    case 5:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(guard, 6, GUARD_ALT_IS_CALM);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x28);
            }
        }
        break;
    case 4:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(guard, GUARD_ALT_STANDS, GUARD_ALT_IS_CALM);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0x14);
            }
        }
        break;
    case 6: {
        Moby *other_moby = &g_moby_pool_start_l13[pvars->linked_moby];
        moby_start_effect_from_entry(guard, fast_arc_tan(other_moby->position[0] - guard->position[0],
                                             other_moby->position[1] - guard->position[1]));
        break;
    }
    case GUARD_ALT_LOOKS_AROUND:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0xA);
            }
            moby_set_state(guard, GUARD_ALT_STANDS, -1);
        }
        break;
    case GUARD_ALT_FOLLOWS_LEAVE_PATH: {
        s32 r;
        if (pvars->on_curved_ground != 0) {
            r = AdvancePathWaypoint(guard, g_paths_l13[pvars->leave_path]);
        } else {
            r = path_follow_nodes(guard, g_paths_l13[pvars->leave_path]);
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
            moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
        }
        break;
    }
    case GUARD_ALT_STARTS_PATROL:
        moby_set_state(guard, GUARD_ALT_PATROLS, -1);
        if (guard->next_seq != 3) {
            anim_start_blended(guard, 3, 0, 0xA);
        }
        break;
    case GUARD_ALT_PATROLS:
        if (path_follow_nodes(guard, g_paths_l13[pvars->patrol_path]) != 0) {
            pvars->has_noticed = 1;
            moby_set_state(guard, GUARD_ALT_ENDS_PATROL, -1);
            if (guard->next_seq != 0xD) {
                anim_start_blended(guard, 0xD, 0, 0xA);
            }
        }
        break;
    case GUARD_ALT_ENDS_PATROL:
        STUB_printf(g_str_guard_alt_msg_d);
        moby_set_state(guard, GUARD_ALT_STANDS, -1);
        break;
    case GUARD_ALT_RUNS_TO_ATTACK_POINT: {
        s32 i;
        s32 j;
        if (moby_enters_state(guard) != 0 && pvars->on_vehicle != 0) {
            i = pvars->called_mobys[0];
            if (i != -1) {
                j = pvars->called_mobys[1];
                if (j != -1) {
                    u8 *moby_table = g_moby_pool_start_l13;
                    (moby_table + (i << 8))[0x20] = 4;
                    (moby_table + (j << 8))[0x20] = 4;
                    pvars->called_mobys[0] = -1;
                    pvars->called_mobys[1] = -1;
                }
            }
        }
        *(VecQuad *)scratch_mtx = ((L13Cam *)g_cuboids_l13)[pvars->attack_point].v;
        if (pvars->on_curved_ground != 0) {
            creature_move_along_ground(guard, scratch_mtx);
        } else {
            moby_turn_toward_target_l01(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xF);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            if (pvars->on_vehicle != 0) {
                moby_set_state(guard, GUARD_ALT_SHOOTS_FROM_VEHICLE, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended(guard, 0x10, 0, 0x14);
                }
            }
        }
        break;
    }
    case GUARD_ALT_RUNS_BACK:
        vec_copy(scratch_mtx, pvars->start_position);
        if (pvars->on_curved_ground != 0) {
            creature_move_along_ground(guard, scratch_mtx);
        } else {
            moby_turn_toward_target_l01(guard, scratch_mtx);
        }
        if (vec_distance_xy(guard->position, scratch_mtx) < 0.5f) {
            moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xF);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            if (pvars->on_vehicle != 0) {
                moby_set_state(guard, GUARD_ALT_SHOOTS_FROM_VEHICLE, -1);
                if (guard->next_seq != 0x10) {
                    anim_start_blended(guard, 0x10, 0, 0x14);
                }
            }
        }
        break;
    case GUARD_ALT_FOLLOWS_ATTACK_PATH:
        if (pvars->on_curved_ground != 0) {
            if (AdvancePathWaypoint(guard, g_paths_l13[pvars->attack_path]) != 0) {
                moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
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
        } else if (path_follow_nodes(guard, g_paths_l13[pvars->attack_path]) != 0
                   || vec_distance_xy(guard->position, pvars->aim.moby->position) < 8.0f) {
            moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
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
    case GUARD_ALT_NOTICES:
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (guard->next_seq != 5) {
                anim_start_blended(guard, 5, 0, 0xA);
            }
            if (pvars->shoots_kneeling == 1) {
                if (guard->next_seq != 0xC) {
                    anim_start_blended(guard, 0xC, 0, 0xA);
                }
            }
            moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
        }
        break;
    case GUARD_ALT_AIMS: {
        u8 *hit_moby;
        if (FastDiffRots(guard->rot[2],
                          fast_arc_tan(pvars->aim.position[0] - guard->position[0],
                                        pvars->aim.position[1] - guard->position[1])) < DEG(45)) {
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
                moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
            } else {
                hit_moby = *(u8 * *)&g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                 || ((Moby *)hit_moby)->oclass == MOBY_CLASS_DECAYING_ENEMY || ((Moby *)hit_moby)->oclass == MOBY_CLASS_EXPLODING_ENEMY
                                 || ((Moby *)hit_moby)->oclass == MOBY_CLASS_CRATE || ((Moby *)hit_moby)->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE
                                 || ((Moby *)hit_moby)->oclass == MOBY_CLASS_AMMO_CRATE)) {
                    if (guard->next_seq != 5) {
                        anim_start_blended(guard, 5, 0, 0xA);
                    }
                    if (pvars->shoots_kneeling == 1) {
                        if (guard->next_seq != 0xC) {
                            anim_start_blended(guard, 0xC, 0, 0xA);
                        }
                    }
                    moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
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
    case GUARD_ALT_SHOOTS: {
        u8 *hit_moby;
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(guard);
        }
        if (moby_anim_passes(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(pvars->aim.position[0] - guard->position[0],
                                            pvars->aim.position[1] - guard->position[1])) < DEG(45)) {
                moby_transform_joint_to_world(pvars->weapon, 0, scratch_mtx);
                FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.5f);
                if (CollLine(scratch_mtx, pvars->aim.position, 0, guard, 0) == 0) {
                    blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                    pvars->shots_fired++;
                } else {
                    hit_moby = *(u8 * *)&g_collision_hit_l13.moby;
                    if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                     || ((Moby *)hit_moby)->oclass == MOBY_CLASS_DECAYING_ENEMY || ((Moby *)hit_moby)->oclass == MOBY_CLASS_EXPLODING_ENEMY
                                     || ((Moby *)hit_moby)->oclass == MOBY_CLASS_CRATE || ((Moby *)hit_moby)->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE
                                     || ((Moby *)hit_moby)->oclass == MOBY_CLASS_AMMO_CRATE)) {
                        blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                        pvars->shots_fired++;
                    }
                }
            }
        }
        if (guard->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->shots_fired <= 0) {
                moby_set_state(guard, GUARD_ALT_AIMS, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 0xA);
                }
            } else {
                s32 r;
                moby_set_state(guard, GUARD_ALT_PAUSES, -1);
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
    case GUARD_ALT_SHOOTS_FROM_VEHICLE:
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(guard);
        }
        if (moby_anim_passes(guard, 1.0f) != 0) {
            if (FastDiffRots(guard->rot[2],
                              fast_arc_tan(pvars->aim.position[0] - guard->position[0],
                                            pvars->aim.position[1] - guard->position[1])) < DEG(45)) {
                pvars->shots_fired++;
                moby_transform_joint_to_world(pvars->weapon, 0, scratch_mtx);
                FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
                vec_scale_to_length(shot_dir, shot_dir, 0.5f);
                blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
            }
        }
        if ((guard->anim_flags & MOBY_ANIM_ENDED) && pvars->shots_fired > 0) {
            s32 r;
            moby_set_state(guard, GUARD_ALT_PAUSES, -1);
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
    case GUARD_ALT_SHOOTS_AND_SIDESTEPS: {
        u8 *hit_moby;
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (pvars->on_curved_ground != 0) {
            moby_turn_toward_hero(guard);
        }
        if (moby_anim_passes(guard, 1.0f) != 0) {
            moby_transform_joint_to_world(pvars->weapon, 0, scratch_mtx);
            FastVecSub(shot_dir, pvars->aim.position, scratch_mtx);
            vec_scale_to_length(shot_dir, shot_dir, PER_SEC(25));
            if (CollLine(scratch_mtx, pvars->aim.position, 0, guard, 0) == 0) {
                blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                pvars->shots_fired++;
            } else {
                hit_moby = *(u8 * *)&g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == pvars->aim.moby
                                 || ((Moby *)hit_moby)->oclass == MOBY_CLASS_DECAYING_ENEMY || ((Moby *)hit_moby)->oclass == MOBY_CLASS_EXPLODING_ENEMY
                                 || ((Moby *)hit_moby)->oclass == MOBY_CLASS_CRATE || ((Moby *)hit_moby)->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE
                                 || ((Moby *)hit_moby)->oclass == MOBY_CLASS_AMMO_CRATE)) {
                    blast_projectile_spawn(guard, shot_dir, scratch_mtx, 0, pvars->info.damage);
                    pvars->shots_fired++;
                }
            }
        }
        break;
    }
    case GUARD_ALT_PAUSES:
        moby_start_effect_from_entry(guard, fast_arc_tan(pvars->aim.moby->position[0] - guard->position[0],
                                             pvars->aim.moby->position[1] - guard->position[1]));
        if (g_current_map_index[0] != LEVEL_SNIVELAK) {
            if (guard->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(guard, GUARD_ALT_AIMS, -1);
                if (guard->next_seq != 4) {
                    anim_start_blended(guard, 4, 0, 0xA);
                }
                if (pvars->on_vehicle != 0) {
                    moby_set_state(guard, GUARD_ALT_SHOOTS_FROM_VEHICLE, -1);
                    if (guard->next_seq != 0x10) {
                        anim_start_blended(guard, 0x10, 0, 0x14);
                    }
                }
                if (pvars->returns != 0 && vec_distance_xy(guard->position, pvars->start_position) > 4.0f) {
                    moby_set_state(guard, GUARD_ALT_RUNS_BACK, -1);
                    if (guard->next_seq != 3) {
                        anim_start_blended(guard, 3, 0, 0xA);
                    }
                }
            }
        } else {
            if (guard->state_time >= 0xB5) {
                moby_set_state(guard, GUARD_ALT_SHOOTS, -1);
                if (guard->next_seq != 5) {
                    anim_start_blended(guard, 5, 0, 0xA);
                }
                if (pvars->shoots_kneeling == 1) {
                    if (guard->next_seq != 0xC) {
                        anim_start_blended(guard, 0xC, 0, 0xA);
                    }
                }
                if (pvars->on_vehicle != 0) {
                    moby_set_state(guard, GUARD_ALT_SHOOTS_FROM_VEHICLE, -1);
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
    case GUARD_ALT_STANDS:
    default:
        break;
    }
    guard_alt_update_hit_timer(guard);
}
