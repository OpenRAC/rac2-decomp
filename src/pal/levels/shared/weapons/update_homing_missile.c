#include "names.h"
/* func_PAL_L00_003E6790, the PAL copy of func_L00_003E2510: the same C, where rename func_L00_003E3258 becomes func_PAL_L00_003E74D8; rename func_00334160 becomes func_PAL_00335DD0; rename func_L00_003E3668 becomes func_PAL_L00_003E78E8. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateHomingMissileVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *target;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 timer;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} UpdateHomingMissileVars;

/* Homing missile, the sibling of func_L00_003ED198 (L00_003EA0E0-seeker.c). The lead correction
 * and the length call share a tail that jump2 cross-jumps, so func_00282CC0 is not the last call
 * of its block, which is what lets a1 be set before a0 for func_00282D30. The store to t on the
 * other arm is dead: it stops gcse propagating t over tracking_delta past the join, which would
 * keep t alive in a saved register. */
extern int save_is_record_value(int, int);
extern void FastVecScale(char *, char *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern int moby_is_health_empty(char *);
extern char *moby_get_private_value_0(char *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern float FastAddRotations(float, float);
extern void moby_update_pulsating_scale(char *);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void part_l00_spawn_spark_burst_3_pal(void *, int, int);
extern int weapon_start_health_drain_pal(void *, int, int);
extern int PlayMobySound(int, int, char *);
extern int fast_dec_word_timer(void *);
extern void part_spawn_small_spark_spray_pal(void *);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern char *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
/* func_L00_002E6EF8 in 23 programs, its twin in levels 08, 09, 19 and 30. */
extern void ref_L00_003E2510_00(void *, void *);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);
extern char g_item_slot_to_record[];
typedef struct { unsigned char flag[4]; unsigned char enabled; char pad[0x6B]; float value; char tail[0x6C]; } B2510Entry;
extern B2510Entry g_weapon_l00_table[];
typedef struct { char pad[0x18]; char *target; char pad1[4]; float position[4]; } B2510Hit;
extern B2510Hit g_collision_result;
extern char g_default_vector[] __attribute__((sda));
extern unsigned char *g_effect_param_pointer_b;
extern unsigned char *g_effect_param_pointer_a;
extern int g_frame_l00_counter __attribute__((sda));
extern char glowing_trail_update[];

/* Per-frame update of the homing missile. It steers toward its target, flies forward, damages what it hits, leaves a smoke trail, then explodes and removes itself (PAL: 50 Hz timings). */
void UpdateHomingMissile_pal(Moby *missile)
{
    float scratch[4], previous[4], delta[4], temp[4];
    unsigned char hit[48];
    float particle[4];
    UpdateHomingMissileVars *state = missile->pvars;
    char *target;
    char *info;
    char *p;
    float *tracking_delta;
    float length, speed, scale;
    int work, i;

    if (!save_is_record_value(state->unk_18, state->unk_14)) {
        table_clear_entry_flag(state->unk_34);
        DeleteMoby(missile);
        return;
    }
    gravity_get_up_direction(missile->position, scratch, 1);
    qcopy(previous, missile->position);
    target = state->target;
    if (target) {
        if (*(unsigned char *)(target + 0x20) == 0xFE) goto clear_target;
        if (*(unsigned char *)(target + 0x20) == 0xFD) goto clear_target;
        if (moby_is_health_empty(target)) goto clear_target;
        {
            { float *t = delta;
            FastVecSub(t, ((char *)state->target) + 0x10, missile->position);
            tracking_delta = t;
            info = moby_get_private_value_0(state->target);
            if (info) {
                FastVecScale((char *)temp, (char *)scratch, *(float *)(info + 0x10));
                FastVecAdd(tracking_delta, tracking_delta, temp);
                length = FastVecLength(tracking_delta);
            } else {
                t = 0;
                length = FastVecLength(tracking_delta);
            } }
            if (length == 0.0f) goto clear_target;
            {
                speed = state->unk_20[3];
                FastVecScale(state->unk_20, (char *)tracking_delta, speed / length);
                state->unk_20[3] = speed;
            }
        }
    }
    goto target_done;
clear_target:
    state->target = 0;
target_done:
    switch (missile->state) {
    case 0:
        part_steer_effect_direction(state->unk_34, state->unk_20, 0);
        FastVecAdd(missile->position, missile->position, state->unk_20);
        vec_transform_or_copy(missile->position, missile->position);
        missile->rot[0] = FastAddRotations(missile->rot[0], state->unk_44);
        missile->rot[1] = FastAddRotations(missile->rot[1], state->unk_48);
        missile->rot[2] = FastAddRotations(missile->rot[2], state->unk_4C);
        moby_update_pulsating_scale(missile);
        *(char **)(hit + 0x10) = missile;
        *(int *)(hit + 0x14) = 0x10000;
        *(float *)(hit + 0x1C) = ((B2510Entry *)((unsigned char)g_item_slot_to_record[0x1E] * 0xE0 + (char *)g_weapon_l00_table))->value;
        *(int *)(hit + 0x20) = 1;
        qcopy(hit, state->unk_20);
        vec_scale_to_length(hit, hit, 1.0f);
        *(float *)(hit + 0xC) = 5627.925f;
        *(short *)(hit + 0x1A) = (u16)missile->oclass;
        hit[0x18] = 1;
        hit[0x19] = 1;
        if (CollLine(previous, missile->position, 0, g_hero.moby, hit)) {
            if (!g_collision_result.target) part_l00_spawn_spark_burst_3_pal(g_collision_result.position, 15, 0);
            else if (*(int *)(g_collision_result.target + 0x98)) {
                part_l00_spawn_spark_burst_3_pal(g_collision_result.position, 10, 1);
                weapon_start_health_drain_pal(g_collision_result.target, 0x1E, (int)missile->parent);
            }
            PlayMobySound(0, 0, missile);
            missile->state = 1;
            state->target = 0;
            missile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        } else if (fast_dec_word_timer(&state->timer)) {
            part_spawn_small_spark_spray_pal(missile->position);
            missile->state = 1;
            state->target = 0;
            missile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        }
        work = math_random_int_below(255);
        p = part_spawn_gravity_fade(missile->position, g_default_vector, 2, 0x202080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (p) p[2] = *g_effect_param_pointer_b;
        p = part_spawn_gravity_fade(missile->position, g_default_vector, 2, 0x202080, (work + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (p) p[2] = *g_effect_param_pointer_b;
        work = (int)delta;
        FastVecSub((void *)work, missile->position, previous);
        FastVecScale((char *)work, (char *)work, 0.2f);
        qcopy(temp, previous);
        tracking_delta = (float *)work;
        for (i = 4; i >= 0; i--) {
            work = math_random_int_below(255);
            scale = math_random_float_range(0.1f, 0.3f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.1f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.1f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(particle, g_default_vector, 12, 0x808080, work, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_frame_l00_counter % 10 == 0) {
            p = part_spawn_gravity_fade(missile->position, g_default_vector, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (p) p[2] = *g_effect_param_pointer_a;
        }
        ref_L00_003E2510_00(glowing_trail_update, missile);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            table_clear_entry_flag(state->unk_34);
            DeleteMoby(missile);
            return;
        }
        ref_L00_003E2510_00(glowing_trail_update, missile);
        break;
    }
    if (missile->position[0] < 2.0f || missile->position[0] > 1021.0f ||
        missile->position[1] < 2.0f || missile->position[1] > 1021.0f ||
        missile->position[2] < 2.0f || missile->position[2] > 1021.0f) {
        table_clear_entry_flag(state->unk_34);
        DeleteMoby(missile);
    }
}
