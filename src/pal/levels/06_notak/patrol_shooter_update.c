#include "common.h"
#include "structs/vector.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/particles.h"
/* patrol_shooter_update_pal, the PAL copy of patrol_shooter_update: the same C with its timers and animation
   lengths scaled to 50 Hz, and 0.1666667f becoming 0.20000002f. */
#include "moby_classes.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *, int, int, int);
extern void actor_init_and_check_hits_pal(char *);
extern void actor_choose_idle_anim_pal(char *);
extern void SetDeathBits_pal(char *, int, int);
extern LevelPath *g_paths_l06[];

extern void part_emit_spark_burst_remove_pal(char *);
extern int actor_find_path_area_point(char *, char *);
extern int actor_steer_toward_goal_pal(char *, char *, float, float, float, float);
extern CollisionHit g_collision_hit_l06;
extern int math_is_value_within_step_pal(char *, float);
extern void *g_child_slot_used[6];
extern void part_spawn_colored_burst_pal(float *, int);
extern char *moby_spawn_child_in_slot_pal(char *, float *, float *, int, float);
extern int coll_sweep_from_object(char *, void *, int, int, int, int, float, float, float);
extern void actor_aim_body_at_target_pal(char *);

/* Updates the actor's alert mode, movement and attack animation states. */
void patrol_shooter_update_pal(Moby *obj)
{
    PatrolShooterVars *vars = obj->pvars;
    LevelPath *path_data;
    int hit_flags;
    float pos[4], target[4], direction[4];
    float frame, saved_w, ground_height;
    int i;

    actor_init_and_check_hits_pal(obj);
    path_data = g_paths_l06[vars->path];
    switch (obj->behavior) {
    case PATROL_SHOOTER_IS_CALM:
        if (vars->sees_near == 1) {
            if (vars->is_startled) {
                vars->is_startled = 0;
                PlayMobySound(11, 0, obj);
            }
            actor_choose_idle_anim_pal(obj);
            if (vars->has_ground) {
                vars->last_record = vars->start_record;
                vars->near_record = vars->far_record;
            }
        } else if (vars->was_hit) {
            actor_choose_idle_anim_pal(obj);
        }
        break;
    case PATROL_SHOOTER_IS_ALERT:
        if (vars->sees_near == 1 || vars->sees_far == 1)
            actor_choose_idle_anim_pal(obj);
        else if (vars->attack_delay == 0)
            obj->behavior = PATROL_SHOOTER_IS_CALM;
        vars->was_hit = 0;
        break;
    case PATROL_SHOOTER_FIGHTS:
        if (vars->sees_near != 1 && vars->sees_far != 1 && ((s8)obj->anim_flags & MOBY_ANIM_ENDED)) {
            if (vars->path != -1)
                vars->path_point = path_data->count - 1;
            vars->alert_scale = 2.0f;
            moby_set_state(obj, PATROL_SHOOTER_STARTS_CHASE, PATROL_SHOOTER_PATROLS);
            vars->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
        }
        break;
    case PATROL_SHOOTER_WAS_HIT:
        hit_flags = moby_dispatch_action_by_kind(obj, &vars->reaction.fade.timer);
        if (hit_flags & 1) {
            SetDeathBits_pal(obj, 0, 3);
            part_queue_moby_for_glow(obj, 0, 0);
            return;
        }
        if (hit_flags & 2) {
            if (vars->sees_near == 1 || vars->sees_far == 1) {
                if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(vars->aim.position[0] - obj->position[0],
                                    vars->aim.position[1] - obj->position[1])) < DEG(25)) {
                    moby_set_state(obj, PATROL_SHOOTER_SHOOTS, PATROL_SHOOTER_FIGHTS);
                    if (obj->next_seq != 9)
                        anim_start_blended_pal(obj, 9, 0, 2);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(8.0f);
                } else {
                    moby_set_state(obj, PATROL_SHOOTER_NOTICES, PATROL_SHOOTER_FIGHTS);
                    if (obj->next_seq != 18)
                        anim_start_blended_pal(obj, 18, 0, 8);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(24.0f);
                }
            } else {
                vars->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
                moby_set_state(obj, PATROL_SHOOTER_LOOKS_AROUND, PATROL_SHOOTER_IS_ALERT);
                if (obj->next_seq != 18)
                    anim_start_blended_pal(obj, 18, 0, 17);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
        }
        break;
    case PATROL_SHOOTER_PATROLS:
        if (vars->alert_scale <= 0.0f) {
            vars->goal_yaw = math_random_angle();
            qcopy(vars->goal, vars->home);
            vars->timer = 225;
            moby_set_state(obj, PATROL_SHOOTER_WALKS, -1);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
            moby_set_state(obj, PATROL_SHOOTER_LOOKS_AROUND, PATROL_SHOOTER_IS_ALERT);
        }
        break;
    }
    switch (obj->state) {
    case PATROL_SHOOTER_STANDS:
        if (FastDecTimer(&vars->timer) && vars->is_alert == 0) {
            if (obj->next_seq != 2)
                anim_start_blended_pal(obj, 2, 0, 17);
            vars->timer = PAL_FRAMES(math_random_int_range(900, 1200));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        } else if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && vars->is_alert == 0) {
            if (obj->next_seq != 1)
                anim_start_blended_pal(obj, 1, 0, 4);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        }
        break;
    case PATROL_SHOOTER_GESTURES:
    case PATROL_SHOOTER_GESTURES_ALERT:
        break;
    case PATROL_SHOOTER_LOOKS_AROUND:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            vars->goal_yaw = math_random_angle();
            actor_find_path_area_point(obj, vars);
            vars->timer = 225;
            moby_set_state(obj, PATROL_SHOOTER_WALKS, -1);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case PATROL_SHOOTER_WALKS:
        if (actor_steer_toward_goal_pal(obj, vars->goal, vars->goal_yaw, 4.0f,
                              0.25f, vars->turn_speed) ||
            FastDecTimer(&vars->timer)) {
            moby_set_state(obj, PATROL_SHOOTER_LOOKS_AROUND, -1);
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 8);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        }
        break;
    case PATROL_SHOOTER_LANDS:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            obj->state = PATROL_SHOOTER_NOTICES;
            if (obj->next_seq != 18)
                anim_start_blended_pal(obj, 18, 0, 17);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
            vars->is_firing = 0;
        } else if (vars->is_guard) {
            frame = moby_get_anim_value(obj);
            if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = obj->position[3];
                pos[0] = FastCos(obj->rot[2]) * 0.16f;
                pos[1] = FastSin(obj->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(obj->position, pos, obj->position);
                ground_height = coll_probe_ground_height_below(obj->position, 0, 0.5f);
                obj->position[2] -= PAL_SPEED(PER_SEC(10));
                if (obj->position[2] < ground_height)
                    obj->position[2] = ground_height;
                obj->position[3] = saved_w;
            }
            qcopy(pos, obj->position);
            pos[2] += 0.6f;
            target[0] = FastCos(obj->rot[2]);
            target[1] = FastSin(obj->rot[2]);
            target[2] = 0.0f;
            FastVecAdd(pos, target, pos);
        } else {
            frame = moby_get_anim_value(obj);
            if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = obj->position[3];
                pos[0] = FastCos(obj->rot[2]) * 0.16f;
                pos[1] = FastSin(obj->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(obj->position, pos, obj->position);
                obj->position[3] = saved_w;
            }
            qcopy(pos, obj->position);
            pos[2] += 0.6f;
            target[0] = FastCos(obj->rot[2]);
            target[1] = FastSin(obj->rot[2]);
            target[2] = 0.0f;
            FastVecAdd(pos, target, pos);
            if (coll_test_point(pos, 0, obj, 0.5f)) {
                Moby *hit_moby = g_collision_hit_l06.moby;
                if (hit_moby && hit_moby->oclass == MOBY_CLASS_WAKE_ACTORS_TRIGGER)
                    part_emit_spark_burst_remove_pal(hit_moby);
            }
        }
        break;
    case PATROL_SHOOTER_WAKES:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, PATROL_SHOOTER_NOTICES, PATROL_SHOOTER_FIGHTS);
            if (obj->next_seq != 18)
                anim_start_blended_pal(obj, 18, 0, 17);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case PATROL_SHOOTER_FOLLOWS_PATH:
        if (vars->path != -1) {
            Vec4A *waypoint = &path_data->points[vars->path_point];
            actor_steer_toward_goal_pal(obj, waypoint,
                fast_arc_tan(vars->aim.position[0] - obj->position[0],
                            vars->aim.position[1] - obj->position[1]),
                8.0f, 0.25f, 0.0f);
            if (vec_distance_xy(obj->position, &path_data->points[vars->path_point]) < 1.5f)
                ++vars->path_point;
            {
                int count = path_data->count;
                if (vars->path_point >= count) {
                    vars->is_firing = 0;
                    vars->path_point = count - 1;
                    if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(vars->aim.position[0] - obj->position[0],
                                    vars->aim.position[1] - obj->position[1])) < DEG(25)) {
                        qcopy(vars->home, obj->position);
                        moby_set_state(obj, PATROL_SHOOTER_CHASES, -1);
                        if (obj->next_seq != 21)
                            anim_start_blended_pal(obj, 21, 0, 13);
                        vars->info.look_range = FloatToInt(20.0f);
                        vars->info.look_height = FloatToInt(8.0f);
                    }
                }
            }
        } else {
            moby_set_state(obj, PATROL_SHOOTER_NOTICES, -1);
        }
        break;
    case PATROL_SHOOTER_NOTICES:
        if (obj->state_time < 2)
            vars->turn_speed = math_random_signed_float_range(10.0f, 25.0f) * DEG(1);
        if (actor_steer_toward_goal_pal(obj, vars->aim.position,
            fast_arc_tan(vars->aim.position[0] - obj->position[0],
                        vars->aim.position[1] - obj->position[1]),
            8.0f, 16.0f, vars->turn_speed)) {
            if (FastDiffRots(obj->rot[2],
                fast_arc_tan(vars->aim.position[0] - obj->position[0],
                            vars->aim.position[1] - obj->position[1])) < DEG(25)) {
                moby_set_state(obj, PATROL_SHOOTER_CHASES, -1);
                if (obj->next_seq != 21)
                    anim_start_blended_pal(obj, 21, 0, 13);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case PATROL_SHOOTER_CHASES:
        actor_steer_toward_goal_pal(obj, obj->position,
            fast_arc_tan(vars->aim.position[0] - obj->position[0],
                        vars->aim.position[1] - obj->position[1]),
            6.0f, 6.0f, 0.0f);
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, vars->aim.position) < 3.0f) {
                moby_set_state(obj, PATROL_SHOOTER_HITS, -1);
                if (obj->next_seq != 13)
                    anim_start_blended_pal(obj, 13, 10, 17);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            } else {
                moby_set_state(obj, PATROL_SHOOTER_SHOOTS, -1);
                if (obj->next_seq != 9)
                    anim_start_blended_pal(obj, 9, 0, 2);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case PATROL_SHOOTER_SHOOTS:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, PATROL_SHOOTER_PAUSES, -1);
            if (obj->next_seq != 10)
                anim_start_blended_pal(obj, 10, 0, PAL_FRAMES(math_random_int_range(10, 30)));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        } else if (math_is_value_within_step_pal(obj, 2.0f)) {
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, vars->aim.position);
            FastVecSub(direction, target, pos);
            vec_scale_to_length(direction, direction, PAL_SPEED(PER_SEC(10)));
            vars->child_slot = -1;
            for (i = 0; i < 6; i++) {
                if (!g_child_slot_used[i]) {
                    vars->child_slot = i;
                    break;
                }
            }
            if (vars->child_slot != -1) {
                part_spawn_colored_burst_pal(pos, 10);
                moby_spawn_child_in_slot_pal(obj, direction, pos, vars->child_slot,
                                  (float)vars->info.attack_damage[0]);
                vars->child_slot = -1;
            }
            vars->reaction.ignores_small = 0;
        }
        break;
    case PATROL_SHOOTER_HITS:
        frame = moby_get_anim_value(obj);
        if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq && frame >= 17.0f && frame <= 25.0f) {
            vars->reaction.ignores_small = 0;
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, obj->position);
            target[2] += 2.0f;
            lerp_vector(direction, pos, target, 0.5f);
            direction[3] = fast_vec_dist(direction, target) * 0.75f;
            coll_sweep_from_object(obj, direction, 1, 0, 1, 0, direction[3], vars->distance, 1.0f);
        } else if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, PATROL_SHOOTER_PAUSES, -1);
            if (obj->next_seq != 11)
                anim_start_blended_pal(obj, 11, 0, PAL_FRAMES(math_random_int_range(10, 30)));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case PATROL_SHOOTER_PAUSES:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if ((unsigned char)(s8)obj->behavior == PATROL_SHOOTER_PATROLS) {
                vars->alert_scale -= 1.0f;
                moby_set_state(obj, PATROL_SHOOTER_STARTS_CHASE, -1);
            } else {
                moby_set_state(obj, PATROL_SHOOTER_NOTICES, -1);
                if (obj->next_seq != 18)
                    anim_start_blended_pal(obj, 18, 0, 8);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
            if (vec_distance_xy(obj->position, vars->aim.position) < 16.0f) {
                if (FastDiffRots(obj->rot[2],
                    fast_arc_tan(vars->aim.position[0] - obj->position[0],
                                vars->aim.position[1] - obj->position[1])) < DEG(25)) {
                    moby_set_state(obj, PATROL_SHOOTER_CHASES, -1);
                    if (obj->next_seq != 21)
                        anim_start_blended_pal(obj, 21, 0, 13);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(8.0f);
                }
            }
        }
        break;
    case PATROL_SHOOTER_STARTS_CHASE:
        moby_set_state(obj, PATROL_SHOOTER_CHASES, -1);
        if (obj->next_seq != 21)
            anim_start_blended_pal(obj, 21, 0, 13);
        vars->info.look_range = FloatToInt(20.0f);
        vars->info.look_height = FloatToInt(8.0f);
        break;
    }
    actor_aim_body_at_target_pal(obj);
}
