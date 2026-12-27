#ifndef STRUCTS_LEVELS_PROCESS_OBJECT_COLLISION_DAMAGE_H
#define STRUCTS_LEVELS_PROCESS_OBJECT_COLLISION_DAMAGE_H

#include "common.h"

/* A colour flash: gfx_start_color_fade starts it, gfx_update_color_fade plays it. */
typedef struct {
    u8 pad00[0x04];
    u8 baseColor[3];            /* 0x04: the moby's own colour */
    u8 flashColor[3];           /* 0x07: 0 leaves a channel alone */
} ColorFlash;

/* The instance data of the mobies this callback serves. */
typedef struct {
    f32 *health;                /* 0x00 */
    u8 pad04[0x10 - 0x04];
    ColorFlash *flash;          /* 0x10: 0 when it has none */
} TargetVars;

#endif
