#ifndef PVARS_WAVE_LINE_H
#define PVARS_WAVE_LINE_H

#include "common.h"

struct Moby;

/*
 * Class 4501.
 * Its update: wave_line_update.
 */
typedef struct WaveLineVars {
    /* 0x00 */ void *point_buffer;
    /* 0x04 */ void *state_buffer;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 sound;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u16 life;
    /* 0x20 */ struct Moby *child;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 velocity[4];
} WaveLineVars;

#endif /* PVARS_WAVE_LINE_H */
