#ifndef PVARS_TELEPORTER_H
#define PVARS_TELEPORTER_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct TeleporterVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 distance;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x44];
    /* 0x6C */ s32 unk_6C;
} TeleporterVars;

#endif /* PVARS_TELEPORTER_H */
