#ifndef PVARS_BARLOW_ENCOUNTER_TRIGGER_H
#define PVARS_BARLOW_ENCOUNTER_TRIGGER_H

#include "common.h"

/*
 * Class 4439.
 * Its update: barlow_encounter_trigger_update.
 */
typedef struct BarlowEncounterTriggerVars {
    /* 0x00 */ u32 watched_moby;
    /* 0x04 */ u8 pad_04[0xC];
} BarlowEncounterTriggerVars;

typedef char BarlowEncounterTriggerVarsSizeCheck[(sizeof(BarlowEncounterTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BARLOW_ENCOUNTER_TRIGGER_H */
