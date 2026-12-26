#ifndef PVARS_MUSEUM_INFO_H
#define PVARS_MUSEUM_INFO_H

#include "common.h"

/*
 * Class 2263.
 * Its update: museum_info_stand_update.
 */
typedef struct MuseumInfoVars {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s32 unk_00C;
    /* 0x010 */ u8 pad_010[0x190];
} MuseumInfoVars;

typedef char MuseumInfoVarsSizeCheck[(sizeof(MuseumInfoVars) == 0x1A0) ? 1 : -1];

#endif /* PVARS_MUSEUM_INFO_H */
