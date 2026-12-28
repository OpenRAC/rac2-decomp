#include "common.h"
#include "structs/vector.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/particles.h"

extern void SetDeathBits_kr(struct Moby *moby, int flags, int);
extern int moby_anim_passes_kr(struct Moby *moby, float mark);

extern void actor_init_and_check_hits(char *);
extern void actor_choose_idle_anim(char *);
extern LevelPath *g_paths_l06[];

extern void part_emit_spark_burst_remove(char *);
extern int actor_find_path_area_point(char *, char *);
extern int actor_steer_toward_goal(char *, char *, float, float, float, float);
extern CollisionHit g_collision_hit_l06;
extern void *g_child_slot_used[6];
extern void part_spawn_colored_burst(float *, int);
extern int coll_sweep_from_object(char *, void *, float, int, float, float, int, int, int);
extern void actor_aim_body_at_target(char *);

/* Updates the actor's alert mode, movement and attack animation states. */
void patrol_shooter_update_kr(Moby *moby)
{
    PatrolShooterVars *vars = moby->pvars;
    LevelPath *path_data;
    int hit_flags;
    float pos[4], target[4], direction[4];
    float frame, saved_w, ground_height;
    int i;

    actor_init_and_check_hits(moby);
    path_data = g_paths_l06[vars->path];
    switch (moby->behavior) {
    case PATROL_SHOOTER_IS_CALM:
        if (vars->sees_near == 1) {
            if (vars->is_startled) {
                vars->is_startled = 0;
                PlayMobySound(11, 0, moby);
            }
            actor_choose_idle_anim(moby);
            if (vars->has_ground) {
                vars->last_record = vars->start_record;
                vars->near_record = vars->far_record;
            }
        } else if (vars->was_hit) {
            actor_choose_idle_anim(moby);
        }
        break;
    case PATROL_SHOOTER_IS_ALERT:
        if (vars->sees_near == 1 || vars->sees_far == 1)
            actor_choose_idle_anim(moby);
        else if (vars->attack_delay == 0)
            moby->behavior = PATROL_SHOOTER_IS_CALM;
        vars->was_hit = 0;
        break;
    case PATROL_SHOOTER_FIGHTS:
        if (vars->sees_near != 1 && vars->sees_far != 1 && ((s8)moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (vars->path != -1)
                vars->path_point = path_data->count - 1;
            vars->alert_scale = 2.0f;
            moby_set_state(moby, PATROL_SHOOTER_STARTS_CHASE, PATROL_SHOOTER_PATROLS);
            vars->attack_delay = math_random_int_range(580, 600);
        }
        break;
    case PATROL_SHOOTER_WAS_HIT:
        hit_flags = moby_update_hit_reaction(moby, &vars->reaction.fade.timer);
        if (hit_flags & 1) {
            SetDeathBits_kr(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (hit_flags & 2) {
            if (vars->sees_near == 1 || vars->sees_far == 1) {
                if (FastDiffRots(moby->rot[2],
                        fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                    vars->aim.position[1] - moby->position[1])) < DEG(25)) {
                    moby_set_state(moby, PATROL_SHOOTER_SHOOTS, PATROL_SHOOTER_FIGHTS);
                    if (moby->next_seq != 9)
                        anim_start_blended(moby, 9, 0, 2);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(8.0f);
                } else {
                    moby_set_state(moby, PATROL_SHOOTER_NOTICES, PATROL_SHOOTER_FIGHTS);
                    if (moby->next_seq != 18)
                        anim_start_blended(moby, 18, 0, 10);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(24.0f);
                }
            } else {
                vars->attack_delay = math_random_int_range(580, 600);
                moby_set_state(moby, PATROL_SHOOTER_LOOKS_AROUND, PATROL_SHOOTER_IS_ALERT);
                if (moby->next_seq != 18)
                    anim_start_blended(moby, 18, 0, 20);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
        }
        break;
    case PATROL_SHOOTER_PATROLS:
        if (vars->alert_scale <= 0.0f) {
            vars->goal_yaw = math_random_angle();
            qcopy(vars->goal, vars->home);
            vars->timer = 270;
            moby_set_state(moby, PATROL_SHOOTER_WALKS, -1);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
            moby_set_state(moby, PATROL_SHOOTER_LOOKS_AROUND, PATROL_SHOOTER_IS_ALERT);
        }
        break;
    }
    switch (moby->state) {
    case PATROL_SHOOTER_STANDS:
        if (FastDecTimer(&vars->timer) && vars->is_alert == 0) {
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 20);
            vars->timer = math_random_int_range(900, 1200);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        } else if (((s8)moby->anim_flags & MOBY_ANIM_ENDED) && vars->is_alert == 0) {
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 5);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        }
        break;
    case PATROL_SHOOTER_GESTURES:
    case PATROL_SHOOTER_GESTURES_ALERT:
        break;
    case PATROL_SHOOTER_LOOKS_AROUND:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->goal_yaw = math_random_angle();
            actor_find_path_area_point(moby, vars);
            vars->timer = 270;
            moby_set_state(moby, PATROL_SHOOTER_WALKS, -1);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case PATROL_SHOOTER_WALKS:
        if (actor_steer_toward_goal(moby, vars->goal, vars->goal_yaw, 4.0f,
                              0.25f, vars->turn_speed) ||
            FastDecTimer(&vars->timer)) {
            moby_set_state(moby, PATROL_SHOOTER_LOOKS_AROUND, -1);
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 10);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        }
        break;
    case PATROL_SHOOTER_LANDS:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->state = PATROL_SHOOTER_NOTICES;
            if (moby->next_seq != 18)
                anim_start_blended(moby, 18, 0, 20);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
            vars->is_firing = 0;
        } else if (vars->is_guard) {
            frame = moby_get_anim_value(moby);
            if ((unsigned char)(s8)moby->seq == (unsigned char)(s8)moby->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = moby->position[3];
                pos[0] = FastCos(moby->rot[2]) * 0.16f;
                pos[1] = FastSin(moby->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(moby->position, pos, moby->position);
                ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
                moby->position[2] -= PER_SEC(10);
                if (moby->position[2] < ground_height)
                    moby->position[2] = ground_height;
                moby->position[3] = saved_w;
            }
            qcopy(pos, moby->position);
            pos[2] += 0.6f;
            target[0] = FastCos(moby->rot[2]);
            target[1] = FastSin(moby->rot[2]);
            target[2] = 0.0f;
            FastVecAdd(pos, target, pos);
        } else {
            frame = moby_get_anim_value(moby);
            if ((unsigned char)(s8)moby->seq == (unsigned char)(s8)moby->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = moby->position[3];
                pos[0] = FastCos(moby->rot[2]) * 0.16f;
                pos[1] = FastSin(moby->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(moby->position, pos, moby->position);
                moby->position[3] = saved_w;
            }
            qcopy(pos, moby->position);
            pos[2] += 0.6f;
            target[0] = FastCos(moby->rot[2]);
            target[1] = FastSin(moby->rot[2]);
            target[2] = 0.0f;
            FastVecAdd(pos, target, pos);
            if (coll_test_point(pos, 0, moby, 0.5f)) {
                Moby *hit_moby = g_collision_hit_l06.moby;
                if (hit_moby && hit_moby->oclass == MOBY_CLASS_WAKE_ACTORS_TRIGGER)
                    part_emit_spark_burst_remove(hit_moby);
            }
        }
        break;
    case PATROL_SHOOTER_WAKES:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, PATROL_SHOOTER_NOTICES, PATROL_SHOOTER_FIGHTS);
            if (moby->next_seq != 18)
                anim_start_blended(moby, 18, 0, 20);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case PATROL_SHOOTER_FOLLOWS_PATH:
        if (vars->path != -1) {
            Vec4A *waypoint = &path_data->points[vars->path_point];
            actor_steer_toward_goal(moby, waypoint,
                fast_arc_tan(vars->aim.position[0] - moby->position[0],
                            vars->aim.position[1] - moby->position[1]),
                8.0f, 0.25f, 0.0f);
            if (vec_distance_xy(moby->position, &path_data->points[vars->path_point]) < 1.5f)
                ++vars->path_point;
            {
                int count = path_data->count;
                if (vars->path_point >= count) {
                    vars->is_firing = 0;
                    vars->path_point = count - 1;
                    if (FastDiffRots(moby->rot[2],
                        fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                    vars->aim.position[1] - moby->position[1])) < DEG(25)) {
                        qcopy(vars->home, moby->position);
                        moby_set_state(moby, PATROL_SHOOTER_CHASES, -1);
                        if (moby->next_seq != 21)
                            anim_start_blended(moby, 21, 0, 16);
                        vars->info.look_range = FloatToInt(20.0f);
                        vars->info.look_height = FloatToInt(8.0f);
                    }
                }
            }
        } else {
            moby_set_state(moby, PATROL_SHOOTER_NOTICES, -1);
        }
        break;
    case PATROL_SHOOTER_NOTICES:
        if (moby->state_time < 2)
            vars->turn_speed = math_random_signed_float_range(10.0f, 25.0f) * DEG(1);
        if (actor_steer_toward_goal(moby, vars->aim.position,
            fast_arc_tan(vars->aim.position[0] - moby->position[0],
                        vars->aim.position[1] - moby->position[1]),
            8.0f, 16.0f, vars->turn_speed)) {
            if (FastDiffRots(moby->rot[2],
                fast_arc_tan(vars->aim.position[0] - moby->position[0],
                            vars->aim.position[1] - moby->position[1])) < DEG(25)) {
                moby_set_state(moby, PATROL_SHOOTER_CHASES, -1);
                if (moby->next_seq != 21)
                    anim_start_blended(moby, 21, 0, 16);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case PATROL_SHOOTER_CHASES:
        actor_steer_toward_goal(moby, moby->position,
            fast_arc_tan(vars->aim.position[0] - moby->position[0],
                        vars->aim.position[1] - moby->position[1]),
            6.0f, 6.0f, 0.0f);
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, vars->aim.position) < 3.0f) {
                moby_set_state(moby, PATROL_SHOOTER_HITS, -1);
                if (moby->next_seq != 13)
                    anim_start_blended(moby, 13, 10, 20);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            } else {
                moby_set_state(moby, PATROL_SHOOTER_SHOOTS, -1);
                if (moby->next_seq != 9)
                    anim_start_blended(moby, 9, 0, 2);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case PATROL_SHOOTER_SHOOTS:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, PATROL_SHOOTER_PAUSES, -1);
            if (moby->next_seq != 10)
                anim_start_blended(moby, 10, 0, math_random_int_range(10, 30));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        } else if (moby_anim_passes_kr(moby, 2.0f)) {
            moby_transform_joint_to_world(moby, 0, pos);
            qcopy(target, vars->aim.position);
            FastVecSub(direction, target, pos);
            vec_scale_to_length(direction, direction, PER_SEC(10));
            vars->child_slot = -1;
            for (i = 0; i < 6; i++) {
                if (!g_child_slot_used[i]) {
                    vars->child_slot = i;
                    break;
                }
            }
            if (vars->child_slot != -1) {
                part_spawn_colored_burst(pos, 10);
                moby_spawn_child_in_slot(moby, direction, pos, vars->child_slot,
                                  (float)vars->info.attack_damage[0]);
                vars->child_slot = -1;
            }
            vars->reaction.ignores_small = 0;
        }
        break;
    case PATROL_SHOOTER_HITS:
        frame = moby_get_anim_value(moby);
        if ((unsigned char)(s8)moby->seq == (unsigned char)(s8)moby->next_seq && frame >= 17.0f && frame <= 25.0f) {
            vars->reaction.ignores_small = 0;
            moby_transform_joint_to_world(moby, 0, pos);
            qcopy(target, moby->position);
            target[2] += 2.0f;
            lerp_vector(direction, pos, target, 0.5f);
            direction[3] = fast_vec_dist(direction, target) * 0.75f;
            coll_sweep_from_object(moby, direction, direction[3], 1, vars->distance, 1.0f, 0, 1, 0);
        } else if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, PATROL_SHOOTER_PAUSES, -1);
            if (moby->next_seq != 11)
                anim_start_blended(moby, 11, 0, math_random_int_range(10, 30));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case PATROL_SHOOTER_PAUSES:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            if ((unsigned char)(s8)moby->behavior == PATROL_SHOOTER_PATROLS) {
                vars->alert_scale -= 1.0f;
                moby_set_state(moby, PATROL_SHOOTER_STARTS_CHASE, -1);
            } else {
                moby_set_state(moby, PATROL_SHOOTER_NOTICES, -1);
                if (moby->next_seq != 18)
                    anim_start_blended(moby, 18, 0, 10);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
            if (vec_distance_xy(moby->position, vars->aim.position) < 16.0f) {
                if (FastDiffRots(moby->rot[2],
                    fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                vars->aim.position[1] - moby->position[1])) < DEG(25)) {
                    moby_set_state(moby, PATROL_SHOOTER_CHASES, -1);
                    if (moby->next_seq != 21)
                        anim_start_blended(moby, 21, 0, 16);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(8.0f);
                }
            }
        }
        break;
    case PATROL_SHOOTER_STARTS_CHASE:
        moby_set_state(moby, PATROL_SHOOTER_CHASES, -1);
        if (moby->next_seq != 21)
            anim_start_blended(moby, 21, 0, 16);
        vars->info.look_range = FloatToInt(20.0f);
        vars->info.look_height = FloatToInt(8.0f);
        break;
    }
    actor_aim_body_at_target(moby);
}
