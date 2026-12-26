#ifndef PVARS_MINI_NUKE_H
#define PVARS_MINI_NUKE_H

#include "common.h"

/*
 * Class 2650 (MOBY_CLASS_MINI_NUKE).
 * Its update: mini_l00_nuke_update, mini_l04_nuke_update.
 */
typedef struct MiniNukeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 has_hit;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 rumble;
} MiniNukeVars;

#endif /* PVARS_MINI_NUKE_H */
