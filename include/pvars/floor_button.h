#ifndef PVARS_FLOOR_BUTTON_H
#define PVARS_FLOOR_BUTTON_H

#include "common.h"

/*
 * Class 2209.
 * Its update: FloorButtonUpdate.
 */
typedef struct FloorButtonVars {
    /* 0x00 */ s32 path; /* 0x00: index into g_paths_l00, -1 for none */
    /* 0x04 */ f32 tag; /* 0x04: the button clears the path points tagged with it */
    /* 0x08 */ s32 by_mission; /* 0x08: also pressed once the moby's mission is complete */
    /* 0x0C */ f32 phase; /* 0x0C: glow pulse angle */
} FloorButtonVars;

#endif /* PVARS_FLOOR_BUTTON_H */
