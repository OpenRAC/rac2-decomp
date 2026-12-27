#ifndef PVARS_RIBBON_H
#define PVARS_RIBBON_H

#include "common.h"
#include "structs/vector.h"

/*
 * Class 3968.
 * Its update: ribbon_update.
 */
typedef struct RibbonVars {
    /* 0x00 */ VecQuad pos; /* 0x00 */
    /* 0x10 */ VecQuad next; /* 0x10 */
    /* 0x20 */ f32 height; /* 0x20 */
    /* 0x24 */ s32 handle; /* 0x24 */
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 count; /* 0x2C */
    /* 0x30 */ s32 mode; /* 0x30 */
    /* 0x34 */ s32 shape; /* 0x34 */
    /* 0x38 */ s32 row; /* 0x38 */
    /* 0x3C */ s32 dirty; /* 0x3C */
    /* 0x40 */ f32 unk_40; /* 0x40 */
    /* 0x44 */ f32 unk_44; /* 0x44 */
    /* 0x48 */ s32 core_color; /* 0x48 */
    /* 0x4C */ s32 halo_color; /* 0x4C */
} RibbonVars;

#endif /* PVARS_RIBBON_H */
