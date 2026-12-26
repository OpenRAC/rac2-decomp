#ifndef PVARS_MIRRORED_FRAGMENT_H
#define PVARS_MIRRORED_FRAGMENT_H

#include "common.h"

/*
 * Class 401.
 * Its update: mirrored_fragment_update.
 */
typedef struct MirroredFragmentVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ void *tracked;
} MirroredFragmentVars;

#endif /* PVARS_MIRRORED_FRAGMENT_H */
