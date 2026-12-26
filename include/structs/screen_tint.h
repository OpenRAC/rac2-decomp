#ifndef STRUCTS_SCREEN_TINT_H
#define STRUCTS_SCREEN_TINT_H

#include "common.h"

/* From rac1-decomp (include/structs/screen_tint.h, GPL-3.0): only what the code here uses. */

/* A colour over the whole screen. */
typedef struct ScreenTint {
    s32 on; /* 0x0 */
    union {
        u32 rgba;
        u8 part[4]; /* red, green, blue, alpha */
    } color; /* 0x4 */
    long blend; /* 0x8 GS_REG_ALPHA */
} ScreenTint;

#endif /* STRUCTS_SCREEN_TINT_H */
