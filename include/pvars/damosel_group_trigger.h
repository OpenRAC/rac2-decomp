#ifndef PVARS_DAMOSEL_GROUP_TRIGGER_H
#define PVARS_DAMOSEL_GROUP_TRIGGER_H

#include "common.h"

/*
 * Class 3841.
 * Its update: UpdateDamoselGroupTriggerController.
 */
typedef struct DamoselGroupTriggerVars {
    /* 0x000 */ u8 pad_000[0x44];
    /* 0x044 */ s32 cuboid_index_44;
    /* 0x048 */ u8 pad_048[0x38];
    /* 0x080 */ f32 *unk_080;
    /* 0x084 */ s32 cuboid_index_84;
    /* 0x088 */ s32 mode;
    /* 0x08C */ u8 pad_08C[0x1C];
    /* 0x0A8 */ s16 unk_0A8;
    /* 0x0AA */ s16 unk_0AA;
    /* 0x0AC */ s16 unk_0AC;
    /* 0x0AE */ s16 unk_0AE;
    /* 0x0B0 */ u8 pad_0B0[0x8];
    /* 0x0B8 */ s32 unk_0B8;
    /* 0x0BC */ u8 pad_0BC[0x4];
    /* 0x0C0 */ s32 unk_0C0;
    /* 0x0C4 */ s32 unk_0C4;
    /* 0x0C8 */ s32 unk_0C8;
    /* 0x0CC */ s32 unk_0CC;
    /* 0x0D0 */ s32 unk_0D0;
    /* 0x0D4 */ s32 unk_0D4;
    /* 0x0D8 */ s32 unk_0D8;
    /* 0x0DC */ u8 pad_0DC[0x4];
    /* 0x0E0 */ s32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0x4];
    /* 0x0E8 */ s32 unk_0E8;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ s32 reach;
    /* 0x104 */ s32 request_key;
    /* 0x108 */ u8 pad_108[0x8];
} DamoselGroupTriggerVars;

typedef char DamoselGroupTriggerVarsSizeCheck[(sizeof(DamoselGroupTriggerVars) == 0x110) ? 1 : -1];

#endif /* PVARS_DAMOSEL_GROUP_TRIGGER_H */
