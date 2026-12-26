#ifndef PVARS_SIBERIUS_ENTITY_SENDER_H
#define PVARS_SIBERIUS_ENTITY_SENDER_H

#include "common.h"

/*
 * Class 3356.
 * Its update: entity_sender_update.
 */
typedef struct SiberiusEntitySenderVars {
    /* 0x00 */ s32 group;
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 platform;
    /* 0x14 */ s32 timer;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
} SiberiusEntitySenderVars;

typedef char SiberiusEntitySenderVarsSizeCheck[(sizeof(SiberiusEntitySenderVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SIBERIUS_ENTITY_SENDER_H */
