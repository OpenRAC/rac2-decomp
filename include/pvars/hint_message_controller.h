#ifndef PVARS_HINT_MESSAGE_CONTROLLER_H
#define PVARS_HINT_MESSAGE_CONTROLLER_H

#include "common.h"

/*
 * Class 3107.
 * Its update: hint_message_controller_update.
 */
typedef struct HintMessageControllerVars {
    /* 0x00 */ s32 area[7];
    /* 0x1C */ u8 message_active;
    /* 0x1D */ u8 initial_flag;
    /* 0x1E */ s16 counter;
    /* 0x20 */ s32 object_index;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 exit_area;
    /* 0x2C */ s32 message_timer;
    /* 0x30 */ s32 weapon_area;
    /* 0x34 */ s32 message_arg;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s32 initial_progress;
    /* 0x40 */ s32 repeat_area;
    /* 0x44 */ s32 late_area;
    /* 0x48 */ s32 dialogue_timer;
    /* 0x4C */ s32 dialogue_index;
    /* 0x50 */ s32 dialogue_areas[11];
    /* 0x7C */ s32 special_area;
    /* 0x80 */ s32 mission_area;
    /* 0x84 */ s32 dialogue_active;
    /* 0x88 */ s32 dialogues[4];
    /* 0x98 */ s32 special_dialogue;
    /* 0x9C */ s32 last_dialogue;
    /* 0xA0 */ s32 complete_area0;
    /* 0xA4 */ s32 complete_area1;
    /* 0xA8 */ u8 pad_A8[0x4];
    /* 0xAC */ s32 departure_area;
    /* 0xB0 */ s32 departed;
    /* 0xB4 */ s32 camera_index;
} HintMessageControllerVars;

#endif /* PVARS_HINT_MESSAGE_CONTROLLER_H */
