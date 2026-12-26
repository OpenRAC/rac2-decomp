#include "names.h"
/* func_PAL_L06_00422184, the PAL copy of func_L06_0041DED8: the same C with its timers and animation
   lengths scaled to 50 Hz, and 0.1666667f becoming 0.20000002f. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PatrolShooterVars {
    /* 0x00 */ u8 pad_00[0x35];
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 pad_36[0x1CA];
    /* 0x200 */ f32 goal_200[4];
    /* 0x210 */ u8 pad_210[0x10];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ s32 unk_22C;
    /* 0x230 */ u8 pad_230[0x4];
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 pad_240[0xA];
    /* 0x24A */ s16 unk_24A;
    /* 0x24C */ s16 timer;
    /* 0x24E */ u8 pad_24E[0xA];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x204];
    /* 0x460 */ f32 unk_460[4];
    /* 0x470 */ u8 pad_470[0x8];
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ f32 unk_47C;
    /* 0x480 */ u8 pad_480[0x12];
    /* 0x492 */ s16 unk_492;
    /* 0x494 */ f32 unk_494;
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ u8 pad_49C[0x104];
    /* 0x5A0 */ s32 unk_5A0;
    /* 0x5A4 */ f32 goal_yaw;
    /* 0x5A8 */ u8 pad_5A8[0x4];
    /* 0x5AC */ f32 distance;
    /* 0x5B0 */ f32 goal_5B0[4];
    /* 0x5C0 */ s32 unk_5C0;
    /* 0x5C4 */ s32 unk_5C4;
    /* 0x5C8 */ s32 unk_5C8;
} PatrolShooterVars;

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
    sequence = g_path_list[state->unk_23C];
    switch (obj->behavior) {
    case 0:
        if (state->unk_228 == 1) {
            if (state->unk_5C8) {
                state->unk_5C8 = 0;
                PlayMobySound(11, 0, obj);
            }
            actor_choose_idle_anim_pal(obj);
            if (state->unk_5C0) {
                state->unk_238 = state->unk_234;
                state->unk_220 = state->unk_224;
            }
        } else if (state->unk_258) {
            actor_choose_idle_anim_pal(obj);
        }
        break;
    case 1:
        if (state->unk_228 == 1 || state->unk_22C == 1)
            actor_choose_idle_anim_pal(obj);
        else if (state->unk_24A == 0)
            obj->behavior = 0;
        state->unk_258 = 0;
        break;
    case 2:
        if (state->unk_228 != 1 && state->unk_22C != 1 && ((s8)obj->anim_flags & MOBY_ANIM_ENDED)) {
            if (state->unk_23C != -1)
                state->unk_478 = sequence[0] - 1;
            state->unk_494 = 2.0f;
            moby_set_state(obj, 14, 4);
            state->unk_24A = (math_random_int_range(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        hit = moby_dispatch_action_by_kind(obj, (char *)state + 0x60);
        if (hit & 1) {
            SetDeathBits_pal(obj, 0, 3);
            func_L06_004294A0(obj, 0, 0);
            return;
        }
        if (hit & 2) {
            if (state->unk_228 == 1 || state->unk_22C == 1) {
                if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(state->goal_200[0] - obj->position[0],
                                    state->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                    moby_set_state(obj, 11, 2);
                    if (obj->next_seq != 9)
                        anim_start_blended_pal(obj, 9, 0, 2);
                    ((char *)state)[0x48] = FloatToInt(20.0f);
                    ((char *)state)[0x4A] = FloatToInt(8.0f);
                } else {
                    moby_set_state(obj, 9, 2);
                    if (obj->next_seq != 18)
                        anim_start_blended_pal(obj, 18, 0, 8);
                    ((char *)state)[0x48] = FloatToInt(20.0f);
                    ((char *)state)[0x4A] = FloatToInt(24.0f);
                }
            } else {
                state->unk_24A = (math_random_int_range(580, 600) * 5 + 2) / 6;
                moby_set_state(obj, 5, 1);
                if (obj->next_seq != 18)
                    anim_start_blended_pal(obj, 18, 0, 17);
                ((char *)state)[0x48] = FloatToInt(20.0f);
                ((char *)state)[0x4A] = FloatToInt(24.0f);
            }
        }
        break;
    case 4:
        if (state->unk_494 <= 0.0f) {
            state->goal_yaw = math_random_angle();
            qcopy(state->goal_5B0, state->unk_460);
            state->timer = 225;
            moby_set_state(obj, 4, -1);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(24.0f);
            moby_set_state(obj, 5, 1);
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (FastDecTimer((char *)state + 0x24C) && state->unk_492 == 0) {
            if (obj->next_seq != 2)
                anim_start_blended_pal(obj, 2, 0, 17);
            state->timer = (math_random_int_range(900, 1200) * 5 + 2) / 6;
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(24.0f);
        } else if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && state->unk_492 == 0) {
            if (obj->next_seq != 1)
                anim_start_blended_pal(obj, 1, 0, 4);
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(8.0f);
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
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(24.0f);
        }
        break;
    case 4:
        if (actor_steer_toward_goal_pal(obj, state->goal_5B0, state->goal_yaw, 4.0f,
                              0.25f, state->unk_47C) ||
            FastDecTimer(&state->timer)) {
            moby_set_state(obj, 5, -1);
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 8);
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(8.0f);
        }
        break;
    case 7:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            obj->state = 9;
            if (obj->next_seq != 18)
                anim_start_blended_pal(obj, 18, 0, 17);
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(24.0f);
            state->unk_5A0 = 0;
        } else if (state->unk_5C4) {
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
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(24.0f);
        }
        break;
    case 8:
        if (state->unk_23C != -1) {
            char *waypoint = (char *)(sequence + 4) + state->unk_478 * 16;
            actor_steer_toward_goal_pal(obj, waypoint,
                fast_arc_tan(state->goal_200[0] - obj->position[0],
                            state->goal_200[1] - obj->position[1]),
                8.0f, 0.25f, 0.0f);
            if (vec_distance_xy(obj->position, (char *)(sequence + 4) + state->unk_478 * 16) < 1.5f)
                ++state->unk_478;
            {
                int count = sequence[0];
                if (state->unk_478 >= count) {
                    state->unk_5A0 = 0;
                    state->unk_478 = count - 1;
                    if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(state->goal_200[0] - obj->position[0],
                                    state->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                        qcopy(state->unk_460, obj->position);
                        moby_set_state(obj, 10, -1);
                        if (obj->next_seq != 21)
                            anim_start_blended_pal(obj, 21, 0, 13);
                        ((char *)state)[0x48] = FloatToInt(20.0f);
                        ((char *)state)[0x4A] = FloatToInt(8.0f);
                    }
                }
            }
        } else {
            moby_set_state(obj, 9, -1);
        }
        break;
    case 9:
        if (obj->state_time < 2)
            state->unk_47C = math_random_signed_float_range(10.0f, 25.0f) * 0.01745329424738884f;
        if (actor_steer_toward_goal_pal(obj, state->goal_200,
            fast_arc_tan(state->goal_200[0] - obj->position[0],
                        state->goal_200[1] - obj->position[1]),
            8.0f, 16.0f, state->unk_47C)) {
            if (FastDiffRots(obj->rot[2],
                fast_arc_tan(state->goal_200[0] - obj->position[0],
                            state->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                moby_set_state(obj, 10, -1);
                if (obj->next_seq != 21)
                    anim_start_blended_pal(obj, 21, 0, 13);
                ((char *)state)[0x48] = FloatToInt(20.0f);
                ((char *)state)[0x4A] = FloatToInt(8.0f);
            }
        }
        break;
    case 10:
        actor_steer_toward_goal_pal(obj, obj->position,
            fast_arc_tan(state->goal_200[0] - obj->position[0],
                        state->goal_200[1] - obj->position[1]),
            6.0f, 6.0f, 0.0f);
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, state->goal_200) < 3.0f) {
                moby_set_state(obj, 12, -1);
                if (obj->next_seq != 13)
                    anim_start_blended_pal(obj, 13, 10, 17);
                ((char *)state)[0x48] = FloatToInt(20.0f);
                ((char *)state)[0x4A] = FloatToInt(24.0f);
            } else {
                moby_set_state(obj, 11, -1);
                if (obj->next_seq != 9)
                    anim_start_blended_pal(obj, 9, 0, 2);
                ((char *)state)[0x48] = FloatToInt(20.0f);
                ((char *)state)[0x4A] = FloatToInt(8.0f);
            }
        }
        break;
    case 11:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 13, -1);
            if (obj->next_seq != 10)
                anim_start_blended_pal(obj, 10, 0, (math_random_int_range(10, 30) * 5 + 2) / 6);
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(8.0f);
        } else if (math_is_value_within_step_pal(obj, 2.0f)) {
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, state->goal_200);
            FastVecSub((char *)direction, (char *)target, (char *)pos);
            vec_scale_to_length((char *)direction, (char *)direction, 0.20000002f);
            state->unk_498 = -1;
            for (i = 0; i < 6; i++) {
                if (!g_child_slot_used[i]) {
                    state->unk_498 = i;
                    break;
                }
            }
            if (state->unk_498 != -1) {
                part_spawn_colored_burst_pal(pos, 10);
                moby_spawn_child_in_slot_pal(obj, direction, pos, state->unk_498,
                                  (float)state->unk_35);
                state->unk_498 = -1;
            }
            ((char *)state)[0xD7] = 0;
        }
        break;
    case 12:
        frame = moby_get_anim_value(obj);
        if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq && frame >= 17.0f && frame <= 25.0f) {
            ((char *)state)[0xD7] = 0;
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
            ((char *)state)[0x48] = FloatToInt(20.0f);
            ((char *)state)[0x4A] = FloatToInt(24.0f);
        }
        break;
    case 13:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if ((unsigned char)(s8)obj->behavior == 4) {
                state->unk_494 -= 1.0f;
                moby_set_state(obj, 14, -1);
            } else {
                moby_set_state(obj, 9, -1);
                if (obj->next_seq != 18)
                    anim_start_blended_pal(obj, 18, 0, 8);
                ((char *)state)[0x48] = FloatToInt(20.0f);
                ((char *)state)[0x4A] = FloatToInt(24.0f);
            }
            if (vec_distance_xy(obj->position, state->goal_200) < 16.0f) {
                if (FastDiffRots(obj->rot[2],
                    fast_arc_tan(state->goal_200[0] - obj->position[0],
                                state->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                    moby_set_state(obj, 10, -1);
                    if (obj->next_seq != 21)
                        anim_start_blended_pal(obj, 21, 0, 13);
                    ((char *)state)[0x48] = FloatToInt(20.0f);
                    ((char *)state)[0x4A] = FloatToInt(8.0f);
                }
            }
        }
        break;
    case 14:
        moby_set_state(obj, 10, -1);
        if (obj->next_seq != 21)
            anim_start_blended_pal(obj, 21, 0, 13);
        ((char *)state)[0x48] = FloatToInt(20.0f);
        ((char *)state)[0x4A] = FloatToInt(8.0f);
        break;
    }
    actor_aim_body_at_target_pal(obj);
}
