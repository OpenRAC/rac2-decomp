#ifndef PVARS_VISIBOMB_MISSILE_H
#define PVARS_VISIBOMB_MISSILE_H

#include "common.h"

/*
 * Class 832.
 * Its update: visibomb_missile_watcher_update.
 */
typedef struct VisibombMissileVars {
    /* 0x000 */ u8 pad_000[0x140];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0xC];
} VisibombMissileVars;

typedef char VisibombMissileVarsSizeCheck[(sizeof(VisibombMissileVars) == 0x150) ? 1 : -1];

#endif /* PVARS_VISIBOMB_MISSILE_H */
