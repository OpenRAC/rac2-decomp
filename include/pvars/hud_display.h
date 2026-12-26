#ifndef PVARS_HUD_DISPLAY_H
#define PVARS_HUD_DISPLAY_H

#include "common.h"

/*
 * Class 4400.
 * Its update: hud_init_display_width_value, moby_init_from_rotation.
 */
typedef struct HudDisplayVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
} HudDisplayVars;

typedef char HudDisplayVarsSizeCheck[(sizeof(HudDisplayVars) == 0x20) ? 1 : -1];

#endif /* PVARS_HUD_DISPLAY_H */
