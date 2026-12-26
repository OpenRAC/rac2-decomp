#ifndef PVARS_SLOT_MACHINE_H
#define PVARS_SLOT_MACHINE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SlotMachineVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 mode_5C;
    /* 0x60 */ u8 pad_60[0x30];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 mode_98;
    /* 0x9C */ u8 pad_9C[0x8];
    /* 0xA4 */ s32 unk_A4;
} SlotMachineVars;

#endif /* PVARS_SLOT_MACHINE_H */
