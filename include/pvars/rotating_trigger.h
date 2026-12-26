#ifndef PVARS_ROTATING_TRIGGER_H
#define PVARS_ROTATING_TRIGGER_H

#include "common.h"

/*
 * Class 3792.
 * Its update: rotating_trigger_update.
 */
typedef struct RotatingTriggerVars {
    /* 0x00 */ s32 target_index;
    /* 0x04 */ f32 spin;
    /* 0x08 */ u8 is_first_frame;
    /* 0x09 */ u8 holds_hero;
    /* 0x0A */ u8 group_state;
    /* 0x0B */ u8 enabled;
    /* 0x0C */ s32 group_id;
    /* 0x10 */ u8 is_done;
    /* 0x11 */ u8 ignores_mission;
    /* 0x12 */ u8 marks_mission;
    /* 0x13 */ u8 needs_mission;
    /* 0x14 */ u8 pad_14[0xC];
} RotatingTriggerVars;

typedef char RotatingTriggerVarsSizeCheck[(sizeof(RotatingTriggerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_ROTATING_TRIGGER_H */
