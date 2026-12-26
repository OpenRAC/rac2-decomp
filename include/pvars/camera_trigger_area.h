#ifndef PVARS_CAMERA_TRIGGER_AREA_H
#define PVARS_CAMERA_TRIGGER_AREA_H

#include "common.h"

/*
 * Class 2571.
 * Its update: camera_trigger_area_update.
 */
typedef struct CameraTriggerAreaVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ s32 cuboid;
    /* 0x08 */ u8 pad_08[0x10];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x6C];
} CameraTriggerAreaVars;

typedef char CameraTriggerAreaVarsSizeCheck[(sizeof(CameraTriggerAreaVars) == 0x90) ? 1 : -1];

#endif /* PVARS_CAMERA_TRIGGER_AREA_H */
