#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/collision.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "game/enemies.h"
#include "pvars/aranos_prison_guard.h"
typedef struct { u8 pad0[0x30]; VecQuad v; u8 pad40[0x40]; } L13Cam;
extern Moby *g_moby_pool_start_l13 __attribute__((section(".sdata")));
extern Cuboid *g_cuboids_l13 __attribute__((section(".sdata")));
extern CollisionHit g_collision_hit_l13;
extern LevelPath *g_paths_l13[];
extern char g_str_guard_msg_a[];
extern char g_str_guard_msg_b[];
extern char g_str_guard_msg_c[];
extern char g_str_guard_msg_d[];
extern char g_str_guard_msg_e[];
extern void STUB_printf(void *);
extern void SetDeathBits_us2(void *, int, int);
extern int moby_anim_passes_us2(void *, float);

/* The per-frame update of the level-13 guard: the action states (+0x95) first, then the
   animation states (+0x20), then the shared timer update. */
void guard_update_l13_us2(Moby *moby)
{
    float scratch_mtx[16] __attribute__((aligned(16)));
    float shot_dir[4];
    GuardVars *st;

    st = moby->pvars;
    if (guard_init_check(moby) != 0) {
        part_queue_moby_for_glow(moby, 0, 0);
    }
    switch (moby->behavior) {
    case GUARD_CALM: {
        s32 r;
        r = st->target_near;
        if (r == 1 && fast_dec_word_timer(&st->start_delay) != 0) {
            if (st->on_vehicle == 0 || g_hero.magnet_mode == r) {
                st->has_noticed = r;
                moby_set_state(moby, GUARD_ENDS_SHOTS, GUARD_FIGHTS);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                if (st->attack_point != -1) {
                    moby_set_state(moby, GUARD_RUNS_TO_ATTACK_POINT, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (st->attack_path != -1) {
                    moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (st->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[st->vehicle_moby];
                    other_moby->state = 3;
                    ((AranosPrisonGuardVars *)other_moby->pvars)->blocks.aim = moby;
                }
                if (st->follows_shield != 0) {
                    moby_set_state(moby, GUARD_FOLLOWS_SHIELD, GUARD_BEHIND_SHIELD);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                    moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG(0.4f), PER_SEC(DEG(2880)));
                }
            }
        } else if (*(s64 *)&st->target_in_patrol_area == 1) {
            if (st->patrol_path != -1) {
                moby_set_state(moby, GUARD_PATROLS, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
                st->patrols = 1;
            }
        } else if (st->alarmed != 0) {
            if (st->target_near == 1 || st->target_far == 1) {
                st->has_noticed = 1;
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
                if (st->attack_point != -1) {
                    moby_set_state(moby, GUARD_RUNS_TO_ATTACK_POINT, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (st->attack_path != -1) {
                    moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                }
                if (st->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[st->vehicle_moby];
                    other_moby->state = 3;
                    ((AranosPrisonGuardVars *)other_moby->pvars)->blocks.aim = moby;
                }
                if (st->follows_shield != 0) {
                    moby_set_state(moby, GUARD_FOLLOWS_SHIELD, GUARD_BEHIND_SHIELD);
                    if (moby->next_seq != 3) {
                        anim_start_blended(moby, 3, 0, 0xF);
                    }
                    moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG(0.4f), PER_SEC(DEG(2880)));
                }
            }
            st->alarmed = 0;
            if (st->alert_timer < 0x12C) {
                st->alert_timer = math_random_int_range(0x1E0, 0x258);
            }
        }
        break;
    }
    case GUARD_ABSENT: {
        s32 r;
        s32 i;
        Moby *other_moby;
        if (st->is_hidden != 0 && (i = st->hiding_moby) != -1) {
            other_moby = &g_moby_pool_start_l13[i];
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                st->is_hidden = 0;
                if (st->leave_path != -1) {
                    moby_set_state(moby, GUARD_FOLLOWS_LEAVE_PATH, GUARD_LEAVES_HIDING);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended(moby, 0xD, 0, 0xF);
                    }
                } else {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                    if (st->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
                        }
                        moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                    }
                }
            }
        } else {
            r = st->target_near;
            if (r == 1 && fast_dec_word_timer(&st->start_delay) != 0) {
                st->has_noticed = r;
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (st->shoots_kneeling == r) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            } else {
                r = moby->command;
                if (r == 1) {
                    st->has_noticed = r;
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                    if (st->shoots_kneeling == r) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
                        }
                        moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                    }
                    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    moby->collision = moby->pclass->collision;
                    moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                }
            }
        }
        break;
    }
    case GUARD_LOOKS_FOR_HERO:
        if (st->target_near == 1 || st->target_far == 1) {
            st->has_noticed = 1;
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
            if (st->attack_point != -1) {
                moby_set_state(moby, GUARD_RUNS_TO_ATTACK_POINT, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            }
            if (st->attack_path != -1) {
                moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            }
            if (st->on_vehicle != 0) {
                Moby *other_moby = &g_moby_pool_start_l13[st->vehicle_moby];
                other_moby->state = 3;
                ((AranosPrisonGuardVars *)other_moby->pvars)->blocks.aim = moby;
            }
        }
        break;
    case GUARD_FIGHTS: {
        s32 r;
        if (st->target_near != 1 && st->target_far != 1 && moby->state != GUARD_RUNS_TO_ATTACK_POINT) {
            moby_set_state(moby, GUARD_LOOKS_AROUND, GUARD_LOOKS_FOR_HERO);
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0x1E);
            }
            st->alert_timer = math_random_int_range(0x244, 0x258);
            r = math_random_int_below(2);
            st->shots_fired = 0;
            st->shots_to_fire = st->min_shots + r;
        }
        if (st->target_in_warn_area == 1 && st->has_noticed == 0) {
            moby_set_state(moby, GUARD_RUNS_TO_WARN_POINT, GUARD_GOES_TO_WARN_POINT);
            if (moby->next_seq != 0xD) {
                anim_start_blended(moby, 0xD, 0, 0x14);
            }
            r = math_random_int_below(2);
            st->shots_fired = 0;
            st->shots_to_fire = st->min_shots + r;
        }
        break;
    }
    case GUARD_HIDES: {
        Moby *other_moby;
        other_moby = &g_moby_pool_start_l13[st->hiding_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED || st->target_in_leave_area == 1) {
            st->is_hidden = 0;
            if (st->leave_path != -1) {
                moby_set_state(moby, GUARD_FOLLOWS_LEAVE_PATH, GUARD_LEAVES_HIDING);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            } else {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            }
        }
        break;
    }
    case GUARD_IS_HIT: {
        s32 r;
        Moby *other_moby;
        r = moby_update_hit_reaction(moby, &st->reaction);
        if (r & 1) {
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (st->target_near == 1 || st->target_far == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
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
                moby_set_state(moby, GUARD_LOOKS_AROUND, GUARD_LOOKS_FOR_HERO);
                st->alert_timer = math_random_int_range(0x244, 0x258);
            }
            if (st->attack_path != -1) {
                moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xF);
                }
            }
            if (st->patrol_path != -1 && st->has_noticed == 0) {
                moby_set_state(moby, GUARD_PATROLS, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
            }
            if (st->is_hidden != 0) {
                if (moby->next_seq != 0x15) {
                    anim_start_blended(moby, 0x15, 0, 0xA);
                }
                moby_set_state(moby, GUARD_HIDDEN, GUARD_HIDES);
            }
            other_moby = &g_moby_pool_start_l13[st->shield_moby];
            if (st->follows_shield != 0 && other_moby != 0 && other_moby->state != MOBY_FREE && other_moby->state != MOBY_DELETED) {
                moby_set_state(moby, GUARD_FOLLOWS_SHIELD, GUARD_BEHIND_SHIELD);
                if (moby->next_seq != 3) {
                    anim_start_blended(moby, 3, 0, 0xF);
                }
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG(0.4f), PER_SEC(DEG(2880)));
            }
        }
        if (st->info.health <= 0.0f && moby->state_time == 0x28) {
            STUB_printf(g_str_guard_msg_a);
            moby_transform_joint_point(moby, 0, scratch_mtx);
            vec_scale_to_length(shot_dir, &scratch_mtx[4], -PER_SEC(50));
            SpawnEA7Moby(moby, shot_dir, &scratch_mtx[12], 0, st->info.damage);
        }
        break;
    }
    }

    switch (moby->state) {
    case GUARD_RPS_AGAIN:
        if (moby->state_time >= 0x38) {
            moby_set_state(moby, GUARD_RPS_SHOWS_HAND, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended(moby, math_random_int_below(3) + 0x19, 0, 3);
            }
            if (moby->next_seq == 0x19) {
                st->rps_hand = RPS_HAND_0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                st->rps_hand = RPS_HAND_1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                st->rps_hand = RPS_HAND_2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case GUARD_RPS_SHAKES_HAND:
        if (moby->state_time >= 0x47) {
            moby_set_state(moby, GUARD_RPS_SHOWS_HAND, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended(moby, math_random_int_below(3) + 0x19, 0, 3);
            }
            if (moby->next_seq == 0x19) {
                st->rps_hand = RPS_HAND_0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                st->rps_hand = RPS_HAND_1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                st->rps_hand = RPS_HAND_2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case GUARD_RPS_SHOWS_HAND: {
        s32 r;
        if (moby->state_time >= 0x3D) {
            r = rps_judge(moby);
            if (r == 2) {
                moby_set_state(moby, GUARD_RPS_AGAIN, -1);
                if (moby->next_seq != 0x18) {
                    anim_start_blended(moby, 0x18, 0, 3);
                }
            } else if (r == 0) {
                moby_set_state(moby, GUARD_RPS_ENDS_ROUND, -1);
                if (moby->next_seq != 7) {
                    anim_start_blended(moby, 7, 2, 0x1B);
                }
            } else {
                moby_set_state(moby, GUARD_RPS_ENDS_ROUND, -1);
                if (moby->next_seq != 0x1C) {
                    anim_start_blended(moby, 0x1C, 0, 0xA);
                }
            }
        }
        break;
    }
    case GUARD_RPS_ENDS_ROUND:
        if (moby->state_time >= 0x49) {
            moby_set_state(moby, GUARD_RPS_SHAKES_HAND, -1);
            if (moby->next_seq != 0x18) {
                anim_start_blended(moby, 0x18, 0, 0x12);
            }
        }
        break;
    case GUARD_WALKS:
        if (st->on_curved_ground != 0) {
            if (AdvancePathWaypoint(moby, g_paths_l13[st->walk_path]) != 0) {
                moby_set_state(moby, GUARD_WAITS_AT_PATH_END, -1);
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
            if (path_follow_nodes(moby, g_paths_l13[st->walk_path]) != 0) {
                moby_set_state(moby, GUARD_WAITS_AT_PATH_END, -1);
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
    case GUARD_WAITS_AT_PATH_END: {
        LevelPath *path;
        float start_distance;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path = g_paths_l13[st->walk_path];
            start_distance = vec_distance_xy(moby->position, path->points);
            if (vec_distance_xy(moby->position, (int *)((u8 *)path + (path->count) * 16)) < start_distance) {
                path_set_follower_nodes(moby, g_paths_l13[st->walk_path], 0, path->count - 1);
            } else {
                path_set_follower_nodes(moby, g_paths_l13[st->walk_path], path->count - 1, 0);
            }
            moby_set_state(moby, GUARD_WALKS, -1);
            if (moby->next_seq != 3) {
                anim_start_blended(moby, 3, 0, 0x14);
            }
        }
        break;
    }
    case GUARD_PATROLS:
        if (path_follow_nodes(moby, g_paths_l13[st->patrol_path]) != 0) {
            st->has_noticed = 1;
            moby_set_state(moby, GUARD_ENDS_PATROL, -1);
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0xA);
            }
        }
        break;
    case GUARD_ENDS_PATROL:
        STUB_printf(g_str_guard_msg_e);
        moby_set_state(moby, GUARD_STANDS, -1);
        break;
    case GUARD_LOOKS_AROUND:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0xA);
            }
            moby_set_state(moby, GUARD_STANDS, -1);
        }
        break;
    case GUARD_FOLLOWS_SHIELD: {
        Moby *other_moby;
        if (path_check_entry_for_moby(moby, st->shield_path) != 0) {
            if (moby->next_seq != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0xA);
            }
            moby_set_state(moby, GUARD_WAITS_BEHIND_SHIELD, -1);
        }
        other_moby = &g_moby_pool_start_l13[st->shield_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED
            || FastDiffRots(moby->rot[2],
                             fast_arc_tan(st->aim.position[0] - moby->position[0],
                                           st->aim.position[1] - moby->position[1])) > DEG(100)) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
            if (st->charges != 0) {
                moby_set_state(moby, GUARD_CHARGES, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
                moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG(0.4f), PER_SEC(DEG(2880)));
            }
        }
        break;
    }
    case GUARD_CHARGES:
        moby_turn_toward_target_and_step(moby, st->aim.position, st->charge_angle * DEG(1));
        if (moby->state_time >= 0x65) {
            if (math_random_int_below(0xA) == 1) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            }
        }
        break;
    case GUARD_FOLLOWS_LEAVE_PATH: {
        s32 r;
        if (st->on_curved_ground != 0) {
            r = AdvancePathWaypoint(moby, g_paths_l13[st->leave_path]);
        } else {
            r = path_follow_nodes(moby, g_paths_l13[st->leave_path]);
        }
        if (r != 0 || vec_distance_xy(moby->position, st->aim.moby->position) < 8.0f) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
        }
        break;
    }
    case GUARD_RUNS_TO_ATTACK_POINT: {
        s32 i;
        s32 j;
        if (moby_enters_state(moby) != 0 && st->on_vehicle != 0) {
            i = st->called_mobys[0];
            if (i != -1) {
                j = st->called_mobys[1];
                if (j != -1) {
                    u8 *moby_table = g_moby_pool_start_l13;
                    (moby_table + (i << 8))[0x20] = 4;
                    (moby_table + (j << 8))[0x20] = 4;
                    st->called_mobys[0] = -1;
                    st->called_mobys[1] = -1;
                }
            }
        }
        *(VecQuad *)scratch_mtx = ((L13Cam *)g_cuboids_l13)[st->attack_point].v;
        if (st->on_curved_ground != 0) {
            creature_move_along_ground(moby, scratch_mtx);
        } else {
            moby_turn_toward_target_l01(moby, scratch_mtx);
        }
        if (st->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, scratch_mtx) < 0.9f) {
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xF);
                }
            }
        } else if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xF);
            }
            if (st->on_vehicle != 0) {
                moby_set_state(moby, GUARD_SHOOTS_FROM_VEHICLE, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
            }
        }
        break;
    }
    case GUARD_RUNS_BACK:
        vec_copy(scratch_mtx, st->start_position);
        if (st->on_curved_ground != 0) {
            creature_move_along_ground(moby, scratch_mtx);
        } else {
            moby_turn_toward_target_l01(moby, scratch_mtx);
        }
        if (st->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, scratch_mtx) < 0.9f) {
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xF);
                }
            }
        } else if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xF);
            }
            if (st->on_vehicle != 0) {
                moby_set_state(moby, GUARD_SHOOTS_FROM_VEHICLE, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
            }
        }
        break;
    case GUARD_WAITS_BEHIND_SHIELD: {
        Moby *other_moby;
        Moby *hit_moby;
        other_moby = &g_moby_pool_start_l13[st->shield_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 0xA);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
            if (st->charges != 0) {
                moby_set_state(moby, GUARD_CHARGES, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
                moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG(0.4f), PER_SEC(DEG(2880)));
            }
        } else {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            if (CollLine(scratch_mtx, st->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            } else {
                hit_moby = g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY
                                 || hit_moby == st->aim.moby)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                    if (st->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
                        }
                        moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                    }
                }
            }
        }
        break;
    }
    case GUARD_KNEELS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xA);
            }
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
        }
        break;
    case GUARD_FOLLOWS_ATTACK_PATH:
        if (st->on_curved_ground != 0) {
            if (AdvancePathWaypoint(moby, g_paths_l13[st->attack_path]) != 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
                st->attack_path = -1;
            }
        } else if (path_follow_nodes(moby, g_paths_l13[st->attack_path]) != 0
                   || vec_distance_xy(moby->position, st->aim.moby->position) < 8.0f) {
            moby_set_state(moby, GUARD_ENDS_SHOTS, GUARD_FIGHTS);
            if (moby->next_seq != 6) {
                anim_start_blended(moby, 6, 0, 0xA);
            }
            st->attack_path = -1;
        }
        break;
    case GUARD_WAITS_KNEELING: {
        Moby *hit_moby;
        moby_transform_joint_to_world(moby, 0, scratch_mtx);
        FastVecSub(&scratch_mtx[4], st->aim.position, scratch_mtx);
        vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PER_SEC(40));
        if (CollLine(scratch_mtx, st->aim.position, 0, moby, 0) == 0) {
            if (moby->next_seq != 5) {
                anim_start_blended(moby, 5, 0, 1);
            }
            moby_set_state(moby, GUARD_SHOOTS, -1);
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 0xA);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
        } else {
            hit_moby = g_collision_hit_l13.moby;
            if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == st->aim.moby
                             || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY || hit_moby->oclass == MOBY_CLASS_EXPLODING_ENEMY
                             || hit_moby->oclass == MOBY_CLASS_CRATE || hit_moby->oclass == MOBY_CLASS_SNIVELAK_REMAINS
                             || hit_moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE || hit_moby->oclass == MOBY_CLASS_AMMO_CRATE)) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, math_random_int_below(0xF));
                }
                moby_set_state(moby, GUARD_SHOOTS, -1);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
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
    case GUARD_SHOOTS_KNEELING:
        moby_turn_to_yaw(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (st->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (moby_anim_passes_us2(moby, 1.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], st->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PER_SEC(40));
            SpawnEA7Moby(moby, &scratch_mtx[4], scratch_mtx, 0, st->info.damage);
            st->shots_fired++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (st->shots_to_fire == st->shots_fired) {
                s32 r;
                moby_set_state(moby, GUARD_ENDS_SHOTS, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                r = math_random_int_below(4);
                st->shots_fired = 0;
                st->shots_to_fire = st->min_shots + r;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, math_random_int_below(5) + 0xA);
                }
                moby_set_state(moby, GUARD_WAITS_KNEELING, -1);
            }
        }
        break;
    case GUARD_WAITS_TO_SHOOT: {
        Moby *hit_moby;
        if (moby->state_time >= 0x79) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], st->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PER_SEC(40));
            if (CollLine(scratch_mtx, st->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended(moby, 5, 0, 1);
                }
                moby_set_state(moby, GUARD_SHOOTS, -1);
                if (st->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended(moby, 0x13, 0, 0xA);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            } else {
                hit_moby = g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == st->aim.moby
                                 || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY || hit_moby->oclass == MOBY_CLASS_EXPLODING_ENEMY
                                 || hit_moby->oclass == MOBY_CLASS_CRATE || hit_moby->oclass == MOBY_CLASS_SNIVELAK_REMAINS
                                 || hit_moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE || hit_moby->oclass == MOBY_CLASS_AMMO_CRATE)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended(moby, 5, 0, math_random_int_below(0xF));
                    }
                    moby_set_state(moby, GUARD_SHOOTS, -1);
                    if (st->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended(moby, 0x13, 0, 0xA);
                        }
                        moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                    }
                }
            }
        }
        break;
    }
    case GUARD_SHOOTS:
        moby_turn_to_yaw(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (st->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (moby_anim_passes_us2(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], st->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PER_SEC(40));
            SpawnEA7Moby(moby, &scratch_mtx[4], scratch_mtx, 0, st->info.damage);
            st->shots_fired++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (st->shots_to_fire == st->shots_fired) {
                moby_set_state(moby, GUARD_ENDS_SHOTS, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended(moby, 6, 0, 0xA);
                }
                if (math_random_int_below(2) == 1) {
                    st->shots_to_fire = st->min_shots + math_random_int_below(4);
                }
                st->shots_fired = 0;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, math_random_int_below(5) + 0xA);
                }
                moby_set_state(moby, GUARD_WAITS_TO_SHOOT, -1);
            }
        }
        break;
    case GUARD_SHOOTS_FROM_VEHICLE:
        moby_turn_to_yaw(moby, fast_arc_tan(st->aim.moby->position[0] - moby->position[0],
                                             st->aim.moby->position[1] - moby->position[1]));
        if (st->on_curved_ground != 0) {
            moby_turn_toward_hero(moby);
        }
        if (moby_anim_passes_us2(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], st->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PER_SEC(40));
            SpawnEA7Moby(moby, &scratch_mtx[4], scratch_mtx, 0, st->info.damage);
            st->shots_fired++;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && st->shots_to_fire == st->shots_fired) {
            moby_set_state(moby, GUARD_ENDS_SHOTS, -1);
            if (moby->next_seq != 6) {
                anim_start_blended(moby, 6, 0, 0x14);
            }
            if (math_random_int_below(2) == 1) {
                st->shots_to_fire = st->min_shots + math_random_int_below(4);
            }
            st->shots_fired = 0;
        }
        break;
    case GUARD_RUNS_TO_WARN_POINT:
        *(VecQuad *)scratch_mtx = ((L13Cam *)g_cuboids_l13)[st->warn_point].v;
        moby_turn_toward_target_l01(moby, scratch_mtx);
        if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            st->has_noticed = 1;
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0xF);
            }
        }
        break;
    case GUARD_ENDS_SHOTS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0xE) {
                anim_start_blended(moby, 0xE, 0, 0xA);
            }
            moby_set_state(moby, GUARD_WAITS_TO_SHOOT, GUARD_FIGHTS);
            if (st->shoots_kneeling == 1) {
                if (moby->next_seq != 0xE) {
                    anim_start_blended(moby, 0xE, 0, 0xA);
                }
                moby_set_state(moby, GUARD_WAITS_KNEELING, GUARD_FIGHTS);
            }
            if (st->on_vehicle != 0 && g_hero.motion.pos[2] - moby->position[2] > 6.0f) {
                moby_set_state(moby, GUARD_SHOOTS_FROM_VEHICLE, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
            }
            if (st->returns != 0 && vec_distance_xy(moby->position, st->start_position) > 4.0f) {
                moby_set_state(moby, GUARD_RUNS_BACK, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended(moby, 0xD, 0, 0xA);
                }
            }
        }
        break;
    case GUARD_STANDS:
    default:
        break;
    }
    guard_update_hit_timer(moby);
}
