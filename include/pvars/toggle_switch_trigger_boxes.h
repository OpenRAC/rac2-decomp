#ifndef PVARS_TOGGLE_SWITCH_TRIGGER_BOXES_H
#define PVARS_TOGGLE_SWITCH_TRIGGER_BOXES_H

#include "common.h"

/*
 * Class 4845.
 * Its update: toggle_switch_trigger_boxes_update.
 */
typedef struct ToggleSwitchTriggerBoxesVars {
    /* 0x00 */ s32 first_cuboid;
    /* 0x04 */ s32 second_cuboid;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 first_group;
    /* 0x14 */ s32 second_group;
    /* 0x18 */ s32 first_state;
    /* 0x1C */ s32 second_state;
} ToggleSwitchTriggerBoxesVars;

typedef char ToggleSwitchTriggerBoxesVarsSizeCheck[(sizeof(ToggleSwitchTriggerBoxesVars) == 0x20) ? 1 : -1];

#endif /* PVARS_TOGGLE_SWITCH_TRIGGER_BOXES_H */
