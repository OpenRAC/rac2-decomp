#ifndef PVARS_TOGGLE_SWITCH_TRIGGER_BOXES_H
#define PVARS_TOGGLE_SWITCH_TRIGGER_BOXES_H

#include "common.h"

/*
 * Class 4845.
 * Its update: toggle_switch_trigger_boxes_update.
 */
typedef struct ToggleSwitchTriggerBoxesVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} ToggleSwitchTriggerBoxesVars;

typedef char ToggleSwitchTriggerBoxesVarsSizeCheck[(sizeof(ToggleSwitchTriggerBoxesVars) == 0x20) ? 1 : -1];

#endif /* PVARS_TOGGLE_SWITCH_TRIGGER_BOXES_H */
