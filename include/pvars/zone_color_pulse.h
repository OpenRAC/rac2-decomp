#ifndef PVARS_ZONE_COLOR_PULSE_H
#define PVARS_ZONE_COLOR_PULSE_H

#include "common.h"

/*
 * Class 4361.
 * Its update: zone_color_pulse_update.
 */
typedef struct ZoneColorPulseVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 linked_moby;
    /* 0x08 */ s32 linked_moby_2;
    /* 0x0C */ u8 pad_0C[0x4];
} ZoneColorPulseVars;

typedef char ZoneColorPulseVarsSizeCheck[(sizeof(ZoneColorPulseVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ZONE_COLOR_PULSE_H */
