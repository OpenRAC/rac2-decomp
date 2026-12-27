#ifndef PVARS_WAVE_LINE_H
#define PVARS_WAVE_LINE_H

#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4501.
 * Its update: wave_line_update.
 */
typedef struct WaveLineVars {
    /* 0x00 */ Vec4 *line_points;
    /* 0x04 */ Vec4 *wave_points;
    /* 0x08 */ f32 phase1;
    /* 0x0C */ f32 phase2;
    /* 0x10 */ f32 phase3;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 sound;
    /* 0x1C */ s16 timer;                   /* frames until it hits the target */
    /* 0x1E */ u16 life;
    /* 0x20 */ struct Moby *target;
    /* 0x24 */ s32 color;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ Vec4 end;                    /* the line goes from its position to here */
} WaveLineVars;

#endif /* PVARS_WAVE_LINE_H */
