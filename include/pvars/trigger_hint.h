#ifndef PVARS_TRIGGER_HINT_H
#define PVARS_TRIGGER_HINT_H

#include "common.h"

/*
 * Class 3119.
 * Its update: trigger_hint_update.
 */
typedef struct TriggerHintVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} TriggerHintVars;

typedef char TriggerHintVarsSizeCheck[(sizeof(TriggerHintVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGER_HINT_H */
