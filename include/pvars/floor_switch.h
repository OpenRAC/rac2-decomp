#ifndef PVARS_FLOOR_SWITCH_H
#define PVARS_FLOOR_SWITCH_H

#include "common.h"

/*
 * Class 3836, 4617.
 * Its update: floor_switch_update_l20, floor_switch_update_l09.
 */
typedef struct FloorSwitchVars {
    /* 0x00 */ s32 objects[4];
    /* 0x10 */ s32 modes[4];
    /* 0x20 */ f32 angle;
    /* 0x24 */ s32 activated;
    /* 0x28 */ u32 event;
    /* 0x2C */ s32 callback;
} FloorSwitchVars;

#endif /* PVARS_FLOOR_SWITCH_H */
