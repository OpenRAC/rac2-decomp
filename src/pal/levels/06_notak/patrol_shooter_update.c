#include "names.h"
/* func_PAL_L06_00422184, the PAL copy of func_L06_0041DED8: the same C with its timers and animation
   lengths scaled to 50 Hz, and 0.1666667f becoming 0.20000002f. */
#include "common.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

extern int PlayMobySound(int, int, char *);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern int FloatToInt(float);
extern float fast_arc_tan(float, float);
extern float math_random_angle(void);
extern void actor_init_and_check_hits_pal(char *);
extern void actor_choose_idle_anim_pal(char *);
extern int math_random_int_range(int, int);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void SetDeathBits_pal(char *, int, int);
extern void func_L06_004294A0(char *, int, int);
extern float FastDiffRots(float, float);
extern int *g_path_list[];

extern int FastDecTimer(char *);
extern void part_emit_spark_burst_remove_pal(char *);
extern void FastVecAdd(char *, char *, char *);
extern void FastVecSub(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int actor_find_path_area_point(char *, char *);
extern int actor_steer_toward_goal_pal(char *, char *, float, float, float, float);
extern float moby_get_anim_value(char *);
extern float FastCos(float);
extern float FastSin(float);
extern float coll_probe_ground_height_below(char *, int, float);
extern int coll_test_point(char *, int, char *, float);
extern char *g_hit_l06_result;
extern float vec_distance_xy(char *, char *);
extern float math_random_signed_float_range(float, float);
extern int math_is_value_within_step_pal(char *, float);
extern void *g_child_slot_used[6];
extern void part_spawn_colored_burst_pal(float *, int);
extern char *moby_spawn_child_in_slot_pal(char *, float *, float *, int, float);
extern void lerp_vector(void *, void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern int coll_sweep_from_object(char *, void *, int, int, int, int, float, float, float);
extern void actor_aim_body_at_target_pal(char *);

/* Updates the actor's alert mode, movement and attack animation states. */
void patrol_shooter_update_pal(Moby *obj)
{
    PatrolShooterVars *state = obj->pvars;
    int *sequence;
    int hit;
    float pos[4], target[4], direction[4];
    float frame, saved_w, ground;
    int i;

    actor_init_and_check_hits_pal(obj);
    sequence = g_path_list[state->path];
    switch (obj->behavior) {
    case 0:
        if (state->is_turning_left == 1) {
            if (state->is_startled) {
                state->is_startled = 0;
                PlayMobySound(11, 0, obj);
            }
            actor_choose_idle_anim_pal(obj);
            if (state->has_ground) {
                state->last_record = state->start_record;
                state->near_record = state->far_record;
            }
        } else if (state->was_hit) {
            actor_choose_idle_anim_pal(obj);
        }
        break;
    case 1:
        if (state->is_turning_left == 1 || state->is_turning_right == 1)
            actor_choose_idle_anim_pal(obj);
        else if (state->attack_delay == 0)
            obj->behavior = 0;
        state->was_hit = 0;
        break;
    case 2:
        if (state->is_turning_left != 1 && state->is_turning_right != 1 && ((s8)obj->anim_flags & MOBY_ANIM_ENDED)) {
            if (state->path != -1)
                state->path_point = sequence[0] - 1;
            state->alert_scale = 2.0f;
            moby_set_state(obj, 14, 4);
            state->attack_delay = (math_random_int_range(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        hit = moby_dispatch_action_by_kind(obj, &state->reaction.fade.timer);
        if (hit & 1) {
            SetDeathBits_pal(obj, 0, 3);
            func_L06_004294A0(obj, 0, 0);
            return;
        }
        if (hit & 2) {
            if (state->is_turning_left == 1 || state->is_turning_right == 1) {
                if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(state->aim.position[0] - obj->position[0],
                                    state->aim.position[1] - obj->position[1])) < 0.4363323450088501f) {
                    moby_set_state(obj, 11, 2);
                    if (obj->next_seq != 9)
                        anim_start_blended_pal(obj, 9, 0, 2);
                    state->info.look_range = FloatToInt(20.0f);
                    state->info.look_height = FloatToInt(8.0f);
                } else {
                    moby_set_state(obj, 9, 2);
                    if (obj->next_seq != 18)
                        anim_start_blended_pal(obj, 18, 0, 8);
                    state->info.look_range = FloatToInt(20.0f);
                    state->info.look_height = FloatToInt(24.0f);
                }
            } else {
                state->attack_delay = (math_random_int_range(580, 600) * 5 + 2) / 6;
                moby_set_state(obj, 5, 1);
                if (obj->next_seq != 18)
                    anim_start_blended_pal(obj, 18, 0, 17);
                state->info.look_range = FloatToInt(20.0f);
                state->info.look_height = FloatToInt(24.0f);
            }
        }
        break;
    case 4:
        if (state->alert_scale <= 0.0f) {
            state->goal_yaw = math_random_angle();
            qcopy(state->goal, state->home);
            state->timer = 225;
            moby_set_state(obj, 4, -1);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
            moby_set_state(obj, 5, 1);
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (FastDecTimer(&state->timer) && state->is_alert == 0) {
            if (obj->next_seq != 2)
                anim_start_blended_pal(obj, 2, 0, 17);
            state->timer = (math_random_int_range(900, 1200) * 5 + 2) / 6;
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        } else if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && state->is_alert == 0) {
            if (obj->next_seq != 1)
                anim_start_blended_pal(obj, 1, 0, 4);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(8.0f);
        }
        break;
    case 2:
    case 3:
        break;
    case 5:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            state->goal_yaw = math_random_angle();
            actor_find_path_area_point(obj, state);
            state->timer = 225;
            moby_set_state(obj, 4, -1);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        }
        break;
    case 4:
        if (actor_steer_toward_goal_pal(obj, state->goal, state->goal_yaw, 4.0f,
                              0.25f, state->turn_speed) ||
            FastDecTimer(&state->timer)) {
            moby_set_state(obj, 5, -1);
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 8);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(8.0f);
        }
        break;
    case 7:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            obj->state = 9;
            if (obj->next_seq != 18)
                anim_start_blended_pal(obj, 18, 0, 17);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
            state->is_firing = 0;
        } else if (state->is_guard) {
            frame = moby_get_anim_value(obj);
            if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = obj->position[3];
                pos[0] = FastCos(obj->rot[2]) * 0.16f;
                pos[1] = FastSin(obj->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(obj->position, (char *)pos, obj->position);
                ground = coll_probe_ground_height_below(obj->position, 0, 0.5f);
                obj->position[2] -= 0.20000002f;
                if (obj->position[2] < ground)
                    obj->position[2] = ground;
                obj->position[3] = saved_w;
            }
            qcopy(pos, obj->position);
            pos[2] += 0.6f;
            target[0] = FastCos(obj->rot[2]);
            target[1] = FastSin(obj->rot[2]);
            target[2] = 0.0f;
            FastVecAdd((char *)pos, (char *)target, (char *)pos);
        } else {
            frame = moby_get_anim_value(obj);
            if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = obj->position[3];
                pos[0] = FastCos(obj->rot[2]) * 0.16f;
                pos[1] = FastSin(obj->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(obj->position, (char *)pos, obj->position);
                obj->position[3] = saved_w;
            }
            qcopy(pos, obj->position);
            pos[2] += 0.6f;
            target[0] = FastCos(obj->rot[2]);
            target[1] = FastSin(obj->rot[2]);
            target[2] = 0.0f;
            FastVecAdd((char *)pos, (char *)target, (char *)pos);
            if (coll_test_point((char *)pos, 0, obj, 0.5f)) {
                char *hit_obj = g_hit_l06_result;
                if (hit_obj && *(short *)(hit_obj + 0xAA) == 0xFDC)
                    part_emit_spark_burst_remove_pal(hit_obj);
            }
        }
        break;
    case 6:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 9, 2);
            if (obj->next_seq != 18)
                anim_start_blended_pal(obj, 18, 0, 17);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        }
        break;
    case 8:
        if (state->path != -1) {
            char *waypoint = (char *)(sequence + 4) + state->path_point * 16;
            actor_steer_toward_goal_pal(obj, waypoint,
                fast_arc_tan(state->aim.position[0] - obj->position[0],
                            state->aim.position[1] - obj->position[1]),
                8.0f, 0.25f, 0.0f);
            if (vec_distance_xy(obj->position, (char *)(sequence + 4) + state->path_point * 16) < 1.5f)
                ++state->path_point;
            {
                int count = sequence[0];
                if (state->path_point >= count) {
                    state->is_firing = 0;
                    state->path_point = count - 1;
                    if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(state->aim.position[0] - obj->position[0],
                                    state->aim.position[1] - obj->position[1])) < 0.4363323450088501f) {
                        qcopy(state->home, obj->position);
                        moby_set_state(obj, 10, -1);
                        if (obj->next_seq != 21)
                            anim_start_blended_pal(obj, 21, 0, 13);
                        state->info.look_range = FloatToInt(20.0f);
                        state->info.look_height = FloatToInt(8.0f);
                    }
                }
            }
        } else {
            moby_set_state(obj, 9, -1);
        }
        break;
    case 9:
        if (obj->state_time < 2)
            state->turn_speed = math_random_signed_float_range(10.0f, 25.0f) * 0.01745329424738884f;
        if (actor_steer_toward_goal_pal(obj, state->aim.position,
            fast_arc_tan(state->aim.position[0] - obj->position[0],
                        state->aim.position[1] - obj->position[1]),
            8.0f, 16.0f, state->turn_speed)) {
            if (FastDiffRots(obj->rot[2],
                fast_arc_tan(state->aim.position[0] - obj->position[0],
                            state->aim.position[1] - obj->position[1])) < 0.4363323450088501f) {
                moby_set_state(obj, 10, -1);
                if (obj->next_seq != 21)
                    anim_start_blended_pal(obj, 21, 0, 13);
                state->info.look_range = FloatToInt(20.0f);
                state->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case 10:
        actor_steer_toward_goal_pal(obj, obj->position,
            fast_arc_tan(state->aim.position[0] - obj->position[0],
                        state->aim.position[1] - obj->position[1]),
            6.0f, 6.0f, 0.0f);
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, state->aim.position) < 3.0f) {
                moby_set_state(obj, 12, -1);
                if (obj->next_seq != 13)
                    anim_start_blended_pal(obj, 13, 10, 17);
                state->info.look_range = FloatToInt(20.0f);
                state->info.look_height = FloatToInt(24.0f);
            } else {
                moby_set_state(obj, 11, -1);
                if (obj->next_seq != 9)
                    anim_start_blended_pal(obj, 9, 0, 2);
                state->info.look_range = FloatToInt(20.0f);
                state->info.look_height = FloatToInt(8.0f);
            }
        }
        break;
    case 11:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 13, -1);
            if (obj->next_seq != 10)
                anim_start_blended_pal(obj, 10, 0, (math_random_int_range(10, 30) * 5 + 2) / 6);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(8.0f);
        } else if (math_is_value_within_step_pal(obj, 2.0f)) {
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, state->aim.position);
            FastVecSub((char *)direction, (char *)target, (char *)pos);
            vec_scale_to_length((char *)direction, (char *)direction, 0.20000002f);
            state->child_slot = -1;
            for (i = 0; i < 6; i++) {
                if (!g_child_slot_used[i]) {
                    state->child_slot = i;
                    break;
                }
            }
            if (state->child_slot != -1) {
                part_spawn_colored_burst_pal(pos, 10);
                moby_spawn_child_in_slot_pal(obj, direction, pos, state->child_slot,
                                  (float)state->info.attack_damage[0]);
                state->child_slot = -1;
            }
            state->reaction.ignores_small = 0;
        }
        break;
    case 12:
        frame = moby_get_anim_value(obj);
        if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq && frame >= 17.0f && frame <= 25.0f) {
            state->reaction.ignores_small = 0;
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, obj->position);
            target[2] += 2.0f;
            lerp_vector(direction, pos, target, 0.5f);
            direction[3] = fast_vec_dist(direction, target) * 0.75f;
            coll_sweep_from_object(obj, direction, 1, 0, 1, 0, direction[3], state->distance, 1.0f);
        } else if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 13, -1);
            if (obj->next_seq != 11)
                anim_start_blended_pal(obj, 11, 0, (math_random_int_range(10, 30) * 5 + 2) / 6);
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        }
        break;
    case 13:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if ((unsigned char)(s8)obj->behavior == 4) {
                state->alert_scale -= 1.0f;
                moby_set_state(obj, 14, -1);
            } else {
                moby_set_state(obj, 9, -1);
                if (obj->next_seq != 18)
                    anim_start_blended_pal(obj, 18, 0, 8);
                state->info.look_range = FloatToInt(20.0f);
                state->info.look_height = FloatToInt(24.0f);
            }
            if (vec_distance_xy(obj->position, state->aim.position) < 16.0f) {
                if (FastDiffRots(obj->rot[2],
                    fast_arc_tan(state->aim.position[0] - obj->position[0],
                                state->aim.position[1] - obj->position[1])) < 0.4363323450088501f) {
                    moby_set_state(obj, 10, -1);
                    if (obj->next_seq != 21)
                        anim_start_blended_pal(obj, 21, 0, 13);
                    state->info.look_range = FloatToInt(20.0f);
                    state->info.look_height = FloatToInt(8.0f);
                }
            }
        }
        break;
    case 14:
        moby_set_state(obj, 10, -1);
        if (obj->next_seq != 21)
            anim_start_blended_pal(obj, 21, 0, 13);
        state->info.look_range = FloatToInt(20.0f);
        state->info.look_height = FloatToInt(8.0f);
        break;
    }
    actor_aim_body_at_target_pal(obj);
}
