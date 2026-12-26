#ifndef GLOBALS_LOCK_ON_MARKER_H
#define GLOBALS_LOCK_ON_MARKER_H
#include "common.h"

/* One entry of g_lock_on_marker: cam override slot pointer. */
typedef struct LockOnMarker {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 x_c;
    /* 0x010 */ u8 pad_010[0xF];
    /* 0x01F */ u8 x1_f;
    /* 0x020 */ f32 pos[4];
    /* 0x030 */ u8 pad_030[0x10];
} LockOnMarker;

#endif
