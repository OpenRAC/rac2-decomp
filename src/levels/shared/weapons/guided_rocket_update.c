#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GuidedRocketVars {
    /* 0x00 */ u8 pad_00[0x12];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ void *info;
    /* 0x18 */ s16 timer_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x8];
    /* 0x28 */ f32 angle_28;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ u8 pad_2E[0x2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 sound;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 target[4];
    /* 0x50 */ s32 key;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 angle_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 timer_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ void *unk_68;
    /* 0x6C */ s32 unk_6C;
} GuidedRocketVars;


/* the level-class table entry, 0xE0 bytes */
typedef struct {
    u8 pad0[4];
    u8 upgraded;
    u8 pad5[0x4B];
    f32 speed;
    u8 pad54[0x1C];
    f32 damage;
    u8 pad74[0x6C];
} LevelClass;

/* the collision query's result */

/* the query passed to func_002761F8 */
typedef struct {
    f32 v[4];
    char *moby;
    s32 mask;
    s8 b18;
    s8 b19;
    u16 source_class;
    f32 damage;
    s32 i20;
} CollQuery;

extern u8 g_item_slot_to_record[];
extern SoundVoices g_sound_state;
extern WeaponRow g_weapon_l00_table[];
extern CollisionHit g_collision_result __attribute__((aligned(16)));
extern char g_camera_l00_position[];
extern f32 g_guided_rocket_turn_rate __attribute__((sda));

extern u8 *level_get_slot_body(int id, int index);
extern int *level_get_slot_header(int id, int index);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void reflect_vector(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern float math_fabs(float);
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_move_angle_toward_target(float, float, float);
extern float *moby_get_private_value_0(char *);
extern char *SelectBestTargetInCone(void *, void *, int *, float, float, int, int, int,
                           float, float, float, int, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void part_l00_spawn_hit_sparks(void *, int, int);
extern int PlayMobySound(int, int, void *);
extern int StartAttachedEffect(char *, int, int);
extern char *guided_rocket_create(int, void *, int, int, int, int);
extern float missile_steer_toward_target(char *, void *, void *);
extern void part_steer_effect_direction(int, void *, int);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);
extern void level_release_slot_list(void *);
extern void moby_update_transform_history_followers(void *, int);
extern void snd_stop_voice(int);
extern int snd_is_voice_playing_for_owner(void *, int);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern void ref_L00_0041CB80_00(void *, void *);
extern void rocket_draw_trail(void *);
extern int FastTweenColor(int, int, float);
extern void copy_matrix_rotation(void *, void *);
extern void mat_get_euler_angles(void *, void *);

/* Flies the guided rocket (class 2170) each frame: steers toward its target, bounces off or explodes on hits, updates its trail, and removes it when it ends. */
void guided_rocket_update(Moby *rocket)
{
    f32 old_position[4] __attribute__((aligned(16)));
    f32 view_dir[4] __attribute__((aligned(16)));
    f32 aim_offset[4] __attribute__((aligned(16)));
    f32 previous_position[4] __attribute__((aligned(16)));
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    CollQuery hit_query __attribute__((aligned(16)));
    f32 jitter_offset[4] __attribute__((aligned(16)));
    f32 side_offset[4] __attribute__((aligned(16)));
    f32 mat[16] __attribute__((aligned(16)));
    int found;
    GuidedRocketVars *vars;
    char *base;
    int *slot_offsets;
    char *ribbons;
    char *slots;
    char *flags;
    Moby *target;
    Moby *split_rocket;
    char *split_vars;
    float *info;
    float *target_health;
    float *target_info;
    float damage;
    LevelClass *weapon;
    int max_bounces;
    u64 state_bits;
    u64 state_bits2;
    float turn;
    float split_angle;
    float roll;
    float speed;
    float ribbon_width;
    float glow;
    float jitter;
    int hit_moby;
    int target_lost;
    int parent;
    int j1, j2, j3, j5, j6, n;
    char *voice, *ended_voice, *trail_record, *split_trail_record, *follower, *split_follower, *history_point;
    int glow_color_a;
    int glow_color_b;
    int coll_flags;
    void *query_out;

    vars = rocket->pvars;
    base = (char *)level_get_slot_body(vars->key, vars->unk_3C);
    if (base == 0) {
        table_clear_entry_flag(vars->unk_6C);
        DeleteMoby(rocket);
        return;
    }
    slot_offsets = level_get_slot_header(vars->key, vars->unk_3C);
    slots = base + slot_offsets[0];
    flags = base + slot_offsets[1];
    ribbons = base + slot_offsets[2];
    qcopy(old_position, rocket->position);
    gravity_get_up_direction(rocket->position, view_dir, 1);
    vec_transform_or_copy(rocket->position, rocket->position);
    vec_transform_or_copy(vars->target, vars->target);
    FastVecSub(aim_offset, vars->target, g_hero.motion.pos);
    math_apply_axis_rotation_to_quat(aim_offset, aim_offset, g_hero.gravity_dir, -g_hero.motion.platform_carry[3]);
    FastVecAdd(vars->target, aim_offset, g_hero.motion.pos);
    qcopy(previous_position, rocket->position);
    switch (rocket->state) {
    case 0:
        if (FastDecTimer((char *)vars + 0x10) != 0) {
            rocket->state = 1;
        }
        FastDecTimer(&vars->timer_18);
        if (vars->unk_34 != 0) {
            vars->unk_34 = 0;
            info = g_hero.lock_target;
            if (info != 0 && *(u8 *)((char *)info + 0x20) != 0xFE && *(u8 *)((char *)info + 0x20) != 0xFD) {
                vars->info = info;
            } else {
                vars->info = SelectBestTargetInCone(rocket->position, vars, &found, 3.14159298f, 3.14159298f, 0, 0, 0,
                                                     12.0f, 3.14159298f, 3.14159298f, 1, 0);
            }
            if (vars->info != 0) {
                vars->unk_1A = 0;
                vars->unk_12 = 10;
                vars->timer_18 = 0;
            }
        }
        turn = 0.0f;
        target_lost = 0;
        target = vars->info;
        if (target == 0 || target->state == MOBY_FREE || target->state == MOBY_DELETED
            || target->draw_dist == 0 || !(target->flags & MOBY_IS_TARGET)
            || ((target_health = moby_get_private_value_0(target)) != 0 && *target_health <= turn)) {
            target_lost = 1;
        }
        if (vars->info != 0 && target_lost == 0) {
            if (vars->timer_18 == 0) {
                target_info = moby_get_private_value_0(vars->info);
                if (target_info != 0) {
                    FastVecScale(vec_b, view_dir, target_info[4]);
                    FastVecAdd(vec_a, ((char *)vars->info) + 0x10, vec_b);
                } else {
                    qcopy(vec_a, ((char *)vars->info) + 0x10);
                }
                turn = missile_steer_toward_target(rocket, vec_a, view_dir);
            }
        } else {
            vars->info = 0;
            if (vars->unk_36 != 0) {
                turn = missile_steer_toward_target(rocket, vars->target, view_dir);
                FastVecAdd(vec_a, rocket->position, vars);
                FastVecSub(vec_b, vars->target, vec_a);
                if (FastVecDot(vec_b, vars) < 0.0f) {
                    vars->unk_36 = 0;
                }
            }
        }
        part_steer_effect_direction(vars->unk_6C, vars, 0);
        hit_query.mask = 0x10000;
        hit_query.moby = rocket;
        hit_query.i20 = 1;
        hit_query.damage = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]])->damage;
        qcopy(hit_query.v, vars);
        vec_scale_to_length(hit_query.v, hit_query.v, 1.0f);
        hit_query.b18 = 1;
        hit_query.v[3] = HIT_PUSH_MARK;
        hit_query.b19 = 1;
        hit_query.source_class = (u16)rocket->oclass;
        FastVecAdd(rocket->position, rocket->position, vars);
        if (rocket->position[0] < 2.0f || rocket->position[0] > 1021.0f
            || rocket->position[1] < 2.0f || rocket->position[1] > 1021.0f
            || rocket->position[2] < 2.0f || rocket->position[2] > 1021.0f) {
            if (vars->unk_30 >= 0) {
                ((int *)flags)[vars->unk_30] = 0;
                level_release_slot_list(slots + vars->unk_30 * 0x150);
                vars->unk_30 = -1;
            }
            if (vars->sound != -1) {
                voice = VOICE_ROW(vars->sound);
                if ((char *)((VoicePoolRow *)voice)->voice.moby == rocket && ((VoicePoolRow *)voice)->voice.state != VOICE_FREE) {
                    snd_stop_voice(vars->sound);
                }
            }
            vars->sound = -1;
            table_clear_entry_flag(vars->unk_6C);
            DeleteMoby(rocket);
            return;
        }
        if (vars->timer_18 != 0) {
            coll_flags = 2;
            query_out = 0;
        } else {
            query_out = &hit_query;
            coll_flags = 0;
        }
        if (CollLine(previous_position, rocket->position, coll_flags | 0x10, g_hero.moby, query_out) != 0) {
            qcopy(rocket->position, g_collision_result.point.f);
            part_l00_spawn_hit_sparks(g_collision_result.point.f, 10, vars->unk_68 == 0);
            vars->unk_36 = 0;
            hit_moby = 0;
            if ((char *)g_collision_result.moby != 0) {
                hit_moby = g_collision_result.surface < 1;
            }
            if (hit_moby != 0) {
                info = moby_get_private_value_0((char *)g_collision_result.moby);
                if (info != 0) {
                    if (*(u8 *)((char *)info + 9) == 1) {
                        PlayMobySound(3, 0, rocket);
                    } else {
                        PlayMobySound(4, 0, rocket);
                    }
                } else {
                    PlayMobySound(2, 0, rocket);
                }
                if ((char *)g_collision_result.moby == vars->info) {
                    weapon = (LevelClass *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]];
                    damage = weapon->damage;
                    if (info != 0 && info[0] <= damage) {
                        vars->info = 0;
                        vars->unk_34 = 1;
                    }
                }
                vars->unk_2C += 1;
                max_bounces = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]])->level ? 2 : 3;
                if (vars->unk_2C >= max_bounces) {
                    rocket->state = 1;
                }
                if ((&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]])->level != 0) {
                    StartAttachedEffect((char *)g_collision_result.moby, 0x41, (int)rocket->parent);
                } else {
                    StartAttachedEffect((char *)g_collision_result.moby, 0x16, (int)rocket->parent);
                }
            } else {
                PlayMobySound(2, 0, rocket);
            }
            if (vars->unk_1C == 1.0f && hit_moby != 0) {
                FastVecCross(vec_a, vars, rocket->rot_rows[2]);
                math_apply_axis_rotation_to_quat(vars, vars, vec_a, -math_random_float_range(0.17453295f, 0.610865295f));
                vars->unk_1C = 2.0f;
            } else {
                if (hit_moby != 0) {
                    qcopy(vec_a, (char *)g_collision_result.moby + 0xE0);
                } else {
                    FastVecScale(vec_a, g_collision_result.normal.f, 0.0009765625f);
                    vec_scale_to_length(vec_a, vec_a, 1.0f);
                }
                reflect_vector(vars, vars, vec_a);
                FastVecScale(vec_b, vec_a, 0.2f);
                FastVecAdd(rocket->position, rocket->position, vec_b);
                if (vars->info == 0) {
                    vars->unk_34 = 1;
                }
                vars->unk_1C = 2.0f;
            }
            if (hit_moby != 0) {
                vars->timer_18 = 10;
                vars->unk_1A = 1;
                vars->unk_12 = 0;
                if ((&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]])->level != 0 && vars->unk_68 != 0) {
                    vars->unk_68 = 0;
                    gravity_get_up_direction(rocket->position, vec_a, 1);
                    split_angle = math_random_signed_float_range(0.785398245f, 1.3962636f);
                    math_build_axis_angle_quat(vec_b, vec_a, split_angle);
                    vec_rotate_by_quaternion(vars, vars, vec_b);
                    split_rocket = guided_rocket_create((int)rocket->parent, rocket->position, 0, vars->unk_3C, 0, 0);
                    if (split_rocket != 0) {
                        split_vars = split_rocket->pvars;
                        rocket->scale = rocket->scale * 0.5f;
                        split_rocket->scale = split_rocket->scale * 0.5f;
                        if (vars->unk_30 >= 0) {
                            trail_record = slots + vars->unk_30 * 0x150;
                            for (j1 = 0; j1 < *(int *)(trail_record + 0x148); j1++) {
                                follower = ((char **)(trail_record + 0x120))[j1];
                                if (follower != 0) {
                                    *(f32 *)(follower + 0x2C) = *(f32 *)(follower + 0x2C) * 0.5f;
                                }
                            }
                        }
                        if (*(int *)(split_vars + 0x30) >= 0) {
                            split_trail_record = slots + *(int *)(split_vars + 0x30) * 0x150;
                            for (j2 = 0; j2 < *(int *)(split_trail_record + 0x148); j2++) {
                                split_follower = ((char **)(split_trail_record + 0x120))[j2];
                                if (split_follower != 0) {
                                    *(f32 *)(split_follower + 0x2C) = *(f32 *)(split_follower + 0x2C) * 0.5f;
                                }
                            }
                        }
                        qcopy(split_rocket->position, rocket->position);
                        parent = (int)rocket->parent;
                        for (j3 = 0; j3 < 3; j3++) {
                            qcopy((char *)split_rocket + 0xC0 + j3 * 16, (char *)rocket + 0xC0 + j3 * 16);
                        }
                        qcopy(split_rocket->rot, rocket->rot);
                        qcopy(split_vars, vars);
                        *(int *)&split_rocket->parent = parent;
                        math_build_axis_angle_quat(vec_b, vec_a, -split_angle);
                        vec_rotate_by_quaternion(split_vars, split_vars, vec_b);
                    }
                }
            }
        }
        /* One word read covers the homing delay at +0x18 and the flag at +0x1A. */
        state_bits = *(u32 *)&vars->timer_18;
        if (state_bits == 0x10000) {
            if (vars->info == 0) {
                vars->unk_1A = 0;
            } else {
                FastVecSub(vec_a, ((char *)vars->info) + 0x10, rocket->position);
                if (FastVecDot(vars, vec_a) >= 0.0f) {
                    vars->unk_1A = 0;
                }
            }
        }
        if (vars->info != 0 && (state_bits2 = *(u32 *)&vars->timer_18) == 0) {
            FastVecSub(vec_a, ((char *)vars->info) + 0x10, rocket->position);
            if (FastVecDot(vars, vec_a) < 0.0f) {
                vars->unk_1A = 1;
                vars->timer_18 = 10;
            }
        }
        vec_scale_to_length(rocket->rot_rows, vars, 1.0f);
        FastVecCross(rocket->rot_rows[1], rocket->rot_rows, view_dir);
        vec_scale_to_length(rocket->rot_rows[1], rocket->rot_rows[1], 1.0f);
        FastVecCross(rocket->rot_rows[2], rocket->rot_rows[1], rocket->rot_rows);
        roll = -turn * 1.0471977f;
        if (roll == 0.0f) {
            roll = -0.069813177f;
            if (vars->angle_58 > 0.0f) {
                roll = 0.069813177f;
            }
        }
        vars->angle_58 = math_move_angle_toward_target(vars->angle_58, roll, 0.05f);
        if (math_fabs(vars->angle_58) > 1e-05f) {
            math_build_axis_angle_quat(vec_a, rocket->rot_rows, vars->angle_58);
            vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], vec_a);
            vec_rotate_by_quaternion(rocket->rot_rows[2], rocket->rot_rows[2], vec_a);
        }
        vars->angle_28 = FastAddRotations(vars->angle_28, 0.418879062f);
        if (math_fabs(vars->angle_28) > 1e-05f) {
            math_build_axis_angle_quat(vec_a, rocket->rot_rows[2], vars->angle_28);
            vec_rotate_by_quaternion(rocket->rot_rows, rocket->rot_rows, vec_a);
            vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], vec_a);
        }
        rocket->rot_rows[0][3] = rocket->rot_rows[1][3] = rocket->rot_rows[2][3] = 0.0f;
        speed = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]])->shot_speed * 0.016666668f;
        vec_scale_to_length(vars, vars, speed + (0.25f - speed) * turn);
        if (vars->unk_30 >= 0) {
            for (n = vars->unk_54 - 1; n > 0; n--) {
                history_point = (char *)(n * 16 + ((int *)base)[vars->unk_30]);
                qcopy(history_point, history_point - 16);
                vec_transform_or_copy(history_point, history_point);
            }
            qcopy(((char **)base)[vars->unk_30], previous_position);
            if (vars->unk_54 < 40) {
                vars->unk_54 += 1;
            }
            if (fast_dec_word_timer((char *)vars + 0x60) != 0) {
                ribbon_width = 0.5f;
                if (vars->unk_68 == 0) {
                    ribbon_width = 0.25f;
                }
                FastVecSub(vec_a, rocket->position, g_camera_l00_position);
                FastVecCross(vec_b, vec_a, rocket->rot_rows[2]);
                vec_scale_to_length(vec_b, vec_b, ribbon_width);
                FastVecSub(((char **)ribbons)[vars->unk_30], rocket->position, vec_b);
                jitter = math_random_signed_float_range(0.0f, 0.1f);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->unk_30], ((char **)ribbons)[vars->unk_30], jitter_offset);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x60, rocket->position, vec_b);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x60, ((char **)ribbons)[vars->unk_30] + 0x60, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.666f);
                FastVecSub(((char **)ribbons)[vars->unk_30] + 0x10, rocket->position, side_offset);
                jitter = jitter + math_random_signed_float_range(0.0f, 0.1f);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x10, ((char **)ribbons)[vars->unk_30] + 0x10, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.666f);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x50, rocket->position, side_offset);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x50, ((char **)ribbons)[vars->unk_30] + 0x50, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.333f);
                FastVecSub(((char **)ribbons)[vars->unk_30] + 0x20, rocket->position, side_offset);
                jitter = jitter + math_random_signed_float_range(0.0f, 0.1f);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x20, ((char **)ribbons)[vars->unk_30] + 0x20, jitter_offset);
                FastVecScale(side_offset, vec_b, 0.333f);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x40, rocket->position, side_offset);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter);
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x40, ((char **)ribbons)[vars->unk_30] + 0x40, jitter_offset);
                qcopy(((char **)ribbons)[vars->unk_30] + 0x30, rocket->position);
                FastVecScale(jitter_offset, rocket->rot_rows[2], jitter + math_random_signed_float_range(0.0f, 0.1f));
                FastVecAdd(((char **)ribbons)[vars->unk_30] + 0x30, ((char **)ribbons)[vars->unk_30] + 0x30, jitter_offset);
                for (j5 = 0; j5 < 7; j5++) {
                    *(f32 *)(((char **)ribbons)[vars->unk_30] + j5 * 16 + 0xC) = 0.15f;
                }
                vars->timer_60 = 4;
            } else {
                for (j6 = 0; j6 < 7; j6++) {
                    FastVecSub(jitter_offset, old_position, ((char **)ribbons)[vars->unk_30] + j6 * 16);
                    FastVecAdd(((char **)ribbons)[vars->unk_30] + j6 * 16, jitter_offset, rocket->position);
                    *(f32 *)(((char **)ribbons)[vars->unk_30] + j6 * 16 + 0xC) = 0.15f;
                }
            }
            ref_L00_0041CB80_00(rocket_draw_trail, rocket);
        }
        vars->unk_64 = FastAddRotations(vars->unk_64, g_guided_rocket_turn_rate * 0.000290888245f);
        glow = FastSin(vars->unk_64) * 0.5f + 0.5f;
        if ((&g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]])->level != 0) {
            if (vars->unk_68 != 0) {
                glow_color_a = 0xFF0A0A;
                glow_color_b = 0xFF7F7F;
            } else {
                glow_color_a = 0xFF7FFF;
                glow_color_b = 0xFF7FFF;
            }
        } else {
            glow_color_a = 0x0A0AFF;
            glow_color_b = 0x7F7FFF;
        }
        rocket->glow_color = FastTweenColor(glow_color_a, glow_color_b, glow) | 0xFF000000;
        if (vars->unk_30 >= 0) {
            copy_matrix_rotation(mat, rocket->rot_rows);
            mat_get_euler_angles(mat, rocket->rot);
            moby_update_transform_history_followers(slots + vars->unk_30 * 0x150, 0);
        }
        if (snd_is_voice_playing_for_owner(rocket, vars->sound) == 0) {
            vars->sound = PlayMobySound(1, 4, rocket);
        }
        break;
    case 1:
        if (vars->unk_30 >= 0) {
            ((int *)flags)[vars->unk_30] = 0;
            level_release_slot_list(slots + vars->unk_30 * 0x150);
            vars->unk_30 = -1;
        }
        if (vars->sound != -1) {
            ended_voice = VOICE_ROW(vars->sound);
            if ((char *)((VoicePoolRow *)ended_voice)->voice.moby == rocket && ((VoicePoolRow *)ended_voice)->voice.state != VOICE_FREE) {
                snd_stop_voice(vars->sound);
            }
        }
        vars->sound = -1;
        part_spawn_explosion_with_sparks(rocket, rocket->position, -1, 0.5f, 5.0f);
        table_clear_entry_flag(vars->unk_6C);
        DeleteMoby(rocket);
        break;
    }
}
