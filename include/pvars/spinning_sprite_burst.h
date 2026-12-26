#ifndef PVARS_SPINNING_SPRITE_BURST_H
#define PVARS_SPINNING_SPRITE_BURST_H

#include "common.h"

/*
 * Class 4877.
 * Its update: spinning_sprite_burst_update.
 */
typedef struct SpinningSpriteBurstVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} SpinningSpriteBurstVars;

typedef char SpinningSpriteBurstVarsSizeCheck[(sizeof(SpinningSpriteBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPINNING_SPRITE_BURST_H */
