#ifndef PVARS_TRIGGER2647_H
#define PVARS_TRIGGER2647_H

#include "common.h"

/*
 * Class 2647.
 * Its update: trigger_update_l02.
 */
typedef struct Trigger2647Vars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0xC];
} Trigger2647Vars;

typedef char Trigger2647VarsSizeCheck[(sizeof(Trigger2647Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGER2647_H */
