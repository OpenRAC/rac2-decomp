#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosMobyVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 next_key;
    /* 0x16 */ s16 key_index;
    /* 0x18 */ u8 pad_18[0x18];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ s32 wrap_count;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *unk_3C;
} AranosMobyVars;

/* func_L14_003E4EA0 is a unit of its own: it reads four float constants through $gp (hence
   -g8), and it is built with -g, whose line label in front of the `mul.s` before the second
   division makes the assembler pad that `div.s` with retail's `nop` (the division-floor class
   of docs/build/compiler-notes.md, as in func_L23_004160B0). func_00282C48 is `fabs`. The state
   block is read as a halfword key table at +0x00, with the current position at +0x14 and the
   current key index at +0x16: the span runs from the key to the previous one (index != 0), or
   to one of three words (index == 0). Computing both results before the two stores gives
   retail's store order. */


extern float g_keyframe_blend_bias_a __attribute__((sda));
extern float g_keyframe_blend_bias_b __attribute__((sda));
extern float g_keyframe_blend_scale_a __attribute__((sda));
extern float g_keyframe_blend_scale_b __attribute__((sda));
extern float math_fabs(float);

/* Blends two numbers on a linked object based on how far its position has moved between two key points. */
void moby_update_keyframe_span_blend(Moby *self)
{
    AranosMobyVars *state = self->pvars;
    char *linked = state->unk_30;
    char *linkedVars;
    int nextKey;
    int wrapCount;
    u16 position;
    u16 keyIndex;
    float keyStart;
    float span;
    float ratioA;
    float ratioB;
    float blendA;
    float out0;
    float out1;

    if (linked == 0)
        return;
    linkedVars = *(char **)(linked + 0x68);
    keyIndex = (u16)state->key_index;
    if (state->key_index == 0) {
        wrapCount = state->wrap_count;
        if (wrapCount > 0) {
            nextKey = wrapCount;
            position = state->next_key;
        } else if (state->unk_38 >= 0) {
            position = state->next_key;
            nextKey = *(int *)(*(char **)(((char *)state->unk_3C) + 0x68) + 0x34);
        } else {
            nextKey = (s16)state->next_key;
            position = state->next_key;
        }
    } else {
        position = state->next_key;
        nextKey = *(s16 *)((char *)state + state->key_index * 2 - 2);
    }
    keyStart = (float)*(s16 *)((char *)state + (s16)keyIndex * 2);
    span = (float)(nextKey - *(s16 *)((char *)state + (s16)keyIndex * 2));
    ratioA = math_fabs((g_keyframe_blend_bias_a - 1.0f) - (g_keyframe_blend_bias_a + g_keyframe_blend_bias_a - 2.0f) * ((float)(s16)position - keyStart) / span);
    blendA = g_keyframe_blend_bias_a - ratioA;
    ratioB = math_fabs((g_keyframe_blend_bias_b - 1.0f) - (g_keyframe_blend_bias_b + g_keyframe_blend_bias_b - 2.0f) * ((float)(s16)state->next_key - keyStart) / span);
    out0 = blendA * g_keyframe_blend_scale_a;
    out1 = (g_keyframe_blend_bias_b - ratioB) * g_keyframe_blend_scale_b;
    *(float *)(linkedVars + 0x40) = out0;
    *(float *)(linkedVars + 0x44) = out1;
}
