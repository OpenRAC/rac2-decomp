#include "include_asm.h"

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
void patrol_shooter_update_us2(Moby *obj)
{
    PatrolShooterVars *st = obj->pvars;
    int *sequence;
    int hit;
    float pos[4], target[4], direction[4];
    float frame, saved_w, ground;
    int i;

    actor_init_and_check_hits(obj);
    sequence = g_path_list[st->unk_23C];
    switch (obj->behavior) {
    case 0:
        if (st->unk_228 == 1) {
            if (st->unk_5C8) {
                st->unk_5C8 = 0;
                PlayMobySound(11, 0, obj);
            }
            actor_choose_idle_anim(obj);
            if (st->unk_5C0) {
                st->unk_238 = st->unk_234;
                st->unk_220 = st->unk_224;
            }
        } else if (st->unk_258) {
            actor_choose_idle_anim(obj);
        }
        break;
    case 1:
        if (st->unk_228 == 1 || st->unk_22C == 1)
            actor_choose_idle_anim(obj);
        else if (st->unk_24A == 0)
            obj->behavior = 0;
        st->unk_258 = 0;
        break;
    case 2:
        if (st->unk_228 != 1 && st->unk_22C != 1 && ((s8)obj->anim_flags & MOBY_ANIM_ENDED)) {
            if (st->unk_23C != -1)
                st->unk_478 = sequence[0] - 1;
            st->unk_494 = 2.0f;
            moby_set_state(obj, 14, 4);
            st->unk_24A = math_random_int_range(580, 600);
        }
        break;
    case 3:
        hit = moby_dispatch_action_by_kind(obj, (char *)st + 0x60);
        if (hit & 1) {
            SetDeathBits_us2(obj, 0, 3);
            part_queue_moby_for_glow(obj, 0, 0);
            return;
        }
        if (hit & 2) {
            if (st->unk_228 == 1 || st->unk_22C == 1) {
                if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(st->goal_200[0] - obj->position[0],
                                    st->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                    moby_set_state(obj, 11, 2);
                    if (obj->next_seq != 9)
                        anim_start_blended(obj, 9, 0, 2);
                    ((char *)st)[0x48] = FloatToInt(20.0f);
                    ((char *)st)[0x4A] = FloatToInt(8.0f);
                } else {
                    moby_set_state(obj, 9, 2);
                    if (obj->next_seq != 18)
                        anim_start_blended(obj, 18, 0, 10);
                    ((char *)st)[0x48] = FloatToInt(20.0f);
                    ((char *)st)[0x4A] = FloatToInt(24.0f);
                }
            } else {
                st->unk_24A = math_random_int_range(580, 600);
                moby_set_state(obj, 5, 1);
                if (obj->next_seq != 18)
                    anim_start_blended(obj, 18, 0, 20);
                ((char *)st)[0x48] = FloatToInt(20.0f);
                ((char *)st)[0x4A] = FloatToInt(24.0f);
            }
        }
        break;
    case 4:
        if (st->unk_494 <= 0.0f) {
            st->goal_yaw = math_random_angle();
            qcopy(st->goal_5B0, st->unk_460);
            st->timer = 270;
            moby_set_state(obj, 4, -1);
            if (obj->next_seq != 6)
                anim_start_blended(obj, 6, 0, 10);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(24.0f);
            moby_set_state(obj, 5, 1);
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (FastDecTimer((char *)st + 0x24C) && st->unk_492 == 0) {
            if (obj->next_seq != 2)
                anim_start_blended(obj, 2, 0, 20);
            st->timer = math_random_int_range(900, 1200);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(24.0f);
        } else if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && st->unk_492 == 0) {
            if (obj->next_seq != 1)
                anim_start_blended(obj, 1, 0, 5);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(8.0f);
        }
        break;
    case 2:
    case 3:
        break;
    case 5:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            st->goal_yaw = math_random_angle();
            actor_find_path_area_point(obj, st);
            st->timer = 270;
            moby_set_state(obj, 4, -1);
            if (obj->next_seq != 6)
                anim_start_blended(obj, 6, 0, 10);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(24.0f);
        }
        break;
    case 4:
        if (actor_steer_toward_goal(obj, st->goal_5B0, st->goal_yaw, 4.0f,
                              0.25f, st->unk_47C) ||
            FastDecTimer(&st->timer)) {
            moby_set_state(obj, 5, -1);
            if (obj->next_seq != 7)
                anim_start_blended(obj, 7, 0, 10);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(8.0f);
        }
        break;
    case 7:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            obj->state = 9;
            if (obj->next_seq != 18)
                anim_start_blended(obj, 18, 0, 20);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(24.0f);
            st->unk_5A0 = 0;
        } else if (st->unk_5C4) {
            frame = moby_get_anim_value(obj);
            if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq &&
                frame >= 4.0f && frame <= 22.0f) {
                saved_w = obj->position[3];
                pos[0] = FastCos(obj->rot[2]) * 0.16f;
                pos[1] = FastSin(obj->rot[2]) * 0.16f;
                pos[2] = 0.0f;
                FastVecAdd(obj->position, (char *)pos, obj->position);
                ground = coll_probe_ground_height_below(obj->position, 0, 0.5f);
                obj->position[2] -= 0.1666666716337204f;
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
                    part_emit_spark_burst_remove(hit_obj);
            }
        }
        break;
    case 6:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 9, 2);
            if (obj->next_seq != 18)
                anim_start_blended(obj, 18, 0, 20);
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(24.0f);
        }
        break;
    case 8:
        if (st->unk_23C != -1) {
            char *waypoint = (char *)(sequence + 4) + st->unk_478 * 16;
            actor_steer_toward_goal(obj, waypoint,
                fast_arc_tan(st->goal_200[0] - obj->position[0],
                            st->goal_200[1] - obj->position[1]),
                8.0f, 0.25f, 0.0f);
            if (vec_distance_xy(obj->position, (char *)(sequence + 4) + st->unk_478 * 16) < 1.5f)
                ++st->unk_478;
            {
                int count = sequence[0];
                if (st->unk_478 >= count) {
                    st->unk_5A0 = 0;
                    st->unk_478 = count - 1;
                    if (FastDiffRots(obj->rot[2],
                        fast_arc_tan(st->goal_200[0] - obj->position[0],
                                    st->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                        qcopy(st->unk_460, obj->position);
                        moby_set_state(obj, 10, -1);
                        if (obj->next_seq != 21)
                            anim_start_blended(obj, 21, 0, 16);
                        ((char *)st)[0x48] = FloatToInt(20.0f);
                        ((char *)st)[0x4A] = FloatToInt(8.0f);
                    }
                }
            }
        } else {
            moby_set_state(obj, 9, -1);
        }
        break;
    case 9:
        if (obj->state_time < 2)
            st->unk_47C = math_random_signed_float_range(10.0f, 25.0f) * 0.01745329424738884f;
        if (actor_steer_toward_goal(obj, st->goal_200,
            fast_arc_tan(st->goal_200[0] - obj->position[0],
                        st->goal_200[1] - obj->position[1]),
            8.0f, 16.0f, st->unk_47C)) {
            if (FastDiffRots(obj->rot[2],
                fast_arc_tan(st->goal_200[0] - obj->position[0],
                            st->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                moby_set_state(obj, 10, -1);
                if (obj->next_seq != 21)
                    anim_start_blended(obj, 21, 0, 16);
                ((char *)st)[0x48] = FloatToInt(20.0f);
                ((char *)st)[0x4A] = FloatToInt(8.0f);
            }
        }
        break;
    case 10:
        actor_steer_toward_goal(obj, obj->position,
            fast_arc_tan(st->goal_200[0] - obj->position[0],
                        st->goal_200[1] - obj->position[1]),
            6.0f, 6.0f, 0.0f);
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, st->goal_200) < 3.0f) {
                moby_set_state(obj, 12, -1);
                if (obj->next_seq != 13)
                    anim_start_blended(obj, 13, 10, 20);
                ((char *)st)[0x48] = FloatToInt(20.0f);
                ((char *)st)[0x4A] = FloatToInt(24.0f);
            } else {
                moby_set_state(obj, 11, -1);
                if (obj->next_seq != 9)
                    anim_start_blended(obj, 9, 0, 2);
                ((char *)st)[0x48] = FloatToInt(20.0f);
                ((char *)st)[0x4A] = FloatToInt(8.0f);
            }
        }
        break;
    case 11:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 13, -1);
            if (obj->next_seq != 10)
                anim_start_blended(obj, 10, 0, math_random_int_range(10, 30));
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(8.0f);
        } else if (math_is_value_within_step_us2(obj, 2.0f)) {
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, st->goal_200);
            FastVecSub((char *)direction, (char *)target, (char *)pos);
            vec_scale_to_length((char *)direction, (char *)direction, 0.1666666716337204f);
            st->unk_498 = -1;
            for (i = 0; i < 6; i++) {
                if (!g_child_slot_used[i]) {
                    st->unk_498 = i;
                    break;
                }
            }
            if (st->unk_498 != -1) {
                part_spawn_colored_burst(pos, 10);
                moby_spawn_child_in_slot(obj, direction, pos, st->unk_498,
                                  (float)st->unk_35);
                st->unk_498 = -1;
            }
            ((char *)st)[0xD7] = 0;
        }
        break;
    case 12:
        frame = moby_get_anim_value(obj);
        if ((unsigned char)(s8)obj->seq == (unsigned char)(s8)obj->next_seq && frame >= 17.0f && frame <= 25.0f) {
            ((char *)st)[0xD7] = 0;
            moby_transform_joint_to_world(obj, 0, pos);
            qcopy(target, obj->position);
            target[2] += 2.0f;
            lerp_vector(direction, pos, target, 0.5f);
            direction[3] = fast_vec_dist(direction, target) * 0.75f;
            coll_sweep_from_object(obj, direction, 1, 0, 1, 0, direction[3], st->distance, 1.0f);
        } else if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, 13, -1);
            if (obj->next_seq != 11)
                anim_start_blended(obj, 11, 0, math_random_int_range(10, 30));
            ((char *)st)[0x48] = FloatToInt(20.0f);
            ((char *)st)[0x4A] = FloatToInt(24.0f);
        }
        break;
    case 13:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if ((unsigned char)(s8)obj->behavior == 4) {
                st->unk_494 -= 1.0f;
                moby_set_state(obj, 14, -1);
            } else {
                moby_set_state(obj, 9, -1);
                if (obj->next_seq != 18)
                    anim_start_blended(obj, 18, 0, 10);
                ((char *)st)[0x48] = FloatToInt(20.0f);
                ((char *)st)[0x4A] = FloatToInt(24.0f);
            }
            if (vec_distance_xy(obj->position, st->goal_200) < 16.0f) {
                if (FastDiffRots(obj->rot[2],
                    fast_arc_tan(st->goal_200[0] - obj->position[0],
                                st->goal_200[1] - obj->position[1])) < 0.4363323450088501f) {
                    moby_set_state(obj, 10, -1);
                    if (obj->next_seq != 21)
                        anim_start_blended(obj, 21, 0, 16);
                    ((char *)st)[0x48] = FloatToInt(20.0f);
                    ((char *)st)[0x4A] = FloatToInt(8.0f);
                }
            }
        }
        break;
    case 14:
        moby_set_state(obj, 10, -1);
        if (obj->next_seq != 21)
            anim_start_blended(obj, 21, 0, 16);
        ((char *)st)[0x48] = FloatToInt(20.0f);
        ((char *)st)[0x4A] = FloatToInt(8.0f);
        break;
    }
    actor_aim_body_at_target(obj);
}
