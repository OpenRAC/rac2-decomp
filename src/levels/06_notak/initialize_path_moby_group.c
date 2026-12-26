#include "names.h"
/* Path group setup, motion and spacing update. This unit needs -g for division padding. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePathMobySpacingVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 deceleration;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ void *path;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ f32 next_speed;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 loop;
    /* 0x44 */ u8 pad_44[0x8];
    /* 0x4C */ f32 phase;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
} UpdatePathMobySpacingVars;

extern void path_sample_position(char *, int, float *, float *, int, float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern float math_random_float_range(float, float);
extern float g_bob_l06_amplitude __attribute__((sda));

extern unsigned short *g_group_l06_id_lists[];
typedef struct { char prefix[0x68]; char *state; char tail[0x94]; } PathMoby;
extern PathMoby *g_moby_l06_table;
extern char *g_path_list[];
/* Tuning ranges, read only here. The upper bounds are read-only declarations: retail schedules
   their loads ahead of the stores before them and keeps them absolute; the lower bounds go to
   the call slots, where the assembler addresses them through $gp. */
extern int g_spawn_timer_min;
extern const int g_spawn_timer_max;
extern float g_spawn_spin_min;
extern const float g_spawn_spin_max;
extern float fast_vec_dist(void *, void *);
extern float math_random_signed_float_range(float, float);
extern float IntToFloat(int);
extern void vec_clear_128(void *);
extern int math_random_int_range(int, int);
extern float math_random_angle(void);

/* Space the group's objects around a path and initialize their movement. */
void InitializePathMobyGroup(int group)
{
    unsigned short *entry = g_group_l06_id_lists[group];
    char *path, *state, *last;
    float reciprocal, pathLength;
    int count, reverse, closed;
    if (!entry)
        return;
    state = g_moby_l06_table[*entry & 0x7FFF].state;
    path = g_path_list[*(int *)state];
    count = 0;
    reciprocal = fast_vec_dist(path + 0x10, path + 0x20);
    reciprocal = 1.0f / reciprocal;
    pathLength = (float)*(int *)path;
    closed = 1;
    if (!(fast_vec_dist(path + 0x10, path + (*(int *)path << 4)) < 5.0f))
        closed = 0;
    do {
        last = (char *)&g_moby_l06_table[*entry & 0x7FFF];
        count++;
    } while ((short)*entry++ >= 0);
    entry = g_group_l06_id_lists[group];
    reverse = count - 1;
    do {
        Moby *moby = (char *)&g_moby_l06_table[*entry & 0x7FFF];
        float position;
        state = moby->pvars;
        *(float *)(state + 0x14) = (reciprocal * (1.0f / 60.0f)) *
                                  math_random_float_range(*(float *)(state + 8), *(float *)(state + 0xC));
        *(float *)(state + 0x18) = (reciprocal * 0.0002777777845f) *
                                  (*(float *)(state + 0xC) - *(float *)(state + 8));
        position = IntToFloat(reverse);
        reverse--;
        position = position / IntToFloat(count);
        position *= pathLength;
        *(char **)(state + 0x34) = last;
        *(float *)(state + 0x60) = reciprocal;
        *(char **)(state + 0x30) = path;
        *(int *)(state + 0x40) = closed;
        *(float *)(state + 0x38) = *(float *)(state + 0x14);
        *(float *)(state + 0x5C) = *(float *)(state + 0x14);
        *(float *)(state + 0x1C) = reciprocal * 3.5f;
        *(float *)(state + 0x10) = position;
        vec_clear_128(state + 0x20);
        *(float *)(state + 0x20) = math_random_signed_float_range(0.0f, *(float *)(state + 4));
        *(float *)(state + 0x28) = math_random_signed_float_range(0.0f, *(float *)(state + 4));
        *(int *)(state + 0x48) = math_random_int_range(g_spawn_timer_min, g_spawn_timer_max);
        *(float *)(state + 0x4C) = math_random_angle();
        *(float *)(state + 0x50) = math_random_signed_float_range(g_spawn_spin_min, g_spawn_spin_max) * 0.0002908882452f;
        moby->state = 1;
        moby->draw_dist = 0xFF;
        *(int *)(state + 0x54) = -1;
        last = moby;
    } while ((short)*entry++ >= 0);
}

/* Advance a moving object's path and keep its spacing from the next object. */
void UpdatePathMobySpacing(Moby *moby)
{
    UpdatePathMobySpacingVars *state = moby->pvars;
    char *next;
    float phase, pathPosition;
    int length;
    path_sample_position(state->path, state->loop,
                 moby->position, moby->rot, 0, state->unk_10);
    phase = FastAddRotations(state->phase, state->unk_50);
    state->phase = phase;
    moby->position[2] += g_bob_l06_amplitude * FastSin(phase);
    length = *((int *)state->path);
    pathPosition = state->unk_10 + state->unk_14;
    state->unk_10 = pathPosition;
    if ((float)length <= pathPosition)
        state->unk_10 = pathPosition - (float)length;
    if (state->unk_14 > state->next_speed)
        state->unk_14 -= state->deceleration;
    else
        state->unk_14 += state->deceleration;
    next = state->unk_34;
    if (next && next != moby) {
        char *other = *(char **)(next + 0x68);
        float nextSpeed;
        float gap = *(float *)(other + 0x10) - state->unk_10;
        float ownSpeed;
        if (gap < 0.0f)
            gap += (float)*((int *)state->path);
        nextSpeed = *(float *)(other + 0x38);
        ownSpeed = state->next_speed;
        if (nextSpeed < ownSpeed) {
            float difference = ownSpeed - nextSpeed;
            float deceleration = state->deceleration;
            float nextMargin = *(float *)(other + 0x1C);
            float ownMargin = state->unk_1C;
            deceleration += deceleration;
            /* The shared source line preserves the measured debug-label padding. */
            difference *= difference; if (gap < difference / deceleration + nextMargin + ownMargin) {
                *(float *)(other + 0x38) = ownSpeed;
                state->next_speed = nextSpeed;
            }
        }
        if (*(unsigned char *)(((char *)state->unk_34) + 0x20) == 2 &&
            gap < state->unk_1C * 3.0f) {
            state->unk_5C = state->next_speed;
            state->next_speed = 0;
        }
        if (*(unsigned char *)(((char *)state->unk_34) + 0x20) == 3) {
            state->next_speed = state->unk_5C;
            state->unk_34 = *(char **)(other + 0x34);
        }
        if (state->next_speed != 0.0f)
            return;
        if (*(float *)(other + 0x38) == 0.0f)
            return;
        state->next_speed = *(float *)(other + 0x38);
    } else {
        float random = math_random_float_range(state->unk_08, state->unk_0C);
        state->next_speed = (state->unk_60 * (1.0f / 60.0f)) * random;
    }
}
