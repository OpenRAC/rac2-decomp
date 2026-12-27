#ifndef PVARS_SCROLLING_STREAM_H
#define PVARS_SCROLLING_STREAM_H

#include "common.h"

/*
 * Class 4582.
 * Its update: scrolling_stream_update.
 */
typedef struct ScrollingStreamVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 target_index;
    /* 0x20 */ f32 span;
} ScrollingStreamVars;

#endif /* PVARS_SCROLLING_STREAM_H */
