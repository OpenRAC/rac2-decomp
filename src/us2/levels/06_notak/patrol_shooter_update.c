#include "common.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

extern int PlayMobySound(int, int, char *);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern int FloatToInt(float);
extern float fast_arc_tan(float, float);
extern float math_random_angle(void);
extern void actor_init_and_check_hits(char *);
extern void actor_choose_idle_anim(char *);
extern int math_random_int_range(int, int);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void SetDeathBits_us2(char *, int, int);
extern void part_queue_moby_for_glow(char *, int, int);
extern float FastDiffRots(float, float);
extern int *g_path_list[];

extern int FastDecTimer(char *);
extern void part_emit_spark_burst_remove(char *);
extern void FastVecAdd(char *, char *, char *);
extern void FastVecSub(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int actor_find_path_area_point(char *, char *);
extern int actor_steer_toward_goal(char *, char *, float, float, float, float);
extern float moby_get_anim_value(char *);
extern float FastCos(float);
extern float FastSin(float);
extern float coll_probe_ground_height_below(char *, int, float);
extern int coll_test_point(char *, int, char *, float);
extern char *g_hit_l06_result;
extern float vec_distance_xy(char *, char *);
extern float math_random_signed_float_range(float, float);
extern int math_is_value_within_step_us2(char *, float);
extern void *g_child_slot_used[6];
extern void part_spawn_colored_burst(float *, int);
extern char *moby_spawn_child_in_slot(char *, float *, float *, int, float);
extern void lerp_vector(void *, void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern int coll_sweep_from_object(char *, void *, int, int, int, int, float, float, float);
extern void actor_aim_body_at_target(char *);

/* Updates the actor's alert mode, movement and attack animation states. */
void patrol_shooter_update_us2(Moby *moby)
{
    PatrolShooterVars *vars = moby->pvars;
    int *path_data;
    int hit_flags;
    float pos[4], target[4], direction[4];
    float frame, saved_w, ground_height;
    int i;

    actor_init_and_check_hits(moby);
    path_data = g_path_list[vars->path];
    switch (moby->behavior) {
    case 0:
        if (vars->is_turning_left == 1) {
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
    case 1:
        if (vars->is_turning_left == 1 || vars->is_turning_right == 1)
            actor_choose_idle_anim(moby);
        else if (vars->attack_delay == 0)
            moby->behavior = 0;
        vars->was_hit = 0;
        break;
    case 2:
        if (vars->is_turning_left != 1 && vars->is_turning_right != 1 && ((s8)moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (vars->path != -1)
                vars->path_point = path_data[0] - 1;
            vars->alert_scale = 2.0f;
            moby_set_state(moby, 14, 4);
            vars->attack_delay = math_random_int_range(580, 600);
        }
        break;
    case 3:
        hit_flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
        if (hit_flags & 1) {
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (hit_flags & 2) {
            if (vars->is_turning_left == 1 || vars->is_turning_right == 1) {
                if (FastDiffRots(moby->rot[2],
                        fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                    vars->aim.position[1] - moby->position[1])) < 0.4363323450088501f) {
                    moby_set_state(moby, 11, 2);
                    if (moby->next_seq != 9)
                        anim_start_blended(moby, 9, 0, 2);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(8.0f);
                } else {
                    moby_set_state(moby, 9, 2);
                    if (moby->next_seq != 18)
                        anim_start_blended(moby, 18, 0, 10);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(24.0f);
                }
            } else {
                vars->attack_delay = math_random_int_range(580, 600);
                moby_set_state(moby, 5, 1);
                if (moby->next_seq != 18)
                    anim_start_blended(moby, 18, 0, 20);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
        }
        break;
    case 4:
        if (vars->alert_scale <= 0.0f) {
            vars->goal_yaw = math_random_angle();
            qcopy(vars->goal, vars->home);
            vars->timer = 270;
            moby_set_state(moby, 4, -1);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
            moby_set_state(moby, 5, 1);
        }
        break;
    }
    switch (moby->state) {
    case 1:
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
    case 2:
    case 3:
        break;
    case 5:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->goal_yaw = math_random_angle();
            actor_find_path_area_point(moby, vars);
            vars->timer = 270;
            moby_set_state(moby, 4, -1);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case 4:
        if (actor_steer_toward_goal(moby, vars->goal, vars->goal_yaw, 4.0f,
                              0.25f, vars->turn_speed) ||
            FastDecTimer(&vars->timer)) {
            moby_set_state(moby, 5, -1);
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 10);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        }
        break;
    case 7:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->state = 9;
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
                FastVecAdd(moby->position, (char *)pos, moby->position);
                ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
                moby->position[2] -= 0.1666666716337204f;
                if (moby->position[2] < ground_height)
                    moby->position[2] = ground_height;
                moby->position[3] = saved_w;
            }
            qcopy(pos, moby->position);
            pos[2] += 0.6f;
            target[0] = FastCos(moby->rot[2]);
            target[1] = FastSin(moby->rot[2]);
            target[2] = 0.0f;
            FastVecAdd((char *)pos, (char *)target, (char *)pos);
        } else {
            frame = moby_get_anim_value(moby);
            if ((unsigned char)(s8)moby->seq == (unsigned char)(s8)moby->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = moby->position[3];
                pos[0] = FastCos(moby->rot[2]) * 0.16f;
                pos[1] = FastSin(moby->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(moby->position, (char *)pos, moby->position);
                moby->position[3] = saved_w;
            }
            qcopy(pos, moby->position);
            pos[2] += 0.6f;
            target[0] = FastCos(moby->rot[2]);
            target[1] = FastSin(moby->rot[2]);
            target[2] = 0.0f;
            FastVecAdd((char *)pos, (char *)target, (char *)pos);
            if (coll_test_point((char *)pos, 0, moby, 0.5f)) {
                char *hit_moby = g_hit_l06_result;
                if (hit_moby && *(short *)(hit_moby + 0xAA) == 0xFDC /* moby class 4060 */)
                    part_emit_spark_burst_remove(hit_moby);
            }
        }
        break;
    case 6:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 9, 2);
            if (moby->next_seq != 18)
                anim_start_blended(moby, 18, 0, 20);
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case 8:
        if (vars->path != -1) {
            char *waypoint = (char *)(path_data + 4) + vars->path_point * 16;
            actor_steer_toward_goal(moby, waypoint,
                fast_arc_tan(vars->aim.position[0] - moby->position[0],
                            vars->aim.position[1] - moby->position[1]),
                8.0f, 0.25f, 0.0f);
            if (vec_distance_xy(moby->position, (char *)(path_data + 4) + vars->path_point * 16) < 1.5f)
                ++vars->path_point;
            {
                int count = path_data[0];
                if (vars->path_point >= count) {
                    vars->is_firing = 0;
                    vars->path_point = count - 1;
                    if (FastDiffRots(moby->rot[2],
                        fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                    vars->aim.position[1] - moby->position[1])) < 0.4363323450088501f) {
                        qcopy(vars->home, moby->position);
                        moby_set_state(moby, 10, -1);
                        if (moby->next_seq != 21)
                            anim_start_blended(moby, 21, 0, 16);
                        vars->info.look_range = FloatToInt(20.0f);
                        vars->info.look_height = FloatToInt(8.0f);
                    }
                }
            }
        } else {
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        if (moby->state_time < 2)
            vars->turn_speed = math_random_signed_float_range(10.0f, 25.0f) * 0.01745329424738884f;
        if (actor_steer_toward_goal(moby, vars->aim.position,
            fast_arc_tan(vars->aim.position[0] - moby->position[0],
                        vars->aim.position[1] - moby->position[1]),
            8.0f, 16.0f, vars->turn_speed)) {
            if (FastDiffRots(moby->rot[2],
                fast_arc_tan(vars->aim.position[0] - moby->position[0],
                            vars->aim.position[1] - moby->position[1])) < 0.4363323450088501f) {
                moby_set_state(moby, 10, -1);
                if (moby->next_seq != 21)
                    anim_start_blended(moby, 21, 0, 16);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case 10:
        actor_steer_toward_goal(moby, moby->position,
            fast_arc_tan(vars->aim.position[0] - moby->position[0],
                        vars->aim.position[1] - moby->position[1]),
            6.0f, 6.0f, 0.0f);
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, vars->aim.position) < 3.0f) {
                moby_set_state(moby, 12, -1);
                if (moby->next_seq != 13)
                    anim_start_blended(moby, 13, 10, 20);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            } else {
                moby_set_state(moby, 11, -1);
                if (moby->next_seq != 9)
                    anim_start_blended(moby, 9, 0, 2);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case 11:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 13, -1);
            if (moby->next_seq != 10)
                anim_start_blended(moby, 10, 0, math_random_int_range(10, 30));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(8.0f);
        } else if (math_is_value_within_step_us2(moby, 2.0f)) {
            moby_transform_joint_to_world(moby, 0, pos);
            qcopy(target, vars->aim.position);
            FastVecSub((char *)direction, (char *)target, (char *)pos);
            vec_scale_to_length((char *)direction, (char *)direction, 0.1666666716337204f);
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
    case 12:
        frame = moby_get_anim_value(moby);
        if ((unsigned char)(s8)moby->seq == (unsigned char)(s8)moby->next_seq && frame >= 17.0f && frame <= 25.0f) {
            vars->reaction.ignores_small = 0;
            moby_transform_joint_to_world(moby, 0, pos);
            qcopy(target, moby->position);
            target[2] += 2.0f;
            lerp_vector(direction, pos, target, 0.5f);
            direction[3] = fast_vec_dist(direction, target) * 0.75f;
            coll_sweep_from_object(moby, direction, 1, 0, 1, 0, direction[3], vars->distance, 1.0f);
        } else if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 13, -1);
            if (moby->next_seq != 11)
                anim_start_blended(moby, 11, 0, math_random_int_range(10, 30));
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
        break;
    case 13:
        if ((s8)moby->anim_flags & MOBY_ANIM_ENDED) {
            if ((unsigned char)(s8)moby->behavior == 4) {
                vars->alert_scale -= 1.0f;
                moby_set_state(moby, 14, -1);
            } else {
                moby_set_state(moby, 9, -1);
                if (moby->next_seq != 18)
                    anim_start_blended(moby, 18, 0, 10);
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
            if (vec_distance_xy(moby->position, vars->aim.position) < 16.0f) {
                if (FastDiffRots(moby->rot[2],
                    fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                vars->aim.position[1] - moby->position[1])) < 0.4363323450088501f) {
                    moby_set_state(moby, 10, -1);
                    if (moby->next_seq != 21)
                        anim_start_blended(moby, 21, 0, 16);
                    vars->info.look_range = FloatToInt(20.0f);
                    vars->info.look_height = FloatToInt(8.0f);
                }
            }
        }
        break;
    case 14:
        moby_set_state(moby, 10, -1);
        if (moby->next_seq != 21)
            anim_start_blended(moby, 21, 0, 16);
        vars->info.look_range = FloatToInt(20.0f);
        vars->info.look_height = FloatToInt(8.0f);
        break;
    }
    actor_aim_body_at_target(moby);
}
