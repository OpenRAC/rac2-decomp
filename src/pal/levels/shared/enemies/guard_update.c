#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/collision.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "game/enemies.h"
#include "pvars/aranos_prison_guard.h"

extern void anim_start_blended_pal(char *,int,int,int);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void SetDeathBits_pal(char *,int,int);
extern CameraSystem g_camera_l13;
extern void guard_alert_nearby(u8 *);
extern Moby *g_moby_pool_start_l13 __attribute__((section(".sdata")));
/* A 0x80-byte record of the level table at g_cuboids_l13; its point is at +0x30. */
typedef struct { u8 pad0[0x30]; VecQuad point; u8 pad40[0x40]; } L13Cam;
extern Cuboid *g_cuboids_l13 __attribute__((section(".sdata")));
extern CollisionHit g_collision_hit_l13;
extern LevelPath *g_paths_l13[];
extern char g_str_guard_msg_a[];
extern char g_str_guard_msg_b[];
extern char g_str_guard_msg_c[];
extern char g_str_guard_msg_d[];
extern char g_str_guard_msg_e[];
extern void STUB_printf(void *);
extern int moby_anim_passes_pal(void *, float);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern int path_follow_nodes_pal(void *, void *);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern int path_check_entry_for_moby_pal(void *, int);
extern int guard_init_check_pal(Moby *);
extern int creature_move_along_ground_pal(char *, char *);
extern int AdvancePathWaypoint_pal(void *, void *);
extern void moby_turn_toward_hero_pal(void *);
extern u8 *SpawnEA7Moby_pal(void *, void *, void *, int, float);

/* guard_update_l13_pal, the PAL copy of guard_update_l13: the same C, where frame counts are scaled to 50 Hz,
   PAL_FRAMES(x), and per-frame rates grow by 6/5. */
/* The per-frame update of the level-13 guard: the action states (+0x95) first, then the
   animation states (+0x20), then the shared timer update. */
void guard_update_l13_pal(Moby *moby)
{
    float scratch_mtx[16] __attribute__((aligned(16)));
    float shot_dir[4];
    GuardVars *vars;

    vars = moby->pvars;
    if (guard_init_check_pal(moby) != 0) {
        part_queue_moby_for_glow(moby, 0, 0);
    }
    switch (moby->behavior) {
    case GUARD_CALM: {
        s32 r;
        r = vars->target_near;
        if (r == 1 && fast_dec_word_timer(&vars->start_delay) != 0) {
            if (vars->on_vehicle == 0 || g_hero.magnet_mode == r) {
                vars->has_noticed = r;
                moby_set_state(moby, GUARD_ENDS_SHOTS, GUARD_FIGHTS);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 8);
                }
                if (vars->attack_point != -1) {
                    moby_set_state(moby, GUARD_RUNS_TO_ATTACK_POINT, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[vars->vehicle_moby];
                    other_moby->state = 3;
                    ((AranosPrisonGuardVars *)other_moby->pvars)->blocks.aim = moby;
                }
                if (vars->follows_shield != 0) {
                    moby_set_state(moby, GUARD_FOLLOWS_SHIELD, GUARD_BEHIND_SHIELD);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
                }
            }
        } else if (*(s64 *)&vars->target_in_patrol_area == 1) {
            if (vars->patrol_path != -1) {
                moby_set_state(moby, GUARD_PATROLS, -1);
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
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
                if (vars->attack_point != -1) {
                    moby_set_state(moby, GUARD_RUNS_TO_ATTACK_POINT, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->attack_path != -1) {
                    moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                }
                if (vars->on_vehicle != 0) {
                    Moby *other_moby = &g_moby_pool_start_l13[vars->vehicle_moby];
                    other_moby->state = 3;
                    ((AranosPrisonGuardVars *)other_moby->pvars)->blocks.aim = moby;
                }
                if (vars->follows_shield != 0) {
                    moby_set_state(moby, GUARD_FOLLOWS_SHIELD, GUARD_BEHIND_SHIELD);
                    if (moby->next_seq != 3) {
                        anim_start_blended_pal(moby, 3, 0, 0xC);
                    }
                    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
                }
            }
            vars->alarmed = 0;
            if (vars->alert_timer < 0xFA) {
                vars->alert_timer = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
            }
        }
        break;
    }
    case GUARD_ABSENT: {
        s32 r;
        s32 i;
        Moby *other_moby;
        if (vars->is_hidden != 0 && (i = vars->hiding_moby) != -1) {
            other_moby = &g_moby_pool_start_l13[i];
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
                vars->is_hidden = 0;
                if (vars->leave_path != -1) {
                    moby_set_state(moby, GUARD_FOLLOWS_LEAVE_PATH, GUARD_LEAVES_HIDING);
                    if (moby->next_seq != 0xD) {
                        anim_start_blended_pal(moby, 0xD, 0, 0xC);
                    }
                } else {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
                        }
                        moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                    }
                }
            }
        } else {
            r = vars->target_near;
            if (r == 1 && fast_dec_word_timer(&vars->start_delay) != 0) {
                vars->has_noticed = r;
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (vars->shoots_kneeling == r) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
                moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                moby->collision = moby->pclass->collision;
                moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            } else {
                r = moby->command;
                if (r == 1) {
                    vars->has_noticed = r;
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                    if (vars->shoots_kneeling == r) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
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
        if (vars->target_near == 1 || vars->target_far == 1) {
            vars->has_noticed = 1;
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
            if (vars->attack_point != -1) {
                moby_set_state(moby, GUARD_RUNS_TO_ATTACK_POINT, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            }
            if (vars->attack_path != -1) {
                moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            }
            if (vars->on_vehicle != 0) {
                Moby *other_moby = &g_moby_pool_start_l13[vars->vehicle_moby];
                other_moby->state = 3;
                ((AranosPrisonGuardVars *)other_moby->pvars)->blocks.aim = moby;
            }
        }
        break;
    case GUARD_FIGHTS: {
        s32 r;
        if (vars->target_near != 1 && vars->target_far != 1 && moby->state != GUARD_RUNS_TO_ATTACK_POINT) {
            moby_set_state(moby, GUARD_LOOKS_AROUND, GUARD_LOOKS_FOR_HERO);
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 0x19);
            }
            vars->alert_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
            r = math_random_int_below(2);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + r;
        }
        if (vars->target_in_warn_area == 1 && vars->has_noticed == 0) {
            moby_set_state(moby, GUARD_RUNS_TO_WARN_POINT, GUARD_GOES_TO_WARN_POINT);
            if (moby->next_seq != 0xD) {
                anim_start_blended_pal(moby, 0xD, 0, 0x11);
            }
            r = math_random_int_below(2);
            vars->shots_fired = 0;
            vars->shots_to_fire = vars->min_shots + r;
        }
        break;
    }
    case GUARD_HIDES: {
        Moby *other_moby;
        other_moby = &g_moby_pool_start_l13[vars->hiding_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED || vars->target_in_leave_area == 1) {
            vars->is_hidden = 0;
            if (vars->leave_path != -1) {
                moby_set_state(moby, GUARD_FOLLOWS_LEAVE_PATH, GUARD_LEAVES_HIDING);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            } else {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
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
        r = moby_update_hit_reaction(moby, &vars->reaction);
        if (r & 1) {
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (vars->target_near == 1 || vars->target_far == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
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
                moby_set_state(moby, GUARD_LOOKS_AROUND, GUARD_LOOKS_FOR_HERO);
                vars->alert_timer = PAL_FRAMES(math_random_int_range(0x244, 0x258));
            }
            if (vars->attack_path != -1) {
                moby_set_state(moby, GUARD_FOLLOWS_ATTACK_PATH, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 0xC);
                }
            }
            if (vars->patrol_path != -1 && vars->has_noticed == 0) {
                moby_set_state(moby, GUARD_PATROLS, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
            }
            if (vars->is_hidden != 0) {
                if (moby->next_seq != 0x15) {
                    anim_start_blended_pal(moby, 0x15, 0, 8);
                }
                moby_set_state(moby, GUARD_HIDDEN, GUARD_HIDES);
            }
            other_moby = &g_moby_pool_start_l13[vars->shield_moby];
            if (vars->follows_shield != 0 && other_moby != 0 && other_moby->state != MOBY_FREE && other_moby->state != MOBY_DELETED) {
                moby_set_state(moby, GUARD_FOLLOWS_SHIELD, GUARD_BEHIND_SHIELD);
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 0xC);
                }
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
            }
        }
        if (vars->info.health <= 0.0f && moby->state_time == 0x28) {
            STUB_printf(g_str_guard_msg_a);
            moby_transform_joint_point(moby, 0, scratch_mtx);
            vec_scale_to_length(shot_dir, &scratch_mtx[4], -PAL_SPEED(PER_SEC(50)));
            SpawnEA7Moby_pal(moby, shot_dir, &scratch_mtx[12], 0, vars->info.damage);
        }
        break;
    }
    }

    switch (moby->state) {
    case GUARD_RPS_AGAIN:
        if (moby->state_time >= 0x38) {
            moby_set_state(moby, GUARD_RPS_SHOWS_HAND, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended_pal(moby, math_random_int_below(3) + 0x19, 0, 2);
            }
            if (moby->next_seq == 0x19) {
                vars->rps_hand = RPS_HAND_0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                vars->rps_hand = RPS_HAND_1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                vars->rps_hand = RPS_HAND_2;
                STUB_printf(g_str_guard_msg_d);
            }
        }
        break;
    case GUARD_RPS_SHAKES_HAND:
        if (moby->state_time >= 0x47) {
            moby_set_state(moby, GUARD_RPS_SHOWS_HAND, -1);
            if (moby->next_seq != math_random_int_below(3) + 0x19) {
                anim_start_blended_pal(moby, math_random_int_below(3) + 0x19, 0, 2);
            }
            if (moby->next_seq == 0x19) {
                vars->rps_hand = RPS_HAND_0;
                STUB_printf(g_str_guard_msg_b);
            } else if (moby->next_seq == 0x1B) {
                vars->rps_hand = RPS_HAND_1;
                STUB_printf(g_str_guard_msg_c);
            } else {
                vars->rps_hand = RPS_HAND_2;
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
                    anim_start_blended_pal(moby, 0x18, 0, 2);
                }
            } else if (r == 0) {
                moby_set_state(moby, GUARD_RPS_ENDS_ROUND, -1);
                if (moby->next_seq != 7) {
                    anim_start_blended_pal(moby, 7, 2, 0x16);
                }
            } else {
                moby_set_state(moby, GUARD_RPS_ENDS_ROUND, -1);
                if (moby->next_seq != 0x1C) {
                    anim_start_blended_pal(moby, 0x1C, 0, 8);
                }
            }
        }
        break;
    }
    case GUARD_RPS_ENDS_ROUND:
        if (moby->state_time >= 0x49) {
            moby_set_state(moby, GUARD_RPS_SHAKES_HAND, -1);
            if (moby->next_seq != 0x18) {
                anim_start_blended_pal(moby, 0x18, 0, 0xF);
            }
        }
        break;
    case GUARD_WALKS:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(moby, g_paths_l13[vars->walk_path]) != 0) {
                moby_set_state(moby, GUARD_WAITS_AT_PATH_END, -1);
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
            if (path_follow_nodes_pal(moby, g_paths_l13[vars->walk_path]) != 0) {
                moby_set_state(moby, GUARD_WAITS_AT_PATH_END, -1);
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
    case GUARD_WAITS_AT_PATH_END: {
        LevelPath *path;
        float start_distance;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path = g_paths_l13[vars->walk_path];
            start_distance = vec_distance_xy(moby->position, path->points);
            if (vec_distance_xy(moby->position, (int *)((u8 *)path + (path->count) * 16)) < start_distance) {
                path_set_follower_nodes(moby, g_paths_l13[vars->walk_path], 0, path->count - 1);
            } else {
                path_set_follower_nodes(moby, g_paths_l13[vars->walk_path], path->count - 1, 0);
            }
            moby_set_state(moby, GUARD_WALKS, -1);
            if (moby->next_seq != 3) {
                anim_start_blended_pal(moby, 3, 0, 0x11);
            }
        }
        break;
    }
    case GUARD_PATROLS:
        if (path_follow_nodes_pal(moby, g_paths_l13[vars->patrol_path]) != 0) {
            vars->has_noticed = 1;
            moby_set_state(moby, GUARD_ENDS_PATROL, -1);
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 8);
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
                anim_start_blended_pal(moby, 0x15, 0, 8);
            }
            moby_set_state(moby, GUARD_STANDS, -1);
        }
        break;
    case GUARD_FOLLOWS_SHIELD: {
        Moby *other_moby;
        if (path_check_entry_for_moby_pal(moby, vars->shield_path) != 0) {
            if (moby->next_seq != 0x15) {
                anim_start_blended_pal(moby, 0x15, 0, 8);
            }
            moby_set_state(moby, GUARD_WAITS_BEHIND_SHIELD, -1);
        }
        other_moby = &g_moby_pool_start_l13[vars->shield_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED
            || FastDiffRots(moby->rot[2],
                             fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                           vars->aim.position[1] - moby->position[1])) > DEG(100)) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
            if (vars->charges != 0) {
                moby_set_state(moby, GUARD_CHARGES, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
            }
        }
        break;
    }
    case GUARD_CHARGES:
        moby_turn_toward_target_and_step_pal(moby, vars->aim.position, vars->charge_angle * DEG(1));
        if (moby->state_time >= 0x65) {
            if (math_random_int_below(0xA) == 1) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            }
        }
        break;
    case GUARD_FOLLOWS_LEAVE_PATH: {
        s32 r;
        if (vars->on_curved_ground != 0) {
            r = AdvancePathWaypoint_pal(moby, g_paths_l13[vars->leave_path]);
        } else {
            r = path_follow_nodes_pal(moby, g_paths_l13[vars->leave_path]);
        }
        if (r != 0 || vec_distance_xy(moby->position, vars->aim.moby->position) < 8.0f) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
        }
        break;
    }
    case GUARD_RUNS_TO_ATTACK_POINT: {
        s32 i;
        s32 j;
        if (moby_enters_state(moby) != 0 && vars->on_vehicle != 0) {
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
            creature_move_along_ground_pal(moby, scratch_mtx);
        } else {
            moby_turn_toward_target_l01_pal(moby, scratch_mtx);
        }
        if (vars->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, scratch_mtx) < 0.9f) {
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 0xC);
                }
            }
        } else if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 0xC);
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(moby, GUARD_SHOOTS_FROM_VEHICLE, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended_pal(moby, 0x11, 0, 0x11);
                }
            }
        }
        break;
    }
    case GUARD_RUNS_BACK:
        vec_copy(scratch_mtx, vars->start_position);
        if (vars->on_curved_ground != 0) {
            creature_move_along_ground_pal(moby, scratch_mtx);
        } else {
            moby_turn_toward_target_l01_pal(moby, scratch_mtx);
        }
        if (vars->on_curved_ground != 0) {
            if (vec_distance_xy(moby->position, scratch_mtx) < 0.9f) {
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 0xC);
                }
            }
        } else if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 0xC);
            }
            if (vars->on_vehicle != 0) {
                moby_set_state(moby, GUARD_SHOOTS_FROM_VEHICLE, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended_pal(moby, 0x11, 0, 0x11);
                }
            }
        }
        break;
    case GUARD_WAITS_BEHIND_SHIELD: {
        Moby *other_moby;
        Moby *hit_moby;
        other_moby = &g_moby_pool_start_l13[vars->shield_moby];
        if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 8);
            }
            moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
            if (vars->charges != 0) {
                moby_set_state(moby, GUARD_CHARGES, GUARD_FIGHTS);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
                }
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(2880))));
            }
        } else {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            if (CollLine(scratch_mtx, vars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            } else {
                hit_moby = g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY
                                 || hit_moby == vars->aim.moby)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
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
                anim_start_blended_pal(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, -1);
        }
        break;
    case GUARD_FOLLOWS_ATTACK_PATH:
        if (vars->on_curved_ground != 0) {
            if (AdvancePathWaypoint_pal(moby, g_paths_l13[vars->attack_path]) != 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS, GUARD_FIGHTS);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
                vars->attack_path = -1;
            }
        } else if (path_follow_nodes_pal(moby, g_paths_l13[vars->attack_path]) != 0
                   || vec_distance_xy(moby->position, vars->aim.moby->position) < 8.0f) {
            moby_set_state(moby, GUARD_ENDS_SHOTS, GUARD_FIGHTS);
            if (moby->next_seq != 6) {
                anim_start_blended_pal(moby, 6, 0, 8);
            }
            vars->attack_path = -1;
        }
        break;
    case GUARD_WAITS_KNEELING: {
        Moby *hit_moby;
        moby_transform_joint_to_world(moby, 0, scratch_mtx);
        FastVecSub(&scratch_mtx[4], vars->aim.position, scratch_mtx);
        vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PAL_SPEED(PER_SEC(40)));
        if (CollLine(scratch_mtx, vars->aim.position, 0, moby, 0) == 0) {
            if (moby->next_seq != 5) {
                anim_start_blended_pal(moby, 5, 0, 1);
            }
            moby_set_state(moby, GUARD_SHOOTS, -1);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            }
        } else {
            hit_moby = g_collision_hit_l13.moby;
            if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == vars->aim.moby
                             || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY || hit_moby->oclass == MOBY_CLASS_EXPLODING_ENEMY
                             || hit_moby->oclass == MOBY_CLASS_CRATE || hit_moby->oclass == MOBY_CLASS_SNIVELAK_REMAINS
                             || hit_moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE || hit_moby->oclass == MOBY_CLASS_AMMO_CRATE)) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, PAL_FRAMES(math_random_int_below(0xF)));
                }
                moby_set_state(moby, GUARD_SHOOTS, -1);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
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
    case GUARD_SHOOTS_KNEELING:
        moby_turn_to_yaw(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (moby_anim_passes_pal(moby, 1.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], vars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PAL_SPEED(PER_SEC(40)));
            SpawnEA7Moby_pal(moby, &scratch_mtx[4], scratch_mtx, 0, vars->info.damage);
            vars->shots_fired++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shots_to_fire == vars->shots_fired) {
                s32 r;
                moby_set_state(moby, GUARD_ENDS_SHOTS, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 8);
                }
                r = math_random_int_below(4);
                vars->shots_fired = 0;
                vars->shots_to_fire = vars->min_shots + r;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, PAL_FRAMES(math_random_int_below(5) + 0xA));
                }
                moby_set_state(moby, GUARD_WAITS_KNEELING, -1);
            }
        }
        break;
    case GUARD_WAITS_TO_SHOOT: {
        Moby *hit_moby;
        if (moby->state_time >= 0x79) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], vars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PAL_SPEED(PER_SEC(40)));
            if (CollLine(scratch_mtx, vars->aim.position, 0, moby, 0) == 0) {
                if (moby->next_seq != 5) {
                    anim_start_blended_pal(moby, 5, 0, 1);
                }
                moby_set_state(moby, GUARD_SHOOTS, -1);
                if (vars->shoots_kneeling == 1) {
                    if (moby->next_seq != 0x13) {
                        anim_start_blended_pal(moby, 0x13, 0, 8);
                    }
                    moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                }
            } else {
                hit_moby = g_collision_hit_l13.moby;
                if (hit_moby != 0 && (hit_moby == g_hero.moby || hit_moby == vars->aim.moby
                                 || hit_moby->oclass == MOBY_CLASS_DECAYING_ENEMY || hit_moby->oclass == MOBY_CLASS_EXPLODING_ENEMY
                                 || hit_moby->oclass == MOBY_CLASS_CRATE || hit_moby->oclass == MOBY_CLASS_SNIVELAK_REMAINS
                                 || hit_moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE || hit_moby->oclass == MOBY_CLASS_AMMO_CRATE)) {
                    if (moby->next_seq != 5) {
                        anim_start_blended_pal(moby, 5, 0, PAL_FRAMES(math_random_int_below(0xF)));
                    }
                    moby_set_state(moby, GUARD_SHOOTS, -1);
                    if (vars->shoots_kneeling == 1) {
                        if (moby->next_seq != 0x13) {
                            anim_start_blended_pal(moby, 0x13, 0, 8);
                        }
                        moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
                    }
                }
            }
        }
        break;
    }
    case GUARD_SHOOTS:
        moby_turn_to_yaw(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (moby_anim_passes_pal(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], vars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PAL_SPEED(PER_SEC(40)));
            SpawnEA7Moby_pal(moby, &scratch_mtx[4], scratch_mtx, 0, vars->info.damage);
            vars->shots_fired++;
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shots_to_fire == vars->shots_fired) {
                moby_set_state(moby, GUARD_ENDS_SHOTS, -1);
                if (moby->next_seq != 6) {
                    anim_start_blended_pal(moby, 6, 0, 8);
                }
                if (math_random_int_below(2) == 1) {
                    vars->shots_to_fire = vars->min_shots + math_random_int_below(4);
                }
                vars->shots_fired = 0;
            } else {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, PAL_FRAMES(math_random_int_below(5) + 0xA));
                }
                moby_set_state(moby, GUARD_WAITS_TO_SHOOT, -1);
            }
        }
        break;
    case GUARD_SHOOTS_FROM_VEHICLE:
        moby_turn_to_yaw(moby, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                             vars->aim.moby->position[1] - moby->position[1]));
        if (vars->on_curved_ground != 0) {
            moby_turn_toward_hero_pal(moby);
        }
        if (moby_anim_passes_pal(moby, 3.0f) != 0) {
            moby_transform_joint_to_world(moby, 0, scratch_mtx);
            FastVecSub(&scratch_mtx[4], vars->aim.position, scratch_mtx);
            vec_scale_to_length(&scratch_mtx[4], &scratch_mtx[4], PAL_SPEED(PER_SEC(40)));
            SpawnEA7Moby_pal(moby, &scratch_mtx[4], scratch_mtx, 0, vars->info.damage);
            vars->shots_fired++;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && vars->shots_to_fire == vars->shots_fired) {
            moby_set_state(moby, GUARD_ENDS_SHOTS, -1);
            if (moby->next_seq != 6) {
                anim_start_blended_pal(moby, 6, 0, 0x11);
            }
            if (math_random_int_below(2) == 1) {
                vars->shots_to_fire = vars->min_shots + math_random_int_below(4);
            }
            vars->shots_fired = 0;
        }
        break;
    case GUARD_RUNS_TO_WARN_POINT:
        *(VecQuad *)scratch_mtx = ((L13Cam *)g_cuboids_l13)[vars->warn_point].point;
        moby_turn_toward_target_l01_pal(moby, scratch_mtx);
        if (vec_distance_xy(moby->position, scratch_mtx) < 0.5f) {
            vars->has_noticed = 1;
            moby_set_state(moby, GUARD_SHOOTS_KNEELING, GUARD_FIGHTS);
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 0xC);
            }
        }
        break;
    case GUARD_ENDS_SHOTS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0xE) {
                anim_start_blended_pal(moby, 0xE, 0, 8);
            }
            moby_set_state(moby, GUARD_WAITS_TO_SHOOT, GUARD_FIGHTS);
            if (vars->shoots_kneeling == 1) {
                if (moby->next_seq != 0xE) {
                    anim_start_blended_pal(moby, 0xE, 0, 8);
                }
                moby_set_state(moby, GUARD_WAITS_KNEELING, GUARD_FIGHTS);
            }
            if (vars->on_vehicle != 0 && g_hero.motion.pos[2] - moby->position[2] > 6.0f) {
                moby_set_state(moby, GUARD_SHOOTS_FROM_VEHICLE, -1);
                if (moby->next_seq != 0x11) {
                    anim_start_blended_pal(moby, 0x11, 0, 0x11);
                }
            }
            if (vars->returns != 0 && vec_distance_xy(moby->position, vars->start_position) > 4.0f) {
                moby_set_state(moby, GUARD_RUNS_BACK, -1);
                if (moby->next_seq != 0xD) {
                    anim_start_blended_pal(moby, 0xD, 0, 8);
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

/* Sets up a guard on its first frame from its path and settings, then keeps its ground check
 * and aim targets up to date; returns 1 when the guard is gone. (PAL) */
int guard_init_check_pal(Moby *obj) {
    GuardVars *vars = obj->pvars;
    if (!obj->state) {
        qcopy(vars->start_position,obj->position);
        vars->info.aim_height=1.25f;
        if (math_random_int_below(2)) obj->flags|=MOBY_MIRRORED;
        vars->shots_to_fire=vars->min_shots+math_random_int_below(2);
        vars->reaction.state=0x1a; vars->reaction.behavior=4;
        vars->reaction.bounce=0.15f; vars->reaction.air_anim=12;
        vars->shots_fired=0; vars->has_noticed=0;
        vars->reaction.height=vars->reaction.radius=0.5f;
        if (vars->area_path!=-1) vars->reaction.area_path=vars->area_path;
        if (!vars->info.max_health) { vars->info.max_health=1; vars->info.health=1.0f; }
        vars->move.arrive_distance=0.5f; vars->move.clearance=0.2f; vars->move.radius=0.825f;
        vars->move.max_step_down=vars->move.max_step_up=0.75f;
        vars->move.max_slope=DEG(90); vars->move.walk_angle=DEG(30);
        if (vars->on_curved_ground) {
            vars->move.flags|=4; vars->move.max_step_down=vars->move.max_step_up=0.7f;
            obj->flags|=MOBY_OWN_MATRIX; vars->move.max_slope=DEG(720);
            vars->move.flags|=1;
        }
        if (vars->on_vehicle) { vars->move.flags|=5; vars->move.radius=0; vars->reaction.min_height=97.5f; }
        moby_set_controller_speed_limits(obj,0.0048f,0.120000005f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        moby_set_state(obj, GUARD_STANDS, GUARD_CALM);
        if (obj->next_seq!=21) anim_start_blended_pal(obj,21,0,0);
        if (vars->walk_path!=-1) {
            moby_set_state(obj, GUARD_WALKS, GUARD_CALM); if (obj->next_seq!=3) anim_start_blended_pal(obj,3,0,0);
            moby_set_controller_speed_limits(obj,PAL_ACCEL(PER_SEC_SQ(8)),PAL_SPEED(PER_SEC(4)),PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        }
        if (vars->is_hidden && vars->hiding_moby!=-1) moby_set_state(obj, GUARD_HIDDEN, GUARD_HIDES);
        if (vars->plays_rps) { moby_set_state(obj, GUARD_RPS_AGAIN, GUARD_CALM); if (obj->next_seq!=24) anim_start_blended_pal(obj,24,0,0); }
        if (vars->starts_absent) {
            obj->collision=0; obj->flags=(obj->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
            moby_set_state(obj, GUARD_STANDS, GUARD_ABSENT);
        }
        vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(12.0f); vars->info.is_living=1;
    }
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_l13.pos)<24.0f) { moby_update_ground_check(obj); obj->shadow_range=22; }
    if (moby_apply_damage_to_object_pal(obj,&vars->reaction.fade.timer,0)) guard_alert_nearby((u8 *)obj);
    vars->target_in_warn_area=weapon_select_aim_target(obj,vars->warn_area,0.0f,0.0f,0,0);
    vars->target_in_patrol_area=weapon_select_aim_target(obj,vars->patrol_area,0.0f,0.0f,0,0);
    vars->target_in_leave_area=weapon_select_aim_target(obj,vars->leave_area,0.0f,0.0f,0,0);
    vars->target_near=weapon_select_aim_target(obj,vars->near_area,vars->near_range,0.0f,0,0);
    vars->target_far=weapon_select_aim_target(obj,vars->far_area,vars->far_range,0.0f,0,0);
    if (obj->position[2]<89.0f || (vars->on_vehicle && obj->position[2]<98.0f)) {
        vars->info.health=0; SetDeathBits_pal(obj,0,3); return 1;
    }
    return 0;
}
