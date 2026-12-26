#include "names.h"
/* func_PAL_L00_00424128, the PAL copy of func_L00_0041EE58: the same C, where rename func_L00_0041FC20 becomes func_PAL_L00_00424EF0; rename func_00334160 becomes func_PAL_00335DD0; rename func_L00_004200F0 becomes func_PAL_L00_004253C0. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HomingShotPalVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 shot_age;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *target;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 timer_38;
} HomingShotPalVars;

/* Homing shot, the twin of func_L00_003E2510 (L00_003D37E8-missile.c), with the same shape: the
 * lead correction and the length call share a tail that jump2 cross-jumps, and the store to t on
 * the other arm stops gcse propagating t over tracking_delta past the join. */
extern int save_is_record_value(int, int);
extern void FastVecScale(char *, char *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern int moby_is_target_dead(char *);
extern char *moby_get_private_value_0(char *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void part_l00_spawn_impact_spark_burst_2_pal(void *, int, int);
extern int weapon_start_health_drain_pal(void *, int, int);
extern int PlayMobySound(int, int, char *);
extern int fast_dec_word_timer(void *);
extern void rocket_spawn_smoke_burst_pal(void *);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern char *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
/* func_L00_002E6EF8 in 23 programs, its twin in levels 08, 09, 19 and 30. */
extern void ref_L00_0041EE58_00(void (*)(void *), void *);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);
extern char g_item_slot_to_record[];
typedef struct { unsigned char flag[4]; unsigned char enabled; char pad[0x6B]; float value; char tail[0x6C]; } BEE58Entry;
extern BEE58Entry g_weapon_l00_table[];
typedef struct { char pad[0x18]; char *target; char pad1[4]; float position[4]; } BEE58Hit;
extern BEE58Hit g_collision_result;
extern char g_default_vector[] __attribute__((sda));
extern unsigned char *g_effect_param_pointer_b;
extern unsigned char *g_effect_param_pointer_a;
extern int g_frame_l00_counter MACRO_ADDR;
extern void shot_update_and_draw_trail(void *);

/* Updates the homing shot: steers it at its target, tests the step for a hit, spawns the impact
   or smoke effects and the particle trail, and ends it when it hits or leaves the world. */
void homing_l00_shot_update_4_pal(Moby *obj)
{
    float previous[4], scratch[4], delta[4], temp[4];
    unsigned char hit[48];
    float particle[4];
    HomingShotPalVars *state = obj->pvars;
    char *target;
    char *info;
    char *part;
    float *tracking_delta;
    float length, speed, scale;
    int work, i;

    if (!save_is_record_value(state->unk_18, state->shot_age)) {
        DeleteMoby(obj);
        table_clear_entry_flag(state->unk_34);
        return;
    }
    vec_transform_or_copy(obj->position, obj->position);
    qcopy(previous, obj->position);
    gravity_get_up_direction(obj->position, scratch, 1);
    target = state->target;
    if (target) {
        if (*(unsigned char *)(target + 0x20) == 0xFE) goto clear_target;
        if (*(unsigned char *)(target + 0x20) == 0xFD) goto clear_target;
        if (moby_is_target_dead(target)) goto clear_target;
        {
            { float *t = delta;
            FastVecSub(t, ((char *)state->target) + 0x10, obj->position);
            tracking_delta = t;
            info = moby_get_private_value_0(state->target);
            if (info) {
                FastVecScale((char *)temp, ((char *)state->target) + 0xE0, *(float *)(info + 0x10));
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
    switch (obj->state) {
    case 0:
        part_steer_effect_direction(state->unk_34, state->unk_20, 0);
        FastVecAdd(obj->position, obj->position, state->unk_20);
        *(char **)(hit + 0x10) = obj;
        *(int *)(hit + 0x14) = 0x10000;
        *(float *)(hit + 0x1C) = ((BEE58Entry *)((unsigned char)g_item_slot_to_record[0x1E] * 0xE0 + (char *)g_weapon_l00_table))->value;
        *(int *)(hit + 0x20) = 1;
        qcopy(hit, state->unk_20);
        vec_scale_to_length(hit, hit, 1.0f);
        *(float *)(hit + 0xC) = 5627.925f;
        *(short *)(hit + 0x1A) = (u16)obj->oclass;
        hit[0x18] = 1;
        hit[0x19] = 1;
        if (CollLine(previous, obj->position, 0, g_hero.moby, hit)) {
            qcopy(obj->position, g_collision_result.position);
            if (!g_collision_result.target) part_l00_spawn_impact_spark_burst_2_pal(g_collision_result.position, 15, 0);
            else if (*(int *)(g_collision_result.target + 0x98)) {
                part_l00_spawn_impact_spark_burst_2_pal(g_collision_result.position, 10, 1);
                weapon_start_health_drain_pal(g_collision_result.target, 0x3C, (int)obj->parent);
            }
            PlayMobySound(0, 0, obj);
            obj->state = 1;
            state->target = 0;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer_38 = 5;
        } else if (fast_dec_word_timer(&state->timer_38)) {
            rocket_spawn_smoke_burst_pal(obj->position);
            obj->state = 1;
            state->target = 0;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer_38 = 5;
        }
        work = math_random_int_below(255);
        part = part_spawn_gravity_fade(obj->position, g_default_vector, 2, 0x205080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (part) part[2] = *g_effect_param_pointer_b;
        work = (work + 128) % 255;
        part = part_spawn_gravity_fade(obj->position, g_default_vector, 2, 0x205080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (part) part[2] = *g_effect_param_pointer_b;
        part = part_spawn_gravity_fade(obj->position, g_default_vector, 2, 0xFFFFFF, (work + 64) % 255, 48, 16, 252000.02f, 252000.02f, 0.0f, 1);
        if (part) part[2] = *g_effect_param_pointer_b;
        work = (int)delta;
        FastVecSub((void *)work, obj->position, previous);
        FastVecScale((char *)work, (char *)work, 0.4f);
        qcopy(temp, previous);
        tracking_delta = (float *)work;
        for (i = 4; i >= 0; i--) {
            work = math_random_int_below(255);
            scale = math_random_float_range(0.2f, 0.6f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.1f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.1f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(particle, g_default_vector, 12, 0x808080, work, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_frame_l00_counter % 10 == 0) {
            part = part_spawn_gravity_fade(obj->position, g_default_vector, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (part) part[2] = *g_effect_param_pointer_a;
        }
        ref_L00_0041EE58_00(shot_update_and_draw_trail, obj);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer_38)) {
            table_clear_entry_flag(state->unk_34);
            DeleteMoby(obj);
            return;
        }
        ref_L00_0041EE58_00(shot_update_and_draw_trail, obj);
        break;
    }
    if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
        obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
        obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
        table_clear_entry_flag(state->unk_34);
        DeleteMoby(obj);
    }
}
