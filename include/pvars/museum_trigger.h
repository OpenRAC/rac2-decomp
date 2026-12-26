#ifndef PVARS_MUSEUM_TRIGGER_H
#define PVARS_MUSEUM_TRIGGER_H

#include "common.h"

/*
 * Class 4839.
 * Its update: museum_trigger_update.
 */
typedef struct MuseumTriggerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} MuseumTriggerVars;

typedef char MuseumTriggerVarsSizeCheck[(sizeof(MuseumTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_MUSEUM_TRIGGER_H */
