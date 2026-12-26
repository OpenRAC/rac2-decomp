#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePathMobySpacing2Vars {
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
    /* 0x38 */ f32 speed;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 loop;
    /* 0x44 */ u8 pad_44[0x8];
    /* 0x4C */ f32 phase;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
} UpdatePathMobySpacing2Vars;

extern void path_sample_position(char *, int, float *, float *, int, float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern float math_random_float_range(float, float);
extern float g_bob_l06_amplitude __attribute__((sda));

/* Advance a moving object's path and keep its spacing from the next object. */
void update_path_moby_spacing_pal(Moby *moby)
{
    UpdatePathMobySpacing2Vars *state = moby->pvars;
    char *next;
    float phase, path_position;
    int length;
    path_sample_position(state->path, state->loop,
                 moby->position, moby->rot, 0, state->unk_10);
    phase = FastAddRotations(state->phase, state->unk_50);
    state->phase = phase;
    moby->position[2] += g_bob_l06_amplitude * FastSin(phase);
    length = *((int *)state->path);
    path_position = state->unk_10 + state->unk_14;
    state->unk_10 = path_position;
    if ((float)length <= path_position)
        state->unk_10 = path_position - (float)length;
    if (state->unk_14 > state->speed)
        state->unk_14 -= state->deceleration;
    else
        state->unk_14 += state->deceleration;
    next = state->unk_34;
    if (next && next != moby) {
        char *other = *(char **)(next + 0x68);
        float next_speed;
        float gap = *(float *)(other + 0x10) - state->unk_10;
        float own_speed;
        if (gap < 0.0f)
            gap += (float)*((int *)state->path);
        next_speed = *(float *)(other + 0x38);
        own_speed = state->speed;
        if (next_speed < own_speed) {
            float difference = own_speed - next_speed;
            float deceleration = state->deceleration;
            float next_margin = *(float *)(other + 0x1C);
            float own_margin = state->unk_1C;
            deceleration += deceleration;
            /* The shared source line preserves the measured debug-label padding. */
            difference *= difference; if (gap < difference / deceleration + next_margin + own_margin) {
                *(float *)(other + 0x38) = own_speed;
                state->speed = next_speed;
            }
        }
        if (*(unsigned char *)(((char *)state->unk_34) + 0x20) == 2 &&
            gap < state->unk_1C * 3.0f) {
            state->unk_5C = state->speed;
            state->speed = 0;
        }
        if (*(unsigned char *)(((char *)state->unk_34) + 0x20) == 3) {
            state->speed = state->unk_5C;
            state->unk_34 = *(char **)(other + 0x34);
        }
        if (state->speed != 0.0f)
            return;
        if (*(float *)(other + 0x38) == 0.0f)
            return;
        state->speed = *(float *)(other + 0x38);
    } else {
        float random = math_random_float_range(state->unk_08, state->unk_0C);
        state->speed = (state->unk_60 * (0.020000001f)) * random;
    }
}
