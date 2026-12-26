#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WaveLineVars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u8 pad_1E[0x2];
    /* 0x20 */ void *child;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30[4];
} WaveLineVars;

/* Clear both entry tables and reset the record state. */
void wave_line_reset_effect_pal(Moby *object)
{
    WaveLineVars *state = object->pvars;
    int i;

    for (i = 0; i < 10; i++) {
        *(int *)(((char *)state->unk_00) + i * 16 + 0) = 0;
        *(int *)(((char *)state->unk_00) + i * 16 + 4) = 0;
        *(int *)(((char *)state->unk_00) + i * 16 + 8) = 0;
        *(float *)(((char *)state->unk_00) + i * 16 + 12) = 1.0f;
    }

    for (i = 0; i < 20; i++) {
        *(int *)(((char *)state->unk_04) + i * 16 + 0) = 0;
        *(int *)(((char *)state->unk_04) + i * 16 + 4) = 0;
        *(int *)(((char *)state->unk_04) + i * 16 + 8) = 0;
        *(float *)(((char *)state->unk_04) + i * 16 + 12) = 1.0f;
    }

    state->unk_0C = 0;
    state->unk_1C = 5;
    state->unk_10 = 0;
    state->unk_14 = 0;
    state->unk_08 = 0;
}


