#ifndef PVARS_TRIGGER_SLOT_H
#define PVARS_TRIGGER_SLOT_H

#include "common.h"

/*
 * Class 4021.
 * Its update: trigger_slot_burst_update.
 */
typedef struct TriggerSlotVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ f32 spin_speed;
    /* 0x08 */ s32 watched_group;
    /* 0x0C */ s32 sound;
} TriggerSlotVars;

typedef char TriggerSlotVarsSizeCheck[(sizeof(TriggerSlotVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGER_SLOT_H */
